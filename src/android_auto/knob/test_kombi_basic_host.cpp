// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Valentin Radu
//
// Host test of kombi_basic.hpp: the base cluster's (KOMBI low) list line against the line the cluster showed (car
// 2026-12-23: "NBT TEST" to 3002 E0/02 C04), and the detection rule.
//   g++ -std=c++11 -Wall -I. test_kombi_basic_host.cpp -o /tmp/tb && /tmp/tb
#include "kombi_basic.hpp"
#include <stdio.h>
#include <string.h>

static int g_fail = 0, g_n = 0;

static std::string hex(const std::vector<uint8_t>& v) {
    std::string s;
    char b[3];
    for (size_t i = 0; i < v.size(); ++i) { snprintf(b, sizeof(b), "%02x", v[i]); s += b; }
    return s;
}

static void check(const char* what, const std::vector<uint8_t>& got, const char* want) {
    ++g_n;
    const std::string h = hex(got);
    if (h == want) return;
    ++g_fail;
    printf("FAIL %s\n  got  %s\n  want %s\n", what, h.c_str(), want);
}

static void checkKind(const char* what, kbasic::Kind got, kbasic::Kind want) {
    ++g_n;
    if (got == want) return;
    ++g_fail;
    printf("FAIL %s\n  got  %d\n  want %d\n", what, (int)got, (int)want);
}

int main() {
    using namespace kbasic;
    // car 2026-12-23: shown on the cluster
    check("NBT TEST", line(0x02, 0x13, "NBT TEST"), "02130100ffff00004e00420054002000540045005300540000");
    check("clear", clear(), "00000000ffff000000");
    check("empty text", line(0x02, 0x10, ""), "02100100ffff000000");
    // 25 characters (confirmed visible on MINI F56 BKombi), after the filter
    std::vector<uint8_t> l = line(0x02, 0x13, std::string(35, 'a'));
    check("cut at 25: size", std::vector<uint8_t>(1, (uint8_t)l.size()), "3b");   // 6 + 1 + 50 + 2 = 59
    check("cut at 25: last", std::vector<uint8_t>(l.end() - 4, l.end()), "00610000");
    check("accent kept, emoji out", line(0x02, 0x10, "Caf\xc3\xa9 \xe2\x9d\xa4"), "02100100ffff00004300610066" "00e90000");
    // arrow rows: words plus the arrow, the arrow not filtered (explicit EN & ES)
    check("next", rowLine(0x02, 0x12, kombi::symbolRow(1, 2), false),
          "02120100ffff00" "004e00650078007400200074007200610063006b0020203a" "0000");
    check("prev", rowLine(0x02, 0x11, kombi::symbolRow(2, 1), false),
          "02110100ffff00" "2039" "0020" "0050" "0072" "0065" "0076" "0069" "006f" "0075" "0073" "0020" "0074" "0072"
          "0061" "0063" "006b" "0000");
    check("next es", rowLine(0x02, 0x12, kombi::symbolRow(1, 2), true),
          "02120100ffff00" "005300690067007500690065006e007400650020007000690073007400610020203a" "0000");
    check("prev es", rowLine(0x02, 0x11, kombi::symbolRow(2, 1), true),
          "02110100ffff00" "2039" "0020" "0050006900730074006100200061006e0074006500720069006f0072" "0000");
    check("text row = line", rowLine(0x02, 0x13, kombi::textRow("Song", true)), hex(line(0x02, 0x13, "Song")).c_str());
    // flags
    check("first", std::vector<uint8_t>(1, flags(3, 1, true)), "12");
    check("middle", std::vector<uint8_t>(1, flags(3, 2, true)), "13");
    check("last", std::vector<uint8_t>(1, flags(3, 3, true)), "11");
    check("not selectable", std::vector<uint8_t>(1, flags(3, 2, false)), "03");
    check("one row", std::vector<uint8_t>(1, flags(1, 1, true)), "10");
    // listLine: the focused row; empty rows clear; focus 0 is row 1; past the end is the last
    std::vector<kombi::Row> rows;
    rows.push_back(kombi::symbolRow(1, 2));
    rows.push_back(kombi::textRow("Song", true));
    rows.push_back(kombi::symbolRow(2, 1));
    std::vector<std::string> act;
    act.push_back("next"); act.push_back("playpause"); act.push_back("prev");
    check("focus 2", listLine(rows, 2, act), hex(line(0x02, 0x13, "Song")).c_str());
    check("focus 0", listLine(rows, 0, act), hex(rowLine(0x02, 0x12, rows[0])).c_str());
    check("focus 9", listLine(rows, 9, act), hex(rowLine(0x02, 0x11, rows[2])).c_str());
    check("no rows", listLine(std::vector<kombi::Row>(), 1, std::vector<std::string>()), "00000000ffff000000");
    act[1] = "";
    check("no action", listLine(rows, 2, act), hex(line(0x02, 0x03, "Song")).c_str());
    // detection: any 0101 answer wins, even late; 3002 only after kDecideMs
    checkKind("6WA", decide(true, true, 0), kSixWa);
    checkKind("6WA late", decide(true, true, 9000), kSixWa);
    checkKind("6WA alone", decide(true, false, 5000), kSixWa);
    checkKind("basic early", decide(false, true, 1000), kWait);
    checkKind("basic", decide(false, true, 3000), kBasic);
    checkKind("none yet", decide(false, false, 2999), kWait);
    checkKind("none", decide(false, false, 3000), kNone);
    // which E0 message is an answer: anything from 0101 (the trip poll's answers too); from 3002 only the E0/02 FktIDs
    check("0101 FktIDs", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x0101, 0x00, 0x000, 0xC)), "01");
    check("0101 trip 509", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x0101, 0x00, 0x509, 0xC)), "01");
    check("0101 error", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x0101, 0x00, 0x000, 0xF)), "01");
    check("3002 E0/02 FktIDs", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x3002, 0x02, 0x000, 0xC)), "02");
    check("3002 E0/02 C05", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x3002, 0x02, 0xC05, 0xC)), "00");
    check("3002 E0/02 error", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x3002, 0x02, 0x000, 0xF)), "00");
    check("3002 E0/00", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x3002, 0x00, 0x000, 0xC)), "00");
    check("HMI", std::vector<uint8_t>(1, (uint8_t)answerFrom(0x2021, 0x02, 0x000, 0xC)), "00");
    // Turn-by-turn navigation on BKombi (flags = 0x00, no checkmark, verified Unicode arrows)
    check("nav right", navLine(navText(8, 0, 0, false, "200 m", 200, "Av", false)),
          "02000100ffff00" "2192" "0020003200300030006d002000410076" "0000");
    check("nav left no dist", navLine(navText(7, 0, 0, false, "", 0, "Sol", false)),
          "02000100ffff00" "2190" "00200053006f006c" "0000");
    check("nav cw roundabout exit 2", navLine(navText(32, 2, 0, false, "", 150, "", false)),
          "02000100ffff00" "21bb00320020003100350030006d" "0000");
    check("nav ccw roundabout exit 3", navLine(navText(34, 3, 0, false, "", 1500, "", false)),
          "02000100ffff00" "21ba003300200031002e0035006b006d" "0000");
    check("nav straight km round", navLine(navText(1, 0, 0, false, "", 12400, "", false)),
          "02000100ffff00" "2191002000310032006b006d" "0000");
    check("nav slight left", navLine(navText(5, 0, 0, false, "", 80, "", false)),
          "02000100ffff00" "2196002000380030006d" "0000");
    check("nav slight right", navLine(navText(6, 0, 0, false, "", 80, "", false)),
          "02000100ffff00" "2197002000380030006d" "0000");
    check("nav dest es", navLine(navText(39, 0, 0, false, "", 50, "", true)),
          "02000100ffff00" "2193002000350030006d002000440065007300740069006e006f" "0000");
    std::vector<uint8_t> nl = navLine(navText(8, 0, 0, false, "", 200, std::string(30, 'x'), false));
    check("nav cut at 22: flags 00", std::vector<uint8_t>(1, nl[1]), "00");
    check("nav cut at 22: size", std::vector<uint8_t>(1, (uint8_t)nl.size()), "35");   // 7 + 44 + 2 = 53 (0x35)
    // smart list_id icons verified on MINI F56 BKombi (2026-12-26); 0x04 also works on BMW F30 (PR #251)
    check("listLine kIdMedia", std::vector<uint8_t>(1, listLine(rows, 2, act, kIdMedia)[0]), "04");
    check("listLine kIdPhone", std::vector<uint8_t>(1, listLine(rows, 2, act, kIdPhone)[0]), "08");
    check("listLine kIdVoice", std::vector<uint8_t>(1, listLine(rows, 2, act, kIdVoice)[0]), "0a");
    check("listLine kIdContact", std::vector<uint8_t>(1, listLine(rows, 2, act, kIdContact)[0]), "0b");
    // unit suffix tests (1 m, 2/3 km, 4/5 mi, 6 ft, 7 yd; no double suffix when already present)
    check("nav unit 1 m", navLine(navText(8, 0, 0, false, "80", 80, "", false, 1)),
          "02000100ffff00" "2192002000380030006d" "0000");
    check("nav unit 3 km", navLine(navText(8, 0, 0, false, "2,5", 2500, "", false, 3)),
          "02000100ffff00" "219200200032002c0035006b006d" "0000");
    check("nav unit 5 mi", navLine(navText(8, 0, 0, false, "2.0", 3200, "", false, 5)),
          "02000100ffff00" "219200200032002e0030006d0069" "0000");
    check("nav unit 6 ft", navLine(navText(8, 0, 0, false, "500", 150, "", false, 6)),
          "02000100ffff00" "2192002000350030003000660074" "0000");
    check("nav unit 7 yd", navLine(navText(8, 0, 0, false, "100", 90, "", false, 7)),
          "02000100ffff00" "2192002000310030003000790064" "0000");
    check("nav unit 1 no double m", navLine(navText(8, 0, 0, false, "200 m", 200, "", false, 1)),
          "02000100ffff00" "21920020003200300030006d" "0000");
    // zero distance with no GPS fix should omit "0m" / "0,0km", while non-zero distText still displays
    check("nav zero dist -1m omit", navLine(navText(0, 0, 0, false, "0", -1, "Sigue", true, 1)),
          "02000100ffff00" "2191002000530069006700750065" "0000");
    check("nav zero dist 0 m dest", navLine(navText(39, 0, 0, false, "0 m", 0, "", true, 1)),
          "02000100ffff00" "2193002000440065007300740069006e006f" "0000");
    check("nav zero dist 0,0 km", navLine(navText(1, 0, 0, false, "0,0", -1, "Via", true, 3)),
          "02000100ffff00" "21910020005600690061" "0000");
    check("nav nonzero distText kept with -1m", navLine(navText(8, 0, 0, false, "200", -1, "Av", false, 1)),
          "02000100ffff00" "21920020003200300030006d002000410076" "0000");
    // BMW F30 BKombi fallback (unicodeArrows = false): ASCII and verified chevrons (‹ / ›)
    check("f30 right", navLine(navText(8, 0, 0, false, "200 m", 200, "Av", false, 1, false)),
          "02000100ffff00" "003e0020003200300030006d002000410076" "0000");
    check("f30 left", navLine(navText(7, 0, 0, false, "", 0, "Sol", false, 0, false)),
          "02000100ffff00" "003c00200053006f006c" "0000");
    check("f30 slight left", navLine(navText(5, 0, 0, false, "", 80, "", false, 0, false)),
          "02000100ffff00" "2039002000380030006d" "0000");
    check("f30 slight right", navLine(navText(6, 0, 0, false, "", 80, "", false, 0, false)),
          "02000100ffff00" "203a002000380030006d" "0000");
    check("f30 roundabout exit 2", navLine(navText(32, 2, 0, false, "", 150, "", false, 0, false)),
          "02000100ffff00" "005200320020003100350030006d" "0000");
    check("f30 u-turn", navLine(navText(11, 0, 0, false, "", 50, "", false, 0, false)),
          "02000100ffff00" "0055002000350030006d" "0000");
    check("f30 dest", navLine(navText(39, 0, 0, false, "", 50, "", false, 0, false)),
          "02000100ffff00" "0076002000350030006d002000440065007300740069006e006100740069006f006e" "0000");
    check("f30 straight", navLine(navText(1, 0, 0, false, "", 100, "", false, 0, false)),
          "02000100ffff00" "005e0020003100300030006d" "0000");
    printf("%d/%d passed\n", g_n - g_fail, g_n);
    return g_fail ? 1 : 0;
}

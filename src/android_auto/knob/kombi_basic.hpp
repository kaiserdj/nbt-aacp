// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Valentin Radu
//
// kombi_basic.hpp - the lists on the base instrument cluster (BKOMBI, "KOMBI low": K-CAN only, no 6WA/6WB). Such a car
// has no cluster at MOST 0101, so the FBlock CA lists of kombi_list.hpp go "not delivered" and the cluster shows "Not
// available". The HMI's own path for it (HmiMain3D, CPxyKIListBasic) is FBlock E0 (KombiInterface) instance 02 at the
// ZGW (3002), which passes it on over K-CAN: the cluster shows one line, the list's focused row.
//   C04 (write only), a Set (op 0): [list id][flags][01][00][ff][ff], then the text: 00, UTF-16BE, 00 00
//       the text at most 30 characters; flags 10 when the row is selectable, plus 2 first row, 1 last row, 3 a row in
//       between (lists of more than one row)
//   clear: 00 00 00 00 ff ff and an empty text
//   C05: one byte of state (Get: 00)
// Car 2026-12-23 (F30 BKOMBI): "02 13 01 00 ff ff" + "NBT TEST" from our own MOST device showed on the cluster; list ids
// 01 and 03 did nothing. The HMI writes its own line at every roller turn; the last line sent stays.
#pragma once
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "kombi_list.hpp"

namespace kbasic {

enum { kMaxChars = 25, kNavMaxChars = 22, kListId = 0x02, kDecideMs = 3000 };
// MINI F56 BKombi video-verified list_id icons/colors (2026-12-26, 3002 E0/02 C04; 0x0C..0x0F ignored):
enum ListId {
    kIdRadio = 0x02,    // red-orange radio box (0x01/0x02/0x05)
    kIdMedia = 0x04,    // red-orange media play <|> icon (0x04 works on both BMW F30 and MINI F56 BKombi)
    kIdPhone = 0x08,    // cyan phone bubble (0x08/0x09)
    kIdVoice = 0x0A,    // cyan speaking person + rounded blue speech-bubble frame
    kIdContact = 0x0B   // cyan contact silhouette + rounded blue speech-bubble frame
};
enum Fkt { kLine = 0xC04 };
enum Kind { kWait, kSixWa, kBasic, kNone };
// the arrows of the track list's words, written past the symbol filter (not car-tested; '>' / '<' if they show '?')
const unsigned kArrowNext = 0x203A, kArrowPrev = 0x2039;

inline bool isSpanish(const char* langFile = "/fs/ram3/nbt-aa-language") {
    char buf[32];
    FILE* f = langFile ? fopen(langFile, "r") : 0;
    if (!f) return false;
    const bool ok = fgets(buf, (int)sizeof(buf), f) != 0;
    fclose(f);
    return ok && buf[0] == 'e' && buf[1] == 's';
}

// focus 1-based
inline uint8_t flags(unsigned rows, unsigned focus, bool selectable) {
    uint8_t f = selectable ? 0x10 : 0x00;
    if (rows > 1) f |= focus <= 1 ? 2 : focus >= rows ? 1 : 3;
    return f;
}

inline void head(std::vector<uint8_t>& v, uint8_t id, uint8_t flags) {
    v.push_back(id); v.push_back(flags); v.push_back(0x01); v.push_back(0x00); v.push_back(0xFF); v.push_back(0xFF);
    v.push_back(0x00);
}

inline std::vector<uint8_t> line(uint8_t id, uint8_t flags, const std::string& text, size_t maxChars = kMaxChars) {
    std::vector<uint8_t> v;
    head(v, id, flags);
    kombi::putText(v, text, maxChars);
    kombi::put16(v, 0);
    return v;
}

inline std::vector<uint8_t> clear() {
    std::vector<uint8_t> v = line(0x00, 0x00, "");
    v[2] = 0x00;
    return v;
}

// a row; the track list's symbol rows as words: sym 1 (its top row) next, sym 2 previous
inline std::vector<uint8_t> rowLine(uint8_t id, uint8_t flags, const kombi::Row& r, bool es = isSpanish()) {
    if (!r.text.empty() || (r.sym != 1 && r.sym != 2)) return line(id, flags, r.text);
    std::vector<uint8_t> v;
    head(v, id, flags);
    if (r.sym == 1) {
        kombi::putText(v, es ? "Siguiente pista" : "Next track", kMaxChars);
        kombi::put16(v, ' ');
        kombi::put16(v, kArrowNext);
    } else {
        kombi::put16(v, kArrowPrev);
        kombi::put16(v, ' ');
        kombi::putText(v, es ? "Pista anterior" : "Previous track", kMaxChars);
    }
    kombi::put16(v, 0);
    return v;
}

// the list's line: its focused row (1-based; 0 the first, past the end the last), selectable when it has an action;
// no rows clear the line
inline std::vector<uint8_t> listLine(const std::vector<kombi::Row>& rows, unsigned focus,
                                     const std::vector<std::string>& act, uint8_t listId = kListId) {
    if (rows.empty()) return clear();
    const unsigned n = (unsigned)rows.size();
    const unsigned f = focus < 1 ? 1 : focus > n ? n : focus;
    const bool selectable = f - 1 < act.size() && !act[f - 1].empty();
    return rowLine(listId, flags(n, f, selectable), rows[f - 1]);
}

// a FBlock E0 message as an answer: kFromSix any from 0101 (an error too, and the trip poll's answers: a cluster is
// there; a "not delivered" never reaches the routes), kFromBasic the status of 3002 E0/02's FktIDs, 0 anything else
enum From { kFromSix = 1, kFromBasic = 2 };
inline int answerFrom(uint16_t src, uint8_t inst, uint16_t fkt, uint8_t op) {
    if (src == 0x0101) return kFromSix;
    if (src == 0x3002 && inst == 0x02 && fkt == 0x000 && op == 0xC) return kFromBasic;
    return 0;
}

// the cluster, from the answers to a FktIDs Get to 0101 E0/00 and to 3002 E0/02, waitedMs after them: any answer from
// 0101 is a 6WA/6WB (even a late one: such a car never stays in this mode); 3002 alone, once kDecideMs went by, a BKOMBI
inline Kind decide(bool kombiAnswered, bool basicAnswered, long long waitedMs) {
    if (kombiAnswered) return kSixWa;
    if (waitedMs < kDecideMs) return kWait;
    return basicAnswered ? kBasic : kNone;
}

// MINI F56 BKombi supports the 8 Unicode arrows verified 2026-12-26; BMW F30 BKombi renders them as '?'
// while ASCII and chevrons (U+2039 / U+203A) work (PR #251). Detect MINI via /mnt/data/iba.mini.
inline bool hasUnicodeArrows(const char* miniFile = "/mnt/data/iba.mini") {
    return miniFile && access(miniFile, F_OK) == 0;
}

// --- Turn-by-turn navigation on BKombi (3002 E0/02 C04, flags = 0x00 -> no checkmark) ---
// Uses only the 8 Unicode arrows verified on MINI F56 BKombi (2026-12-26):
//   U+2191 ↑  U+2193 ↓  U+2190 ←  U+2192 →  U+2197 ↗  U+2196 ↖  U+21BB ↻  U+21BA ↺
// When unicodeArrows is false (BMW F30 BKombi), falls back to ASCII / verified chevrons (‹ / ›).
inline std::string navArrow(int type, int exitNo, long long /*angle*/, bool /*hasAngle*/, bool unicodeArrows = true) {
    if (!unicodeArrows) {
        switch (type) {
            case 32: case 33: case 43: case 44:
            case 34: case 35: case 45: case 46: {   // roundabout
                std::string s = "R";
                if (exitNo >= 1 && exitNo <= 9) s.push_back((char)('0' + exitNo));
                return s;
            }
            case 3: case 5: case 13: case 21: case 23: case 25: case 27:
                return "\xe2\x80\xb9";              // ‹ slight / keep / exit left
            case 4: case 6: case 14: case 22: case 24: case 26: case 28:
                return "\xe2\x80\xba";              // › slight / keep / exit right
            case 7: case 9: case 15: case 17:
                return "<";                         // turn / sharp left
            case 8: case 10: case 16: case 18:
                return ">";                         // turn / sharp right
            case 11: case 12: case 19: case 20:
                return "U";                         // U-turn
            case 39: case 40: case 41: case 42:
                return "v";                         // destination
            default:
                return "^";                         // straight / depart
        }
    }
    switch (type) {
        case 32: case 33: case 43: case 44: {   // clockwise roundabout
            std::string s = "\xe2\x86\xbb";     // ↻
            if (exitNo >= 1 && exitNo <= 9) s.push_back((char)('0' + exitNo));
            return s;
        }
        case 34: case 35: case 45: case 46: {   // counter-clockwise roundabout
            std::string s = "\xe2\x86\xba";     // ↺
            if (exitNo >= 1 && exitNo <= 9) s.push_back((char)('0' + exitNo));
            return s;
        }
        case 3: case 5: case 13: case 21: case 23: case 25: case 27:
            return "\xe2\x86\x96";              // ↖ slight / keep / exit left
        case 4: case 6: case 14: case 22: case 24: case 26: case 28:
            return "\xe2\x86\x97";              // ↗ slight / keep / exit right
        case 7: case 9: case 15: case 17:
            return "\xe2\x86\x90";              // ← turn / sharp left
        case 8: case 10: case 16: case 18:
            return "\xe2\x86\x92";              // → turn / sharp right
        case 11: case 12: case 19: case 20:
        case 39: case 40: case 41: case 42:
            return "\xe2\x86\x93";              // ↓ U-turn / destination
        default:
            return "\xe2\x86\x91";              // ↑ straight / depart
    }
}

inline const char* unitSuffix(int unit) {
    switch (unit) {
        case 1: return "m";
        case 2:
        case 3: return "km";
        case 4:
        case 5: return "mi";
        case 6: return "ft";
        case 7: return "yd";
        default: return "";
    }
}

inline bool isZeroDistText(const std::string& s) {
    bool sawDigit = false;
    for (size_t i = 0; i < s.size(); ++i) {
        const char c = s[i];
        if (c == '0') sawDigit = true;
        else if (c >= '1' && c <= '9') return false;
        else if (c != '.' && c != ',' && c != 'm' && c != 'k' && c != 'f' && c != 't' && c != 'y' && c != 'd' && c != 'i')
            return false;
    }
    return sawDigit;
}

inline std::string navDist(const std::string& distText, long long distM, int unit = 0) {
    if (!distText.empty()) {
        std::string out;
        for (size_t i = 0; i < distText.size(); ++i)
            if (distText[i] != ' ' && distText[i] != '\t') out.push_back(distText[i]);
        if (!out.empty()) {
            if (distM <= 0 && isZeroDistText(out)) return "";
            const char last = out[out.size() - 1];
            if (last >= '0' && last <= '9') out += unitSuffix(unit);
            return out;
        }
    }
    char b[32];
    if (distM >= 10000) {
        snprintf(b, sizeof(b), "%lldkm", (distM + 500) / 1000);
        return b;
    }
    if (distM >= 1000) {
        snprintf(b, sizeof(b), "%.1fkm", (double)distM / 1000.0);
        return b;
    }
    if (distM > 0) {
        snprintf(b, sizeof(b), "%lldm", distM);
        return b;
    }
    return "";
}

inline void putUtf8Raw(std::vector<uint8_t>& v, const std::string& utf8, size_t maxChars, size_t& written) {
    const unsigned char* p = (const unsigned char*)utf8.c_str();
    while (*p && written < maxChars) {
        unsigned cp = *p++;
        if (cp >= 0xC0) {
            const int more = cp >= 0xF0 ? 3 : cp >= 0xE0 ? 2 : 1;
            cp &= more == 1 ? 0x1F : more == 2 ? 0x0F : 0x07;
            for (int i = 0; i < more && (*p & 0xC0) == 0x80; ++i)
                cp = (cp << 6) | (*p++ & 0x3F);
        } else if (cp >= 0x80) {
            continue;
        }
        if (cp < 0x20 || cp > 0xFFFF) continue;
        kombi::put16(v, (unsigned)cp);
        ++written;
    }
}

inline std::string navText(int type, int exitNo, long long angle, bool hasAngle,
                           const std::string& distText, long long distM,
                           const std::string& road, bool es, int unit = 0, bool unicodeArrows = true) {
    std::string out = navArrow(type, exitNo, angle, hasAngle, unicodeArrows);
    const std::string d = navDist(distText, distM, unit);
    if (!d.empty()) {
        out.push_back(' ');
        out += d;
    }
    std::string r = road;
    if (r.empty() && (type == 39 || type == 40 || type == 41 || type == 42))
        r = es ? "Destino" : "Destination";
    if (!r.empty()) {
        out.push_back(' ');
        out += r;
    }
    return out;
}

// Encodes a navigation turn line with flags = 0x00 (no checkmark), keeping arrow codepoints intact past symbol filter.
inline std::vector<uint8_t> navLine(const std::string& text, size_t maxChars = kNavMaxChars) {
    std::vector<uint8_t> v;
    head(v, kListId, 0x00);
    size_t written = 0;
    putUtf8Raw(v, text, maxChars, written);
    kombi::put16(v, 0);
    return v;
}

}  // namespace kbasic

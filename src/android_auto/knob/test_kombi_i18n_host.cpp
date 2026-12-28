// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Valentin Radu
//
// Host test of kombi_i18n.hpp: language tag mapping, length limits, symbol preservation,
// and integration with kombi_basic.hpp.
//   g++ -Wall -Wextra -I. test_kombi_i18n_host.cpp -o /tmp/tki && /tmp/tki
#include "kombi_basic.hpp"
#include "kombi_i18n.hpp"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int g_n = 0, g_fail = 0;

static void check(const char* what, bool ok) {
    ++g_n;
    if (!ok) {
        ++g_fail;
        printf("FAIL %s\n", what);
    }
}

static size_t utf8Len(const char* s) {
    return ctext::codePoints(s).size();
}

static void checkStr(int lang, const char* field, const char* s, size_t maxCp) {
    std::vector<unsigned> cps = ctext::codePoints(s);
    std::vector<uint8_t> u16;
    kombi::putText(u16, s, kombi::kMaxChars);
    const size_t outChars = u16.size() / 2;
    char msg[128];
    snprintf(msg, sizeof(msg), "lang %d %s non-empty", lang, field);
    check(msg, s && s[0] != 0 && !cps.empty());
    snprintf(msg, sizeof(msg), "lang %d %s <= %u cp (got %u)", lang, field, (unsigned)maxCp, (unsigned)cps.size());
    check(msg, cps.size() <= maxCp);
    // Verify kombi::putText keeps every codepoint (no symbol dropped/replaced except trailing space on avgPrefix)
    size_t expect = cps.size();
    if (!cps.empty() && cps.back() == ' ') --expect;
    snprintf(msg, sizeof(msg), "lang %d %s preserved by putText (%u vs %u)", lang, field, (unsigned)outChars, (unsigned)expect);
    check(msg, outChars == expect);
}

int main() {
    using namespace ki18n;
    check("tag de-DE", langFromTag("de-DE 1\n") == kDe);
    check("tag es-ES", langFromTag("es-ES 4\n") == kEs);
    check("tag es-MX", langFromTag("es-MX 16\n") == kEs);
    check("tag fr-CA", langFromTag("fr-CA 15\n") == kFr);
    check("tag it-IT", langFromTag("it-IT 5\n") == kIt);
    check("tag nl-BE", langFromTag("nl-BE 7\n") == kNl);
    check("tag pt-BR", langFromTag("pt-BR 24\n") == kPt);
    check("tag pl-PL", langFromTag("pl-PL 18\n") == kPl);
    check("tag ro-RO", langFromTag("ro-RO 22\n") == kRo);
    check("tag en-GB", langFromTag("en-GB 2\n") == kEn);
    check("tag unknown -> en", langFromTag("ja-JP 13\n") == kEn);
    check("tag prefix mismatch -> en", langFromTag("esp") == kEn);
    check("tag null -> en", langFromTag(0) == kEn);
    check("tag empty -> en", langFromTag("") == kEn);
    check("tag leading spaces", langFromTag("  de-DE") == kDe);

    const char* tmp = "/tmp/test_kombi_i18n_lang.tmp";
    if (FILE* f = fopen(tmp, "w")) { fputs("de-DE 1\n", f); fclose(f); }
    check("currentLang reads file", currentLang(tmp) == kDe);
    check("currentStrings reads DE accept", strcmp(currentStrings(tmp).accept, "Annehmen") == 0);
    unlink(tmp);
    check("currentLang missing -> en", currentLang(tmp) == kEn);

    for (int i = 0; i < kLangCount; ++i) {
        const Strings& st = strings((Lang)i);
        checkStr(i, "accept", st.accept, kombi::kMaxChars);
        checkStr(i, "reject", st.reject, kombi::kMaxChars);
        checkStr(i, "hangUp", st.hangUp, kombi::kMaxChars);
        checkStr(i, "dialling", st.dialling, kombi::kMaxChars);
        checkStr(i, "callEnded", st.callEnded, kombi::kMaxChars);
        checkStr(i, "unknownNumber", st.unknownNumber, kombi::kMaxChars);
        checkStr(i, "redial", st.redial, kombi::kMaxChars);
        checkStr(i, "phoneApp", st.phoneApp, kombi::kMaxChars);
        checkStr(i, "noFavs", st.noFavs, kombi::kMaxChars);
        checkStr(i, "favsUnavail", st.favsUnavail, kombi::kMaxChars);
        checkStr(i, "noRecents", st.noRecents, kombi::kMaxChars);
        checkStr(i, "recentsUnavail", st.recentsUnavail, kombi::kMaxChars);
        checkStr(i, "startAvg", st.startAvg, kombi::kMaxChars);
        checkStr(i, "avgPrefix", st.avgPrefix, kombi::kMaxChars);
        checkStr(i, "trip", st.trip, kombi::kMaxChars);
        checkStr(i, "vehicle", st.vehicle, kombi::kMaxChars);
        checkStr(i, "hidden", st.hidden, kombi::kMaxChars);
        checkStr(i, "large", st.large, kombi::kMaxChars);
        checkStr(i, "altOn", st.altOn, kombi::kMaxChars);
        checkStr(i, "altOff", st.altOff, kombi::kMaxChars);
        checkStr(i, "nextTrack", st.nextTrack, 22);
        checkStr(i, "prevTrack", st.prevTrack, 22);
        checkStr(i, "destination", st.destination, kombi::kMaxChars);
    }

    // German / Spanish exact checks requested in #384
    check("DE accept", strcmp(strings(kDe).accept, "Annehmen") == 0);
    check("DE reject", strcmp(strings(kDe).reject, "Ablehnen") == 0);
    check("DE hangUp", strcmp(strings(kDe).hangUp, "Auflegen") == 0);
    check("DE callEnded", strcmp(strings(kDe).callEnded, "Gespr\xc3\xa4""ch beendet") == 0);
    check("DE unknownNumber", strcmp(strings(kDe).unknownNumber, "Unbekannte Nummer") == 0);
    check("ES accept", strcmp(strings(kEs).accept, "Aceptar") == 0);
    check("ES reject", strcmp(strings(kEs).reject, "Rechazar") == 0);
    check("ES hangUp", strcmp(strings(kEs).hangUp, "Colgar") == 0);

    // kombi_basic integration
    std::vector<uint8_t> deNext = kbasic::rowLineLang(0x04, 0x12, kombi::symbolRow(1, 2), kDe);
    check("rowLineLang DE next ends with arrow", deNext.size() >= 4 && deNext[deNext.size() - 4] == 0x20 && deNext[deNext.size() - 3] == 0x3A);
    std::vector<uint8_t> esPrev = kbasic::rowLineLang(0x04, 0x11, kombi::symbolRow(2, 1), kEs);
    check("rowLineLang ES prev starts with arrow", esPrev.size() >= 9 && esPrev[7] == 0x20 && esPrev[8] == 0x39);
    std::string deDest = kbasic::navTextLang(39, 0, 0, false, "", 50, "", kDe);
    check("navTextLang DE dest", deDest.find("Ziel") != std::string::npos);
    std::string esDest = kbasic::navTextLang(39, 0, 0, false, "", 50, "", kEs);
    check("navTextLang ES dest", esDest.find("Destino") != std::string::npos);

    check("dialling lengths valid", utf8Len(strings(kDe).dialling) <= 25 && utf8Len(strings(kEs).dialling) <= 25);

    printf("%d/%d passed\n", g_n - g_fail, g_n);
    return g_fail ? 1 : 0;
}

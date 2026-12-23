// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Valentin Radu
//
// dr_page.hpp - the grey lines of iDrive's page Advanced > Dead reckoning (page 61, user 2026-12-15): what nbt_carplay
// learned of the wheels and the yaw rate (cp_dr.c), or how far the learning is. Free text, English only, as Logging's.
//   ram    /fs/ram3/nbt-aa-dr (key=value, cp_loc_feed.c), "" = none: the current session's (live), or the last one's
//          since the head unit's start
//   kept   carplay/wheel-scale in the package: "<m per tick> <sign>", learned=, changed=, updates= ("" = none)
//   keptAt that file's time, for the first version's file, which has no dates
// Pure, host-tested (test_dr_page_host.cpp).
#ifndef NBT_DR_PAGE_HPP
#define NBT_DR_PAGE_HPP

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

namespace drpage {

enum { kLines = 6, kWidth = 96 };

// the text after "key=" at a line's start, 0 = none
inline const char* find(const char* text, const char* key) {
    const size_t n = strlen(key);
    for (const char* p = text; p; p = strchr(p, '\n'), p = p ? p + 1 : 0)
        if (!strncmp(p, key, n) && p[n] == '=') return p + n + 1;
    return 0;
}
inline double num(const char* text, const char* key) { const char* p = find(text, key); return p ? atof(p) : 0; }
inline bool is(const char* text, const char* key, const char* v) {
    const char* p = find(text, key);
    return p && !strncmp(p, v, strlen(v)) && (p[strlen(v)] == '\n' || !p[strlen(v)]);
}

// "15 Dec 2026, 18:52" in iDrive's time zone, with "UTC" where that is not known (the unit's clock runs in UTC)
inline void date(double utc, char* out, size_t size, bool spanish = false) {
    static const char* const monEn[] = {"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
    static const char* const monEs[] = {"Ene","Feb","Mar","Abr","May","Jun","Jul","Ago","Sep","Oct","Nov","Dic"};
    const char* const* mon = spanish ? monEs : monEn;
    const time_t t = (time_t)utc;
    struct tm l, u;
    memset(&l, 0, sizeof(l));
    memset(&u, 0, sizeof(u));
    localtime_r(&t, &l);
    gmtime_r(&t, &u);
    snprintf(out, size, "%d %s %d, %02d:%02d%s", l.tm_mday, mon[(unsigned)l.tm_mon % 12], l.tm_year + 1900, l.tm_hour,
             l.tm_min, l.tm_hour == u.tm_hour && l.tm_min == u.tm_min ? " UTC" : "");
}

// the lines, an empty one is hidden; true = there is something to reset
inline bool lines(const char* ram, const char* kept, double keptAt, bool live, char out[kLines][kWidth], bool spanish = false) {
    char d[48];
    double scale = 0;
    int sign = 0;
    for (int i = 0; i < kLines; ++i) out[i][0] = 0;
    const bool have = sscanf(kept, "%lf %d", &scale, &sign) == 2 && scale > 0.0001 && scale < 1 && (sign == 1 || sign == -1);
    if (live && is(ram, "state", "learning")) {
        const int p = (int)num(ram, "paths"), pn = (int)num(ram, "paths_need"), t = (int)num(ram, "turns"),
                  tn = (int)num(ram, "turns_need");
        if (spanish) {
            snprintf(out[0], kWidth, "Estado: aprendiendo, %d %%", (pn > 0 ? 50 * p / pn : 0) + (tn > 0 ? 50 * t / tn : 0));
            snprintf(out[1], kWidth, "Paso 1: rectas de 100 m: %d de %d%s", p, pn, p >= pn ? ", listo" : "");
            snprintf(out[2], kWidth, "Paso 2: curvas: %d de %d%s", t, tn, t >= tn ? ", listo" : "");
            snprintf(out[3], kWidth, "%s", p >= pn && t >= tn ? "Las rectas difieren demasiado: sigue conduciendo" :
                     p < pn && t < tn ? "Conduce a m\xc3\xa1s de 18 km/h: rectas y curvas" :
                     p < pn ? "Conduce recto a m\xc3\xa1s de 18 km/h constante" : "Toma varias curvas a m\xc3\xa1s de 18 km/h");
            snprintf(out[4], kWidth, "%s", "Mant\xc3\xa9n CarPlay conectado hasta terminar");
        } else {
            snprintf(out[0], kWidth, "Status: learning, %d %%", (pn > 0 ? 50 * p / pn : 0) + (tn > 0 ? 50 * t / tn : 0));
            snprintf(out[1], kWidth, "Step 1: steady stretches of 100 m: %d of %d%s", p, pn, p >= pn ? ", done" : "");
            snprintf(out[2], kWidth, "Step 2: bends: %d of %d%s", t, tn, t >= tn ? ", done" : "");
            snprintf(out[3], kWidth, "%s", p >= pn && t >= tn ? "The stretches still differ too much: drive on steadily" :
                     p < pn && t < tn ? "Drive above 18 km/h: straight at a steady speed, and bends" :
                     p < pn ? "Drive straight above 18 km/h at a steady speed" : "Take some bends above 18 km/h");
            snprintf(out[4], kWidth, "%s", "Keep CarPlay connected until it is ready");
        }
        return p > 0 || t > 0;
    }
    if (!have) {
        if (spanish) {
            snprintf(out[0], kWidth, "%s", "Estado: a\xc3\xban sin aprender");
            snprintf(out[1], kWidth, "%s", "Conecta CarPlay y conduce para aprender");
        } else {
            snprintf(out[0], kWidth, "%s", "Status: not learned yet");
            snprintf(out[1], kWidth, "%s", "Connect CarPlay and drive to start learning");
        }
        return false;
    }
    if (spanish) {
        if (live && is(ram, "state", "active")) snprintf(out[0], kWidth, "%s", "Estado: en uso, sin GPS ahora");
        else if (live && is(ram, "state", "waiting"))
            snprintf(out[0], kWidth, "Estado: aprendido, pero %s", is(ram, "why", "no yaw rate") ? "sin giroscopio del coche" :
                                                                                                   "sin datos de ruedas");
        else snprintf(out[0], kWidth, "%s", "Estado: listo");
        const double learned = num(kept, "learned") > 0 ? num(kept, "learned") : keptAt, changed = num(kept, "changed");
        const int updates = (int)num(kept, "updates");
        if (learned > 0) date(learned, d, sizeof(d), true);
        snprintf(out[1], kWidth, "Aprendido: %s", learned > 0 ? d : "fecha desconocida");
        if (updates <= 0) snprintf(out[2], kWidth, "%s", "\xc3\x9altimo cambio: nunca");
        else {
            if (changed > 0) date(changed, d, sizeof(d), true);
            snprintf(out[2], kWidth, "\xc3\x9altimo cambio: %s (%d act.)", changed > 0 ? d : "fecha desconocida", updates);
        }
        const double confirmed = num(ram, "confirmed");
        if (confirmed > 0) date(confirmed, d, sizeof(d), true);
        snprintf(out[3], kWidth, "Confirmado: %s", confirmed > 0 ? d : "no desde el \xc3\xbaltimo reinicio");
        const int checks = (int)num(ram, "checks");
        if (checks > 0)
            snprintf(out[4], kWidth, "Precisi\xc3\xb3n: %.0f m despu\xc3\xa9s de %.0f m (%d comp.)", num(ram, "off"), num(ram, "off_after"), checks);
        else snprintf(out[4], kWidth, "%s", "Precisi\xc3\xb3n: sin medir desde el reinicio");
        if (num(ram, "gone_m") > 0)
            snprintf(out[5], kWidth, "\xc3\x9altima vez sin GPS: %.0f m tras %.0f m", num(ram, "gone_off"), num(ram, "gone_m"));
        return true;
    }
    if (live && is(ram, "state", "active")) snprintf(out[0], kWidth, "%s", "Status: in use, no GPS at the moment");
    else if (live && is(ram, "state", "waiting"))
        snprintf(out[0], kWidth, "Status: learned, but %s", is(ram, "why", "no yaw rate") ? "no yaw rate from the car" :
                                                                                           "no wheel data from the car");
    else snprintf(out[0], kWidth, "%s", "Status: ready");
    const double learned = num(kept, "learned") > 0 ? num(kept, "learned") : keptAt, changed = num(kept, "changed");
    const int updates = (int)num(kept, "updates");
    if (learned > 0) date(learned, d, sizeof(d));
    snprintf(out[1], kWidth, "Learned: %s", learned > 0 ? d : "date not known");
    if (updates <= 0) snprintf(out[2], kWidth, "%s", "Last changed: never");
    else {
        if (changed > 0) date(changed, d, sizeof(d));
        snprintf(out[2], kWidth, "Last changed: %s (%d update%s)", changed > 0 ? d : "date not known", updates, updates == 1 ? "" : "s");
    }
    const double confirmed = num(ram, "confirmed");
    if (confirmed > 0) date(confirmed, d, sizeof(d));
    snprintf(out[3], kWidth, "Last confirmed: %s", confirmed > 0 ? d : "not since the last restart");
    const int checks = (int)num(ram, "checks");
    if (checks > 0)
        snprintf(out[4], kWidth, "Accuracy: %.0f m off after %.0f m (%d check%s)", num(ram, "off"), num(ram, "off_after"), checks,
                 checks == 1 ? "" : "s");
    else snprintf(out[4], kWidth, "%s", "Accuracy: not measured since the last restart");
    if (num(ram, "gone_m") > 0)
        snprintf(out[5], kWidth, "Last time without GPS: %.0f m off after %.0f m", num(ram, "gone_off"), num(ram, "gone_m"));
    return true;
}

}   // namespace drpage

#endif

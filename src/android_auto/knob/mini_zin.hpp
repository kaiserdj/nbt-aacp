// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Valentin Radu
//
// mini_zin.hpp - MINI F56 central LED ring (Zentralinstrument, MOST 2002 FBlock D1 instance 07).
// Animation IDs verified against /opt/car/etc/zinanimation.dat (21 entries) and live MOST traces
// on MINI Cooper F56 (2026-12-26). Pure C++98 header (no C++11 brace-init, QNX GCC 4.4.2 clean).
#pragma once
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <vector>

namespace mzin {

enum {
    kDev = 0x2002,
    kFBlock = 0xD1,
    kInst = 0x07,
    kFktMode = 0xC20,
    kFktAnim = 0xC22,
    kFktOverlay = 0xC23,
    kOpStart = 0x06
};

enum {
    kAnimWelcome = 0x01,
    kAnimPulse = 0x02,
    kAnimModeGreen = 0x03,
    kAnimModeSport = 0x04,
    kAnimFlashGreenIn = 0x07,
    kAnimFlashGreenOut = 0x08,
    kAnimFlashOrangeIn = 0x09,
    kAnimFlashOrangeOut = 0x0A,
    kAnimCallActive = 0x10,
    kAnimModeMid = 0x21,
    kOverlayCallRing = 0x68,   // sub 0x01
    kOverlayCallLeft = 0x67,
    kOverlayNav = 0x6B         // sub 0x00
};

inline std::vector<uint8_t> animPayload(uint8_t animId) {
    std::vector<uint8_t> v;
    v.push_back(0x90);
    v.push_back(0x90);
    v.push_back(animId);
    return v;
}

inline std::vector<uint8_t> overlayPayload(uint8_t animId, uint8_t sub, bool on) {
    std::vector<uint8_t> v;
    v.push_back(0x90);
    v.push_back(0x91);
    v.push_back(animId);
    v.push_back(sub);
    v.push_back((uint8_t)(on ? 0x01 : 0x00));
    return v;
}

inline bool pathEndsWith(const char* s, const char* tail) {
    if (!s || !tail) return false;
    size_t sl = strlen(s);
    const size_t tl = strlen(tail);
    if (sl > 1 && s[sl - 1] == '/') --sl;
    return sl >= tl && memcmp(s + sl - tl, tail, tl) == 0;
}

inline bool isMiniZinEnabled(const char* rtDir = "/var/opt/hmi/data/rw/NbtAndroidAutoRT",
                             const char* ibaLink = "/mnt/data/iba",
                             const char* ibaMini = "/mnt/data/iba.mini") {
    const char* rt = (rtDir && rtDir[0]) ? rtDir : "/var/opt/hmi/data/rw/NbtAndroidAutoRT";
    char buf[256];
    const size_t rlen = strlen(rt);
    if (rlen + 20 < sizeof(buf)) {
        memcpy(buf, rt, rlen);
        strcpy(buf + rlen, "/mini-ring-off");
        if (access(buf, F_OK) == 0) return false;
        strcpy(buf + rlen, "/mini-ring-on");
        if (access(buf, F_OK) == 0) return true;
        strcpy(buf + rlen, "/mini-screen");
        if (access(buf, F_OK) == 0) return true;
    }
#ifndef _WIN32
    if (ibaLink && ibaLink[0]) {
        char target[128];
        const ssize_t n = readlink(ibaLink, target, sizeof(target) - 1);
        if (n > 0) {
            target[n] = 0;
            return pathEndsWith(target, "iba.mini") &&
                   (strcmp(target, "iba.mini") == 0 || pathEndsWith(target, "/iba.mini"));
        }
    }
#else
    (void)ibaLink;
#endif
    if (ibaMini && ibaMini[0] && access(ibaMini, F_OK) == 0) return true;
    return false;
}

}  // namespace mzin

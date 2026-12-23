/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Valentin Radu
 *
 * nbt_utf8_es.h - lightweight UTF-8 decoder and antialiased Spanish diacritic / punctuation stamper
 * for bitmap glyph renderers (nbt_panel_font.h and nbt_notice.font, which only store ASCII 32..126).
 * Pure C99, GCC 4.4.2 clean.
 */
#ifndef NBT_UTF8_ES_H
#define NBT_UTF8_ES_H

#include <stdint.h>

enum {
    NBT_DIAC_NONE = 0,
    NBT_DIAC_ACUTE = 1,    /* á é í ó ú Á É Í Ó Ú */
    NBT_DIAC_TILDE = 2,    /* ñ Ñ */
    NBT_DIAC_UMLAUT = 3,   /* ü Ü */
    NBT_DIAC_INV_EXCL = 4, /* ¡ */
    NBT_DIAC_INV_Q = 5,    /* ¿ */
    NBT_DIAC_BULLET = 6,   /* • */
    NBT_DIAC_LAQUO = 7,    /* « */
    NBT_DIAC_RAQUO = 8     /* » */
};

/* Decode next UTF-8 codepoint from *p and advance *p. Invalid bytes yield '?'. */
static inline unsigned nbt_utf8_next(const char** p)
{
    const unsigned char* s = (const unsigned char*)*p;
    if (!s || !*s)
        return 0;
    const unsigned c0 = s[0];
    if (c0 < 0x80) {
        *p = (const char*)(s + 1);
        return c0;
    }
    if ((c0 & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) {
        *p = (const char*)(s + 2);
        return ((c0 & 0x1F) << 6) | (s[1] & 0x3F);
    }
    if ((c0 & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80) {
        *p = (const char*)(s + 3);
        return ((c0 & 0x0F) << 12) | ((unsigned)(s[1] & 0x3F) << 6) | (s[2] & 0x3F);
    }
    if ((c0 & 0xF8) == 0xF0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80 && (s[3] & 0xC0) == 0x80) {
        *p = (const char*)(s + 4);
        return ((c0 & 0x07) << 18) | ((unsigned)(s[1] & 0x3F) << 12) | ((unsigned)(s[2] & 0x3F) << 6) | (s[3] & 0x3F);
    }
    *p = (const char*)(s + 1);
    return '?';
}

/* Map a Unicode codepoint to a base ASCII char (32..126) + optional diacritic / custom mark. */
static inline int nbt_es_decompose(unsigned cp, int* diac)
{
    *diac = NBT_DIAC_NONE;
    if (cp >= 32 && cp <= 126)
        return (int)cp;
    switch (cp) {
    case 0x00E1: *diac = NBT_DIAC_ACUTE; return 'a';
    case 0x00E9: *diac = NBT_DIAC_ACUTE; return 'e';
    case 0x00ED: *diac = NBT_DIAC_ACUTE; return 'i';
    case 0x00F3: *diac = NBT_DIAC_ACUTE; return 'o';
    case 0x00FA: *diac = NBT_DIAC_ACUTE; return 'u';
    case 0x00C1: *diac = NBT_DIAC_ACUTE; return 'A';
    case 0x00C9: *diac = NBT_DIAC_ACUTE; return 'E';
    case 0x00CD: *diac = NBT_DIAC_ACUTE; return 'I';
    case 0x00D3: *diac = NBT_DIAC_ACUTE; return 'O';
    case 0x00DA: *diac = NBT_DIAC_ACUTE; return 'U';
    case 0x00F1: *diac = NBT_DIAC_TILDE; return 'n';
    case 0x00D1: *diac = NBT_DIAC_TILDE; return 'N';
    case 0x00FC: *diac = NBT_DIAC_UMLAUT; return 'u';
    case 0x00DC: *diac = NBT_DIAC_UMLAUT; return 'U';
    case 0x00A1: *diac = NBT_DIAC_INV_EXCL; return '!';
    case 0x00BF: *diac = NBT_DIAC_INV_Q; return '?';
    case 0x00AB: *diac = NBT_DIAC_LAQUO; return '<';
    case 0x00BB: *diac = NBT_DIAC_RAQUO; return '>';
    case 0x00B0: return 0xB0;   /* degree sign: handled natively by panel font */
    case 0x2022: *diac = NBT_DIAC_BULLET; return ' ';
    default: return '?';
    }
}

/* Stamp a max-blend pixel (0..255 coverage) into an 8-bit coverage buffer. */
static inline void nbt_es_plot(uint8_t* buf, int stride, int h, int x, int y, int val)
{
    if (x < 0 || x >= stride || y < 0 || y >= h || val <= 0)
        return;
    if (val > 255)
        val = 255;
    if (val > buf[y * stride + x])
        buf[y * stride + x] = (uint8_t)val;
}

/* Draw a smooth antialiased line segment into an 8-bit coverage buffer (radius in px). */
static inline void nbt_es_line(uint8_t* buf, int stride, int h, double x0, double y0, double x1, double y1, double rad)
{
    const double dx = x1 - x0, dy = y1 - y0;
    const double len2 = dx * dx + dy * dy;
    const int minx = (int)((x0 < x1 ? x0 : x1) - rad) - 1;
    const int maxx = (int)((x0 > x1 ? x0 : x1) + rad) + 1;
    const int miny = (int)((y0 < y1 ? y0 : y1) - rad) - 1;
    const int maxy = (int)((y0 > y1 ? y0 : y1) + rad) + 1;
    int y, x;
    for (y = miny; y <= maxy; ++y) {
        for (x = minx; x <= maxx; ++x) {
            double t = 0.0;
            if (len2 > 1e-6) {
                t = ((x - x0) * dx + (y - y0) * dy) / len2;
                if (t < 0.0) t = 0.0;
                if (t > 1.0) t = 1.0;
            }
            const double px = x0 + t * dx - x;
            const double py = y0 + t * dy - y;
            const double d = px * px + py * py;
            const double outer = (rad + 0.6) * (rad + 0.6);
            if (d >= outer)
                continue;
            double cov = 1.0;
            if (d > (rad - 0.5) * (rad - 0.5) && rad > 0.5) {
                const double dist = (rad > 0.0) ? (d / outer) : 1.0;
                cov = 1.0 - dist;
                if (cov < 0.0) cov = 0.0;
            }
            nbt_es_plot(buf, stride, h, x, y, (int)(cov * 255.0 + 0.5));
        }
    }
}

/* Stamp a Spanish diacritic (acute, tilde, umlaut) over a glyph at [gx, gx+gw) with top row at top. */
static inline void nbt_es_stamp_diac(uint8_t* buf, int stride, int h, int gx, int top, int gw, int fh, int is_upper, int diac)
{
    const double cx = gx + gw * 0.5;
    const double sc = fh / 27.0;
    const double ybase = top + (is_upper ? 2.5 : 5.5) * sc;
    const double r = (sc > 1.1) ? 1.15 : 0.85;
    if (diac == NBT_DIAC_ACUTE) {
        nbt_es_line(buf, stride, h, cx - 1.4 * sc, ybase + 1.0 * sc, cx + 2.4 * sc, ybase - 3.0 * sc, r);
    } else if (diac == NBT_DIAC_TILDE) {
        nbt_es_line(buf, stride, h, cx - 3.8 * sc, ybase - 0.4 * sc, cx - 1.2 * sc, ybase - 2.3 * sc, r);
        nbt_es_line(buf, stride, h, cx - 1.2 * sc, ybase - 2.3 * sc, cx + 1.2 * sc, ybase - 0.2 * sc, r);
        nbt_es_line(buf, stride, h, cx + 1.2 * sc, ybase - 0.2 * sc, cx + 3.8 * sc, ybase - 2.2 * sc, r);
    } else if (diac == NBT_DIAC_UMLAUT) {
        nbt_es_line(buf, stride, h, cx - 2.6 * sc, ybase - 1.4 * sc, cx - 2.6 * sc, ybase - 1.4 * sc, r * 1.15);
        nbt_es_line(buf, stride, h, cx + 2.6 * sc, ybase - 1.4 * sc, cx + 2.6 * sc, ybase - 1.4 * sc, r * 1.15);
    }
}

/* Stamp a bullet dot '•' centered in a glyph advance box. */
static inline void nbt_es_stamp_bullet(uint8_t* buf, int stride, int h, int x, int top, int adv, int fh)
{
    const double cx = x + adv * 0.5;
    const double cy = top + fh * 0.52;
    const double r = fh * 0.11;
    int py, px;
    for (py = (int)(cy - r) - 1; py <= (int)(cy + r) + 1; ++py) {
        for (px = (int)(cx - r) - 1; px <= (int)(cx + r) + 1; ++px) {
            const double dx = px - cx, dy = py - cy;
            const double d2 = dx * dx + dy * dy;
            if (d2 <= r * r)
                nbt_es_plot(buf, stride, h, px, py, 255);
            else if (d2 <= (r + 0.9) * (r + 0.9))
                nbt_es_plot(buf, stride, h, px, py, 140);
        }
    }
}

/* Stamp guillemets « or » inside a glyph advance box. */
static inline void nbt_es_stamp_guillemet(uint8_t* buf, int stride, int h, int x, int top, int adv, int fh, int right)
{
    const double sc = fh / 27.0;
    const double cy = top + fh * 0.54;
    const double off = right ? -1.0 : 1.0;
    const double r = (sc > 1.1) ? 0.95 : 0.72;
    const double cx = x + adv * 0.5;
    int k;
    for (k = 0; k < 2; ++k) {
        const double sx = cx + (k == 0 ? -2.1 : 2.1) * sc;
        nbt_es_line(buf, stride, h, sx + off * 2.1 * sc, cy - 3.6 * sc, sx - off * 1.4 * sc, cy, r);
        nbt_es_line(buf, stride, h, sx - off * 1.4 * sc, cy, sx + off * 2.1 * sc, cy + 3.6 * sc, r);
    }
}

#endif

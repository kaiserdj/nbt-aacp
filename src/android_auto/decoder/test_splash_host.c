/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Valentin Radu
 *
 * test_splash_host.c - host test for nbt_step_i18n.h, nbt_utf8_es.h and nbt_splash.h.
 * Build & run:
 *   gcc -O2 -Wall -Wextra -std=gnu99 -Isrc/android_auto/decoder src/android_auto/decoder/test_splash_host.c -lm -o /tmp/ts && /tmp/ts
 * Optional visual dump:
 *   /tmp/ts --dump /tmp/splash_previews
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nbt_splash.h"

static int g_fail = 0;
static int g_n = 0;

static void check(const char* what, int ok)
{
    ++g_n;
    if (!ok) {
        ++g_fail;
        printf("FAIL %s\n", what);
    }
}

static void write_ppm(const char* path, const uint8_t* frame, const unsigned char rgb[16][3])
{
    FILE* f = fopen(path, "wb");
    if (!f)
        return;
    fprintf(f, "P6\n%d %d\n255\n", SPLASH_W, SPLASH_H);
    for (int i = 0; i < SPLASH_W * SPLASH_H; ++i) {
        const unsigned idx = frame[i] & 0x0F;
        fwrite(rgb[idx], 1, 3, f);
    }
    fclose(f);
}

int main(int argc, char** argv)
{
    char buf[192];
    const char* dump_dir = (argc == 3 && strcmp(argv[1], "--dump") == 0) ? argv[2] : 0;

    /* 1. Language tag detection */
    check("es-ES is spanish", nbt_lang_is_spanish_tag("es-ES 4\n"));
    check("es-MX is spanish", nbt_lang_is_spanish_tag("es-MX 16"));
    check("en-US is not spanish", !nbt_lang_is_spanish_tag("en-US 3"));
    check("de-DE is not spanish", !nbt_lang_is_spanish_tag("de-DE 1"));

    /* 2. Step translations */
    nbt_step_translate("CarPlay: connecting to the iPhone", 1, buf, sizeof(buf));
    check("carplay connecting ES", strcmp(buf, "CarPlay: conectando con el iPhone") == 0);
    nbt_step_translate("Tap Trust on the iPhone", 1, buf, sizeof(buf));
    check("tap trust ES", strcmp(buf, "Pulsa «Confiar» en el iPhone") == 0);
    nbt_step_translate("Wireless: Wi-Fi \"MINI-12345\" ready", 1, buf, sizeof(buf));
    check("wifi ssid ES", strcmp(buf, "Inalámbrico: Wi-Fi \"MINI-12345\" listo") == 0);
    nbt_step_translate("Android Auto: TLS handshake", 1, buf, sizeof(buf));
    check("aa tls ES", strcmp(buf, "Android Auto: enlace seguro TLS") == 0);
    nbt_step_translate("USB found: enable in Settings > Connections > Wired", 1, buf, sizeof(buf));
    check("usb not enabled ES", strcmp(buf, "USB detectado: actívalo en Ajustes > Conexiones > Cable") == 0);
    nbt_step_translate("CarPlay: waiting for the picture", 0, buf, sizeof(buf));
    check("english passthrough", strcmp(buf, "CarPlay: waiting for the picture") == 0);

    /* 3. Progress curve */
    check("progress initial", nbt_step_progress("") < nbt_step_progress("Android Auto: TLS handshake"));
    check("progress picture > tls", nbt_step_progress("CarPlay: waiting for the picture") > nbt_step_progress("Android Auto: TLS handshake"));
    check("progress ready == 100", nbt_step_progress("ready") == 100);

    /* 4. Dynamic colors */
    unsigned char rgb[16][3];
    unsigned char acc[3];
    splash_accent_rgb(SPLASH_MINI, 3, 0, acc);
    check("MINI MID is amber-orange", acc[0] == 255 && acc[1] == 106 && acc[2] == 0);
    splash_accent_rgb(SPLASH_MINI, 4, 0, acc);
    check("MINI SPORT is red", acc[0] > 200 && acc[1] < 60 && acc[2] < 60);
    splash_accent_rgb(SPLASH_MINI, 7, 0, acc);
    check("MINI GREEN is green", acc[1] > 180 && acc[0] < 80);
    splash_accent_rgb(SPLASH_BMW, 7, 0, acc);
    check("BMW Eco Pro is blue", acc[2] > 200 && acc[0] < 80);
    splash_accent_rgb(SPLASH_MINI, 4, "112233", acc);
    check("hex override wins", acc[0] == 0x11 && acc[1] == 0x22 && acc[2] == 0x33);

    /* 5. Full frame rendering & animation delta check */
    uint8_t* frame = (uint8_t*)calloc((size_t)SPLASH_W * SPLASH_H, 1);
    uint8_t* frame2 = (uint8_t*)calloc((size_t)SPLASH_W * SPLASH_H, 1);
    check("frame alloc", frame != 0 && frame2 != 0);
    if (frame && frame2) {
        splash_build_rgb(SPLASH_MINI, SPLASH_CARPLAY, 3, 0, rgb);
        splash_draw_full(frame, SPLASH_W, SPLASH_H, SPLASH_MINI, SPLASH_CARPLAY, 1,
                         "CarPlay: conectando con el iPhone", 45, 0);
        int opaque = 0;
        for (int i = 0; i < SPLASH_W * SPLASH_H; ++i)
            opaque += ((frame[i] & 0xF0) == 0xF0);
        check("MINI CarPlay frame fully opaque", opaque == SPLASH_W * SPLASH_H);
        if (dump_dir) {
            char p[256];
            snprintf(p, sizeof(p), "%s/mini_carplay_mid.ppm", dump_dir);
            write_ppm(p, frame, rgb);
        }

        memcpy(frame2, frame, (size_t)SPLASH_W * SPLASH_H);
        splash_draw_bar(frame2, SPLASH_W, SPLASH_H, 45, 6);
        check("bar animation changes pixels", memcmp(frame, frame2, (size_t)SPLASH_W * SPLASH_H) != 0);

        splash_build_rgb(SPLASH_MINI, SPLASH_ANDROID, 4, 0, rgb);
        splash_draw_full(frame, SPLASH_W, SPLASH_H, SPLASH_MINI, SPLASH_ANDROID, 1,
                         "Inalámbrico: iniciando Android Auto", 32, 4);
        if (dump_dir) {
            char p[256];
            snprintf(p, sizeof(p), "%s/mini_aa_sport.ppm", dump_dir);
            write_ppm(p, frame, rgb);
        }

        splash_build_rgb(SPLASH_BMW, SPLASH_CARPLAY, 2, 0, rgb);
        splash_draw_full(frame, SPLASH_W, SPLASH_H, SPLASH_BMW, SPLASH_CARPLAY, 1,
                         "Pulsa «Confiar» en el iPhone", 50, 2);
        check("BMW header hairline uses accent", (frame[50 * SPLASH_W + 200] & 0x0F) == SP_ACC);
        if (dump_dir) {
            char p[256];
            snprintf(p, sizeof(p), "%s/bmw_carplay_comfort.ppm", dump_dir);
            write_ppm(p, frame, rgb);
        }
    }
    free(frame);
    free(frame2);

    printf("%s: %d checks, %d failed\n", g_fail ? "FAIL" : "PASS", g_n, g_fail);
    return g_fail ? 1 : 0;
}

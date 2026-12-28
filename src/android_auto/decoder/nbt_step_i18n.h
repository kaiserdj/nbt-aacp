/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Valentin Radu
 *
 * nbt_step_i18n.h - language detection (/fs/ram3/nbt-aa-language, written by the HMI plugin from CDS vehicle.language)
 * and Spanish translations + rough progress % for session setup stages (/fs/ram3/nbt-aa-step).
 * Pure C99 / C++ compatible header (no STL, GCC 4.4.2 clean).
 */
#ifndef NBT_STEP_I18N_H
#define NBT_STEP_I18N_H

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define NBT_LANG_FILE "/fs/ram3/nbt-aa-language"

/* 1 if /fs/ram3/nbt-aa-language names a Spanish locale ("es", "es-ES", "es-MX", "es-US", ...), else 0. */
static inline int nbt_lang_is_spanish_tag(const char* s)
{
    if (!s)
        return 0;
    while (*s == ' ' || *s == '\t')
        ++s;
    return s[0] == 'e' && s[1] == 's' &&
           (s[2] == 0 || s[2] == '-' || s[2] == '_' || s[2] == ' ' || s[2] == '\n' || s[2] == '\r');
}

static inline int nbt_lang_is_spanish(void)
{
    char buf[32];
    const int fd = open(NBT_LANG_FILE, O_RDONLY);
    if (fd < 0)
        return 0;
    const ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0)
        return 0;
    buf[n] = 0;
    return nbt_lang_is_spanish_tag(buf);
}

/* Copy a quoted Wi-Fi SSID out of a step line like 'Wireless: Wi-Fi "NAME" ready'. Returns 1 on match. */
static inline int nbt_step_extract_quoted(const char* src, const char* prefix, char* out, size_t size)
{
    const size_t plen = strlen(prefix);
    if (strncmp(src, prefix, plen) != 0)
        return 0;
    const char* p = src + plen;
    const char* q = strchr(p, '"');
    if (!q || size == 0)
        return 0;
    size_t len = (size_t)(q - p);
    if (len >= size)
        len = size - 1;
    memcpy(out, p, len);
    out[len] = 0;
    return 1;
}

/* Translate a session stage string into Spanish when spanish != 0; otherwise copy it unchanged. */
static inline void nbt_step_translate(const char* step, int spanish, char* out, size_t size)
{
    if (!out || size == 0)
        return;
    if (!step) {
        out[0] = 0;
        return;
    }
    if (!spanish) {
        snprintf(out, size, "%s", step);
        return;
    }
    static const struct {
        const char* en;
        const char* es;
    } kSteps[] = {
        /* native_service.c */
        {"USB found: enable in Settings > Connections > Wired", "USB detectado: actívalo en Ajustes > Conexiones > Cable"},
        {"CarPlay: starting", "CarPlay: iniciando"},
        {"Wireless: starting CarPlay", "Inalámbrico: iniciando CarPlay"},
        {"Wireless: starting the picture decoder", "Inalámbrico: iniciando decodificador"},
        {"iPhone found: starting the picture decoder", "iPhone detectado: iniciando vídeo"},
        {"Wireless: Android phone found, starting Android Auto", "Inalámbrico: iniciando Android Auto"},
        {"Android phone found: switching to Android Auto", "Móvil Android: cambiando a Android Auto"},
        {"Android Auto: starting the picture decoder", "Android Auto: iniciando decodificador"},
        {"Android Auto: connecting", "Android Auto: conectando"},
        /* nbt_carplay.c / cp_*.c */
        {"CarPlay: checking the authentication chip", "CarPlay: verificando chip de seguridad"},
        {"CarPlay: preparing for the first use", "CarPlay: preparando primer uso"},
        {"CarPlay: waiting for the iPhone", "CarPlay: esperando al iPhone"},
        {"CarPlay: waiting for the iPhone on USB", "CarPlay: esperando al iPhone por USB"},
        {"CarPlay: switching the iPhone to CarPlay mode", "CarPlay: activando modo CarPlay"},
        {"CarPlay: connecting to the iPhone", "CarPlay: conectando con el iPhone"},
        {"CarPlay: iAP2 link", "CarPlay: enlace iAP2"},
        {"Tap Trust on the iPhone", "Pulsa «Confiar» en el iPhone"},
        {"CarPlay: the iPhone is checking the car", "CarPlay: el iPhone verifica el coche"},
        {"CarPlay: identification and authentication", "CarPlay: identificando y autenticando"},
        {"CarPlay: waiting for the iPhone to connect", "CarPlay: esperando conexión del iPhone"},
        {"Wireless: iPhone joining the Wi-Fi", "Inalámbrico: iPhone uniéndose al Wi-Fi"},
        {"CarPlay: iPhone connected", "CarPlay: iPhone conectado"},
        {"CarPlay: securing the connection", "CarPlay: asegurando la conexión"},
        {"CarPlay: AirPlay pairing", "CarPlay: emparejando AirPlay"},
        {"CarPlay: setting up the screen", "CarPlay: preparando la pantalla"},
        {"CarPlay: waiting for the picture", "CarPlay: esperando imagen"},
        {"Wireless: connecting to the bridge board", "Inalámbrico: conectando al puente"},
        {"Wireless: waiting for the bridge board", "Inalámbrico: esperando placa puente"},
        {"Wireless: waiting for the Wi-Fi stick", "Inalámbrico: esperando adaptador Wi-Fi"},
        {"Wireless: waiting for the iPhone over Bluetooth", "Inalámbrico: esperando iPhone por BT"},
        {"Wireless: waiting for a phone over Bluetooth", "Inalámbrico: esperando móvil por BT"},
        {"Wireless: iPhone on Bluetooth", "Inalámbrico: iPhone en Bluetooth"},
        /* Android Auto core (patches/nbt-aad-session-steps.patch) */
        {"Android Auto: version exchange", "Android Auto: negociando versión"},
        {"Android Auto: TLS handshake", "Android Auto: enlace seguro TLS"},
        {"Android Auto: service discovery", "Android Auto: descubriendo servicios"},
        {"Android Auto: opening the channels", "Android Auto: abriendo canales"},
        {"Android Auto: waiting for the picture", "Android Auto: esperando imagen"},
        {"ready", "listo"},
    };
    size_t i;
    for (i = 0; i < sizeof(kSteps) / sizeof(kSteps[0]); ++i) {
        if (strcmp(step, kSteps[i].en) == 0) {
            snprintf(out, size, "%s", kSteps[i].es);
            return;
        }
    }
    char ssid[64];
    if (nbt_step_extract_quoted(step, "Wireless: Wi-Fi \"", ssid, sizeof(ssid))) {
        snprintf(out, size, "Inalámbrico: Wi-Fi \"%s\" listo", ssid);
        return;
    }
    if (nbt_step_extract_quoted(step, "Wireless: bridge board ready (Wi-Fi \"", ssid, sizeof(ssid))) {
        snprintf(out, size, "Puente listo (Wi-Fi \"%s\")", ssid);
        return;
    }
    snprintf(out, size, "%s", step);
}

/* Rough 0..100 progress estimate for the animated splash progress bar from the English stage text. */
static inline int nbt_step_progress(const char* step)
{
    if (!step || !step[0])
        return 12;
    if (strcmp(step, "ready") == 0)
        return 100;
    if (strstr(step, "waiting for the picture"))
        return 90;
    if (strstr(step, "setting up the screen") || strstr(step, "opening the channels"))
        return 82;
    if (strstr(step, "AirPlay pairing") || strstr(step, "securing the connection") || strstr(step, "service discovery"))
        return 72;
    if (strstr(step, "iPhone connected") || strstr(step, "TLS handshake"))
        return 62;
    if (strstr(step, "joining the Wi-Fi") || strstr(step, "waiting for the iPhone to connect") ||
        strstr(step, "version exchange"))
        return 52;
    if (strstr(step, "checking the car") || strstr(step, "identification and authentication") ||
        strstr(step, "Tap Trust"))
        return 42;
    if (strstr(step, "connecting to the iPhone") || strstr(step, "iAP2 link") ||
        strstr(step, "Android Auto: connecting") || strstr(step, "iPhone on Bluetooth"))
        return 34;
    if (strstr(step, "switching the iPhone") || strstr(step, "switching to Android Auto") ||
        strstr(step, "ready (Wi-Fi") || strstr(step, "Wi-Fi \""))
        return 26;
    if (strstr(step, "starting the picture decoder") || strstr(step, "waiting for a phone") ||
        strstr(step, "waiting for the iPhone") || strstr(step, "checking the authentication"))
        return 18;
    return 14;
}

#endif

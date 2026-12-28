// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Valentin Radu
//
// es_texts.hpp - Spanish lookup tables for dynamic rows in settings.hpp (choice rows, their options,
// forwarded buttons, overlay row). No STL (plugin builds without exceptions), GCC 4.4.2 clean.
// Shown values stay <= 15 chars for the right-side value box; descriptions stay <= 58 chars.
#ifndef NBT_ES_TEXTS_HPP
#define NBT_ES_TEXTS_HPP

#include "settings.hpp"

namespace estexts {

struct ChoiceEs {
    const char* name;
    int n;
    const char* const* shown;
    const char* const* titles;
    const char* const* about;
};

static const char* const kOpenShown[] = {"Nunca", "Al arrancar", "Siempre"};
static const char* const kOpenAbout[] = {
    "La sesión no pasa al frente automáticamente",
    "Trae la sesión al frente solo al arrancar iDrive",
    "Trae la sesión al frente siempre que se inicia"
};
static const char* const kSideShown[] = {"Automático", "Izquierda", "Derecha"};
static const char* const kSideTitles[] = {"Automático", "Volante a la izquierda", "Volante a la derecha"};
static const char* const kSideAbout[] = {
    "Ajusta la imagen según la posición del volante",
    "El conductor va en el lado izquierdo",
    "El conductor va en el lado derecho"
};
static const char* const kSchemeShown[] = {"Automático", "Siempre claro", "Siempre oscuro"};
static const char* const kSchemeAbout[] = {
    "Sugiere modo oscuro con las luces encendidas",
    "Sugiere modo claro en todo momento",
    "Sugiere modo oscuro en todo momento"
};
static const char* const kAudioSourceShown[] = {"Automático", "Heredado"};
static const char* const kAudioSourceAbout[] = {
    "Usa Online Entertainment (F3)",
    "Usa Rear-seat Entertainment (F6)"
};
static const char* const kVolumeShown[] = {"Normal", "Compacto", "Desactivado"};
static const char* const kVolumeAbout[] = {
    "Muestra un aviso estilo BMW sobre la imagen",
    "Muestra un indicador compacto arriba",
    "No muestra ningún aviso de volumen"
};
static const char* const kLayoutShown[] = {"Completa", "Dividida", "MINI"};
static const char* const kLayoutAbout[] = {
    "1280x480, la imagen ocupa toda la pantalla",
    "800x480, deja sitio para pantalla dividida",
    "Deja libres los bordes redondeados del MINI"
};
static const char* const kBtShown[] = {"Automático", "Siempre"};
static const char* const kBtAbout[] = {
    "Mantiene conexión solo con Android Auto",
    "Mantiene conexión en CarPlay y Android Auto"
};
static const char* const kOverlayShown[] = {"Viaje", "Vehículo", "Todo", "Ninguno"};
static const char* const kOverlayTitles[] = {"Ordenador de viaje", "Datos del vehículo", "Todo lo anterior", "Ninguno"};
static const char* const kOverlayAbout[] = {
    "Inicio, duración, distancia, consumo y velocidad media",
    "Autonomía, nivel, consumo, temperaturas y batería",
    "Muestra todos los datos anteriores en un panel grande",
    "No muestra información superpuesta"
};
static const char* const kBmwShown[] = {"Enviar BACK", "Enviar MENU", "Atajo 8", "Nada"};
static const char* const kBmwTitles[] = {"Enviar BACK", "Enviar MENU", "Activar atajo 8", "No hacer nada"};
static const char* const kBmwAbout[] = {
    "Vuelve a la pantalla anterior en iDrive",
    "Abre el menú principal de iDrive",
    "Pulsa el botón programable 8",
    "La sesión permanece en pantalla"
};
static const char* const kNightDimShown[] = {"Desactivada", "Suave", "Media", "Fuerte"};
static const char* const kNightDimAbout[] = {
    "No aten\xc3\xba""a la imagen con las luces encendidas",
    "Aten\xc3\xba""a ligeramente la imagen con las luces encendidas",
    "Aten\xc3\xba""a moderadamente la imagen con las luces encendidas",
    "Aten\xc3\xba""a notablemente la imagen con las luces encendidas"
};

static const ChoiceEs kChoicesEs[settings::kChoiceCount] = {
    {"Traer sesión al frente", 3, kOpenShown, kOpenShown, kOpenAbout},
    {"Lado del conductor", 3, kSideShown, kSideTitles, kSideAbout},
    {"Apariencia sugerida", 3, kSchemeShown, kSchemeShown, kSchemeAbout},
    {"Método de reproducción", 2, kAudioSourceShown, kAudioSourceShown, kAudioSourceAbout},
    {"Cambios de volumen", 3, kVolumeShown, kVolumeShown, kVolumeAbout},
    {"Diseño de pantalla", 3, kLayoutShown, kLayoutShown, kLayoutAbout},
    {"Mantener móvil conectado", 2, kBtShown, kBtShown, kBtAbout},
    {"Superposición", 4, kOverlayShown, kOverlayTitles, kOverlayAbout},
    {"App BMW debe", 4, kBmwShown, kBmwTitles, kBmwAbout},
    {"Atenuaci\xc3\xb3n nocturna", 4, kNightDimShown, kNightDimShown, kNightDimAbout},
};

static const char* const kOverlayRowNameEs = "Mostrar esta información";

struct ForwardEs {
    const char* title;
    const char* about;
};

static const ForwardEs kForwardsEs[settings::kForwardCount] = {
    {"Botón MEDIA", "Abre la app de música actual"},
    {"Botón TEL", "Abre teléfono si no hay móvil en iDrive"},
    {"Botón NAV", "Abre la app de navegación actual"},
    {"Pulsación larga mando", "Abre el inicio en CarPlay / Android Auto"},
};

inline const char* choiceName(int c, bool spanish) {
    if (spanish && c >= 0 && c < settings::kChoiceCount) return kChoicesEs[c].name;
    return settings::kChoices[c].name;
}
inline const char* choiceShown(int c, int v, bool spanish) {
    if (spanish && c >= 0 && c < settings::kChoiceCount && v >= 0 && v < kChoicesEs[c].n) return kChoicesEs[c].shown[v];
    return settings::kChoices[c].shown[v];
}
inline const char* choiceTitle(int c, int v, bool spanish) {
    if (spanish && c >= 0 && c < settings::kChoiceCount && v >= 0 && v < kChoicesEs[c].n) return kChoicesEs[c].titles[v];
    return settings::kChoices[c].titles[v];
}
inline const char* choiceAbout(int c, int v, bool spanish) {
    if (spanish && c >= 0 && c < settings::kChoiceCount && v >= 0 && v < kChoicesEs[c].n) return kChoicesEs[c].about[v];
    return settings::kChoices[c].about[v];
}
inline const char* overlayRowName(bool spanish) {
    return spanish ? kOverlayRowNameEs : settings::kOverlayRowName;
}
inline const char* forwardTitle(int r, bool spanish) {
    if (spanish && r >= 0 && r < settings::kForwardCount) return kForwardsEs[r].title;
    return settings::kForwards[r].title;
}
inline const char* forwardAbout(int r, bool spanish) {
    if (spanish && r >= 0 && r < settings::kForwardCount) return kForwardsEs[r].about;
    return settings::kForwards[r].about;
}

}   // namespace estexts

#endif

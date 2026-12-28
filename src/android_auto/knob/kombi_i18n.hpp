// SPDX-License-Identifier: GPL-3.0-only
// Copyright (C) 2026 Valentin Radu
//
// kombi_i18n.hpp - localized short strings for instrument cluster & HUD lists,
// call screens, overlay menu, and BKombi track/navigation lines.
// Reads the BCP-47 tag written to /fs/ram3/nbt-aa-language by the HMI plugin
// (CDS vehicle.language, src/idrive/lang_map.hpp).
// Pure C++98 / GCC 4.4.2 clean. Every string is UTF-8 and <= 25 codepoints
// (kombi::kMaxChars); nextTrack / prevTrack are <= 22 so " " + arrow fits.
#ifndef NBT_KOMBI_I18N_HPP
#define NBT_KOMBI_I18N_HPP

#include <stdio.h>
#include <string.h>

namespace ki18n {

enum Lang { kEn = 0, kDe, kEs, kFr, kIt, kNl, kPt, kPl, kRo, kLangCount };

struct Strings {
    // Call screen
    const char* accept;
    const char* reject;
    const char* hangUp;
    const char* dialling;       // ellipsis U+2026 (\xe2\x80\xa6)
    const char* callEnded;
    const char* unknownNumber;
    // Phone list fallbacks
    const char* redial;
    const char* phoneApp;
    const char* noFavs;
    const char* favsUnavail;
    const char* noRecents;
    const char* recentsUnavail;
    // Cluster overlay menu
    const char* startAvg;
    const char* avgPrefix;
    const char* trip;
    const char* vehicle;
    const char* hidden;
    const char* large;
    const char* altOn;
    const char* altOff;
    // BKombi track / nav
    const char* nextTrack;
    const char* prevTrack;
    const char* destination;
};

inline bool matchPrefix(const char* s, const char* p2) {
    return s[0] == p2[0] && s[1] == p2[1] &&
           (s[2] == 0 || s[2] == '-' || s[2] == '_' || s[2] == ' ' || s[2] == '\n' || s[2] == '\r' || s[2] == '\t');
}

inline Lang langFromTag(const char* tag) {
    if (!tag) return kEn;
    while (*tag == ' ' || *tag == '\t') ++tag;
    if (matchPrefix(tag, "de")) return kDe;
    if (matchPrefix(tag, "es")) return kEs;
    if (matchPrefix(tag, "fr")) return kFr;
    if (matchPrefix(tag, "it")) return kIt;
    if (matchPrefix(tag, "nl")) return kNl;
    if (matchPrefix(tag, "pt")) return kPt;
    if (matchPrefix(tag, "pl")) return kPl;
    if (matchPrefix(tag, "ro")) return kRo;
    return kEn;
}

inline Lang currentLang(const char* path = "/fs/ram3/nbt-aa-language") {
    char buf[32];
    FILE* f = path ? fopen(path, "r") : 0;
    if (!f) return kEn;
    const bool ok = fgets(buf, (int)sizeof(buf), f) != 0;
    fclose(f);
    return ok ? langFromTag(buf) : kEn;
}

inline const Strings& strings(Lang lang) {
    static const Strings kTable[kLangCount] = {
        // kEn
        {
            "Accept", "Reject", "Hang up", "Dialling number\xe2\x80\xa6", "Call ended", "Unknown number",
            "Redial", "Phone app", "No favourites", "Favourites not available", "No recent calls", "Recents not available",
            "Start average", "Average ", "Trip", "Vehicle", "Hidden", "Large", "Alt. position: on", "Alt. position: off",
            "Next track", "Previous track", "Destination"
        },
        // kDe
        {
            "Annehmen", "Ablehnen", "Auflegen", "Nummer wird gew\xc3\xa4hlt\xe2\x80\xa6", "Gespr\xc3\xa4""ch beendet", "Unbekannte Nummer",
            "Wahlwiederholung", "Telefon-App", "Keine Favoriten", "Favoriten nicht verf.", "Keine letzten Anrufe", "Anrufliste nicht verf.",
            "Schnitt starten", "Schnitt ", "Reise", "Fahrzeug", "Ausgeblendet", "Gro\xc3\x9f", "Alt. Position: ein", "Alt. Position: aus",
            "N\xc3\xa4""chster Titel", "Vorheriger Titel", "Ziel"
        },
        // kEs
        {
            "Aceptar", "Rechazar", "Colgar", "Marcando n\xc3\xbamero\xe2\x80\xa6", "Llamada finalizada", "N\xc3\xbamero desconocido",
            "Rellamar", "App tel\xc3\xa9""fono", "Sin favoritos", "Favoritos no disp.", "Sin recientes", "Recientes no disp.",
            "Iniciar media", "Media ", "Viaje", "Veh\xc3\xad""culo", "Oculto", "Grande", "Pos. alt.: s\xc3\xad", "Pos. alt.: no",
            "Siguiente pista", "Pista anterior", "Destino"
        },
        // kFr
        {
            "Accepter", "Refuser", "Raccrocher", "Num\xc3\xa9rotation\xe2\x80\xa6", "Appel termin\xc3\xa9", "Num\xc3\xa9ro inconnu",
            "Rappeler", "App t\xc3\xa9l\xc3\xa9phone", "Aucun favori", "Favoris non disp.", "Aucun appel r\xc3\xa9""cent", "R\xc3\xa9""cents non disp.",
            "D\xc3\xa9marrer moy.", "Moyenne ", "Trajet", "V\xc3\xa9hicule", "Masqu\xc3\xa9", "Grand", "Pos. alt. : oui", "Pos. alt. : non",
            "Piste suivante", "Piste pr\xc3\xa9""c\xc3\xa9""dente", "Destination"
        },
        // kIt
        {
            "Rispondi", "Rifiuta", "Riaggancia", "Composizione\xe2\x80\xa6", "Chiamata terminata", "Numero sconosciuto",
            "Richiama", "App telefono", "Nessun preferito", "Preferiti non disp.", "Nessuna recente", "Recenti non disp.",
            "Avvia media", "Media ", "Viaggio", "Veicolo", "Nascosto", "Grande", "Pos. alt.: on", "Pos. alt.: off",
            "Brano successivo", "Brano precedente", "Destinazione"
        },
        // kNl
        {
            "Opnemen", "Weigeren", "Ophangen", "Nummer bellen\xe2\x80\xa6", "Gesprek be\xc3\xabindigd", "Onbekend nummer",
            "Opnieuw bellen", "Telefoon-app", "Geen favorieten", "Favorieten niet besch.", "Geen recente oproepen", "Recente niet besch.",
            "Gemiddelde starten", "Gem. ", "Rit", "Voertuig", "Verborgen", "Groot", "Alt. positie: aan", "Alt. positie: uit",
            "Volgend nummer", "Vorig nummer", "Bestemming"
        },
        // kPt
        {
            "Atender", "Rejeitar", "Desligar", "A marcar n\xc3\xbamero\xe2\x80\xa6", "Chamada terminada", "N\xc3\xbamero desconhecido",
            "Remarcar", "App telefone", "Sem favoritos", "Favoritos indispon\xc3\xadveis", "Sem recentes", "Recentes indispon\xc3\xadveis",
            "Iniciar m\xc3\xa9""dia", "M\xc3\xa9""dia ", "Viagem", "Ve\xc3\xad""culo", "Oculto", "Grande", "Pos. alt.: sim", "Pos. alt.: n\xc3\xa3o",
            "Faixa seguinte", "Faixa anterior", "Destino"
        },
        // kPl
        {
            "Odbierz", "Odrzu\xc4\x87", "Roz\xc5\x82\xc4\x85""cz", "Wybieranie numeru\xe2\x80\xa6", "Po\xc5\x82\xc4\x85""czenie zako\xc5\x84""cz.", "Nieznany numer",
            "Pon\xc3\xb3w", "App telefon", "Brak ulubionych", "Ulubione niedost.", "Brak ostatnich", "Ostatnie niedost.",
            "Start \xc5\x9br.", "\xc5\x9arednia ", "Podr\xc3\xb3\xc5\xbc", "Pojazd", "Ukryty", "Du\xc5\xbcy", "Alt. pozycja: w\xc5\x82.", "Alt. pozycja: wy\xc5\x82.",
            "Nast\xc4\x99pny utw\xc3\xb3r", "Poprzedni utw\xc3\xb3r", "Cel"
        },
        // kRo
        {
            "R\xc4\x83spunde", "Respinge", "\xc3\x8enchide", "Se apeleaz\xc4\x83\xe2\x80\xa6", "Apel \xc3\xaencheiat", "Num\xc4\x83r necunoscut",
            "Reapeleaz\xc4\x83", "Aplica\xc8\x9bie tel.", "F\xc4\x83r\xc4\x83 favorite", "Favorite indisp.", "F\xc4\x83r\xc4\x83 apeluri recente", "Recente indisp.",
            "Start medie", "Medie ", "Traseu", "Vehicul", "Ascuns", "Mare", "Poz. alt.: pornit", "Poz. alt.: oprit",
            "Pista urm\xc4\x83toare", "Pista anterioar\xc4\x83", "Destina\xc8\x9bie"
        }
    };
    const int idx = (int)lang;
    return kTable[(idx >= 0 && idx < kLangCount) ? idx : (int)kEn];
}

inline const Strings& currentStrings(const char* path = "/fs/ram3/nbt-aa-language") {
    return strings(currentLang(path));
}

}  // namespace ki18n

#endif

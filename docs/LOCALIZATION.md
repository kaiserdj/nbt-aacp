# Localization

The plug-in's iDrive texts, dynamic overlays, session stages, and web interface automatically follow the language chosen in iDrive.

## How the menus follow iDrive's language

The menu, settings and status texts are in a **TextDB**, as BMW's own apps have them. Each text has a number;
`src/idrive/make_aa_entry_resources.py` writes `NbtAndroidAuto_ALL_Texts.zip`, a `.txt` per language whose first line,
`100000=<tag>`, names it. HmiMain3D loads the file of the language chosen in iDrive (`TextDBFile` in
`NbtAndroidAuto.manifest`), so the menus change language automatically.

- Texts the plug-in switches (status lines, rows showing a value, page titles) have fixed ids in `ENGLISH` and `GERMAN`.
- Checkboxes and selection options whose text is only in `NbtAndroidAuto.xml` (their model is their `raBoolModel` tick)
  are assigned text ids at build time (`STATIC_FIRST = 1000`) plus a `textModel` pointing to a new `textIdModel`. The
  source XML stays untouched so `nbt_remote` still reads `text=`.
- **Spanish (`es-ES` / `es-US`)**: keyed by the English string in `SPANISH` inside `make_aa_entry_resources.py`
  (compatible with PR #170's design). Any missing or updated English key safely falls back to English.

## The iDrive language for the rest of the plug-in

The plug-in subscribes to CDS **`vehicle.language`** (id 83, `{"language":<n>}`) and writes `/fs/ram3/nbt-aa-language`
as `<tag> <number>` (for example `es-ES 4` or `es-MX 16`). The number-to-tag map is `src/idrive/lang_map.hpp`
(BimmerGestalt's AAIdrive values).

Consumers reading `/fs/ram3/nbt-aa-language`:
- `src/idrive/aa_entry_plugin.cpp`: dynamic rows (`es_texts.hpp`), About slots, Logging, Dead reckoning (`dr_page.hpp`),
  USB device fallbacks, and session stages (`nbt_step_i18n.h`), converted to Latin-1 via `devices::latin1()`.
- `src/android_auto/decoder/nbt_decoder.c`: trip computer overlay titles, 2-minute stability notice (`nbt_notice.h`),
  and the connecting splash screen (`nbt_splash.h`), rendering Spanish accents via `nbt_utf8_es.h`.
- `src/remote/nbt_remote.cpp`: with `language=auto` (default, PR #173 design), serves `src/remote/lang/es-ES/*.json`
  for `es-ES` / `es-MX` / `es-US`.

## Tests

- `python3 -I src/idrive/test_aa_texts_host.py`: TextDB completeness, XML-only id assignment, Spanish length & accents.
- `g++ -Wall -Wextra -Isrc/idrive src/idrive/test_lang_map_host.cpp -o /tmp/tlm && /tmp/tlm`
- `gcc -O2 -Wall -Wextra -std=gnu99 -Isrc/android_auto/decoder src/android_auto/decoder/test_splash_host.c -lm -o /tmp/ts && /tmp/ts`

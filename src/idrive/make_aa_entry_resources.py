"""Build the local NbtAndroidAuto plugin package (XML, manifest, text/image zips). Never installs anything.
Usage: python make_aa_entry_resources.py <output-dir>   (libNbtAndroidAuto.so is built separately in the QNX VM)
Text ids 2..9 are the status lines (50..56, 230..: the settings pages) the plugin switches between (aa_entry_plugin.cpp kTxt*);
the rows whose text is only in the XML (checkboxes, selection options) get theirs here, at build time (STATIC_FIRST)."""
from pathlib import Path
import shutil
import sys
import zipfile
import xml.etree.ElementTree as ET

source = Path(__file__).resolve().parent
output = Path(sys.argv[1]).resolve()
output.mkdir(parents=True, exist_ok=True)
ET.parse(source / 'NbtAndroidAuto.manifest')
shutil.copyfile(source / 'NbtAndroidAuto.manifest', output / 'NbtAndroidAuto.manifest')
# keep every line short: the page shows about 25 characters per line (car 2026-11-08)
GERMAN = {
    1: 'CarPlay / Android Auto',
    2: 'Telefon per USB verbinden',
    3: 'Kein Telefon verbunden',
    4: 'Wird gestartet ...',
    5: 'Geraet verbunden',   # session running (back since 2026-12-04, user; a space 2026-11-30 to 12-04)
    6: 'Telefon neu anstecken',
    7: 'Geraet nicht unterstuetzt',
    8: 'Dienst laeuft nicht',
    9: 'Nur das Telefon anstecken',
    10: 'Bildmodus',
    11: 'Split screen',
    12: 'Full width',
    13: 'Tipp: 16:9 + Split-Screen',
    14: 'Breitbild: etwas weicher',
    15: 'Wechsel: Telefon abziehen',
    16: 'Split screen (aktiv)',
    17: 'Full width (aktiv)',
    18: 'Bildmodus gespeichert',
    19: 'Dienst neu starten',
    20: 'Dienst startet neu',
    21: 'System neu starten',
    22: 'Head Unit jetzt neu starten?',
    23: 'Jetzt neu starten',
    24: 'Startet neu ...',
    25: 'Erst 30 s nach dem Start',
    26: 'Neustart laeuft bereits',
    27: 'Seite erneut oeffnen',
    28: 'Diagnoseserver nicht erreichbar',
    29: 'Neustart abgelehnt',
    30: 'Keine Antwort vom Diagnoseserver',
    31: 'Start at boot: on',
    32: 'Start at boot: off',
    33: 'Setting saved',
    34: 'Start at boot',
    35: 'Show widget at startup: on',
    36: 'Show widget at startup: off',
    37: 'Show widget at startup',
    38: 'Decoder: Software',
    39: 'Decoder: Hardware',
    40: 'Decoder',
    41: 'Widget size: Full width',
    42: 'Widget size: Small',
    43: 'Widget size: Trip only',
    44: 'Widget size: Car only',
    45: 'Widget size',
    46: 'Bitte System neu starten',
    50: 'Einstellungen',
    52: 'Zuruecksetzen',
    53: 'Alle Werte zuruecksetzen?',
    54: 'Ja',
    55: 'Nein',
    56: 'Neustart',
    57: 'Apple CarPlay',
    58: 'Android Auto',
    59: 'CarPlay / Android Auto hoeren',
    60: 'Apple CarPlay hoeren',
    61: 'Android Auto hoeren',
    62: 'Einstellungen',
    63: 'Einstellungen',
    67: 'OPTION druecken fuer',
    68: 'Einstellungen.',
    69: 'Einstellungen.',
    79: 'Einstellungen.',
    # Developer Options: the note on the *
    80: 'Optionen mit * gelten nach System > Neustart',
    # the main page, under the OPTION hint (user 2026-12-06): what a long BACK does there
    109: 'BACK halten: zurueck zum',
    110: 'vorherigen iDrive-Bildschirm.',
    # About (Settings, user 2026-12-06)
    144: 'Info',
    145: 'NBT AACP, CarPlay und Android Auto fuer BMW NBT',
    146: '\u00a9 2026 Valentin Radu. Alle Rechte vorbehalten.',
    147: 'https://github.com/valinet/nbt-android-auto',
    148: 'Freie Software, nur nicht-kommerzielle Nutzung.',
    150: 'Neu starten und Slot A verwenden',
    151: 'Neu starten und Slot B verwenden',
    152: 'Head Unit neu starten und Slot A verwenden?',
    153: 'Head Unit neu starten und Slot B verwenden?',
    # Logging (page 56, user 2026-12-07): the row and title, the note on the * (the checkbox's text is in the XML)
    162: 'Protokollierung',
    163: '* Gilt nach einem Neustart',
    204: 'Koppelnavigation',
    205: 'Koppelnavigation neu anlernen',
    206: 'Koppelnavigation neu anlernen?',
    # the menu of 2026-12-21 (owner): page titles, the rows that open a page, the grey lines (NbtAndroidAuto.xml's text
    # models 6000 ..; checkbox texts are in the XML, a value row's and its options' texts in settings.hpp)
    230: 'Verbindungen',
    231: 'Anzeige',
    232: 'Ton',
    233: 'Bedienung',
    234: 'Navigation',
    235: 'System',
    236: 'USB',
    237: 'Drahtlos',
    238: 'CarPlay / Android Auto ueber USB mit:',
    240: 'USB-Geraete verwalten',
    241: 'Diese USB-Geraete vergessen:',
    242: 'OK',
    243: 'CarPlay / Android Auto drahtlos mit:',
    245: 'Bluetooth-Geraete verwalten',
    251: 'Sitzung in den Vordergrund',
    252: 'Reboot head unit for changes to take effect.',
    257: 'Telefon verbunden halten',
    263: 'Layout',
    268: 'Fahrerseite',
    269: 'Suggested Appearance',
    277: 'Overlay',
    282: 'Lautstaerkeanzeige',
    284: 'Wiedergabemethode',
    285: 'Controller-Tasten in einer Sitzung weiterleiten',
    290: 'Tasten weiterleiten',
    298: 'BMW-App',
    299: 'Entwickleroptionen',
    300: 'Deinstallieren',
    301: 'CarPlay / Android Auto entfernen?',
    302: 'Deinstallation konnte nicht vorgemerkt werden',
    304: 'Nachtdimmung',
    305: 'USB-Geraet nicht aktiv',
}
ENGLISH = {
    1: 'CarPlay / Android Auto',
    2: 'Connect phone via USB',
    3: 'No phone connected',
    4: 'Starting ...',
    5: 'Device connected',   # session running (back since 2026-12-04, user)
    6: 'Reconnect the phone',
    7: 'Unsupported device',
    8: 'Service not running',
    9: 'Connect only the phone',
    10: 'Picture mode',
    11: 'Split screen',
    12: 'Full width',
    13: 'Tip: 16:9 + split screen',
    14: 'Widescreen: a bit softer',
    15: 'To switch: unplug phone',
    16: 'Split screen (active)',
    17: 'Full width (active)',
    18: 'Picture mode saved',
    19: 'Restart service',
    20: 'Service restarting',
    21: 'Restart system',
    22: 'Reboot head unit now?',
    23: 'Restart now',
    24: 'Rebooting ...',
    25: 'Not yet: 30 s after boot',
    26: 'Restart already running',
    27: 'Open the page again',
    28: 'Diagnostic server not reachable',
    29: 'Reset refused by the unit',
    30: 'No answer from diagnostic server',
    31: 'Start at boot: on',
    32: 'Start at boot: off',
    33: 'Setting saved',
    34: 'Start at boot',
    35: 'Show widget at startup: on',
    36: 'Show widget at startup: off',
    37: 'Show widget at startup',
    38: 'Decoder: Software',
    39: 'Decoder: Hardware',
    40: 'Decoder',
    41: 'Widget size: Full width',
    42: 'Widget size: Small',
    43: 'Widget size: Trip only',
    44: 'Widget size: Car only',
    45: 'Widget size',
    46: 'Please restart the system',
    50: 'Settings',
    52: 'Reset',
    53: 'Reset all values?',
    54: 'Yes',
    55: 'No',
    56: 'Reboot',
    57: 'Apple CarPlay',
    58: 'Android Auto',
    59: 'Listen to CarPlay / Android Auto',
    60: 'Listen to Apple CarPlay',
    61: 'Listen to Android Auto',
    62: 'Settings',
    63: 'Settings',
    67: 'Press OPTION for',
    68: 'Settings.',
    69: 'Settings.',
    79: 'Settings.',
    80: 'Options marked * apply after System > Reboot',
    109: 'Hold BACK to go to',
    110: 'previous screen in iDrive.',
    # About (Settings, user 2026-12-06; 145..148 the user's words, 2026-12-07)
    144: 'About',
    145: 'NBT AACP, CarPlay and Android Auto for BMW NBT',
    146: '\u00a9 2026 Valentin Radu. All rights reserved.',
    147: 'https://github.com/valinet/nbt-android-auto',
    148: 'This is free software, non-commercial use only.',
    150: 'Reboot and use slot A',
    151: 'Reboot and use slot B',
    152: 'Reboot head unit and use slot A?',
    153: 'Reboot head unit and use slot B?',
    # Logging (page 56, user 2026-12-07): the row and title, the note on the * (the checkbox's text is in the XML)
    162: 'Logging',
    163: '* Applies after a reboot',
    # Dead reckoning (pages 61 and 62, user 2026-12-15)
    204: 'Dead reckoning',
    205: 'Reset dead reckoning learning',
    206: 'Reset dead reckoning learning?',
    # the menu of 2026-12-21: see the German texts above
    230: 'Connections',
    231: 'Display',
    232: 'Sound',
    233: 'Interaction',
    234: 'Navigation',
    235: 'System',
    236: 'Wired (uses USB)',
    237: 'Wireless (uses Bluetooth and Wi-Fi)',
    238: 'Use CarPlay / Android Auto over USB with:',
    240: 'Manage USB devices',
    241: 'Forget the following USB devices:',
    242: 'OK',
    243: 'Use CarPlay / Android Auto wirelessly with:',
    245: 'Manage Bluetooth devices',
    251: 'Bring session to front',
    252: 'Reboot head unit for changes to take effect.',
    257: 'Keep telephone connected',
    263: 'Layout',
    268: 'Driver side',
    269: 'Suggested Appearance',
    277: 'Overlay',
    282: 'Show volume changes',
    284: 'Playback method',
    285: 'Forward controller buttons when a session is running',
    290: 'Forward buttons',
    298: 'BMW app',
    299: 'Developer Options',
    300: 'Uninstall',
    301: 'Uninstall CarPlay / Android Auto support?',
    302: 'Could not queue the uninstall',
    303: '(no entries)',
    304: 'Night dimming',
    305: 'USB device not enabled',
}
# Spanish (es-ES / es-US): keyed by the English text (as the web page's lang/es-ES/*.json), for ENGLISH's ids and the
# XML's checkbox rows alike; a text missing here (or changed in English) stays English. Status lines (2..9) <= 25 chars,
# menu rows <= 45 chars.
SPANISH = {
    'Connect phone via USB': 'Conecta el móvil por USB',
    'No phone connected': 'Sin teléfono conectado',
    'Starting ...': 'Iniciando ...',
    'Device connected': 'Dispositivo conectado',
    'Reconnect the phone': 'Reconecta el teléfono',
    'Unsupported device': 'Dispositivo no compatible',
    'Service not running': 'Servicio detenido',
    'Connect only the phone': 'Conecta solo el teléfono',
    'Picture mode': 'Modo de imagen',
    'Split screen': 'Pantalla dividida',
    'Full width': 'Ancho completo',
    'Tip: 16:9 + split screen': 'Consejo: 16:9 + dividida',
    'Widescreen: a bit softer': 'Panorámico: algo suave',
    'To switch: unplug phone': 'Cambiar: desconecta móvil',
    'Split screen (active)': 'Pantalla dividida (activa)',
    'Full width (active)': 'Ancho completo (activo)',
    'Picture mode saved': 'Modo de imagen guardado',
    'Restart service': 'Reiniciar servicio',
    'Service restarting': 'Reiniciando servicio',
    'Restart system': 'Reiniciar sistema',
    'Reboot head unit now?': '¿Reiniciar la unidad ahora?',
    'Restart now': 'Reiniciar ahora',
    'Rebooting ...': 'Reiniciando ...',
    'Not yet: 30 s after boot': 'Espera 30 s tras arrancar',
    'Restart already running': 'Reinicio ya en curso',
    'Open the page again': 'Abre la página de nuevo',
    'Diagnostic server not reachable': 'Servidor de diagnóstico inaccesible',
    'Reset refused by the unit': 'Reinicio rechazado por la unidad',
    'No answer from diagnostic server': 'Sin respuesta del servidor de diagnóstico',
    'Start at boot: on': 'Iniciar al arrancar: sí',
    'Start at boot: off': 'Iniciar al arrancar: no',
    'Setting saved': 'Ajuste guardado',
    'Start at boot': 'Iniciar al arrancar',
    'Show widget at startup: on': 'Widget al inicio: sí',
    'Show widget at startup: off': 'Widget al inicio: no',
    'Show widget at startup': 'Mostrar widget al inicio',
    'Decoder: Software': 'Decodificador: Software',
    'Decoder: Hardware': 'Decodificador: Hardware',
    'Decoder': 'Decodificador',
    'Widget size: Full width': 'Tamaño del widget: Ancho completo',
    'Widget size: Small': 'Tamaño del widget: Pequeño',
    'Widget size: Trip only': 'Tamaño del widget: Solo viaje',
    'Widget size: Car only': 'Tamaño del widget: Solo vehículo',
    'Widget size': 'Tamaño del widget',
    'Please restart the system': 'Reinicia el sistema',
    'Settings': 'Ajustes',
    'Reset': 'Restablecer',
    'Reset all values?': '¿Restablecer todos los valores?',
    'Yes': 'Sí',
    'No': 'No',
    'Reboot': 'Reiniciar',
    'Listen to CarPlay / Android Auto': 'Escuchar CarPlay / Android Auto',
    'Listen to Apple CarPlay': 'Escuchar Apple CarPlay',
    'Listen to Android Auto': 'Escuchar Android Auto',
    'Press OPTION for': 'Pulsa OPTION para',
    'Settings.': 'Ajustes.',
    'Options marked * apply after System > Reboot': 'Ajustes * aplican tras Sistema > Reiniciar',
    'Hold BACK to go to': 'Mantén BACK para volver',
    'previous screen in iDrive.': 'a la pantalla anterior.',
    'About': 'Acerca de',
    'NBT AACP, CarPlay and Android Auto for BMW NBT': 'NBT AACP, CarPlay y Android Auto para NBT',
    '\u00a9 2026 Valentin Radu. All rights reserved.': '\u00a9 2026 Valentin Radu. Derechos reservados.',
    'This is free software, non-commercial use only.': 'Software libre, solo uso no comercial.',
    'Reboot and use slot A': 'Reiniciar y usar ranura A',
    'Reboot and use slot B': 'Reiniciar y usar ranura B',
    'Reboot head unit and use slot A?': '¿Reiniciar la unidad y usar ranura A?',
    'Reboot head unit and use slot B?': '¿Reiniciar la unidad y usar ranura B?',
    'Logging': 'Registro',
    '* Applies after a reboot': '* Se aplica tras reiniciar',
    'Dead reckoning': 'Navegación estimada',
    'Reset dead reckoning learning': 'Reiniciar aprendizaje de estima',
    'Reset dead reckoning learning?': '¿Reiniciar aprendizaje de nav. estimada?',
    'Connections': 'Conexiones',
    'Display': 'Pantalla',
    'Sound': 'Sonido',
    'Interaction': 'Interacción',
    'Navigation': 'Navegación',
    'System': 'Sistema',
    'Wired (uses USB)': 'Por cable (USB)',
    'Wireless (uses Bluetooth and Wi-Fi)': 'Inalámbrico (Bluetooth y Wi-Fi)',
    'Use CarPlay / Android Auto over USB with:': 'Usar CarPlay / Android Auto por USB con:',
    'Manage USB devices': 'Gestionar dispositivos USB',
    'Forget the following USB devices:': 'Olvidar estos dispositivos USB:',
    'OK': 'Aceptar',
    'Use CarPlay / Android Auto wirelessly with:': 'Usar CarPlay / Android Auto sin cables con:',
    'Manage Bluetooth devices': 'Gestionar dispositivos Bluetooth',
    'Bring session to front': 'Traer sesión al frente',
    'Reboot head unit for changes to take effect.': 'Reinicia la unidad para aplicar los cambios.',
    'Keep telephone connected': 'Mantener teléfono conectado',
    'Layout': 'Diseño de pantalla',
    'Driver side': 'Lado del conductor',
    'Suggested Appearance': 'Apariencia sugerida',
    'Overlay': 'Superposición',
    'Show volume changes': 'Mostrar cambios de volumen',
    'Playback method': 'Método de reproducción',
    'Forward controller buttons when a session is running': 'Reenviar botones del mando durante la sesión',
    'Forward buttons': 'Reenviar botones',
    'BMW app': 'App BMW',
    'Developer Options': 'Opciones de desarrollo',
    'Uninstall': 'Desinstalar',
    'Uninstall CarPlay / Android Auto support?': '¿Desinstalar CarPlay / Android Auto?',
    'Could not queue the uninstall': 'No se pudo programar la desinstalación',
    '(no entries)': '(sin entradas)',
    'Night dimming': 'Atenuación nocturna',
    'USB device not enabled': 'USB sin activar',
    # XML-only checkbox texts (assigned text IDs at build time below)
    'Limit supplied power for connected device': 'Limitar energía suministrada al dispositivo',
    'Show overlay on the left side': 'Mostrar superposición a la izquierda',
    'Show frame rate': 'Mostrar fotogramas por segundo',
    'Resume playback when session starts': 'Reanudar reproducción al iniciar sesión',
    'Always resume playback when displaying the image': 'Reanudar siempre al mostrar la imagen',
    'Restore audio source when session ends': 'Restaurar fuente de audio al terminar',
    'Mute audio when announcing navigation': 'Silenciar audio durante avisos de navegación',
    'Hold BACK button to open CarPlay / Android Auto': 'Mantener BACK abre CarPlay / Android Auto',
    'Hold steering wheel voice button for Siri / Gemini': 'Botón de voz del volante: Siri / Gemini',
    'Use controller touchpad in CarPlay / Android Auto': 'Usar panel táctil en CarPlay / Android Auto',
    'Show directions in cluster / HUD': 'Mostrar indicaciones en cuadro / HUD',
    'Show speed limit': 'Mostrar límite de velocidad',
    "Offer CarPlay / Android Auto data from vehicle's GPS": 'Enviar datos del GPS del coche al móvil',
    'Enable web interface on port 8000': 'Activar interfaz web en puerto 8000',
    'Enable SSH and SFTP on port 8000': 'Activar SSH y SFTP en puerto 8000',
    'Bypass AU/HK app speed-lock *': 'Omitir bloqueo velocidad AU/HK *',
    'Hide image': 'Ocultar imagen',
    'Decode picture in software *': 'Decodificar vídeo por software *',
    'Limit display rate to 30 FPS *': 'Limitar pantalla a 30 FPS *',
    'Rounded corners in CarPlay': 'Esquinas redondeadas en CarPlay',
    'Phone button shows Favourites first': 'Botón teléfono muestra Favoritos primero',
    'Enable persistent logging *': 'Activar registro persistente *',
}
SPANISH_IDS = {k: SPANISH.get(v, v) for k, v in ENGLISH.items()}
# "Android Auto DPI" (Developer Options, user 2026-12-08): the gauge's text by its value, 100 .. 200 in 10 DPI steps
# (aa_entry_plugin.cpp kDpi: DPI_FIRST + step)
DPI_FIRST = 164
for texts, row in ((ENGLISH, 'Android Auto DPI: %d'), (GERMAN, 'Android Auto DPI: %d'),
                   (SPANISH_IDS, 'Android Auto DPI: %d')):
    for i in range(11):
        texts[DPI_FIRST + i] = row % (100 + 10 * i)
# "Audio gain" (Sound, user 2026-12-08): the gauge's text by its value, -24 .. +24 dB in 3 dB steps
# (aa_entry_plugin.cpp kGain: GAIN_FIRST + step; 175 .. 191, 183 = 0 dB)
GAIN_FIRST = 175
for texts, prefix in ((ENGLISH, 'Audio gain'), (GERMAN, 'Lautstaerke'), (SPANISH_IDS, 'Ganancia de audio')):
    for i in range(17):
        db = -24 + 3 * i
        texts[GAIN_FIRST + i] = '%s: %s dB' % (prefix, '0' if db == 0 else '%+d' % db)
# The status lines once more for the full-screen page (state 13, iDrive's TerminalUI type; user 2026-12-04): there an
# element of iDrive's covers the line's start, so these copies start with HOLD_PAD spaces. Ids HOLD_FIRST.. in the
# order of HOLD_STATUS; the plugin maps them the same way (aa_entry_plugin.cpp, kHoldPadFirst).
HOLD_PAD = 30   # 20 until 2026-12-04 (car: "Device connected" lost its "Devi")
HOLD_FIRST = 70
HOLD_STATUS = (2, 3, 4, 5, 6, 7, 8, 9, 46)
for texts in (GERMAN, ENGLISH, SPANISH_IDS):
    for i, base in enumerate(HOLD_STATUS):
        texts[HOLD_FIRST + i] = ' ' * HOLD_PAD + texts[base].strip() if texts[base].strip() else texts[base]
    # the two lines under the status, where the settings are (user 2026-12-04): "Press OPTION for" (67), then
    # "Settings." (79; 68 / 69 kept as aliases); under them what a long BACK does (109 / 110, user 2026-12-06); padded alike
    for i in (67, 68, 69, 79, 109, 110):
        texts[i] = ' ' * HOLD_PAD + texts[i]
    texts[306] = ' ' * HOLD_PAD + texts[305]
# The rows whose text is only in the XML: a checkbox's or a radiobutton's model is its tick (raBoolModel), so iDrive shows
# the XML's text in every language. Each such text gets a text id (ENGLISH's if it has the text, else a new one from
# STATIC_FIRST in the XML's order) and its row a textModel: a textIdModel of that id, its model id above the XML's highest
# (every id there is unique). Rows with a textModel, or whose model is a text id or the plugin's data, stay as they are.
# The package's XML is the source one with those added; the web page still reads its text=.
STATIC_FIRST = 1000
xml = (source / 'NbtAndroidAuto.xml').read_text(encoding='utf-8')
root = ET.fromstring(xml.encode('utf-8'))
kinds = {e.get('id'): e.tag for e in root.iter() if e.tag.endswith('Model')}
ids = {int(e.get('id')) for e in root.iter() if (e.get('id') or '').isdigit()}
textIds = {v: k for k, v in sorted(ENGLISH.items(), reverse=True)}
modelOf, models = {}, ''
for e in root.iter():
    text = e.get('text')
    if e.tag not in ('checkbox', 'radiobutton') or not (text or '').strip() or e.get('textModel') or \
            kinds.get(e.get('model')) != 'raBoolModel':
        continue
    if text not in textIds:
        textIds[text] = STATIC_FIRST + len([k for k in ENGLISH if k >= STATIC_FIRST])
        ENGLISH[textIds[text]] = text
        SPANISH_IDS[textIds[text]] = SPANISH.get(text, text)
    if text not in modelOf:
        modelOf[text] = max(ids) + 1
        ids.add(modelOf[text])
        models += '      <textIdModel id="%d" textId="%d" preinst="false"/>\n' % (modelOf[text], textIds[text])
    row = '<%s id="%s" ' % (e.tag, e.get('id'))
    assert xml.count(row) == 1, row
    at = xml.index(' text="', xml.index(row))
    xml = xml[:at] + ' textModel="%d"' % modelOf[text] + xml[at:]
xml = xml.replace('    </models>', models + '    </models>', 1)
ET.fromstring(xml.encode('utf-8'))
(output / 'NbtAndroidAuto.xml').write_text(xml, encoding='utf-8')
# HmiMain3D picks the file by iDrive's language (manifest TextDBFile, the file's first line); an id it lacks is English
languages = {'de': GERMAN, 'en-UK': {}, 'en-US': {}, 'es-US': SPANISH_IDS, 'es-ES': SPANISH_IDS,
             'fr-FR': {}, 'fr-CA': {}, 'it': {}, 'pt': {}, 'ru': {}}
with zipfile.ZipFile(output / 'NbtAndroidAuto_ALL_Texts.zip', 'w', zipfile.ZIP_DEFLATED) as archive:
    for language, own in languages.items():
        texts = dict(ENGLISH)
        texts.update(own)
        body = '100000=' + language + '\n' + ''.join('%d=%s\n' % (k, v) for k, v in sorted(texts.items()))
        archive.writestr(language + '.txt', body)
with zipfile.ZipFile(output / 'NbtAndroidAuto_ALL_Images.zip', 'w'):
    pass
print('Local package resources created:', output)

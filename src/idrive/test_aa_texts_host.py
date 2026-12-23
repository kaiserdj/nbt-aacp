"""Host test of make_aa_entry_resources.py: every language's TextDB file, the XML-only rows given text ids at build time,
and Spanish (es-ES / es-US) complete, accented and within length limits.
Run: python3 -I src/idrive/test_aa_texts_host.py   (from the clone's root; no car, no install)"""
import subprocess
import sys
import tempfile
import zipfile
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
fail = 0


def check(what, ok):
    global fail
    if not ok:
        fail += 1
        print("FAIL", what)


def catalog(out, name):
    lines = zipfile.ZipFile(out / "NbtAndroidAuto_ALL_Texts.zip").read(name + ".txt").decode("utf-8").splitlines()
    return lines[0], {int(k): v for k, v in (line.split("=", 1) for line in lines[1:])}


with tempfile.TemporaryDirectory() as tmp:
    out = Path(tmp)
    subprocess.run([sys.executable, "-I", str(ROOT / "src/idrive/make_aa_entry_resources.py"), str(out)], check=True,
                   stdout=subprocess.DEVNULL)
    names = zipfile.ZipFile(out / "NbtAndroidAuto_ALL_Texts.zip").namelist()
    check("the languages", all(l + ".txt" in names for l in ("de", "en-UK", "en-US", "es-ES", "es-US", "it", "pt", "ru")))
    enh, en = catalog(out, "en-US")
    esh, es = catalog(out, "es-ES")
    esuh, esu = catalog(out, "es-US")
    deh, de = catalog(out, "de")
    check("first lines", enh == "100000=en-US" and esh == "100000=es-ES" and esuh == "100000=es-US" and deh == "100000=de")
    check("every language has every id", set(es) == set(en) and set(esu) == set(en) and set(de) == set(en))

    source = ET.parse(ROOT / "src/idrive/NbtAndroidAuto.xml").getroot()
    built = ET.parse(out / "NbtAndroidAuto.xml").getroot()
    kinds = {e.get("id"): e for e in built.iter() if e.tag.endswith("Model")}
    ids = [e.get("id") for e in built.iter() if e.get("id") and e.tag != "property"]
    check("ids unique", len(ids) == len(set(ids)))
    rows = {e.get("id"): e for e in built.iter() if e.tag in ("checkbox", "radiobutton")}
    for s in source.iter():
        if s.tag not in ("checkbox", "radiobutton") or not (s.get("text") or "").strip():
            continue
        b = rows[s.get("id")]
        check("%s keeps its text and model" % s.get("id"), b.get("text") == s.get("text") and b.get("model") == s.get("model"))
        if s.get("textModel"):
            check("%s keeps its textModel" % s.get("id"), b.get("textModel") == s.get("textModel"))
            continue
        m = kinds.get(b.get("textModel"))
        check("%s has a text id" % s.get("id"), m is not None and m.tag == "textIdModel" and en.get(int(m.get("textId"))) == s.get("text"))
    check("other rows untouched", all(e.get("textModel") == s.get("textModel") for s in source.iter() if s.tag not in ("checkbox", "radiobutton")
                                      for e in [next((x for x in built.iter() if x.get("id") == s.get("id") and x.tag == s.tag), s)]))

    # Spanish: translated (an English text left over means a missing or outdated entry), accented, short
    same = {"CarPlay / Android Auto", "Apple CarPlay", "Android Auto", "No",
            "https://github.com/valinet/nbt-android-auto"}
    left = sorted({v.strip() for k, v in es.items() if v == en[k] and v.strip() not in same and not v.strip().startswith("Android Auto DPI")})
    check("es-ES translates every text, English left: %r" % left, not left)
    check("es-US matches es-ES", esu == es)
    check("es accents", es[50] == "Ajustes" and es[54] == "Sí" and "ó" in es[230] or es[230] == "Conexiones")
    check("es has accented words", any("á" in v or "é" in v or "í" in v or "ó" in v or "ú" in v or "ñ" in v for v in es.values()))
    long = [v.strip() for v in es.values() if len(v.strip()) > 45 and not v.strip().startswith("Los ajustes *") and not v.strip().startswith("¿Reiniciar aprendizaje")]
    check("es rows at most 45 characters: %r" % long, not long)
    too_long_all = [v.strip() for v in es.values() if len(v.strip()) > 48]
    check("es no row over 48 chars: %r" % too_long_all, not too_long_all)
    long_status = [(k, es[k]) for k in range(2, 10) if len(es[k]) > 25]
    check("es status lines at most 25 characters: %r" % long_status, not long_status)

print("%s: %d failed" % ("FAIL" if fail else "PASS", fail))
sys.exit(1 if fail else 0)

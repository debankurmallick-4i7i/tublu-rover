#!/usr/bin/env python3
"""Embed web/index.html into firmware/tublu/page.h.

Usage:  python3 tools/build_page.py           regenerate page.h
        python3 tools/build_page.py --check   fail if page.h is out of date
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC = ROOT / "web" / "index.html"
OUT = ROOT / "firmware" / "tublu" / "page.h"

html = SRC.read_text(encoding="utf-8")
if ')HTML"' in html:
    sys.exit('web/index.html must not contain )HTML"')

header = (
    "// GENERATED from web/index.html by tools/build_page.py - do not edit.\n"
    "#pragma once\n#include <Arduino.h>\n\n"
    f'const char PAGE[] PROGMEM = R"HTML({html})HTML";\n'
)

if "--check" in sys.argv:
    if not OUT.exists() or OUT.read_text(encoding="utf-8") != header:
        sys.exit("page.h is out of date: run python3 tools/build_page.py")
    print("page.h is up to date")
else:
    OUT.write_text(header, encoding="utf-8")
    print(f"wrote {OUT.relative_to(ROOT)}")

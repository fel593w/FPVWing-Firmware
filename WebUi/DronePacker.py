import gzip
import os
import pathlib
from pathlib import Path

# Set File Directory
working_directory = Path(os.path.dirname(os.path.realpath(__file__)))
out_path = working_directory.parent.absolute() / 'Source' / 'FPVWing' / 'WebAssets.h'

# What Files To Pack
WebSiteName = "WEBCONF"
FILES = [
    ("index.html", WebSiteName + "_HTML_GZ"),
    ("style.css",  WebSiteName + "_CSS_GZ"),
    ("app.js",     WebSiteName + "_JS_GZ"),
]

# Open And Write
with open(out_path, "w", encoding="utf-8") as out:
    out.write("#pragma once\n#include <Arduino.h>\n\n")
    for fname, var_name in FILES:
        with open(os.path.join(working_directory, fname), "rb") as f:
            gz_data = gzip.compress(f.read(), compresslevel=9)

        hex_bytes = ", ".join(f"0x{b:02x}" for b in gz_data)
        out.write(f"const uint8_t {var_name}[] PROGMEM = {{{hex_bytes}}};\n")
        out.write(f"const size_t {var_name}_LEN = {len(gz_data)};\n\n")

# Done
print(f"Generated {out_path} successfully!")

"""Rebuilds macos/gangrilla.icns from windows/gangrilla.ico (run windows/make_icon.ps1 first if
the gorilla image changed):   python3 macos/make_icns.py
"""
import struct
from pathlib import Path

root = Path(__file__).resolve().parent.parent
ico = (root / "windows" / "gangrilla.ico").read_bytes()

# The .ico holds PNG images, which the .icns format can store unchanged.
KINDS = {16: b"icp4", 32: b"icp5", 64: b"icp6", 128: b"ic07", 256: b"ic08"}

entries = b""
for index in range(struct.unpack_from("<H", ico, 4)[0]):
    width, _, _, _, _, _, length, offset = struct.unpack_from("<BBBBHHII", ico, 6 + 16 * index)
    kind = KINDS.get(width or 256)  # 0 means 256
    if kind:
        png = ico[offset:offset + length]
        entries += kind + struct.pack(">I", 8 + len(png)) + png

(root / "macos" / "gangrilla.icns").write_bytes(b"icns" + struct.pack(">I", 8 + len(entries)) + entries)
print("Wrote gangrilla.icns")

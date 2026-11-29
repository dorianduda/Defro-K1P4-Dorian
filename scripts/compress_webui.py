import gzip
import os
import re

Import("env")

project_dir = env.subst("$PROJECT_DIR")
src_path = os.path.join(project_dir, "include", "web_page.h")
dst_path = os.path.join(project_dir, "include", "web_page_gz.h")

if not os.path.exists(src_path):
    raise FileNotFoundError(f"Brak pliku {src_path}")

src_mtime = os.path.getmtime(src_path)
dst_mtime = os.path.getmtime(dst_path) if os.path.exists(dst_path) else 0

if src_mtime > dst_mtime:
    with open(src_path, "r", encoding="utf-8") as f:
        content = f.read()

    m = re.search(r'R"rawliteral\((.*?)\)rawliteral"', content, re.DOTALL)
    if not m:
        raise ValueError("Nie znaleziono bloku R\"rawliteral(...)\" w include/web_page.h")

    html_bytes = m.group(1).encode("utf-8")
    gz_bytes = gzip.compress(html_bytes, compresslevel=9, mtime=0)

    lines = []
    for i in range(0, len(gz_bytes), 16):
        chunk = gz_bytes[i:i + 16]
        lines.append("  " + ", ".join(f"0x{b:02X}" for b in chunk))

    header = (
        "#ifndef WEB_PAGE_GZ_H\n"
        "#define WEB_PAGE_GZ_H\n\n"
        "#include <Arduino.h>\n\n"
        f"// Skompresowana (gzip) wersja INDEX_HTML: {len(html_bytes)} B -> {len(gz_bytes)} B\n"
        f"const size_t INDEX_HTML_GZ_LEN = {len(gz_bytes)};\n"
        "const uint8_t INDEX_HTML_GZ[] PROGMEM = {\n"
        + ",\n".join(lines)
        + "\n};\n\n"
        "#endif // WEB_PAGE_GZ_H\n"
    )

    with open(dst_path, "w", encoding="utf-8") as f:
        f.write(header)

    print(f"[WEBUI GZIP] Wygenerowano web_page_gz.h ({len(html_bytes)} B -> {len(gz_bytes)} B)")

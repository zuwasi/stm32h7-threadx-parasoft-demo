#!/usr/bin/env python3
"""Generate the DTP requirements CSV from the StrictDoc source.

DTP's CSV external-system integration expects:
    req-id,req-name,req-url
The URL points at the published StrictDoc HTML anchor for the requirement.
"""
import re
import sys
from pathlib import Path

DOC = Path(__file__).resolve().parent / "docs" / "skapion_sys.sdoc"
OUT = Path(__file__).resolve().parent / "publish" / "requirements.csv"
HTML_ROOT = Path(__file__).resolve().parent / "output" / "html" / "html"
DOC_URL_BASE = "http://localhost:8085/docs/docs/skapion_sys.sdoc.html"


def main() -> int:
    text = DOC.read_text(encoding="utf-8")
    reqs = []
    current = None
    for line in text.splitlines():
        m = re.match(r"\[REQUIREMENT\]", line.strip())
        if m:
            current = {}
            continue
        if current is not None:
            m = re.match(r"UID:\s*(\S+)", line)
            if m:
                current["uid"] = m.group(1)
            m = re.match(r"TITLE:\s*(.+)$", line)
            if m and "title" not in current:
                current["title"] = m.group(1).strip()
            if line.startswith("<<<"):
                reqs.append(current)
                current = None
    OUT.parent.mkdir(parents=True, exist_ok=True)
    with OUT.open("w", encoding="utf-8", newline="") as f:
        f.write("req-id,req-name,req-url\n")
        for r in reqs:
            f.write(f'{r["uid"]},{r["title"]},{DOC_URL_BASE}#{r["uid"]}\n')
    print(f"wrote {len(reqs)} requirements to {OUT}")
    # Copy the StrictDoc HTML export next to the CSV so req-url links resolve.
    # HTML_ROOT contains docs/ and _static/; published under publish/docs/ that
    # yields /docs/docs/<doc>.html, which is what DOC_URL_BASE points at and
    # what StrictDoc's own index.html links to.
    import shutil
    pub = OUT.parent
    dst = pub / "docs"
    if dst.exists():
        shutil.rmtree(dst)
    shutil.copytree(HTML_ROOT, dst, ignore=shutil.ignore_patterns("_cache"))
    print(f"copied HTML export to {dst}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

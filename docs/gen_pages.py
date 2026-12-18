# Copyright (C) 1995-2026 Alain Lebret
# SPDX-License-Identifier: Apache-2.0
"""MkDocs hook: writes the generated pages of the site before each build.

Each chapter page is the README of the chapter (README.fr.md for the French
version, when it exists), followed by every source file of the chapter in a
collapsible block, read from the repository at build time: the site always
shows the code of the commit it was built from. The pages are written as
real files (docs/c/, docs/rust.*.md, docs/assets/), ignored by git, so that
the i18n plugin sees them like the written pages. A file is rewritten only
when its content changes, so that `mkdocs serve` does not rebuild forever.
"""

import re
from pathlib import Path

REPO = "https://github.com/alainlebret/os/blob/master"
LANGUAGES = {".c": "c", ".h": "c", ".sh": "bash", ".rs": "rust"}
LABELS = {
    "en": {"sources": "Sources", "github": "View on GitHub"},
    "fr": {"sources": "Code source", "github": "Voir sur GitHub"},
}


# Order of the chapters in the site, as in the course. A chapter whose path
# holds a slash is a subdirectory with a README and a page of its own.
CHAPTERS = [
    "process", "shell", "files", "memory", "synchronization",
    "interprocess", "interprocess/sockets", "multiplexing", "threads", "various",
]


def sources(root: Path, pattern: str = "*") -> list[Path]:
    own_pages = [root.parent / c for c in CHAPTERS if c.startswith(f"{root.name}/")]
    files = [
        p
        for p in root.rglob(pattern)
        if p.suffix in LANGUAGES
        and "target" not in p.parts
        and not any(d in p.parents for d in own_pages)
    ]
    return sorted(files, key=lambda p: (len(p.relative_to(root).parts), str(p)))


def code_block(path: Path, root: Path, base: Path, lang: str) -> str:
    """A collapsed admonition holding the file, with a link to GitHub."""
    shown = path.relative_to(root).as_posix()
    body = path.read_text(encoding="utf-8").rstrip("\n")
    lines = [
        f'??? example "{shown}"',
        "",
        f"    [{LABELS[lang]['github']}]({REPO}/{path.relative_to(base).as_posix()})",
        "",
        f'    ```{LANGUAGES[path.suffix]} linenums="1"',
        *[("    " + line) if line else "" for line in body.split("\n")],
        "    ```",
        "",
    ]
    return "\n".join(lines)


def readme(directory: Path, lang: str) -> Path:
    """README.fr.md for French when it exists, else the English README.md."""
    translated = directory / f"README.{lang}.md"
    return translated if lang != "en" and translated.exists() else directory / "README.md"


def page(directory: Path, files: list[Path], base: Path, lang: str) -> str:
    text = readme(directory, lang).read_text(encoding="utf-8").rstrip("\n")
    parts = [text, "", f"## {LABELS[lang]['sources']}", ""]
    parts += [code_block(f, directory, base, lang) for f in files]
    return "\n".join(parts) + "\n"


def put(path: Path, data: bytes) -> None:
    """Writes data only when it differs from what the file holds."""
    if not path.exists() or path.read_bytes() != data:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def on_pre_build(config) -> None:
    base = Path(config["config_file_path"]).parent
    docs = Path(config["docs_dir"])
    pages = [
        (f"c/{Path(name).name}", base / "exemplier" / name, sources(base / "exemplier" / name))
        for name in CHAPTERS
    ]
    rust = base / "exemplier-rust"
    pages.append(("rust", rust, sources(rust, "*.rs")))
    for name, directory, files in pages:
        for lang in LABELS:
            put(docs / f"{name}.{lang}.md", page(directory, files, base, lang).encode())
    figure = base / "figures" / "programmation-systeme.svg"
    put(docs / "assets" / figure.name, figure.read_bytes())


# The pages of docs/ link to the files of the repository (README of each
# chapter, figures/), so that the links work when browsing GitHub. For the
# site, these links are rewritten to the generated pages.
SITE_LINKS = [
    (re.compile(r"\]\(\.\./exemplier/(?:[a-z]+/)?([a-z]+)/README(?:\.fr)?\.md\)"), r"](c/\1.md)"),
    (re.compile(r"\]\(sockets/README(?:\.fr)?\.md\)"), "](sockets.md)"),
    (re.compile(r"\]\(\.\./exemplier-rust/README(?:\.fr)?\.md\)"), "](rust.md)"),
    (re.compile(r"\]\(\.\./figures/([^)]+)\)"), r"](assets/\1)"),
    (re.compile(r"\]\(([a-z-]+)\.(?:en|fr)\.md\)"), r"](\1.md)"),
]


def on_page_markdown(markdown: str, page, config, files) -> str:
    for pattern, replacement in SITE_LINKS:
        markdown = pattern.sub(replacement, markdown)
    return markdown

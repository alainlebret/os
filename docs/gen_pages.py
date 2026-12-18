# Copyright (C) 1995-2026 Alain Lebret
# SPDX-License-Identifier: Apache-2.0
"""MkDocs hook: writes the generated pages of the site before each build.

Each chapter page is the README of the chapter (README.fr.md for the French
version, when it exists), followed by every source file of the chapter in a
collapsible block, read from the repository at build time: the site always
shows the code of the commit it was built from. A long chapter (SPLIT) has one
more page for each part, that is for each "## " section of its README: the
sources are in these pages, and each section links to its own. The pages are
written as real files (docs/c/, docs/rust.*.md, docs/assets/), ignored by git, so that
the i18n plugin sees them like the written pages. A file is rewritten only
when its content changes, so that `mkdocs serve` does not rebuild forever.
"""

import re
from collections import Counter
from pathlib import Path

REPO = "https://github.com/alainlebret/os/blob/master"
LANGUAGES = {".c": "c", ".h": "c", ".sh": "bash", ".rs": "rust"}
LABELS = {
    "en": {
        "sources": "Sources",
        "github": "View on GitHub",
        "part": "Source code of this part",
        "back": "List of the examples",
    },
    "fr": {
        "sources": "Code source",
        "github": "Voir sur GitHub",
        "part": "Code source de cette partie",
        "back": "Liste des exemples",
    },
}


# Order of the chapters in the site, as in the course
CHAPTERS = [
    "process", "shell", "files", "memory", "synchronization",
    "interprocess", "multiplexing", "threads", "various",
]

# Chapters whose sources are in one page for each part
SPLIT = {"interprocess"}


def sources(root: Path, pattern: str = "*") -> list[Path]:
    files = [p for p in root.rglob(pattern) if p.suffix in LANGUAGES and "target" not in p.parts]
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


def split_pages(directory: Path, base: Path, lang: str) -> dict[str, str]:
    """The page of the chapter, then one page for each part of its README.

    The folder of a part is the one its table links to most often
    (exemplier/interprocess/pipes/src/...: pipes).
    """
    name = directory.name
    text = readme(directory, lang).read_text(encoding="utf-8").rstrip("\n")
    head, *sections = re.split(r"^(?=## )", text, flags=re.MULTILINE)
    chapter = [head.rstrip("\n")]
    pages = {}
    for section in sections:
        folders = re.findall(rf"exemplier/{name}/(\w+)/src/", section)
        if not folders:
            raise ValueError(f"{name}: no source file in the section {section[:40]!r}")
        part = Counter(folders).most_common(1)[0][0]
        link = f"[{LABELS[lang]['part']}]({name}/{part}.md)"
        chapter.append(section.rstrip("\n") + "\n\n" + link)
        title = section.split("\n", 1)[0].removeprefix("## ")
        back = f"[{LABELS[lang]['back']}](../{name}.md)"
        blocks = [code_block(f, directory / part, base, lang) for f in sources(directory / part)]
        pages[f"{name}/{part}"] = "\n".join([f"# {title}", "", back, "", *blocks]) + "\n"
    folders = {f.relative_to(directory).parts[0] for f in sources(directory)}
    missing = folders - {page.split("/")[1] for page in pages}
    if missing:
        raise ValueError(f"{name}: no section in the README for {missing}")
    return {name: "\n\n".join(chapter) + "\n", **pages}


def put(path: Path, data: bytes) -> None:
    """Writes data only when it differs from what the file holds."""
    if not path.exists() or path.read_bytes() != data:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)


def on_pre_build(config) -> None:
    base = Path(config["config_file_path"]).parent
    docs = Path(config["docs_dir"])
    pages = [
        (f"c/{name}", base / "exemplier" / name, sources(base / "exemplier" / name))
        for name in CHAPTERS
        if name not in SPLIT
    ]
    rust = base / "exemplier-rust"
    pages.append(("rust", rust, sources(rust, "*.rs")))
    for name, directory, files in pages:
        for lang in LABELS:
            put(docs / f"{name}.{lang}.md", page(directory, files, base, lang).encode())
    for name in sorted(SPLIT):
        for lang in LABELS:
            for path, text in split_pages(base / "exemplier" / name, base, lang).items():
                put(docs / "c" / f"{path}.{lang}.md", text.encode())
    figure = base / "figures" / "programmation-systeme.svg"
    put(docs / "assets" / figure.name, figure.read_bytes())


# The pages of docs/ link to the files of the repository (README of each
# chapter, figures/), so that the links work when browsing GitHub. For the
# site, these links are rewritten to the generated pages.
SITE_LINKS = [
    (re.compile(r"\]\(\.\./exemplier/([a-z]+)/README(?:\.fr)?\.md(#[a-z-]+)?\)"), r"](c/\1.md\2)"),
    (re.compile(r"\]\(\.\./exemplier-rust/README(?:\.fr)?\.md\)"), "](rust.md)"),
    (re.compile(r"\]\(\.\./figures/([^)]+)\)"), r"](assets/\1)"),
    (re.compile(r"\]\(([a-z-]+)\.(?:en|fr)\.md\)"), r"](\1.md)"),
]


def on_page_markdown(markdown: str, page, config, files) -> str:
    for pattern, replacement in SITE_LINKS:
        markdown = pattern.sub(replacement, markdown)
    return markdown

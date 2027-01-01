"""Fail on malformed Liquid in documentation and broken local rendered-page links.

The code examples are compared to the authored text after Rouge rendering.
External links are not fetched. GitHub Pages supports extensionless .html
routes, and the audit accepts those as well as explicit .html and index routes.
"""
import argparse
from collections import Counter
import posixpath
from pathlib import Path
import re
import sys
from urllib.parse import unquote, urlsplit

BASE = "/eezCPLibrary"
HOST = "28q.github.io"
FRONT = re.compile(r"\A---\r?\n(.*?)\r?\n---\r?\n", re.S)
LIQUID = re.compile(r"{{|{%-?\s*(raw|endraw)\s*-?%}|{%")
CHOOSER = "{% include sequence_operation_chooser.html %}"


def markdown_body(text):
    match = FRONT.match(text)
    return text[match.end():] if match else text


def check_liquid(path, text):
    """Only explicit raw blocks are allowed in prose; chooser is a template."""
    body = markdown_body(text)
    if path == "sequence-operations/index.md":
        body = body.replace(CHOOSER, "", 1)
    raw = False
    for m in LIQUID.finditer(body):
        kind = m[1]
        if kind == "raw":
            if raw:
                raise ValueError(f"{path}: nested Liquid raw")
            raw = True
        elif kind == "endraw":
            if not raw:
                raise ValueError(f"{path}: unmatched Liquid endraw")
            raw = False
        elif not raw:
            line = body.count("\n", 0, m.start()) + 1
            raise ValueError(f"{path}: unprotected Liquid syntax on body line {line}")
    if raw:
        raise ValueError(f"{path}: unclosed Liquid raw")


def audit_generated_markdown(pages):
    """Used with the actual verify-helper output and the disposable PR preview."""
    n = 0
    for path, content in pages:
        if not path.endswith(".md"):
            continue
        check_liquid(path, content.decode("utf-8") if isinstance(content, bytes) else content)
        n += 1
    print(f"Liquid safety: {n} generated Markdown pages", flush=True)
    return n


def sources(repo):
    import yaml
    sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tests/sequence-operations"))
    from rendered_guides import source_examples
    result = {}
    for path in sorted((repo / "docs").rglob("*.md")):
        text = path.read_text(encoding="utf-8")
        name = path.relative_to(repo).as_posix()
        check_liquid(name, text)
        fm = FRONT.match(text)
        if not fm:
            raise ValueError(f"{name}: missing front matter")
        data = yaml.safe_load(fm[1])
        target = (path.parent / data["documentation_of"]).resolve().relative_to(repo.resolve()).as_posix()
        if not (repo / target).is_file() or target in result:
            raise ValueError(f"{name}: missing or duplicate documentation_of: {target}")
        result[target] = (name, source_examples(text))
    print(f"Source audit: {len(result)} authored documents, "
          f"{sum(len(x[1]) for x in result.values())} C++ examples", flush=True)
    return result


def local_url(source, href):
    """Resolve a link relative to its emitted page, ignoring external origins."""
    try:
        url = urlsplit(href)
    except ValueError:
        return None
    if url.scheme and url.scheme not in ("http", "https"):
        return None
    path = unquote(url.path)
    if url.netloc:
        if url.hostname != HOST or not (path == BASE or path.startswith(BASE + "/")):
            return None
    if path == BASE:
        path = "/"
    elif path.startswith(BASE + "/"):
        path = path[len(BASE):]
    if path.startswith("/"):
        dest = posixpath.normpath(path).lstrip("/")
    elif path:
        dest = posixpath.normpath(posixpath.join(posixpath.dirname(source), path))
    else:
        dest = source
    # Jekyll's site root and directory URLs should resolve to index.html.
    if dest == "." or not dest:
        dest = "index.html"
    return dest, unquote(url.fragment).split(":~:text=", 1)[0]


def target_file(dest, files):
    return next((p for p in (dest, dest + ".html", dest + "/index.html") if p in files), None)


def rendered(repo, preview, site):
    from lxml import html
    docs = sources(repo)
    files = {p.relative_to(site).as_posix() for p in site.rglob("*") if p.is_file()}
    htmls = sorted(p for p in files if p.endswith(".html"))
    expected = {
        p.relative_to(preview).as_posix()[:-3] + ".html"
        for p in preview.rglob("*.md")
        if ".git" not in p.parts and FRONT.match(p.read_text(encoding="utf-8"))
    }
    missing = expected - files
    if missing:
        raise ValueError(f"{len(missing)} generated pages were not rendered: {sorted(missing)[:20]}")
    targets = {}
    references = []
    example_errors = []
    examples = 0
    covered = 0
    for page in htmls:
        tree = html.parse(str(site / page), parser=html.HTMLParser(encoding="utf-8", huge_tree=True))
        targets[page] = set(tree.xpath("//*[@id]/@id | //a[@name]/@name"))
        for href in tree.xpath("//a[@href]/@href | //link[@href]/@href | //img[@src]/@src | //script[@src]/@src | //iframe[@src]/@src"):
            local = local_url(page, href)
            if local is not None and href:
                references.append((page, href, *local))
        path = page.removesuffix(".html")
        if path in docs:
            authored, expected_examples = docs[path]
            covered += 1
            actual = ["".join(el.itertext()).rstrip("\n") for el in tree.xpath(
                '//section[contains(concat(" ",normalize-space(@class)," ")," document-notes ")]'
                '//div[contains(concat(" ",normalize-space(@class)," ")," language-cpp ") or '
                'contains(concat(" ",normalize-space(@class)," ")," language-c++ ") or '
                'contains(concat(" ",normalize-space(@class)," ")," language-cxx ")]//code')]
            if actual != [s.rstrip("\n") for s in expected_examples]:
                example_errors.append(f"{authored}: rendered C++ example differs "
                                      f"({len(expected_examples)} authored, {len(actual)} rendered)")
            examples += len(actual)
    errors = Counter()
    for source, href, dest, fragment in references:
        target = target_file(dest, files)
        if target is None:
            errors[(source, href, "missing target")] += 1
        elif fragment and target in targets and fragment not in targets[target]:
            errors[(source, href, "missing anchor")] += 1
    print(f"Rendered audit: {len(htmls)} HTML pages, {len(references)} internal references; "
          f"{covered}/{len(docs)} authored guides, {examples} unchanged C++ examples; "
          f"{len(errors)} broken references, {len(example_errors)} example mismatches", flush=True)
    for (source, href, cause), count in errors.most_common(100):
        print(f"{cause}: {source} -> {href} ({count})", flush=True)
    for error in example_errors[:100]:
        print(error, flush=True)
    if errors or example_errors:
        raise ValueError(f"{len(errors)} broken rendered links/anchors, "
                         f"{len(example_errors)} rendered example mismatches")


def self_test():
    check_liquid("x.md", "{% raw %}\n```cpp\na{{1}};\n```\n{% endraw %}")
    check_liquid("sequence-operations/index.md", CHOOSER)
    for broken in ("a{{1};", "{% raw %}", "{% endraw %}", "{% include nope %}"):
        try:
            check_liquid("x.md", broken)
        except ValueError:
            pass
        else:
            raise AssertionError("unsafe Liquid accepted")
    assert local_url("fast/tree/A.hpp.html", "../math/B.hpp#x") == ("fast/math/B.hpp", "x")
    assert local_url("index.html", "https://28q.github.io/eezCPLibrary/") == ("index.html", "")
    assert local_url("index.html", "/eezCPLibrary/sigma/") == ("sigma", "")
    assert local_url("index.html", "https://28q.github.io/playground/") is None
    assert target_file("fast/math/B.hpp", {"fast/math/B.hpp.html"}) == "fast/math/B.hpp.html"


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--repo", type=Path, default=Path.cwd())
    p.add_argument("--generated", type=Path)
    p.add_argument("--rendered", type=Path)
    args = p.parse_args()
    self_test()
    if args.generated:
        audit_generated_markdown((path.relative_to(args.generated).as_posix(), path.read_bytes())
                                 for path in args.generated.rglob("*.md") if ".git" not in path.parts)
    if args.rendered:
        if not args.generated:
            p.error("--rendered requires --generated")
        rendered(args.repo, args.generated, args.rendered)
    else:
        sources(args.repo)


if __name__ == "__main__":
    main()

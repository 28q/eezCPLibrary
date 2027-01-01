"""Regression checks for Jekyll/Liquid damage to named operation guides only."""
import re
from html.parser import HTMLParser


def source_examples(text):
    """Return authored C++ fenced examples (including exactly their final line breaks)."""
    examples = []
    active = None
    lang = ""
    body = []
    raw = False
    for line in text.replace("\r\n", "\n").splitlines(keepends=True):
        if active is not None:
            if re.fullmatch(r" {0,3}" + re.escape(active[0]) + "{" + str(len(active)) + r",}[ \t]*\n?", line):
                if lang in ("cpp", "c++", "cxx"):
                    examples.append("".join(body))
                active = None
                continue
            if not raw and lang in ("cpp", "c++", "cxx") and ("{{" in line or "{%" in line):
                raise ValueError("C++ example contains unprotected Liquid syntax; use spaces between braces or wrap the fence in raw/endraw")
            body.append(line)
            continue
        if re.fullmatch(r"\s*{%-?\s*raw\s*-?%}\s*", line):
            raw = True
            continue
        if re.fullmatch(r"\s*{%-?\s*endraw\s*-?%}\s*", line):
            raw = False
            continue
        m = re.match(r"^ {0,3}(`{3,}|~{3,})([^\n]*)", line)
        if m:
            active = m[1]
            info = m[2].strip().split()
            lang = info[0].lower() if info else ""
            body = []
            continue
        if line.lstrip().startswith("|"):
            # It is Markdown's table parser that sees these, before MathJax.
            clean = re.sub(r"(`+).*?\1", "", line)
            for expr in re.finditer(r"(?<!\\)\$\$(.+?)(?<!\\)\$\$|(?<![\\$])\$(?!\$)(.+?)(?<![\\$])\$(?!\$)|\\\((.+?)\\\)", clean):
                if re.search(r"(?<!\\)\|", next(group for group in expr.groups() if group is not None)):
                    raise ValueError("unescaped vertical bar inside table math; use TeX \\lvert / \\rvert or \\mid")
    if active is not None:
        raise ValueError("unclosed Markdown code fence")
    return examples


class RenderedCode(HTMLParser):
    """Read Rouge-rendered guide examples, not the two raw/bundled header listings."""
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.divs = []
        self.in_code = False
        self.examples = []

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if tag == "div":
            classes = set((attrs.get("class") or "").split())
            self.divs.append(bool(classes & {"language-cpp", "language-c++", "language-cxx"}) or
                             bool(self.divs and self.divs[-1]))
        elif tag == "code" and self.divs and self.divs[-1]:
            self.in_code = True
            self.examples.append("")

    def handle_endtag(self, tag):
        if tag == "div" and self.divs:
            self.divs.pop()
        elif tag == "code":
            self.in_code = False

    def handle_data(self, text):
        if self.in_code:
            self.examples[-1] += text


def compare_examples(source, html):
    expected = source_examples(source)
    live = RenderedCode()
    live.feed(html)
    # Rouge can remove extra trailing blank lines. Never normalize indentation,
    # interior spaces, entities, or braces: those change what the user copies.
    normalized = lambda rows: [s.rstrip("\n") for s in rows]
    if normalized(expected) != normalized(live.examples):
        raise ValueError(f"rendered C++ differs from authored fences: {len(expected)} source and {len(live.examples)} rendered")


def self_test():
    source = '~~~cpp\nint x[] = { {1}, {2} };\n~~~\n'
    html = '<div class="language-cpp highlighter-rouge"><div><pre><code><span>int</span> x[] = { {1}, {2} };\n</code></pre></div></div><figure><pre><code class="language-cpp">bundled</code></pre></figure>'
    compare_examples(source, html)
    bad_examples = [(source, html.replace('{ {1}, {2} }', '')), (source, html.replace('int</span> x','int</span>  x'))]
    for raw_source, rendered in bad_examples:
        try:
            compare_examples(raw_source, rendered)
        except ValueError:
            pass
        else:
            raise AssertionError("silent modification accepted")
    for text in ['~~~cpp\na{{1}};\n~~~\n', '| $a|b$ | row |\n']:
        try:
            source_examples(text)
        except ValueError:
            pass
        else:
            raise AssertionError("unsafe Liquid/table accepted")
    assert source_examples('{% raw %}\n~~~cpp\na{{1}};\n~~~\n{% endraw %}\n') == ['a{{1}};\n']
    assert not source_examples('| $\\lvert A\\rvert$ | `x | y` |\n')
    assert not source_examples('| $$a$$ | $$b$$ |\n')
    try:
        source_examples('| $$a|b$$ | foo |\n')
    except ValueError:
        pass
    else:
        raise AssertionError('unescaped double-dollar table math accepted')


if __name__ == "__main__":
    self_test()

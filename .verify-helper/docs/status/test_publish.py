"""Exercise the real upstream and production entry point on four synthetic integer programs only."""
import argparse
import hashlib
from html.parser import HTMLParser
from importlib.metadata import version
import json
import os
import shutil
import time
from pathlib import Path
import subprocess
import sys
import tempfile


def run(*args, cwd, env=None, check=True):
    return subprocess.run(args, cwd=cwd, env=env, check=check)


def check_site(jekyll, templates, source, destination, expected, repo, env):
    class Badges(HTMLParser):
        def __init__(self):
            super().__init__()
            self.cards, self.details = {}, []

        def handle_starttag(self, tag, attrs):
            a = dict(attrs)
            if "data-library-card" in a:
                self.cards[a["data-path"]] = a["data-status"]
            if "document-status" in (a.get("class") or "").split():
                self.details.append(a["data-status"])

    for folder in ("_layouts", "_includes"):
        shutil.copytree(templates / folder, source / folder, dirs_exist_ok=True)
    shutil.copy(templates / "_data/verification_labels.json", source / "_data")
    config = source / "_config.yml"
    config.write_text(json.dumps({"title": "Status fixture", "baseurl": "/eezCPLibrary",
                                  "github": {"repository_url": "https://example.invalid/test", "owner_name":"test",
                                             "repository_name":"test"}}))
    run(str(jekyll), "build", "--source", str(source), "--destination", str(destination),
        "--config", str(config), cwd=repo, env=env)
    def parse(path):
        parser = Badges()
        parser.feed(path.read_text())
        return parser
    assert parse(destination / "index.html").cards == expected
    for path, state in expected.items():
        assert parse(destination / (path + ".html")).details == [state], (path, state)
    print("Real Jekyll catalog and 7 detail badges match production map.")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jekyll", type=Path)
    ap.add_argument("--templates", type=Path, default=Path(__file__).resolve().parents[1] / "static")
    args = ap.parse_args()
    script = Path(__file__).resolve().with_name("build_status.py")
    with tempfile.TemporaryDirectory() as tmp:
        repo = Path(tmp) / "repo"
        repo.mkdir()
        def put(path, data):
            dst = repo / path
            dst.parent.mkdir(parents=True, exist_ok=True)
            dst.write_text(data, encoding="utf-8")

        url = "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ITP1_1_A"
        case = ".verify-helper/cache/" + hashlib.md5(url.encode()).hexdigest() + "/test/sample."
        put(case + "in", "2 3\n")
        put(case + "out", "5\n")
        put(".gitignore", ".verify-helper/cache/\n.verify-helper/markdown/\n")
        put(".verify-helper/config.toml", '[[languages.cpp.environments]]\nCXX="g++"\nCXXFLAGS=["-std=c++17"]\n')
        put("daily/all.hpp", "#pragma once\ninline int add(int a,int b){return a+b;}\n")
        put("daily/partial.hpp", "#pragma once\n")
        put("daily/none.hpp", "#pragma once\n")
        for name, includes, expr, ignore in [
            ("pass", ["all", "partial"], "add(a,b)", False),
            ("wrong", ["all"], "add(a,b)+1", False),
            ("missing", ["partial"], "a+b", True),
            ("stale", [], "a+b", True),
        ]:
            put(f"verify/{name}.test.cpp", f'#define PROBLEM "{url}"\n' + ("#define IGNORE\n" if ignore else "") +
                ''.join(f'#include "../daily/{i}.hpp"\n' for i in includes) +
                '#include <cstdio>\nint main(){int a,b;std::scanf("%d%d",&a,&b);std::printf("%d\\n",' + expr + ');}\n')

        # The real publish hook consumes the repo's templates/data, not a
        # stale gh-pages index. Provide empty authored catalog tables here.
        for name in ("problems", "fps_search"):
            put(f".verify-helper/docs/static/_data/{name}.json", "{}")
        put(".verify-helper/docs/static/_data/verification_labels.json",
            (args.templates / "_data/verification_labels.json").read_text())

        run("git", "init", "-q", cwd=repo)
        run("git", "add", ".", cwd=repo)
        run("git", "-c", "user.name=Fixture", "-c", "user.email=fixture@example.invalid", "commit", "-qm", "fixture", cwd=repo)
        run("git", "update-ref", "refs/remotes/origin/gh-pages", "HEAD", cwd=repo)
        local = Path(tmp) / "local.json"
        local.write_text(json.dumps({"verify/stale.test.cpp": "stale", "verify/wrong.test.cpp": "verified"}))
        # No real CI checkout/remotes/secrets. The cache contains the only testcase and
        # upstream does not submit; the synthetic wrong answer must still exit nonzero.
        env = {k: v for k, v in os.environ.items() if not k.startswith(("GITHUB", "GH_", "YUKICODER", "DROPBOX"))}
        env["HOME"] = str(Path(tmp))
        env["EEZ_VERIFY_EVIDENCE_DIR"] = str(Path(tmp) / "evidence")
        env["XDG_CACHE_HOME"] = str(Path(tmp) / "cache")
        cache = Path(env["XDG_CACHE_HOME"]) / "online-judge-tools/pypi.json"
        cache.parent.mkdir(parents=True)
        # oj test otherwise performs an unrelated PyPI version check. The offline fixture
        # uses the actual installed versions; this cache is not used for test verdicts.
        cache.write_text(json.dumps({pkg: {"version": version(pkg), "time": int(time.time())}
                                     for pkg in ("online-judge-tools", "online-judge-api-client")}))
        # A deliberately wrong synthetic answer must not create a misleading ::error
        # annotation in the otherwise successful PR check.
        cmd = subprocess.run([sys.executable, str(script), "publish", "--local", str(local)], cwd=repo,
                             env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        log = "\n".join("    " + line for line in cmd.stdout.splitlines())
        assert cmd.returncode == 1 and "[FAILURE] WA" in cmd.stdout and "1 tests failed" in cmd.stdout, log
        expected = {"verify/pass.test.cpp": "verified", "verify/wrong.test.cpp": "failed",
                    "verify/missing.test.cpp": "unverified", "verify/stale.test.cpp": "stale",
                    "daily/all.hpp": "failed", "daily/partial.hpp": "partial", "daily/none.hpp": "untested"}
        datafile = repo / ".verify-helper/markdown/_data/verify_status.json"
        statuses = json.loads(datafile.read_bytes())
        assert statuses == expected, statuses
        compact = json.loads((datafile.parents[1] / "assets/catalog-index.json").read_bytes())
        rich = json.loads((datafile.parents[1] / "assets/catalog-guides.json").read_bytes())
        assert {row[0]: row[3] for row in compact["cards"]} == expected
        assert compact["rev"] == rich["rev"] and compact["operations"] == []
        evidence = Path(env["EEZ_VERIFY_EVIDENCE_DIR"])
        assert json.loads((evidence / "verify_status.json").read_bytes()) == expected
        assert (evidence / "verify_ci.json").read_bytes() == (datafile.parent / "verify_ci.json").read_bytes()
        assert json.loads((evidence / "source.json").read_bytes())["tree"] is not None
        if args.jekyll:
            check_site(args.jekyll, args.templates, repo / ".verify-helper/markdown", Path(tmp) / "site",
                       expected, repo, env)
        # The PR-preview CLI must give exactly the deployed state on identical inputs.
        run(sys.executable, str(script), "preview", "--preview", ".verify-helper/markdown", "--local", str(local),
            cwd=repo, env=env)
        assert json.loads(datafile.read_bytes()) == expected
        # A changed tracked dependency no longer inherits a native positive or a failing outcome.
        put("daily/all.hpp", "// changed\n")
        local.write_text("{}")
        run(sys.executable, str(script), "preview", "--preview", ".verify-helper/markdown", "--local", str(local),
            cwd=repo, env=env)
        after = json.loads(datafile.read_bytes())
        assert after["verify/pass.test.cpp"] == after["verify/wrong.test.cpp"] == "stale", after
        assert "daily/all.hpp" not in after, after
        print("Synthetic publish/preview: actual pass, observed wrong answer (exit 1), unrun, stale,"
              " partial and no tests, dependency invalidation: OK")


if __name__ == "__main__":
    main()

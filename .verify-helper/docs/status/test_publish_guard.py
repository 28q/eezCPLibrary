"""Exercise source/marker ordering and actual local Git push conflicts."""
import contextlib
import io
import json
import subprocess
import tempfile
from pathlib import Path

from publish_guard import MainPublicationGuard, TIMESTAMPS
from build_status import source_tree


def git(repo, *args):
    return subprocess.check_output(["git", *args], cwd=repo, stderr=subprocess.STDOUT,
                                   text=True).strip()


def prepare(repo):
    git(repo, "config", "user.name", "Fixture")
    git(repo, "config", "user.email", "fixture@example.invalid")


def commit(repo, name, data):
    path = repo / name
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(data)
    git(repo, "add", name)
    git(repo, "commit", "-m", f"fixture {name}")
    return git(repo, "rev-parse", "HEAD")


def main():
    with tempfile.TemporaryDirectory() as directory:
        base = Path(directory)
        remote = base / "origin.git"
        maint = base / "maint"
        worker = base / "worker"
        git(base, "init", "--bare", "--initial-branch=main", str(remote))
        git(base, "clone", str(remote), str(maint))
        prepare(maint)
        source = commit(maint, "daily.hpp", "int answer = 1;\n")
        git(maint, "push", "origin", "HEAD")
        git(base, "clone", str(remote), str(worker))
        prepare(worker)
        guard = MainPublicationGuard(worker, source)
        writes = []

        def mark():
            writes.append("mark")
            commit(worker, TIMESTAMPS, '{"a":1}\n')
            git(worker, "push", "origin", "HEAD")

        guard.write_timestamps(mark)
        assert writes == ["mark"]
        marker = git(worker, "rev-parse", "HEAD")
        guard.write_pages(lambda **kw: writes.append(kw["dst"]), dst="pages")
        assert writes == ["mark", "pages"], "a native marker commit is not changed source"

        # An old event's code is still identical when only marker JSON changed.
        git(worker, "reset", "--hard", source)
        old = MainPublicationGuard(worker, source)
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            old.write_timestamps(lambda: writes.append("unexpected old marker"))
            old.write_pages(lambda: writes.append("same source pages"))
        assert writes[-1] == "same source pages"
        assert marker in output.getvalue() and source in output.getvalue()

        git(maint, "pull", "--ff-only", "origin", "main")
        newer = commit(maint, "daily.hpp", "int answer = 2;\n")
        git(maint, "push", "origin", "HEAD")
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            old.write_timestamps(lambda: writes.append("unexpected stale marker"))
            old.write_pages(lambda: writes.append("unexpected stale pages"))
        assert "current main " + newer in output.getvalue()
        assert "Test outcomes are unchanged" in output.getvalue()
        assert writes == ["mark", "pages", "same source pages"]

        # A real concurrent main update between the preflight and push is benign
        # for obsolete timestamp publication, but a genuine failure is not.
        git(worker, "fetch", "origin", "main")
        git(worker, "reset", "--hard", "FETCH_HEAD")
        current = MainPublicationGuard(worker, newer)

        def bad_push():
            raise subprocess.CalledProcessError(1, ["git", "push", "origin", "HEAD"])

        try:
            current.write_timestamps(bad_push)
        except subprocess.CalledProcessError:
            pass
        else:
            raise AssertionError("unrelated push failure swallowed")

        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            def racing_push():
                commit(worker, TIMESTAMPS, '{"a":2}\n')
                commit(maint, "daily.hpp", "int answer = 3;\n")
                git(maint, "push", "origin", "HEAD")
                git(worker, "push", "origin", "HEAD")
            current.write_timestamps(racing_push)
            current.write_pages(lambda: writes.append("unexpected race pages"))
        assert "raced a newer commit" in output.getvalue()
        assert "GitHub Pages publication withheld" in output.getvalue()
        assert writes == ["mark", "pages", "same source pages"]
        assert git(maint, "rev-parse", "HEAD") == git(worker, "rev-parse", "FETCH_HEAD")

        # Exact-current pages write failures must retain their original error.
        git(worker, "reset", "--hard", "FETCH_HEAD")
        exact = MainPublicationGuard(worker, git(worker, "rev-parse", "HEAD"))
        try:
            exact.write_pages(bad_push)
        except subprocess.CalledProcessError:
            pass
        else:
            raise AssertionError("Pages write failure swallowed")
        # Monotonic intermediate publication. The source message must name an
        # actual main ancestor and its code digest must match the published CI ledger.
        pg = base / "pages"
        git(maint, "worktree", "add", "--detach", str(pg), source)
        git(pg, "switch", "--orphan", "gh-pages")

        def publish_source(revision, message=None, mismatch=False):
            blobs = {}
            for row in subprocess.check_output(["git", "ls-tree", "-r", "-z", revision], cwd=maint).split(b"\0"):
                if row:
                    info, path = row.split(b"\t", 1)
                    _, kind, sha = info.split()
                    if kind == b"blob":
                        blobs[path.decode()] = sha.decode()
            data = {"schema": 1, "tree": "bad digest" if mismatch else source_tree(blobs)}
            path = pg / "_data/verify_ci.json"
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(json.dumps(data))
            git(pg, "add", "_data/verify_ci.json")
            git(pg, "commit", "--allow-empty", "-m",
                message or "[auto-verifier] docs commit " + revision)
            git(pg, "push", "origin", "HEAD:gh-pages")

        latest = git(maint, "rev-parse", "HEAD")
        publish_source(source)
        git(worker, "reset", "--hard", newer)
        middle = MainPublicationGuard(worker, newer)
        intermediate = []
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            middle.write_pages(lambda: intermediate.append(newer))
        assert intermediate == [newer]
        assert "Advancing GitHub Pages from " + source in output.getvalue()
        assert "current main " + latest in output.getvalue()
        try:
            middle.write_pages(bad_push)
        except subprocess.CalledProcessError:
            pass
        else:
            raise AssertionError("intermediate push failure swallowed")

        publish_source(newer)
        # Equal-source stale replay is not an advance.
        middle.write_pages(lambda: intermediate.append("duplicate"))
        publish_source(latest)
        middle.write_pages(lambda: intermediate.append("rollback"))
        publish_source(source, message="manual rewrite without verified provenance")
        middle.write_pages(lambda: intermediate.append("unknown provenance"))
        publish_source(source, mismatch=True)
        middle.write_pages(lambda: intermediate.append("mismatched ledger"))
        # Even with a valid prior ledger, a detached non-main branch cannot
        # be published as an intermediate main version.
        publish_source(source)
        git(worker, "reset", "--hard", source)
        side = commit(worker, "daily.hpp", "int side_branch = 4;\n")
        off_main = MainPublicationGuard(worker, side)
        off_main.write_pages(lambda: intermediate.append("non-main source"))
        assert intermediate == [newer]
        print("Monotonic intermediate fixtures: advance, equal source, rollback, "
              "unknown metadata, ledger mismatch, non-main source, write failure: OK")
    print("Publication guard fixtures: current, marker-only, stale, real Git race, genuine errors: OK")


if __name__ == "__main__":
    main()

"""Exercise source/marker ordering and actual local Git push conflicts."""
import contextlib
import io
import subprocess
import tempfile
from pathlib import Path

from publish_guard import MainPublicationGuard, TIMESTAMPS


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
    print("Publication guard fixtures: current, marker-only, stale, real Git race, genuine errors: OK")


if __name__ == "__main__":
    main()

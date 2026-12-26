"""Protect the two output writes of the pinned verification helper.

A verification always runs on its checked-out revision and computes its ordinary
status. Only the publication of superseded results is withheld. No force push,
test skipping, success coercion, or rewriting of another run's ledger.
"""
import os
import subprocess
from pathlib import Path

TIMESTAMPS = ".verify-helper/timestamps.remote.json"


class MainPublicationGuard:
    def __init__(self, repo: Path, source: str):
        self.repo = repo
        self.source = source
        if self.head() != source:
            raise RuntimeError("Verification checkout differs from the workflow source SHA")

    def git(self, *args):
        return subprocess.check_output(["git", *args], cwd=self.repo, text=True).strip()

    def head(self):
        return self.git("rev-parse", "HEAD")

    def latest_main(self):
        # FETCH_HEAD is local to this runner. Do not change the checked out tree.
        subprocess.run(["git", "fetch", "--no-tags", "origin", "refs/heads/main"],
                       cwd=self.repo, check=True)
        return self.git("rev-parse", "FETCH_HEAD")

    def code_is_current(self, latest):
        # Native marker bookkeeping is not a code/doc change. This also allows
        # re-running the newest source push after its timestamp-only commit.
        result = subprocess.run(["git", "diff", "--quiet", self.source, latest, "--",
                                 ".", f":(exclude){TIMESTAMPS}"], cwd=self.repo)
        if result.returncode not in (0, 1):
            result.check_returncode()
        return result.returncode == 0

    def is_ancestor(self, old, new):
        result = subprocess.run(["git", "merge-base", "--is-ancestor", old, new], cwd=self.repo)
        if result.returncode not in (0, 1):
            result.check_returncode()
        return result.returncode == 0

    def log_superseded(self, what, latest):
        # Deliberately distinguish a skipped write from a test verdict.
        print(f"[publication] {what} withheld: verified {self.source}; "
              f"current main {latest}. Test outcomes are unchanged. "
              "Re-run the newest main-source verify workflow to publish the current source.",
              flush=True)

    def write_timestamps(self, write):
        before, checkout = self.latest_main(), self.head()
        if before != checkout:
            self.log_superseded("main timestamp write", before)
            return
        try:
            write()
        except subprocess.CalledProcessError as exc:
            # A user merge can race the marker push despite serialized verify
            # jobs. Only classify a failed git push as superseded when a later
            # main descendant actually appeared. Never retry/force-push, nor
            # swallow an unrelated Git/permissions failure.
            if not isinstance(exc.cmd, (list, tuple)) or list(exc.cmd[:2]) != ["git", "push"]:
                raise
            latest = self.latest_main()
            if latest == before or not self.is_ancestor(before, latest):
                raise
            self.log_superseded("main timestamp push raced a newer commit", latest)

    def write_pages(self, write, **kwargs):
        latest = self.latest_main()
        if not self.code_is_current(latest):
            self.log_superseded("GitHub Pages publication", latest)
            return
        # The workflow-level concurrency group serializes this write against
        # all other verification runs. Actual write failures still propagate.
        write(**kwargs)


def active_guard():
    if ("GITHUB_ACTION" in os.environ and "GITHUB_TOKEN" in os.environ
            and os.environ.get("GITHUB_REF") == "refs/heads/main"
            and os.environ.get("GITHUB_EVENT_NAME") == "push"):
        return MainPublicationGuard(Path.cwd(), os.environ["GITHUB_SHA"])
    return None

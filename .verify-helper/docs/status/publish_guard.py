"""Protect the two output writes of the pinned verification helper.

A verification always runs on its checked-out revision and computes its ordinary
status. Only the publication of superseded results is withheld. No force push,
test skipping, success coercion, or rewriting of another run's ledger.
"""
import json
import os
import re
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

    def published_source(self):
        # The pinned helper always records GITHUB_SHA in this exact message.
        # Also require the previously published CI evidence to match that
        # source's tracked code/config blob digest. Unknown/malformed metadata
        # or an unavailable ref must not authorize a stale/intermediate write.
        ref = "refs/eez-publication/gh-pages"
        try:
            subprocess.run(["git", "fetch", "--no-tags", "--no-write-fetch-head", "origin",
                            f"refs/heads/gh-pages:{ref}"], cwd=self.repo,
                           check=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            message = self.git("show", "-s", "--format=%B", ref)
            match = re.fullmatch(r"\[auto-verifier\] docs commit ([0-9a-f]{40})", message)
            if match is None:
                return None
            source = match.group(1)
            if self.git("cat-file", "-t", source) != "commit":
                return None
            ledger = json.loads(self.git("show", f"{ref}:_data/verify_ci.json"))
            blobs = {}
            for row in subprocess.check_output(
                    ["git", "ls-tree", "-r", "-z", source], cwd=self.repo).split(b"\0"):
                if row:
                    info, path = row.split(b"\t", 1)
                    _, kind, sha = info.split()
                    if kind == b"blob":
                        blobs[os.fsdecode(path)] = sha.decode("ascii")
            from build_status import source_tree
            code = source_tree(blobs)
            if code is None or ledger.get("schema") != 1 or ledger.get("tree") != code:
                return None
            return source
        except (subprocess.CalledProcessError, ValueError, TypeError, AttributeError):
            # Fail closed for intermediate publishing. Exact-current publishing
            # retains the existing path and ordinary push-error behavior.
            return None

    def write_pages(self, write, **kwargs):
        latest = self.latest_main()
        if not self.code_is_current(latest):
            prior = self.published_source()
            if (prior is None or prior == self.source
                    or not self.is_ancestor(prior, self.source)
                    or not self.is_ancestor(self.source, latest)):
                self.log_superseded("GitHub Pages publication", latest)
                if prior is None:
                    print("[publication] Intermediate publication requires verified prior source provenance.", flush=True)
                return
            print(f"[publication] Advancing GitHub Pages from {prior} to verified "
                  f"intermediate main ancestor {self.source}; current main {latest}. "
                  "Test outcomes are unchanged.", flush=True)
        # The workflow-level concurrency group serializes this write against
        # all other verification runs. Actual write failures still propagate.
        write(**kwargs)


def active_guard():
    if ("GITHUB_ACTION" in os.environ and "GITHUB_TOKEN" in os.environ
            and os.environ.get("GITHUB_REF") == "refs/heads/main"
            and os.environ.get("GITHUB_EVENT_NAME") == "push"):
        return MainPublicationGuard(Path.cwd(), os.environ["GITHUB_SHA"])
    return None

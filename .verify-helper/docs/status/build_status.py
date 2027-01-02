"""Make Pages badges from positive evidence and observed CI outcomes (never helper WA icons)."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess

DATA = Path("_data")
LEDGER = DATA / "verify_ci.json"
STATUS = DATA / "verify_status.json"
FLAGS = ".verify-helper/config.toml"


def dump(value):
    return (json.dumps(value, ensure_ascii=False, sort_keys=True, separators=(",", ":")) + "\n").encode()


def index_blobs():
    # No solver runs or sources are read here. Discard dirty/unmerged entries rather than
    # presenting a git blob as evidence of uncommitted working-tree contents.
    blobs = {}
    for row in subprocess.check_output(["git", "ls-files", "--stage", "-z"]).split(b"\0"):
        if row:
            info, path = row.split(b"\t", 1)
            _, blob, stage = info.split()
            if stage == b"0":
                blobs[os.fsdecode(path)] = blob.decode("ascii")
    for path in subprocess.check_output(["git", "diff-files", "--name-only", "-z"]).split(b"\0"):
        if path:
            blobs.pop(os.fsdecode(path), None)
    return blobs


def digest(paths, blobs):
    paths = sorted(set(paths))
    if not paths or any(p not in blobs for p in paths):
        return None
    return hashlib.sha256(dump([[p, blobs[p]] for p in paths])).hexdigest()


def aggregate(states):
    if not states:
        return "untested"
    if "failed" in states:
        return "failed"
    if all(s == "verified" for s in states):
        return "verified"
    if "verified" in states:
        return "partial"
    return "stale" if "stale" in states else "unverified"


def graph_from_stats(stats):
    return {
        "drivers": {str(s.path): {"deps": sorted(set(map(str, s.depends_on)) | {str(s.path), FLAGS}),
                                   "accepted": s.verification_status.value == "TEST_ACCEPTED"}
                    for s in stats if s.is_verification_file},
        "libraries": {str(s.path): sorted(set(map(str, s.verified_with)))
                      for s in stats if not s.is_verification_file},
    }


def make_snapshot(graph, blobs, observed, prior):
    # The upstream helper saves positives, not failures. Preserve an observed failure
    # across skipped runs for this exact source and dependency set until an actual rerun.
    records = {}
    for path, info in graph["drivers"].items():
        deps = info["deps"]
        current = digest(deps, blobs)
        old = prior.get("drivers", {}).get(path, {})
        state = observed.get(path)
        if not state and old.get("state") in ("verified", "failed", "stale"):
            # Explicit content provenance is stronger than a cached timestamp, including when
            # multiple revisions share a commit time. A previously stale record stays stale.
            state = old["state"] if current and old.get("digest") == current else "stale"
        if not state and info["accepted"]:
            state = "verified"
        records[path] = {"deps": deps, "digest": current, "state": state or "unverified"}
    return {"schema": 1, "drivers": records, "libraries": graph["libraries"],
            "tree": source_tree(blobs), "names": name_digest(blobs)}


def name_digest(blobs):
    # A newly named header can shadow an older include even when all old blobs match.
    # Only PR previews use a previous graph; releases always have fresh compiler edges.
    return hashlib.sha256(dump(sorted(blobs))).hexdigest()


def source_tree(blobs):
    # A preview uses the last deployed dependency graph. Changed includes or new tests
    # may alter library-to-driver associations; don't claim clean coverage from that graph.
    return digest((p for p in blobs if p.endswith((".cpp", ".cc", ".cxx", ".hpp", ".h", ".ipp", ".inc"))
                   or p == FLAGS), blobs)


def display(snapshot, local, blobs, observed=None):
    if set(local.values()) - {"verified", "stale"}:
        raise ValueError("unexpected local evidence state")
    states = dict(local)
    same_names = snapshot.get("names") == name_digest(blobs)
    for path, record in snapshot.get("drivers", {}).items():
        current = digest(record["deps"], blobs)
        state = record["state"]
        if not same_names or not current or record["digest"] != current:
            state = "stale" if state in ("verified", "failed", "stale") else "unverified"
        if state in ("failed", "verified") or path not in states:
            states[path] = state
    # A result just observed by this invocation needs no inference from historical digests.
    states.update(observed or {})
    fresh_graph = same_names and snapshot.get("tree") is not None and snapshot["tree"] == source_tree(blobs)
    for path, drivers in snapshot.get("libraries", {}).items():
        if fresh_graph:
            states[path] = aggregate([states.get(d, "unverified") for d in drivers])
    return states


def read_snapshot(path=None):
    if path is None:
        # checkout fetch-depth: 0 fetches gh-pages alongside main. A missing file is
        # expected on initial deployment; don't swallow an invalid existing ledger.
        ref = "refs/remotes/origin/gh-pages"
        subprocess.run(["git", "rev-parse", "--verify", "--quiet", ref], check=True,
                       stdout=subprocess.DEVNULL)
        name = f"{ref}:{LEDGER.as_posix()}"
        if not subprocess.check_output(["git", "ls-tree", "--name-only", ref, str(LEDGER)]).strip():
            return {}
        value = json.loads(subprocess.check_output(["git", "show", name]))
    elif path.is_file():
        value = json.loads(path.read_bytes())
    else:
        return {}
    if value.get("schema") != 1:
        raise ValueError("unsupported Pages CI evidence format")
    return value


def local_evidence(path):
    if path is not None:
        return json.loads(path.read_bytes())  # synthetic fixture override
    from verified_evidence import no_duplicate_keys, render
    with Path("verification/local-library-checker.json").open(encoding="utf-8") as f:
        states = render(json.load(f, object_pairs_hook=no_duplicate_keys), Path("."))
    print(f"Official local evidence: {sum(v == 'verified' for v in states.values())} current, "
          f"{sum(v == 'stale' for v in states.values())} stale.", flush=True)
    return states


def run_helper(local_path, arguments, prior):
    # 5.6.0's 'all' renders *and pushes* docs before returning or raising for test
    # failures. Observe its existing runner and add two files to its generated output
    # at render time. Nothing is re-run, and its test time limit, marker contents,
    # and exit code remain untouched. The publication guard only withholds a stale write.
    import onlinejudge_verify.main as cli
    import onlinejudge_verify.verify as runner
    import onlinejudge_verify.documentation.build as build
    from publish_guard import active_guard

    observed = {}
    original_check, original_render = runner.verify_file, build.render_pages
    guard = active_guard()
    original_timestamp = cli.push_timestamp_to_branch
    original_pages = cli.push_documents_to_gh_pages

    def check(path, **kwargs):
        result = original_check(path, **kwargs)
        if result is not None:
            key = Path(path).resolve().relative_to(Path.cwd()).as_posix()
            observed[key] = "verified" if result else "failed"
        return result

    def render(**kwargs):
        pages = original_render(**kwargs)
        blobs = index_blobs()
        snapshot = make_snapshot(graph_from_stats(kwargs["source_code_stats"]), blobs, observed, prior)
        out = kwargs["site_render_config"].destination_dir
        from page_audit import audit_generated_markdown
        audit_generated_markdown((path.relative_to(out).as_posix(), content)
                                 for path, content in pages.items() if path.suffix == ".md")
        pages[out / LEDGER] = dump(snapshot)
        statuses = display(snapshot, local_evidence(local_path), blobs, observed)
        pages[out / STATUS] = dump(statuses)
        from catalog_index import make as make_catalog
        catalog = make_catalog(pages[out / "index.md"], Path(".verify-helper/docs/static/_data"), statuses)
        pages.update({out / name: raw for name, raw in catalog.items()})
        # Keep exact evidence out of the checkout (upstream switches to
        # gh-pages when it publishes). A superseded run is still observable.
        evidence = os.environ.get("EEZ_VERIFY_EVIDENCE_DIR")
        if evidence:
            directory = Path(evidence)
            directory.mkdir(parents=True, exist_ok=True)
            (directory / LEDGER.name).write_bytes(pages[out / LEDGER])
            (directory / STATUS.name).write_bytes(pages[out / STATUS])
            (directory / "source.json").write_bytes(dump({
                "source": guard.source if guard else None, "tree": snapshot["tree"]}))
        return pages

    runner.verify_file, build.render_pages = check, render
    if guard:
        cli.push_timestamp_to_branch = lambda: guard.write_timestamps(original_timestamp)
        cli.push_documents_to_gh_pages = lambda **kwargs: guard.write_pages(original_pages, **kwargs)
    try:
        cli.main(arguments)
    finally:
        runner.verify_file, build.render_pages = original_check, original_render
        cli.push_timestamp_to_branch = original_timestamp
        cli.push_documents_to_gh_pages = original_pages


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("operation", choices=("publish", "preview"))
    p.add_argument("--local", type=Path, help="synthetic fixture status map (default: validate repository manifest)")
    p.add_argument("--preview", type=Path, default=Path("preview"))
    args = p.parse_args()
    if args.operation == "publish":
        run_helper(args.local, ["all"], read_snapshot())
    else:
        status = args.preview / STATUS
        status.parent.mkdir(exist_ok=True)
        status.write_bytes(dump(display(read_snapshot(args.preview / LEDGER), local_evidence(args.local), index_blobs())))


if __name__ == "__main__":
    main()

"""Cross-check the evidence's full case inventory against immutable official Git objects."""
import argparse
import hashlib
import json
import subprocess
import tomllib
from pathlib import Path

from verified_evidence import hex_digest, no_duplicate_keys, relative, require


def audit(manifest, fixtures):
    rev = manifest["fixture_revision"]
    require(hex_digest(rev, 40), "fixture revision")

    def get(path):
        file = str(relative(path))
        return subprocess.check_output(["git", "-C", str(fixtures), "cat-file", "blob",
                                        f"{rev}:{file}"])

    for problem, entry in manifest["problems"].items():
        d = relative(entry["directory"])
        require(d.name == problem and len(d.parts) == 2, "official problem directory")
        config = tomllib.loads(get(d.as_posix() + "/info.toml").decode())
        hashes = json.loads(get(d.as_posix() + "/hash.json"), object_pairs_hook=no_duplicate_keys)
        names = [f"{Path(group['name']).stem}_{i:02d}"
                 for group in config["tests"] for i in range(group["number"])]
        require(len(names) == len(set(names)) == entry["cases"] > 0, "official case names/count")
        data = bytearray()
        for name in names:
            a, b = hashes[name + ".in"], hashes[name + ".out"]
            require(hex_digest(a, 64) and hex_digest(b, 64), "official SHA-256")
            data.extend(f"{name}\0{a}\0{b}\n".encode("utf-8"))
        require(hashlib.sha256(data).hexdigest() == entry["case_set_sha256"],
                "official suite fingerprint for " + problem)


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--manifest", required=True, type=Path)
    ap.add_argument("--fixtures", required=True, type=Path)
    args = ap.parse_args()
    with args.manifest.open(encoding="utf-8") as data:
        manifest = json.load(data, object_pairs_hook=no_duplicate_keys)
    audit(manifest, args.fixtures)
    print(f"Official case inventories match for {len(manifest['problems'])} problems.")

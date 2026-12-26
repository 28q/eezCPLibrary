"""Determine range-edit test batches affected by one PR; no external dependencies."""
import json
from pathlib import Path
import re
import subprocess
import sys

root=Path(__file__).resolve().parents[2]
manifest_dir=root/".verify-helper/docs/static/_data/sequence_operations"
common={"tests/sequence_transforms/range2_select.py","tests/sequence_transforms/range2_examples.py",".github/workflows/range2-01.yml","tests/sequence_transforms/range2_selection_test.py"}
def dependencies(header):
    pending=[header];seen=set()
    while pending:
        cur=pending.pop()
        if cur in seen:continue
        seen.add(cur)
        for dep in re.findall(r'^#\s*include\s*"([^"]+)"',(root/cur).read_text(),re.M):
            target=((root/cur).parent/dep).resolve()
            if not target.is_file():target=(root/dep).resolve()
            if target.is_file() and target.is_relative_to(root):
                pending.append(str(target.relative_to(root)))
    return seen

force=len(sys.argv)<2 or sys.argv[1]=="all"
if not force:
    diff=subprocess.check_output(["git","diff","--name-only","-z",sys.argv[1],"HEAD"],cwd=root)
    changed=set(diff.decode().split("\0"))
    # A removed or renamed shared include is no longer discoverable from the
    # new checkout. Be conservative instead of silently skipping a batch.
    deleted=subprocess.check_output(["git","diff","--no-renames","--diff-filter=D","--name-only","-z",sys.argv[1],"HEAD"],cwd=root)
    force=bool(changed & common) or any(p.startswith(("daily/","docs/algorithm/","tests/sequence_transforms/range2",".verify-helper/docs/static/_data/sequence_operations/range2_")) for p in deleted.decode().split("\0"))
section=".verify-helper/docs/static/_data/sequence_operation_sections/range.json"
moved=set()
if not force and section in changed:
    def locations(groups):return {id:(g["id"],g["label"]) for g in groups for id in g["ids"]}
    old=subprocess.run(["git","show",sys.argv[1]+":"+section],cwd=root,capture_output=True,text=True)
    if old.returncode:force=True
    else:
        before=locations(json.loads(old.stdout));after=locations(json.loads((root/section).read_text()))
        moved={i for i in before.keys()|after.keys() if before.get(i)!=after.get(i)}
selected=[]
for manifest in sorted(manifest_dir.glob("range2_[0-9][0-9].json")):
    batch=manifest.stem[-2:]
    if force:
        selected.append(batch);continue
    match={str(manifest.relative_to(root))}
    operations=json.loads(manifest.read_text())
    for row in operations:
        header=row["path"]
        match.update(dependencies(header))
        match.add("docs/algorithm/"+Path(header).stem+".md")
    if any(row.get("id") in moved for row in operations) or changed & match or any(p.startswith("tests/sequence_transforms/range2_"+batch) for p in changed):selected.append(batch)
print(json.dumps(selected))

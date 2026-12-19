// node .verify-helper/docs/tests/ds/test.cjs [--bench]
const fs = require("node:fs"), path = require("node:path"), cp = require("node:child_process");
const assert = require("node:assert/strict");
const dir = process.env.DS_SITE || path.resolve(__dirname,"../../static/ds");
const ds = require(path.join(dir,"engine.js"));
for (const mod of ["fixed","trees","wavelet","blocks"]) require(path.join(dir,mod+".js"));
const header = process.env.DS_SITE ? require(path.join(dir,"wm-source.js")) :
  fs.readFileSync(path.resolve(__dirname,"../../../../fast/data-structure/DynamicWaveletMatrix.hpp"),"utf8");
const all = ds.ops.map(x=>x[0]);
const cases = [
  ["bit","add sum"],["bit","add set sum get"],["diff","apply get"],["diff","apply get set sum add"],
  ["prefix","get sum"],["sparse","get sum max min"],["sparse","get max"],
  ["array","get set add"],["segment","get sum set add min max"],["segment","add min"],
  ["lazy","assign get set add"],["lazy","apply min max get"],["lazy","assign apply sum get set add max min"],
  ["treap","insert erase get"],["treap","reverse rotate set add get"],["treap","insert erase reverse sum"],
  ["treap","insert erase rotate reverse get set add assign apply sum min max"],
  ["wavelet","kth freq"],["wavelet","get sum min max kth count less freq prev next","i64"],
  ["dynamic","insert erase set kth freq","u20"],["dynamic","insert erase set add get sum min max kth count less freq prev next"],
  ["dynamic","set add get sum kth less next","i64"],["dynamic","erase count","u30"],
  ["blocks","reverse insert get kth"],["blocks","apply get sum less freq"],
  ["blocks","assign set kth get"],["blocks",all.join(" ")],["array",all.join(" ")]
];
assert.equal(ds.generate([]),null);
assert.throws(()=>ds.generate(["sum"],{name:"Bad;"}));
const bench = process.argv.includes("--bench");
const work = fs.mkdtempSync(path.join(require("node:os").tmpdir(),"eez-ds-"));
const exe = path.join(work,process.platform==="win32"?"check.exe":"check");
const driver = fs.readFileSync(path.join(__dirname,bench?"bench.cpp":"check.cpp"),"utf8");
const chosen = bench ? [0,15,17,19,20,26] : cases.map((_,i)=>i);
let calls="", source="";
for (const i of chosen) {
  const [id,list,domain="i32"] = cases[i], name="Case"+i;
  const q=ds.generate(list.split(" "),{name,domain,header,small:i===27});
  assert.equal(q.id,id);
  assert(!/undefined|#\{/.test(q.code));
  source+=q.code+"\n";
  calls+=`std::cerr << "${i} ${id} ${domain} "; run<${name}>(${domain.startsWith("u")},${domain==="i64"});\n`;
}
fs.writeFileSync(path.join(work,"check.cpp"), source+driver+"\nint main(){\n"+calls+"}\n");
try {
  cp.execFileSync(process.env.CXX || "g++",["-std=c++20",...(bench?["-O3","-march=native","-DNDEBUG"]:["-O1"]), "check.cpp","-o",exe],{cwd:work,stdio:"inherit"});
  cp.execFileSync(exe,[],{cwd:work,stdio:"inherit"});
} finally {
  fs.rmSync(work,{recursive:true,force:true});
}

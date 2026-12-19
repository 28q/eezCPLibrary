'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const inner='\\sum_{k=0}^{n-1}\\left\\lfloor\\frac{3k+2}{m}\\right\\rfloor';
const style='\\displaystyle';
const rows=[[0n,1n],[1n,3n],[6n,5n],[58n,3n],[81n,11n],[10n**12n,7n]];
const opts={mode:'queries',variables:'n m',queries:rows.map(x=>x.join(' ')).join('\n')};
const expected=rows.map(([n,m])=>{
 const q=n/m,r=n%m;let period=0n,tail=0n;
 for(let k=0n;k<m;k++){const c=(3n*k+2n)/m;period+=c;if(k<r)tail+=c;}
 return String(3n*m*q*(q-1n)/2n+q*period+3n*q*r+tail);
});
const strips=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const normal=Q.run(inner,opts);
assert.deepEqual(normal.values.map(x=>String(x.value)),expected);
let checked=rows.length;
for(const [open,close] of [['',''],['\\(','\\)'],['\\[','\\]'],['$$','$$'],['$','$']]){
 for(const ws of ['', '\n\t　']){
  const raw=ws+open+ws+style+ws+inner+ws+close+ws;
  const stripped=raw.replace(style,'');
  const ast=E.parse(raw,null);assert.deepEqual(ast,E.parse(stripped,null));checked++;
  const run=Q.run(raw,opts);
  assert.equal(run.source,raw);assert.deepEqual(run.ast,normal.ast);
  assert.deepEqual(run.values.map(v=>String(v.value)),expected);
  assert.deepEqual(run.choices.map(o=>o.id),normal.choices.map(o=>o.id));checked+=3+rows.length;
  for(const id of ['auto','floor-sum','project-signed-affine-floor-sum']){
   assert.equal(strips(D.queries(run,id,'queries',true,'styled_floor').code),
    strips(D.queries(normal,id,'queries',true,'styled_floor').code));checked++;
  }
 }
}
for(const [raw,part,pattern] of [
 ['x+\\displaystyle 1','\\displaystyle',/先頭/],
 ['\\(n+\\displaystyle 0\\)','\\displaystyle',/先頭/],
 ['\\sum_{k=0}^{n}{\\displaystyle k}','\\displaystyle',/先頭/],
 ['{\\displaystyle n}','\\displaystyle',/先頭/],
 ['\\[\\displaystyle \\displaystyle n\\]','\\displaystyle',/1回だけ/],
 ['\\,\\displaystyle n','\\displaystyle',/先頭/],
 ['\\displaystyle','',/数式を入力/],
 ['\\(\\displaystyle \\)','\\)',/数式を入力/],
 ['\\displaystyle \\textstyle n','\\textstyle',/未対応/],
 ['\\displaystylesum_{k=0}^{n}{k}','\\displaystylesum',/未対応/],
 ['\\displaystyle \\begin{aligned}n\\end{aligned}','\\begin',/未対応/],
 ['\\[\\displaystyle \\sum_{k=0}^{n}{ｘ}\\]','ｘ',/未定義の変数/],
]){
 const at=part?raw.lastIndexOf(part):raw.length;
 assert.throws(()=>E.parse(raw),e=>e instanceof SyntaxError&&e.position===at&&pattern.test(e.message)&&Diag.locate(raw,e).token===part,raw);
 checked++;
}
console.log('PASS '+checked+' top-level TeX displaystyle AST/offset checks, floor-sum 10^12 parity and identical C++ body; no recompile.');

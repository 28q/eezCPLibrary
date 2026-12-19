'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const cap=10n**12n;
const box='sum(sum(sum(1,z,max(-e,s-y-x),min(f,t-(x+y))),y,-c,d),x,-a,b)';
const low='\\max\\left\\{-e,s-y-x\\right\\}',high='\\min\\left\\{f,t-(x+y)\\right\\}';
const natural='\\[\\displaystyle \\sum_{-a\\leqslant x\\leqslant b}\\quad\\sum_{-c\\leqslant y\\leqslant d}\\quad\\sum_{'+low+'\\leqslant z\\leqslant'+high+'} 1\\]';
const rev='Σ_{b⩾x⩾-a}　Σ_{d⩾y⩾-c} Σ_{'+high+'⩾z⩾'+low+'}{1}';
const all=[natural,rev,natural.replaceAll('\\leqslant','⩽'),'Σ_{x∈{-a,…,b}}{Σ_{y∈{-c,…,d}}{Σ_{'+low+'≤z≤'+high+'}{1}}}'];
const rows=[[1,2,0,3,1,2,1,4],[0,0,0,0,0,0,0,0]];
for(let j=0;j<33;j++)rows.push(Array.from({length:8},(_,i)=>(j*(5*i+3)+i*i)%(i<6?9:15)));
let checked=0;
function brute([a,b,c,d,e,f,s,t],weighted=false){
 let k=0n;
 for(let x=-a;x<=b;x++)for(let y=-c;y<=d;y++)for(let z=-e;z<=f;z++){
  const v=x+y+z, w=(weighted?2*x:x)+y+z;
  if(s<=w&&v<=t)k++;
 }
 return String(k);
}
const expected=rows.map(row=>brute(row));
rows.push([cap,cap,cap,cap,cap,cap,0,0]);
expected.push(String(3n*cap*cap+3n*cap+1n));
const opts={mode:'queries',variables:'a b c d e f s t',queries:rows.map(r=>r.join(' ')).join('\n')};
const ref=Q.run(box,opts),clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const body=x=>clean(D.queries(x,'auto','queries',true,'box_audit').code);
for(const text of all){
 const out=Q.run(text,opts);
 assert.deepEqual(out.ast,ref.ast);
 assert.equal(out.choices[0].id,'heterogeneous-box-total');
 assert.ok(out.choices[0].proven);
 assert.deepEqual(out.values.map(v=>String(v.value)),expected);
 assert.equal(body(out),body(ref));checked+=4+rows.length;
}
const weighted=natural.replace('s-y-x','s-y-2*x'),w=Q.run(weighted,opts);
assert.ok(!w.choices.some(x=>x.id==='heterogeneous-box-total'));
assert.equal(String(w.values[0].value),brute(rows[0],true));
assert.equal(w.values.at(-1).value,null);checked+=3;
const clip=(tail,comma=false)=>'\\sum_{-a\\leqslant x\\leqslant b}\\sum_{-c\\leqslant y\\leqslant d}\\sum_{'+(comma?'-e\\leqslant z\\leqslant f, ':'\\substack{-e\\leqslant z\\leqslant f\\\\ ')+tail+(comma?'':'}')+'}1';
for(const [text,span,hint,start] of [
 [clip('s\\leqslant x+y+z\\leqslant t'),'\\leqslant',/固定合同条件.*min \/ max/,'s\\leqslant'],
 [clip('s⩽x+y+z⩽t'),'⩽',/固定合同条件.*min \/ max/],
 [clip('s+1≤x+y+z≤t',true),'+',/固定合同条件.*min \/ max/],
 [clip('z<3'),'<',/固定合同条件/],
 [clip('y\\equiv 0\\pmod{3}'),'y',/同じ添字/,'y\\equiv'],
 [clip('z\\equiv 0\\pmod{６５}'),'６５',/1〜64/],
 [natural.replace('\\left\\{','\\bigl\\{'),'\\bigl',/区切り/],
 [natural.replace('z\\leqslant'+high,'z\\geqslant'+high),'\\geqslant',/同じ向き/],
]){
 const pos=start?text.indexOf(start)+start.indexOf(span):text.indexOf(span);
 assert.throws(()=>E.parse(text,null),e=>e instanceof SyntaxError&&e.position===pos&&hint.test(e.message)&&Diag.locate(text,e).token===span,text);checked++;
}
for(const [formula,count] of [
 [clip('z\\equiv 1\\pmod{2}'),null],
 ['\\sum_{\\substack{0\\leqslant z\\leqslant n\\\\ z\\equiv 0\\mod 3}}{1}',4],
]){
 const ast=E.parse(formula,null);assert.equal(ast.type,'call');checked++;
 if(count!==null){assert.equal(String(E.evaluate(ast,10)),String(count));checked++;}
}
console.log('PASS '+checked+' nested TeX/slanted box audits, independent small and 10^12 counts, clearer raw-position unsupported-condition diagnostic, unchanged C++ body.');

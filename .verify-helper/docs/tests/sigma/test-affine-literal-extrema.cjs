'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const dir=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const Q=require(path.join(dir,'queries.js')),D=require(path.join(dir,'code-output.js')),E=require(path.join(dir,'engine.js')),Diag=require(path.join(dir,'sigma-diagnostics.js'));
const wrap=s=>'\\[\n\\displaystyle '+s+'\n\\]';
const sum=(top,lo='0',hi='n-1',d='m',ceil=false)=>{
 const kind=ceil?'ceil':'floor';
 return wrap('\\sum_{k\\in\\{'+lo+',\\dots,'+hi+'\\}}\\left\\l'+kind+'\\frac{'+top+'}{'+d+'}\\right\\r'+kind);
};
const cap=10n**12n,opt={mode:'queries',variables:'n m',queries:'0 1\n6 5\n1000000000000 7'};
const sourceClean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const code=(out,id)=>sourceClean(D.queries(out,id,'queries',true,'floor_literal_extrema').code);
const reference=Q.run(sum('3k+2'),opt);
let checked=0;
function periodic(n,m,a,b,ceiling=false){
 const q=n/m,r=n%m;let full=0n,tail=0n;
 for(let k=0n;k<m;k++){
  const x=(a*k+b+(ceiling?m-1n:0n))/m;
  full+=x;if(k<r)tail+=x;
 }
 return a*m*q*(q-1n)/2n+q*full+a*q*r+tail;
}
const expected=[[0n,1n],[6n,5n],[cap,7n]].map(([n,m])=>String(periodic(n,m,3n,2n)));
assert.deepEqual(reference.values.map(x=>String(x.value)),expected);checked+=expected.length;
for(const expr of [
 '\\max\\{3,2\\}k+2','3k+\\min\\{2,4\\}',
 '\\max\\{3,2\\}k+\\min\\{2,4\\}',
 '\\max\\{3,-2\\}k+\\max\\{-4,2\\}',
]){
 const raw=sum(expr),r=Q.run(raw,opt);
 assert.equal(r.source,raw);assert.match(E.format(r.ast),/m(?:ax|in)\(/);
 assert.deepEqual(r.choices.map(x=>x.id),reference.choices.map(x=>x.id));
 assert.deepEqual(r.values.map(x=>String(x.value)),expected);
 for(const id of ['auto','floor-sum','project-signed-affine-floor-sum'])
  assert.equal(code(r,id),code(reference,id));
 checked+=6+expected.length;
}
const signedOpts={mode:'queries',queries:'0\n8\n1000000000000'};
const signedBase=Q.run(sum('-5k-2','-2','n','-7',true),signedOpts);
const signedRaw=Q.run(sum('\\min\\{-3,-5\\}k+\\max\\{-2,-7\\}',
 '\\min\\{-2,0\\}','n','\\min\\{-7,-5\\}',true),signedOpts);
assert.ok(signedRaw.choices.some(x=>x.id==='signed-affine-floor-sum'));
assert.deepEqual(signedRaw.values.map(x=>String(x.value)),[0n,8n,cap].map(n=>String(periodic(n+1n,7n,5n,2n,true)-1n)));
assert.deepEqual(signedRaw.values,signedBase.values);
assert.equal(code(signedRaw,'signed-affine-floor-sum'),code(signedBase,'signed-affine-floor-sum'));checked+=6;
for(const wrong of [
 '\\max\\{3,n\\}k+2', '\\max\\{k,3\\}k+2',
 '\\max\\{3,1/2\\}k+2',
 '\\max\\{3,1.5\\}k+2',
 '\\min\\{3,1000000000001\\}k+2',
 '\\max\\{\\min\\{3,4\\},2\\}k+2',
 '\\max\\{3,2\\}k^2+2',
]){
 const v=Q.run(sum(wrong),opt);
 assert.ok(!v.choices.some(p=>p.id.includes('signed-affine-floor-sum')),wrong);
 assert.match(E.format(v.ast),/m(?:ax|in)\(/,wrong);
 checked+=2;
}
// The pre-existing symbolic rewrite may independently prove 1+2=3.
const folded=Q.run(sum(String.raw`\max\{1+2,2\}k+2`),opt);
assert.ok(!folded.choices.some(p=>p.id==='signed-affine-floor-sum'||p.id==='project-signed-affine-floor-sum'));
assert.match(E.format(folded.ast),/max\(\(1\+2\),2\)/);
assert.ok(folded.choices.filter(p=>p.id.includes('signed-affine-floor-sum')).every(p=>p.id.startsWith('rewrite-')));
checked+=3;
for(const [raw,token,hint,at] of [
 ['\\sum_{k\\in\\{0,2,\\ldots,n\\}}{k}','2',/連続する整数範囲/,',2'],
 ['\\sum_{k\\in\\left\\{0,\\dots,n\\}}{k}','\\}',/必要/],
 ['\\sum_{k\\in\\{0,\\ldots,n\\}}{\\max\\{k,3,4\\}}','\\max',/引数は 2 個/],
 ['\\sum_{k\\in\\{0,\\ldots,n\\}}{\\left\\lfloor\\frac{k+1}{2}\\right\\rceil}', '\\rceil',/床括弧/],
 ['\\sum_{k\\in\\{0,\\ldots,n\\}}{\\begin{cases}k\\end{cases}}','\\begin',/未対応/],
]){
 const source=wrap(raw),pos=at?source.indexOf(at)+1:source.indexOf(token);
 assert.throws(()=>E.parse(source),e=>e instanceof SyntaxError&&e.position===pos&&hint.test(e.message)&&Diag.locate(source,e).token===token,source);checked++;
}
console.log('PASS '+checked+' local integer-extrema affine recognition, signed/rational guard tests and identical optimized C++ bodies; no recompile.');

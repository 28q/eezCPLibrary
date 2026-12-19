'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const d=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(d,'engine.js')),Q=require(path.join(d,'queries.js')),D=require(path.join(d,'code-output.js')),Diag=require(path.join(d,'sigma-diagnostics.js'));
const forms=[['{','…','}'],['\\{','\\ldots','\\}'],['\\{','\\dots','\\}'],['\\left\\{','\\ldots','\\right\\}']];
let checked=0;
for(const [open,sep,close] of forms)for(const agg of ['sum','prod']){
 for(const bounds of [['a','b'],['-4','n+2'],['max(-2,a)','min(9,b)']]){
  const [lo,hi]=bounds,formula='\\'+agg+'_{k\\in'+open+lo+','+sep+','+hi+close+'}{k+8}';
  const standard='\\'+agg+'_{k='+lo+'}^{'+hi+'}{k+8}';
  const ast=E.parse(formula,null);assert.deepEqual(ast,E.parse(standard,null));checked++;
  for(let j=0;j<33;j++){
   const a=j*7%17-8,b=j*13%17-8,n=j%12;
   const [l,h]=lo==='a'?[a,b]:lo==='-4'?[-4,n+2]:[Math.max(-2,a),Math.min(9,b)];
   let want=agg==='sum'?0n:1n;
   for(let k=l;k<=h;k++)want=agg==='sum'?want+BigInt(k+8):want*BigInt(k+8);
   const env={a:E.q(a),b:E.q(b),n:E.q(n)};
   assert.equal(String(E.evaluate(ast,0,{steps:0},env)),String(want));checked++;
  }
 }
}
for(const [raw,plain] of [
 ['Σ_{k∈{0,…,n},k≡2 (mod 5)}{k^2}','Σ_{0≤k≤n,k≡2 (mod 5)}{k^2}'],
 ['\\sum_{\\substack{k\\in\\{-4,\\dots,n\\}\\\\ k\\equiv 1\\mod 4}}{k^2}','\\sum_{\\substack{-4\\leq k\\leq n\\\\ k\\equiv 1\\mod 4}}{k^2}'],
]){
 // Query binding proves that integer-domain inequalities can drop rounding;
 // the consecutive-sequence notation has exact integer endpoints already.
 assert.deepEqual(Q.bind(raw,{},true),Q.bind(plain,{},true));checked++;
}
const floor='\\left\\lfloor\\frac{3k+2}{m}\\right\\rfloor',std='\\sum_{k=0}^{n-1}'+floor;
const rows=[[0n,1n],[1n,3n],[6n,5n],[58n,3n],[81n,11n],[10n**12n,7n]],opts={mode:'queries',variables:'n m',queries:rows.map(row=>row.join(' ')).join('\n')};
const expected=rows.map(([n,m])=>{
 const q=n/m,r=n%m;let cycle=0n,tail=0n;
 for(let k=0n;k<m;k++){const c=(3n*k+2n)/m;cycle+=c;if(k<r)tail+=c;}
 return String(3n*m*q*(q-1n)/2n+q*cycle+3n*q*r+tail);
});
const reference=Q.run(std,opts),clean=s=>s.replace(/^[ \t]*\/\/ Expression: [^\n]*\n/gm,'');
const code=(value,id)=>clean(D.queries(value,id,'queries',true,'floor_set').code);
for(const [left,dots,right] of forms){
 const formula='\\[\\sum_{k\\in'+left+'0,'+dots+',n-1'+right+'}'+floor+'\\]';
 const out=Q.run(formula,opts);
 assert.deepEqual(out.ast,reference.ast);
 assert.deepEqual(out.values.map(v=>String(v.value)),expected);
 assert.deepEqual(out.choices.map(v=>v.id),reference.choices.map(v=>v.id));
 for(const id of ['auto','floor-sum','project-signed-affine-floor-sum'])assert.equal(code(out,id),code(reference,id));
 checked+=5+rows.length;
}
const fixed={mode:'queries',parameters:'a=1/2',queries:'4'};
const intOnly=Q.run('Σ_{k∈{a,…,n}}{k}',fixed),rounded=Q.run('Σ_{k∈[a,n]}{k}',fixed);
assert.match(intOnly.values[0].error,/整数/);assert.equal(String(rounded.values[0].value),'10');checked+=2;
for(const [text,token,hint] of [
 ['Σ_{k∈{0,n}}{k}','n',/連続する整数範囲/],
 ['Σ_{k∈{0,2,…,n}}{k}','2',/連続する整数範囲/],
 ['Σ_{k∈{0,…,n,2}}{k}',',2',/必要/],
 ['Σ_{k∈{0,…n}}{k}','n',/必要/],
 ['Σ_{k∈{0,……,n}}{k}','…,n',/必要/],
 ['\\sum_{k\\in\\left\\{0,\\dots,n\\}}{k}','\\}',/必要/],
 ['\\sum_{k\\in\\{0,\\dots,n\\right\\}}{k}','\\right',/必要/],
 ['sum(k,k∈{0,…,n})','∈',/必要/],
 ['k∈{0,…,n}','∈',/余分/],
 ['1+\\ldots','\\ldots',/必要/],
]){
 const at=text.indexOf(token),span=token===',2'?',':token==='…,n'?'…':token;
 assert.throws(()=>E.parse(text,null),e=>e instanceof SyntaxError&&e.position===at&&hint.test(e.message)&&Diag.locate(text,e).token===span,text);checked++;
}
console.log('PASS '+checked+' integer ellipsis range aliases, strict grammar and offsets, exact floor-sum at 10^12 and unchanged generated C++; no recompile.');

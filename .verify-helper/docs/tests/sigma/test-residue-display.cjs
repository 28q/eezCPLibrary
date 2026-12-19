'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'sigma-math-display.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const E=require(path.join(base,'engine.js')),V=require(path.join(base,'sigma-math-display.js'));
const ev=(ast,a,b)=>String(E.evaluate(ast,0,{steps:0},{a:E.q(a),b:E.q(b)}));
const mod=(x,m)=>(x%m+m)%m;
const collect=(a,b,s,m,r)=>{
 const out=[];
 for(let x=a;s>0n?x<b:x>b;x+=s)if(mod(x,m)===r)out.push(x);
 return out;
};
let checks=0;
function roundtrip(source,oracle,conditions){
 const ast=E.parse(source,null),before=E.format(ast),projected=V.project(ast),display=V.label(projected);
 assert.equal(E.format(ast),before,'math display must not mutate the original AST');
 assert.doesNotMatch(display,/_sigma_residue|_sigma_range_/);
 assert.equal((display.match(/ if .*?==/g)||[]).length,conditions,display);
 const reparsed=E.parse(display,null);
 assert.deepEqual(E.freeVariables(reparsed),E.freeVariables(ast));
 for(let a=-8n;a<=8n;a++)for(let b=-8n;b<=8n;b++){
  const answer=String(oracle(a,b));
  assert.equal(ev(ast,a,b),answer);
  assert.equal(ev(reparsed,a,b),answer,display);
  checks++;
 }
}
for(const s of [1n,-1n]){
 roundtrip('sum(k^2+3*k for k in range(a,b,'+s+') if k%5==2)',
  (a,b)=>collect(a,b,s,5n,2n).reduce((acc,k)=>acc+k*k+3n*k,0n),1);
 roundtrip('prod([k+7 for k in range(a,b,'+s+') if k%3==1])',
  (a,b)=>collect(a,b,s,3n,1n).reduce((acc,k)=>acc*(k+7n),1n),1);
}
roundtrip('sum(k^2 for k in range(a,b) if k%3==1 for k in range(k+3,k-4,-1) if k%4==2)',
 (a,b)=>collect(a,b,1n,3n,1n).reduce((acc,k)=>acc+collect(k+3n,k-4n,-1n,4n,2n).reduce((sum,j)=>sum+j*j,0n),0n),2);
roundtrip('sum(sum(j*i for j in range(i-3,i+4) if j%3==2) for i in range(a,b,2))',
 (a,b)=>collect(a,b,2n,1n,0n).reduce((acc,i)=>acc+collect(i-3n,i+4n,1n,3n,2n).reduce((sum,j)=>sum+j*i,0n),0n),1);
roundtrip('prod(1/0 for k in range(a,a) if k%2==1)',()=>1n,1);

for(const source of [
 'sum((2+5*_sigma_range_0)^2,_sigma_range_0,_sigma_residue_first(a,5,2),_sigma_residue_last(b,5,3))',
 'sum((2+5*_sigma_range_0)^2,_sigma_range_0,_sigma_residue_first(a,5,2),_sigma_residue_last(b,3,2))',
 'sum(_sigma_range_0^2,_sigma_range_0,_sigma_residue_first(a,5,2),_sigma_residue_last(b,5,2))'
]){
 const ast=E.parse(source,null),projection=V.project(ast),display=V.label(projection);
 assert(!projection.displayResidue);
 assert.match(display,/residueFirst\(a,5,2\)/);
 assert.match(display,/residueLast\(b,[35],[23]\)/);
 assert.doesNotMatch(display,/_sigma_| if /);
}
console.log('sigma residue view '+checks+' exact signed/nested/empty roundtrips and conservative helper fallback');

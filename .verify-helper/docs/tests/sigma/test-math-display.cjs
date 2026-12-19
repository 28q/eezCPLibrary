'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=fs.existsSync(path.join(__dirname,'sigma-math-display.js'))?__dirname:path.join(__dirname,'../../static/sigma');
const E=require(path.join(base,'engine.js')),View=require(path.join(base,'sigma-math-display.js'));
const evaluate=(ast,values)=>String(E.evaluate(ast,0,{steps:0},Object.fromEntries(Object.entries(values).map(([key,v])=>[key,E.q(v)]))));
let checked=0;
function roundtrip(source,fixtures,match){
 const ast=E.parse(source,null),canonical=E.format(ast),printed=View.label(View.project(ast)),back=E.parse(printed,null);
 assert.equal(E.format(ast),canonical,'display did not mutate AST');
 assert.match(printed,match);
 assert(!printed.includes('_sigma_stride_')&&!printed.includes('_sigma_clip_'));
 assert.deepEqual(E.freeVariables(back),E.freeVariables(ast));
 for(const row of fixtures){assert.equal(evaluate(ast,row),evaluate(back,row),source+' displayed as '+printed);checked++;}
 return printed;
}
const rows=Array.from({length:100},(_,i)=>({n:i%10-2,m:Math.floor(i/10)-2,i:4,j:3,_sigma_range_0:1}));
roundtrip('sum(k^2 for k in range(n,m,-2))',rows,/range\(n,m,-2\)/);
roundtrip('prod([(k-2)^2 for k in range(n,m,-3)])',rows,/range\(n,m,-3\)/);
const nested=roundtrip('sum(sum(j*i for j in range(i+2,i-3,-2)) for i in range(2,n+1,2))',rows,/range\(\([a-z]+\+2\),\([a-z]+-3\),-2\)/);
assert.equal(evaluate(E.parse(nested,null),{n:6}),'168');
roundtrip('sum(i^2+j for i in range(_sigma_range_0,n,2) for i in range(i+4,i-3,-3))',rows,/range\(_sigma_range_0,n,2\)/);
roundtrip('sum(sum(j*i,j,i-1,i+3) for i in range(0,n,3))',rows,/range\(0,n,3\)/);
roundtrip('sum(k*k for k in range(n,m) if 2<=k<=6)',rows,/sum\(.*max\(.*min\(/);
roundtrip('sum(k^2 for k in range(n,m,-2) if 2<=k<=6)',rows,/range\(n,m,-2\) if 2<=[a-z]+<=6/);
const filtered=roundtrip('sum(sum(j*i for j in range(i+4,i-3,-2) if 1<=j<=7) for i in range(0,n,3) if 1<=i<=7)',rows,/for .* range.* if /);
assert.equal((filtered.match(/ if /g)||[]).length,2);
const privateButNotAProgression=E.parse('sum(_sigma_range_0^2,_sigma_range_0,0,_sigma_stride_last(n,m,-2))',null);
const safeFallback=View.label(View.project(privateButNotAProgression));
assert.match(safeFallback,/rangeLast\(n,m,\(-2\)\)/);
assert.doesNotMatch(safeFallback,/_sigma_/);
assert.doesNotMatch(safeFallback,/ for /);
const constant=x=>({type:'num',value:x});
const power=(left,right)=>({type:'bin',op:'^',left,right});
const squared=[
 E.parse('(-n)^2',null),power(constant(E.q(-2)),constant(E.q(2))),
 power(constant(new E.Q(3,2)),constant(E.q(2))),
 {type:'bin',op:'/',left:constant(E.q(1)),right:constant(new E.Q(3,2))}
];
for(const ast of squared){
 const rendered=View.label(View.project(ast));
 assert.equal(evaluate(E.parse(rendered,null),{n:3}),evaluate(ast,{n:3}),rendered);
 checked++;
}
console.log('sigma math display '+checked+' meaning-preserving roundtrips; scope, clipped/descending ranges, safe fallback');

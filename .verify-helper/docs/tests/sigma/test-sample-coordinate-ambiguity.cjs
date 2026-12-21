'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const load=name=>require(path.resolve(process.argv[2]||__dirname,name));
const E=load('engine.js'),N=load('sigma-samples-nd.js'),S=load('samples.js'),C=load('code-output.js'),D=load('sigma-data.js');
const range=(n,l=0)=>Array.from({length:n},(_,i)=>l+i),rational=(x,y)=>new E.Q(BigInt(2*x+y+1),7n);
const run=(pts,f,maxDegree=2,maxUnknowns=96)=>N.analyze(pts.map(p=>[...p,f(...p)].join(',')).join('\n'),
 {sampleDimensions:pts[0].length,maxDegree,maxUnknowns});
const keys=r=>r.search.holdoutRows.map(i=>r.samplePoints[i].coords.join(','));
const permute=(pts,seed)=>{
 const ans=pts.slice();
 for(let i=ans.length-1;i>0;--i){seed=(Math.imul(seed,1664525)+1013904223)>>>0;const j=seed%(i+1);[ans[i],ans[j]]=[ans[j],ans[i]];}
 return ans;
};
// Small ragged inputs can certify an alias from all coordinates, even
// when there are not enough training values to fit a rival at that degree.
const constant=new E.Q(13n,17n);
const shortCases=[
 {names:['row','col'],pts:[[-2,-3],[-1,-1],[1,3],[3,7]],alias:([x,y])=>y-2*x-1,degree:1,basis:3},
 {names:['layer','row','col'],pts:[[7,0,0],[7,0,1],[7,1,0],[7,2,2]],alias:([x])=>x-7,degree:1,basis:4},
 {names:['row','col'],pts:range(6,-2).map(x=>[x,x*x+1]),alias:([x,y])=>y-x*x-1,degree:2,basis:6},
];
const shortAnalyze=(names,pts,fn,maxDegree=2,maxUnknowns=96)=>N.analyze(
 ['"'+names.join('","')+'","value"',...pts.map(p=>[...p,fn(...p)].join(','))].join('\n'),
 {sampleDimensions:names.length,maxDegree,maxUnknowns});
const cross=range(21,-10).flatMap(i=>i===0?[[0,0]]:[[i,0],[0,i]]);
const alternative=(x,y)=>rational(x,y).add(x*y);
function ambiguous(r){
 assert.equal(r.search.reason,'coordinate-ambiguous');assert.equal(r.search.holdoutMode,'point');
 assert.equal(r.candidate,null);assert.equal(r.simple,null);assert.equal(r.polynomialTerms,null);assert.deepEqual(r.predictions,[]);
 assert.match(r.sampleNotice,/設定した次数上限の範囲.*異なる候補.*C\+\+ は生成しません.*一部の候補/);assert.match(r.structure.reason,/検算に使っていません/);
 assert.ok(!D.guideSamples(r).showChecks);assert.match(D.guideSamples(r).notes.join(''),/未入力の座標/);
 assert.throws(()=>C.sampleND(r,false,'bad_fit'),/検算を通った/);
 const witness=r.search.coordinateAmbiguity.coords;assert.ok(witness.every(x=>Number.isSafeInteger(x)&&Math.abs(x)<=1000000));
 assert.ok(!r.samplePoints.some(p=>p.coords.every((x,i)=>x===witness[i])));
 return witness;
}
for(const {names,pts,alias,degree,basis} of shortCases){
 const original=shortAnalyze(names,pts,()=>constant);
 const witness=ambiguous(original),held=keys(original);
 assert.deepEqual(original.variables,names);
 assert.equal(original.grid.complete,false);
 assert.ok(original.search.train<basis && basis<=pts.length);
 assert.equal(original.search.holdoutStatus,'not-run');
 assert.equal(original.search.coordinateAmbiguity.maxCandidateDegree,degree);
 assert.ok(pts.every(p=>alias(p)===0));assert.notEqual(alias(witness),0);
 for(let seed=1;seed<=4;seed++){
  const order=permute(pts,seed);
  const altered=shortAnalyze(names,order,(...p)=>held.includes(p.join(','))?'123456789/17':constant);
  assert.deepEqual(ambiguous(altered),witness);
  assert.deepEqual(keys(altered),held);assert.equal(altered.search.holdoutStatus,'not-run');
 }
 // A rival outside the configured model spaces must not suppress a valid fit.
 for(const constrained of [shortAnalyze(names,pts,()=>constant,degree-1),
                            shortAnalyze(names,pts,()=>constant,degree,basis-1)]){
  assert.equal(constrained.search.reason,'holdout-match');assert.equal(constrained.candidate.degree,0);
  assert.equal(String(N.evaluateCandidate(constrained,pts[0])),String(constant));
 }
}
for(const {names,pts} of [
 {names:['row','col'],pts:[[-1,0],[0,0],[0,1],[1,2]]},
 {names:['layer','row','col'],pts:[[-4,-1,7],[-3,-1,7],[-4,0,7],[-4,-1,8]]},
]){
 const full=shortAnalyze(names,pts,()=>constant);
 assert.equal(full.grid.complete,false);assert.equal(full.search.holdoutStatus,'matched');
 assert.match(C.sampleND(full,false,'affine_rank_control').code,/NOT MATHEMATICALLY PROVEN/);
 const held=keys(full);
 const altered=shortAnalyze(names,pts,(...p)=>held.includes(p.join(','))?constant.add(1):constant);
 assert.equal(altered.search.holdoutStatus,'mismatch');assert.deepEqual(keys(altered),held);
 assert.equal(altered.candidate,null);assert.equal(altered.search.coordinateAmbiguity,undefined);
}
const baseline=run(cross,rational),testKeys=keys(baseline),w=ambiguous(baseline);
assert.equal(baseline.search.coordinateAmbiguity.maxCandidateDegree,2);
assert.ok(cross.every(p=>rational(...p).eq(alternative(...p))));
assert.ok(!rational(...w).eq(alternative(...w)));
assert.equal(w.length,2);
for(let i=1;i<=10;++i){
 const order=permute(cross,i),r=run(order,rational);
 assert.deepEqual(ambiguous(r),w);assert.deepEqual(keys(r),testKeys);
 assert.deepEqual(r.samplePoints.map(p=>p.coords),order); // Keep displayed/exported row order.
 const bad=run(order,(x,y)=>testKeys.includes(x+','+y)?rational(x,y).add(13):rational(x,y));
 assert.deepEqual(ambiguous(bad),w);assert.deepEqual(keys(bad),testKeys);assert.equal(bad.search.attempts,r.search.attempts);
}
for(const r of [run(cross,rational,1),run(cross,rational,2,3)]){
 assert.equal(r.candidate?.kind,'polynomial');assert.equal(r.candidate.degree,1);
 assert.equal(r.search.reason,'holdout-match');assert.equal(r.search.coordinateAmbiguity,undefined);
}
const resolvedSet=cross.concat([w]), full=run(resolvedSet,alternative);
assert.equal(full.search.reason,'holdout-match');assert.equal(full.candidate?.degree,2);assert.equal(full.candidate.proven,false);
assert.equal(full.search.coordinateAmbiguity,undefined);assert.match(C.sampleND(full,false,'resolved').code,/NOT MATHEMATICALLY PROVEN/);
for(const p of [[-7,3],[0,4],[3,-1],[7,11]])assert.equal(String(N.evaluateCandidate(full,p)),String(alternative(...p)));
assert.deepEqual(keys(run(permute(resolvedSet,99),alternative)),keys(full));
const parabola=range(25,-12).map(x=>[x,x*x+1]);
const p=ambiguous(run(parabola,rational));assert.notEqual(p[1],p[0]*p[0]+1);
const stacked=cross.flatMap(p=>[-1,0,2].map(z=>p.concat([z])));
const t=ambiguous(run(stacked,(x,y,z)=>rational(x,y).add(3*z)));
assert.notEqual(t[0]*t[1],0);assert.equal(t.length,3);
const square=range(5,-2).flatMap(x=>range(5,-2).map(y=>[x,y]));
const dense=run(square,alternative);assert.equal(dense.grid.complete,true);assert.equal(dense.search.reason,'holdout-match');
const scalar=range(48).map(n=>[n,n*n+(n%2)*(n+7)]);
const sample1D=xs=>S.analyze(xs.map(row=>row.join(',')).join('\n'),{maxDegree:2});
const a=sample1D(scalar);
assert.equal(a.fast.kind,'quasipolynomial');
for(let seed=1;seed<=10;seed++)assert.deepEqual(sample1D(permute(scalar,seed)),a);
console.log('PASS scattered ND exact coordinate ambiguity: quadratic certificates, untouched values, permutation-invariant splits and witness, wider-rank/full-grid/1D controls');

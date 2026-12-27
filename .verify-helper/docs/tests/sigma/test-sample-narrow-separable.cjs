'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),N=require('./sigma-samples-nd.js'),V=require('./sigma-sample-eval.js'),C=require('./code-output.js');
const p=998244353n,inv17=(16n*p+1n)/17n;
const X=[-3,-2,-1],Y=[-2,-1,0,1,2,3,4],cart=(xs,ys)=>xs.flatMap(x=>ys.map(y=>[x,y]));
const pair=cart(X,Y),f=(x,y,den=17n)=>new E.Q((BigInt(x)+4n)*(1n+BigInt(y)**4n),den);
const simpler=(x,y)=>new E.Q((BigInt(x)+4n)*(1n+BigInt(y)**2n),17n);
const run=(names,rows,fun,options={})=>N.analyze(
 ['"'+names.join('","')+'","value"',...rows.map(v=>[...v,String(fun(v))].join(','))].join('\r\n'),
 {sampleDimensions:names.length,maxDegree:4,...options});
const held=r=>r.search.holdoutRows.map(i=>r.samplePoints[i].coords.join(','));
const exactMod=(x,y)=>{const v=f(x,y);return ((v.a%p+p)%p*(v.b===1n?1n:inv17))%p;};
const min=-(1n<<63n),max=(1n<<63n)-1n,outside=[[-501n,111n],[0n,0n],[-4n,503n],[min,max],[max,min]];
const outputs=[];
for(const axis of [null,0,1,2]){
 function insert(p,x=73){return axis===null?p:[...p.slice(0,axis),x,...p.slice(axis)];}
 const axes=p=>axis===null?p:p.filter((_,i)=>i!==axis),names=insert(['row','col'],'layer');
 const points=pair.map(v=>insert(v)),value=v=>f(...axes(v));
 const normal=run(names,points,value),changedOrder=run(names,points.slice().reverse(),value);
 A.equal(normal.grid.complete,true);A.equal(normal.search.holdoutMode,'point');
 A.equal(normal.search.train,16);A.equal(normal.search.holdout,5);A.equal(normal.search.holdoutStatus,'matched');
 A.equal(normal.candidate?.kind,'separable');A.deepEqual(normal.candidate.degrees,insert([1,4],0));
 A.equal(normal.candidate.proven,false);A.deepEqual(normal.fixedAxes,axis===null?[]:[{axis,value:73}]);
 A.match(normal.sampleNotice,/推定に使わなかった独立検算点.*未証明/);A.doesNotMatch(normal.sampleNotice,/検算面/);
 A.deepEqual(held(changedOrder),held(normal));A.deepEqual(changedOrder.candidate,normal.candidate);
 const model=V.evaluator(normal);A.ok(model.codeAvailable);
 const inputs=[...pair,...outside];
 for(const xy of inputs){
  const q=insert(xy.map(BigInt),73n),result=model.evaluate(q);
  A.equal(result.exact,String(f(...xy)));A.equal(result.modular,String(exactMod(...xy)));
 }
 const code=C.sampleND(normal,false,'narrow_'+(axis===null?'2d':axis));
 A.match(code.code,/NOT MATHEMATICALLY PROVEN/);A.match(code.code,/Matched 5 held-out input points/);
 outputs.push({code,inputs,insert,axis});
 // A held-out disagreement never causes a different guess or a split change.
 for(const index of [0,2,4]){
  const target=held(normal)[index];
  const perturbed=run(names,points,v=>v.join(',')===target?value(v).add(new E.Q(1n,103n)):value(v));
  A.deepEqual(held(perturbed),held(normal));A.equal(perturbed.search.attempts,normal.search.attempts);
  A.equal(perturbed.search.holdoutStatus,'mismatch');A.equal(perturbed.candidate,null);
  A.throws(()=>C.sampleND(perturbed),/検算を通った/);
 }
 // Dense fits keep priority; in particular a contradictory dense holdout
 // is not a reason to retry with a factorization.
 const dense=run(names,points,v=>simpler(...axes(v)));
 A.equal(dense.candidate.kind,'polynomial');A.equal(dense.search.holdoutStatus,'matched');
 A.deepEqual(held(dense),held(normal));
 const denseReject=run(names,points,v=>v.join(',')===held(dense)[0]?simpler(...axes(v)).add(1):simpler(...axes(v)));
 A.equal(denseReject.search.holdoutStatus,'mismatch');A.equal(denseReject.candidate,null);
 A.equal(denseReject.search.attempts,dense.search.attempts);
 if(axis!==null){
  A.throws(()=>model.evaluate(insert([0n,1n],73n+p)),/固定軸 layer/);
  A.throws(()=>N.evaluateCandidate(normal,insert([0n,1n],72n)),/固定軸 layer/);
 }
}
const controlNames=['row','col'];
const alteredTrain=run(controlNames,pair,([x,y])=>x===-3&&y===-2?f(x,y).add(1):f(x,y));
A.equal(alteredTrain.search.holdoutStatus,'not-run');A.equal(alteredTrain.candidate,null);
const small=run(controlNames,cart(X,Y.slice(0,-1)),v=>f(...v));
A.equal(small.candidate,null);A.equal(small.search.holdoutStatus,'not-run');
const ragged=run(controlNames,pair.slice(1),v=>f(...v));
A.equal(ragged.grid.complete,false);A.equal(ragged.candidate,null);
const exactOnly=run(controlNames,pair,([x,y])=>f(x,y,p));
A.equal(exactOnly.search.holdoutStatus,'matched');A.equal(exactOnly.candidate.kind,'separable');
A.equal(V.evaluator(exactOnly).evaluate([-4n,1n]).modular,'0');A.equal(V.evaluator(exactOnly).codeAvailable,false);
A.throws(()=>C.sampleND(exactOnly),/係数の分母/);
const signed=cart([-8,-3,3],[-20,-7,-3,-1,0,4,17,23]);
const zeros=run(controlNames,signed,([x,y])=>new E.Q((BigInt(x)+8n)*(1n+BigInt(y)**4n),17n));
A.equal(zeros.candidate.kind,'separable');A.equal(zeros.search.holdoutStatus,'matched'); // first row is all zero, not a pivot
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-narrow-separable-'));
 try{
  const lit=x=>String(x)===String(min)?'(-9223372036854775807LL-1LL)':x+'LL';
  const checks=outputs.flatMap(({code,inputs,axis,insert})=>[
   ...inputs.map(xy=>'if(::'+code.symbols.name+'('+insert(xy).map(lit).join(',')+')!='+exactMod(...xy)+')return 1;'),
   ...(axis===null?[]:['try{::'+code.symbols.name+'('+insert([0,0],73n+p).map(lit).join(',')+');return 2;}catch(const std::invalid_argument&){}'])
  ]);
  const src=path.join(dir,'test.cpp'),bin=path.join(dir,'test');
  fs.writeFileSync(src,outputs.map(({code})=>code.code).join('\n')+'\nint main(){\n'+checks.join('\n')+'\n}\n');
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-Wall','-Wextra','-Werror','-pedantic-errors','-O2',src,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(dir,{recursive:true,force:true});}
}
console.log('PASS narrow rectangular/fixed-plane separable: frozen point split before values, one blind test, redundant training arms, dense priority, fixed axes, exact and C++ parity');

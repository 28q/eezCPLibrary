'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const N=require('./sigma-samples-nd.js'),V=require('./sigma-sample-eval.js'),C=require('./code-output.js'),D=require('./sigma-data.js'),E=require('./engine.js');
const span=(lo,hi)=>Array.from({length:hi-lo+1},(_,i)=>lo+i);
const cart=(sets)=>sets.reduce((a,s)=>a.flatMap(p=>s.map(x=>[...p,x])),[[]]);
const named=(names,points,f)=>[names.map(n=>'"'+n+'"').concat('"value"').join(','),
 ...points.map(p=>p.concat(String(f(p))).join(','))].join('\r\n');
const run=(names,points,f,opt={})=>N.analyze(named(names,points,f),{sampleDimensions:names.length,maxDegree:4,...opt});
const q=(y,z)=>new E.Q((1n+BigInt(y)**4n)*(2n+BigInt(z)**4n),7n);
const spanY=span(-3,3),spanZ=span(-2,5),pts2=cart([spanY,spanZ]);
const heldFace=([y,z])=>y===3||z===5;
const standard=run(['row','col'],pts2,([y,z])=>q(y,z),{maxUnknowns:11});
A.equal(standard.candidate.kind,'separable');A.deepEqual(standard.candidate.degrees,[4,4]);A.equal(standard.search.holdout,14);
const outputs=[];
for(const fixedAxis of [0,1,2]){
 const fixed=[7,-1000000,1000000][fixedAxis],place=(p,x=fixed)=>[...p.slice(0,fixedAxis),x,...p.slice(fixedAxis)];
 const active=p=>p.filter((_,i)=>i!==fixedAxis),names=place(['row','col'],'fixed');
 const pts=pts2.map(p=>place(p)).reverse(),value=p=>q(...active(p));
 const r=run(names,pts,value,{maxUnknowns:11});
 A.equal(r.candidate?.kind,'separable',r.sampleNotice);A.equal(r.candidate.proven,false);
 A.deepEqual(r.candidate.degrees,place([4,4],0));
 A.deepEqual(r.candidate.factors[fixedAxis].map(String),['1']);
 A.deepEqual(r.fixedAxes,[{axis:fixedAxis,value:fixed}]);
 A.equal(r.search.holdoutMode,'coordinate-slices');A.equal(r.search.train,42);A.equal(r.search.holdout,14);
 A.equal(r.search.holdoutStatus,'matched');A.equal(r.search.lowRankStatus,'skipped');
 A.match(r.sampleNotice,/変化する軸.*未使用.*未証明/);
 A.match(r.sampleNotice,new RegExp('fixed = '+fixed+'.*外を推定しません'));
 const holdout=r.search.holdoutRows.map(i=>active(r.samplePoints[i].coords));
 A.deepEqual(holdout,standard.search.holdoutRows.map(i=>standard.samplePoints[i].coords));
 A.ok(holdout.every(heldFace));
 const rr=run(names,pts.slice().reverse(),value);
 A.deepEqual(rr.search.holdoutRows.map(i=>active(rr.samplePoints[i].coords)),holdout);
 const model=V.evaluator(r),p=place([-123456789123456789n,123456789123456789n],BigInt(fixed));
 A.equal(String(N.evaluateCandidate(r,p)),String(value(p)));
 A.equal(model.evaluate(p).exact,String(value(p)));
 A.throws(()=>model.evaluate(place([2n,2n],BigInt(fixed)+998244353n)),/固定軸/);
 A.throws(()=>N.evaluateCandidate(r,place([2n,2n],BigInt(fixed)+1n)),/固定軸/);
 for(const at of [[3,0],[0,5],[3,5]]){
  const bad=run(names,pts,p=>active(p).join(',')===at.join(',')?value(p).add(new E.Q(1n,19n)):value(p));
  A.equal(bad.search.holdoutStatus,'mismatch');A.equal(bad.candidate,null);
  A.deepEqual(bad.search.holdoutRows,r.search.holdoutRows);
  A.match(D.guideSamples(bad).notes.join(''),/変化する軸で最大/);
  A.throws(()=>C.sampleND(bad),/検算を通った/);
 }
 const code=C.sampleND(r,false,'plane_'+fixedAxis);
 A.match(code.code,/NOT MATHEMATICALLY PROVEN/);
 A.match(code.code,/Matched 14 held-out input points/);
 A.match(code.code,new RegExp('Fixed sample axes .*fixed = '+fixed));
 outputs.push({code:code.code,name:'plane_'+fixedAxis,fixed,place});
}
const small=run(['fixed','y','z'],cart([[7],span(-2,2),span(-3,3)]),([,y,z])=>y+2*z);
A.equal(small.candidate.kind,'polynomial');A.equal(small.search.holdoutMode,'point');A.equal(small.search.holdoutStatus,'matched');
const incomplete=run(['fixed','y','z'],cart([[7],spanY,spanZ]).slice(1),([,y,z])=>q(y,z));
A.equal(incomplete.grid.complete,false);A.equal(incomplete.search.holdoutMode,'point');
const full=run(['x','y','z'],cart([span(-2,2),span(-2,2),span(-2,2)]),
 ([x,y,z])=>(x*x+2)*(y*y+3)*(z*z+5),{maxDegree:2});
A.equal(full.candidate.kind,'separable');A.deepEqual(full.fixedAxes,[]);
A.equal(full.search.train,64);A.equal(full.search.holdout,61);A.equal(full.search.holdoutStatus,'matched');
A.match(full.sampleNotice,/各軸の未使用の検算面/);
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-fixed-plane-'));
 try{
  const file=path.join(tmp,'t.cpp'),bin=path.join(tmp,'t'),src=outputs.map(x=>x.code).join('\n');
  const M=998244353n,inv7=(6n*M+1n)/7n,tests=[];
  for(const {name,fixed,place} of outputs){
   for(const [y,z] of [[0n,0n],[3n,5n],[-999999n,99999999n],[-123456789123456789n,123456789123456789n]]){
    const v=q(y,z),expected=(v.a%M*(v.b===1n?1n:inv7))%M;
    tests.push(`if(::${name}(${place([y,z]).map(n=>n+'LL').join(',')})!=${expected})return 1;`);
   }
   for(const x of [BigInt(fixed)+1n,BigInt(fixed)+M])
    tests.push(`try{::${name}(${place([0n,0n],x).map(n=>n+'LL').join(',')});return 2;}catch(const std::invalid_argument&){}`);
  }
  fs.writeFileSync(file,src+'\nint main(){\n'+tests.join('\n')+'\n}\n');
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-pedantic-errors','-Wall','-Wextra','-Werror','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS named 3D fixed-plane separable: all axis positions, exact rectangular slices, three adversarial reserved points, fixed signed JS/C++ inputs, unchanged small/dispersed/full paths');

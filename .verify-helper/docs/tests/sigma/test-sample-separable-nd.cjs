'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const N=require(path.join(base,'sigma-samples-nd.js')),E=require(path.join(base,'engine.js')),O=require(path.join(base,'optimize.js')),C=require(path.join(base,'code-output.js'));
const grid=axes=>axes.reduce((pts,ax)=>pts.flatMap(row=>ax.map(x=>[...row,x])),[[]]);
const make=(points,f,names)=>[names.join(',')+',value',...points.map(x=>[...x,f(x.map(BigInt))].join(','))].join('\n');
const exactPower=(coef,x)=>coef.reduce((s,a,k)=>s+a*x**BigInt(k),0n);
const max64=(1n<<63n)-1n,min64=-1n<<63n;
const literal=x=>x===min64?'(-9223372036854775807LL-1)':x+'LL';
const MOD=998244353n;
let cpp='',checks='',exact=0,generated=0;
for(const [axes,coef,num,den,degree,names] of [
 [Array.from({length:2},()=>[-3,-2,-1,0,1,2,3]),[[2n,1n,0n,0n,1n],[5n,1n,0n,0n,1n]],1n,13n,4,['row','col']],
 [Array.from({length:3},()=>[-4,-3,-2,-1,0,1,2,3,4]),[[7n,2n,1n,-1n,0n,2n,1n],[1n,0n,-3n,0n,1n,4n],[11n,0n,0n,2n,-2n,0n,1n]],-11n,17n,6,['one','two','three']],
 [Array.from({length:2},()=>[0,1,2,3,4,5]),[[MOD,1n,1n],[MOD,1n]],1n,1n,4,['x','y']],
 [Array.from({length:3},()=>[-3,-2,-1,0,1,2,3]),[[3n,0n,1n],[1n],[1n,-1n,0n,1n]],3n,11n,4,['a','b','c']],
 [Array.from({length:2},()=>[-1000000,-999999,-17,0,32767,999999,1000000]),[[1n,0n,1n],[3n,0n,-1n,3n]],2n,7n,4,['start','end']],
]){
 const f=x=>new E.Q(coef.reduce((s,p,i)=>s*exactPower(p,x[i]),num),den);
 const pts=grid(axes).reverse(),r=N.analyze(make(pts,f,names),{sampleDimensions:axes.length,maxDegree:degree});
 assert.equal(r.candidate?.kind,'separable',r.sampleNotice);
 assert.equal(r.candidate.proven,false);assert.equal(r.polynomialTerms,null);
 assert.equal(String(r.candidate.scale),String(new E.Q(num,den)));
 assert.deepEqual(r.candidate.factors.map(p=>p.map(x=>x.a)),coef);
 assert.deepEqual(r.candidate.degrees,coef.map(p=>p.length-1));
 assert.equal(r.search.holdoutMode,'coordinate-slices');
 const excluded=pts.map((p,i)=>p.some((v,j)=>v===axes[j].at(-1))?i:-1).filter(i=>i>=0);
 assert.deepEqual(r.search.holdoutRows.slice().sort((a,b)=>a-b),excluded);
 assert.equal(r.search.train+r.search.holdout,pts.length);
 assert.match(r.sampleNotice,/未証明/);
 const serial=generated,fn='separable_'+serial,code=C.sampleND(r,false,fn).code;
 assert.match(code,/Horner evaluation/);assert.match(code,/NOT MATHEMATICALLY PROVEN/);
 assert.match(code,new RegExp('Matched '+excluded.length+' held-out input points'));
 assert.doesNotMatch(code,/power\d+\[/);cpp+=code+'\n';
 const extrap=grid(names.map(()=>[min64,-558n,-1n,3n,174n,max64]));
 for(const pt of extrap){
  const want=f(pt),got=N.evaluateCandidate(r,pt),env=Object.fromEntries(names.map((x,i)=>[x,E.q(pt[i])]));
  assert(got.eq(want));assert(E.evaluate(r.simple,0,{steps:0},env).eq(want));++exact;
  const expected=O.residue(want);checks+='assert('+fn+'('+pt.map(literal).join(',')+') == '+expected+');\n';++generated;
 }
 // Change only an untouched slice. The training-selected candidate is not
 // quietly re-fit and no dense or higher-degree learner sees the bad point.
 const unstable=N.analyze(make(pts,x=>x.every((v,i)=>v===BigInt(axes[i].at(-1)))?f(x).add(1):f(x),names),{sampleDimensions:axes.length,maxDegree:degree});
 assert.equal(unstable.candidate,null);assert.equal(unstable.search.reason,'holdout-mismatch');
 assert.deepEqual(unstable.search.holdoutRows,r.search.holdoutRows);
}
const axes=[[-3,-2,-1,0,1,2,3],[-3,-2,-1,0,1,2,3]],pts=grid(axes),names=['x','y'];
const general=([x,y])=>x**3n+x*x*y+x*y*y+y**3n;
const dense=N.analyze(make(pts,general,names),{sampleDimensions:2});
assert.equal(dense.candidate.kind,'polynomial');assert.equal(dense.search.holdoutMode,'coordinate-slices');
assert.equal(String(N.evaluateCandidate(dense,[8n,-3n])),String(general([8n,-3n])));
const sparse=N.analyze(make(pts.filter((_,i)=>i%8!==0),general,names),{sampleDimensions:2});
assert.equal(sparse.candidate.kind,'polynomial');assert.equal(sparse.search.holdoutMode,'point');
const zero=N.analyze(make(pts,()=>0n,names),{sampleDimensions:2});
assert.equal(zero.candidate.kind,'polynomial');assert.deepEqual(zero.polynomialTerms,[]);
const badScale=N.analyze(make(pts,([x,y])=>new E.Q((x*x+1n)*(y*y+1n),MOD),names),{sampleDimensions:2});
assert.equal(badScale.candidate.kind,'separable');assert.equal(String(N.evaluateCandidate(badScale,[1n,2n])),'10/'+MOD);
assert.throws(()=>C.sampleND(badScale),/分母/);
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-separable-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-Wall','-Wextra','-pedantic-errors',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS separable 2D/3D: '+exact+' exact & '+generated+' generated C++ checks, untouched full slices, signs, rational normalization and dense/sparse fallback');

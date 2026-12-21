'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const N=require(path.join(base,'sigma-samples-nd.js')),E=require(path.join(base,'engine.js')),O=require(path.join(base,'optimize.js')),C=require(path.join(base,'code-output.js'));
const min64=-(1n<<63n),max64=(1n<<63n)-1n,P=998244353n,q=E.q;
const coords=xs=>xs.flatMap(x=>xs.map(y=>[x,y]));
const toCSV=(pts,f)=>'row,col,value\n'+pts.map(([x,y])=>[x,y,f(BigInt(x),BigInt(y))].join(',')).join('\n');
const denseRank=rows=>{
 const a=rows.map(r=>r.slice());let at=0;
 for(let col=0;col<a[0].length;col++){
  const j=a.findIndex((r,j)=>j>=at&&!r[col].zero());if(j<0)continue;
  [a[at],a[j]]=[a[j],a[at]];
  for(let i=at+1;i<a.length;i++){
   const t=a[i][col].div(a[at][col]);for(let k=col;k<a[i].length;k++)a[i][k]=a[i][k].sub(t.mul(a[at][k]));
  }
  at++;
 }
 return at;
};
const literal=x=>x===min64?'(-9223372036854775807LL-1)':x+'LL';
let cpp='',checks='',exact=0,generated=0;
const axis7=[-3,-2,-1,0,1,2,3],axis9=[-4,-3,-2,-1,0,1,2,3,4],positive=[0,1,2,3,4,5,6];
const broad=([-1000000,-999999,-1999,0,2,999999,1000000]);
const cases=[
 [axis7,4,2,(x,y)=>new E.Q((x**4n+x+2n)*(y**4n+y+5n)+x**3n*y**3n,11n)],
 [axis9,6,3,(x,y)=>new E.Q((x**6n+x+1n)*(y**6n-y+9n)+(x*x-x)*(y*y+3n)+x**3n*y**4n,3n)],
 [positive,4,2,(x,y)=>q(P+x*y)],
 [positive,4,2,(x,y)=>q(1n+x**4n*y**4n),true],
 [positive,4,2,(x,y)=>new E.Q(17n-x**4n*y**4n,17n),true],
 [positive,4,2,(x,y)=>q(P*P+P*x*y)],
 [broad,4,2,(x,y)=>new E.Q((x**4n+2n*x*x)*(y**3n+y+1n)+(x**3n+x*x)*2n*y,7n)],
 [axis7,4,2,(x,y)=>q((x**4n-3n)*(y**4n+2n*y)+x**4n*y**4n*-1n)],
];
for(const [xs,d,rank,f,expectUnit] of cases){
 const pts=coords(xs),result=N.analyze(toCSV(pts,f),{sampleDimensions:2,maxDegree:d});
 assert.equal(result.candidate?.kind,'low-rank',result.sampleNotice);
 assert.equal(result.candidate.rank,rank);assert.equal(result.candidate.proven,false);assert.equal(result.polynomialTerms,null);
 assert.equal(result.search.lowRankStatus,'holdout-match');assert.equal(result.search.holdoutMode,'coordinate-slices');
 assert.equal(result.candidate.products.length,rank);assert(result.candidate.degrees.every(k=>k<=d));
 if(expectUnit){
  const unit=result.candidate.products[0];
  assert(unit.scale.eq(1)&&unit.factors.every(p=>p.length===1&&p[0].eq(1)));
  assert.equal(result.simple.left.type,'num');
  assert(result.simple.left.value.eq(1));
  assert.match(E.format(result.simple),/^\(1\s*\+/);
 }
 const train=xs.slice(0,-1).map(x=>xs.slice(0,-1).map(y=>f(BigInt(x),BigInt(y))));
 assert.equal(denseRank(train),rank);
 assert.deepEqual(result.search.holdoutRows,pts.map(([x,y],i)=>x===xs.at(-1)||y===xs.at(-1)?i:-1).filter(i=>i>=0));
 assert.deepEqual(N.analyze(toCSV([...pts].reverse(),f),{sampleDimensions:2,maxDegree:d}).candidate,result.candidate);
 const name='rank_sum_'+generated,out=C.sampleND(result,false,name);
 assert.match(out.code,new RegExp('Certified training matrix rank: '+rank));
 assert.match(out.code,/NOT MATHEMATICALLY PROVEN/);
 assert.match(out.code,/sum of products by Horner/);
 assert.doesNotMatch(out.code,/power\d+\[/);
 cpp+=out.code+'\n';
 const xx=[min64,-999999n,-3n,0n,2n,6n,1007n,max64];
 for(const x of xx)for(const y of xx){
  const want=f(x,y),got=N.evaluateCandidate(result,[x,y]);
  assert(got.eq(want));assert(E.evaluate(result.simple,0,{steps:0},{row:q(x),col:q(y)}).eq(want));++exact;
  checks+='assert('+name+'('+literal(x)+','+literal(y)+')=='+O.residue(want)+');\n';++generated;
 }
 const bad=N.analyze(toCSV(pts,(x,y)=>x===BigInt(xs.at(-1))&&y===0n?f(x,y).add(1):f(x,y)),{sampleDimensions:2,maxDegree:d});
 assert.equal(bad.candidate,null);assert.equal(bad.search.lowRankStatus,'holdout-mismatch');assert.equal(bad.search.reason,'holdout-mismatch');
 assert.deepEqual(bad.search.holdoutRows,result.search.holdoutRows);
}
const f2=(x,y)=>q((x**4n+x+2n)*(y**4n+y+5n)+x**3n*y**3n);
const unrepresentable=N.analyze(toCSV(coords(axis7),(x,y)=>f2(x,y).div(P)),{sampleDimensions:2});
assert.equal(unrepresentable.candidate.rank,2);assert.throws(()=>C.sampleND(unrepresentable),/分母/);
const largeRank=N.analyze(toCSV(coords(axis7),(x,y)=>q(x*y+(x*y)**2n+(x*y)**3n+(x*y)**4n)),{sampleDimensions:2});
assert.equal(largeRank.candidate,null);assert.equal(largeRank.search.lowRankStatus,'no-match');
const limited=N.analyze(toCSV(coords(axis7),f2),{sampleDimensions:2,maxUnknowns:5});
assert.equal(limited.candidate,null);assert.equal(limited.search.lowRankStatus,'no-match');
const sparse=N.analyze(toCSV(coords(axis7).filter(([x,y])=>x*x+y*y!==10),f2),{sampleDimensions:2});
assert.notEqual(sparse.candidate?.kind,'low-rank');assert.equal(sparse.search.lowRankStatus,'skipped');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-rank-sum-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-Wall','-Wextra','-pedantic-errors',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS low-rank 2D: '+exact+' exact and '+generated+' generated C++ checks, independent rank, untouched full slices, p-adic pivot, rank/configuration guards');

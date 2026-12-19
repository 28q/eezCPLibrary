'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const Q=require(path.join(base,'queries.js')),E=require(path.join(base,'engine.js')),C=require(path.join(base,'code-output.js')),X=require(path.join(base,'sigma-explain.js'));
const make=(rows,opts={})=>Q.run('',{mode:'samples',sampleFormat:'pairs',samples:rows.map(([n,v])=>n+' '+v).join('\n'),...opts});
const P=998244353n;
const norm=x=>(x%P+P)%P;
const modPow=(a,b)=>{a=norm(a);let r=1n;for(;b;b>>=1n,a=a*a%P)if(b&1n)r=r*a%P;return r;};
const sample=[0,1,3,6,8,11,12,15,18,19,22,25,27,28,32,33,36,37,41,44,45,47,52,54];
const l64=(1n<<63n)-1n;
let cpp='',checks='',exact=0,generated=0;
for(const [serial,start,c,den,terms,mul] of [
 [0,3,3n,13n,[[-3,-7n],[2,2n]],1],
 [1,900000,-5n,17n,[[-8,-1n],[8,3n]],1],
 [2,13,0n,19n,[[4,-9n]],1],
 [3,0,6n,23n,[[-10,3n],[5,-2n]],3],
 [4,77,10n,7n,[[2,-2n],[3,3n]],1],
]){
 const points=sample.map(i=>start+i*mul),f=n=>new E.Q(terms.reduce((sum,[b,a])=>sum+a*BigInt(b)**(BigInt(n)-BigInt(start)),c),den);
 const rows=points.map(n=>[n,f(n)]),r=make(rows.slice().reverse()),p=r.fast;
 assert.equal(p?.kind,'sparse-exponential-values',r.sampleNotice);
 assert.equal(p.start,start);assert.equal(p.proven,false);assert.equal(r.g,null);assert.equal(r.gf.proven,false);
 assert.deepEqual(p.terms.map(t=>t.base),terms.map(t=>t[0]));
 assert.deepEqual(p.terms.map(t=>String(t.coefficient)),terms.map(t=>String(new E.Q(t[1],den))));
 assert(p.constant.eq(new E.Q(c,den)));
 assert.equal(r.search.exponentialAttempts,78);assert.equal(r.search.exponentialReason,'holdout-match');
 assert.deepEqual(r.predictions.map(t=>String(t.value)),r.predictions.map(t=>String(f(t.n))));
 assert.equal(X.explain(r,{target:'fast-nth',n:String(l64)}).status,'guessed');
 const ident='exponential_nth_'+serial,prefix='exponential_prefix_'+serial;
 for(const [name,mode] of [[ident,'fast-nth'],[prefix,'fast-prefix']]){
  const code=C.sequence(r,mode,false,name).code;
  assert.match(code,/NOT MATHEMATICALLY PROVEN/);
  assert.doesNotMatch(code,/bostan_mori|void ntt\(/);cpp+=code+'\n';
 }
 for(let n=BigInt(start);n<=BigInt(start+130);n++){
  const model=p.terms.reduce((s,t)=>s.add(t.coefficient.mul(BigInt(t.base)**(n-BigInt(start)))),p.constant);
  assert(model.eq(f(n)));++exact;
 }
 const modAt=n=>norm(terms.reduce((s,[b,a])=>s+norm(a)*modPow(BigInt(b),n-BigInt(start)),c))*modPow(den,P-2n)%P;
 checks+='auto sequence'+serial+'='+prefix+'('+(start+100)+');assert(sequence'+serial+'.size()==101);\n';++generated;
 for(let n=0;n<=100;n++){
  checks+='assert(sequence'+serial+'['+n+']=='+modAt(BigInt(start+n))+');\n';++generated;
 }
 for(const n of [BigInt(start),BigInt(start+1),P,1000000000000000123n,l64]){
  checks+='assert('+ident+'('+n+'LL)=='+modAt(n)+');\n';++generated;
 }
 if(start){
  checks+='must_throw([&]{ '+ident+'('+(start-1)+'LL); });must_throw([&]{ '+prefix+'('+(start-1)+'); });\n';generated+=2;
 }
 // Freeze the base template before seeing any holdout outputs; no retry.
 const bad=rows.slice();bad[bad.length-1]=[bad.at(-1)[0],bad.at(-1)[1].add(1)];
 const rejected=make(bad);assert.equal(rejected.fast,null);assert.equal(rejected.search.exponentialReason,'holdout-mismatch');
 assert.equal(rejected.predictions.length,0);assert.match(rejected.sampleNotice,/再試行/);
}
const sparse=(xs,f)=>xs.map(n=>[n,f(BigInt(n))]);
const bothSigns=sparse(Array.from({length:18},(_,j)=>2*j).concat([37,39,41,43,45,47]),n=>2n**n);
const ambiguous=make(bothSigns);
assert.equal(ambiguous.fast,null);assert.equal(ambiguous.search.exponentialReason,'ambiguous');assert.match(ambiguous.sampleNotice,/偶奇/);
const unknown=make(sparse(sample,n=>7n**n));assert.equal(unknown.fast,null);assert.equal(unknown.search.exponentialReason,'no-match');
const tooWide=make(sparse(sample.map(n=>n*6),n=>2n**n));assert.equal(tooWide.fast,null);assert.equal(tooWide.search.exponentialReason,'ineligible');
const tooFew=make(sparse([0,2,3,5,7,9,12,13],n=>2n**n));assert.equal(tooFew.fast,null);assert.equal(tooFew.search.exponentialReason,'ineligible');
const budget=make(sparse(sample,n=>2n**n),{maxAttempts:50});assert.equal(budget.fast,null);assert.equal(budget.search.exponentialReason,'budget');
const noMod=make(sparse(sample,n=>new E.Q(2n**n,P)));assert.equal(noMod.fast?.kind,'sparse-exponential-values');assert.throws(()=>C.sequence(noMod),/分母/);
const consecutive=make(sparse(Array.from({length:36},(_,n)=>n),n=>3n*2n**n+5n));assert.equal(consecutive.fast?.kind,'rational');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-fixed-base-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\ntemplate<class F> void must_throw(F f){bool ok=false;try{f();}catch(const std::runtime_error&){ok=true;}assert(ok);}\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-Wall','-Wextra','-pedantic-errors',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS sparse fixed-base exponential sample: '+exact+' exact and '+generated+' compiled C++ tests; fixed range, untouched holdout, ambiguity, denominator guards, and consecutive fallback');

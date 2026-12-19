'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),T=load('sigma-central-trinomial.js');
const source='sum(C(n,2*k)*C(2*k,k),k,0,floor(n/2))',ast=E.parse(source);
const equivalents=[
 'sum(C(2*j,j)*C(n,j*2),j,0,n//2)',
 'sum(C(n,k)*C(n-k,k),k,0,n)',
 'sum(C(n-k,k)*C(n,k),k,0,floor(n/2))',
].map(x=>E.parse(x));
// Independent walk DP allows negatively positioned walks as well as positive ones.
let state=[1n],walk=[1n];
for(let n=1;n<=200;n++){
 const next=Array(state.length+2).fill(0n);
 for(let j=0;j<state.length;j++)for(let d=0;d<=2;d++)next[j+d]+=state[j];
 state=next;walk.push(state[n]);
}
for(const x of [ast,...equivalents]){
 A.ok(T.match(x));
 A.equal(String(E.evaluate(x,-1)),'0');
 for(let n=0;n<=200;n++)A.equal(String(E.evaluate(x,n)),String(walk[n]));
}
const factorial=[1n];for(let i=1;i<=1024;i++)factorial.push(factorial.at(-1)*BigInt(i));
function exact(n){let sum=0n;for(let k=0;k*2<=n;k++)sum+=factorial[n]/(factorial[k]**2n*factorial[n-2*k]);return String(sum);}
for(const n of [255,256,511,512,513,768,895,1024])A.equal(String(E.evaluate(ast,n)),exact(n));
A.throws(()=>E.evaluate(ast,1025),/1024/);A.throws(()=>E.evaluate(ast,new E.Q(3,2)),/整数/);
for(const bad of [
 'sum(C(n,2*k)*C(2*k,k),k,1,floor(n/2))',
 'sum(C(n,2*k)*C(2*k,k),k,0,floor(n/3))',
 'sum(C(n,2*k)*C(2*k,k),k,0,n/2)',
 'sum(C(n,2*k)*C(2*k,k),k,0,floor(n/2)-1)',
 'sum(C(n,2*k)*C(2*k,k),k,0,floor(n/2)+1)',
 'sum(C(n,2*k)*C(2*k,k+1),k,0,n)',
 'sum(C(n,k)*C(n-k,k+1),k,0,n)',
 'sum(C(n,2*k)*C(k,k),k,0,n)',
 'sum(C(n,2*n)*C(2*n,n),n,0,n)',
 'sum(C(n,2*k)*C(2*k,k)*2^k,k,0,n)',
 'prod(C(n,2*k)*C(2*k,k),k,0,n)'
])A.equal(T.match(E.parse(bad)),null,bad);
const r=Q.run(source,{count:42}),shifted=Q.run(source,{start:128,count:52});
A.deepEqual(r.seq.map(String),walk.slice(0,42).map(String));
A.deepEqual(shifted.seq.map(String),walk.slice(128,180).map(String));
A.equal(r.fast.kind,'p-recursive');A.equal(r.fast.proven,true);
A.equal(shifted.fast.start,128);A.equal(shifted.fast.proven,true);
A.equal(r.g.proven,true);A.equal(r.g.order,2);A.equal(r.g.degree,1);
A.equal(r.gf.formula,'1 / √(1 − 2x − 3x²)');A.equal(r.gf.proven,true);
const query='sum(C(x,2*k)*C(2*k,k),k,0,floor(x/2))';
const qr=Q.run(query,{mode:'queries',queries:'0\n25\n512'});
A.equal(qr.choices[0]?.id,'sequence-expression');A.deepEqual(qr.values.slice(0,2).map(t=>String(t.value)),[exact(0),exact(25)]);
A.match(qr.values[2].error,/直接検算/); // no rational/sparse assertion for this algebraic series
const P=998244353n,N=21000,fac=[1n],ifac=Array(N+1);
function pow(x,n){let r=1n;for(;n;n>>=1n,x=x*x%P)if(n&1n)r=r*x%P;return r;}
for(let i=1;i<=N;i++)fac.push(fac[i-1]*BigInt(i)%P);
ifac[N]=pow(fac[N],P-2n);
for(let i=N;i>0;i--)ifac[i-1]=ifac[i]*BigInt(i)%P;
function mod(n){let sum=0n;for(let k=0;k*2<=n;k++)sum=(sum+fac[n]*ifac[k]%P*ifac[k]%P*ifac[n-2*k])%P;return String(sum);}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-trinomial-'));
try{
 const args=[0,1,2,9,71,128,256],nth=[0,6,70,4095,4200,5000,19000,21000];
 const funcs=[C.sequence(r,'direct',false,'trinomial_exact').code,C.sequence(r,'fast-nth',false,'trinomial_nth').code,C.sequence(r,'fast-prefix',false,'trinomial_prefix').code,C.sequence(shifted,'fast-nth',false,'trinomial_shifted').code];
 const cppQ=C.queries(qr,'sequence-expression','queries',false,'walk_batch');
 A.match(funcs[0],/central_trinomial/);A.match(funcs[1],/recurrence_bsgs/);A.match(funcs[2],/recurrence_prefix/);
 const wanted=args.map(exact).concat(nth.map(mod),Array.from({length:351},(_,i)=>mod(i)),[128,179,4200].map(mod),[0,2,512,1300].map(mod));
 funcs.push(cppQ.code, 'int main(){for(int n:{'+args.join(',')+'})std::cout<<trinomial_exact(n).str()<<"\\n";for(int n:{'+nth.join(',')+'})std::cout<<trinomial_nth(n)<<"\\n";for(int v:trinomial_prefix(350))std::cout<<v<<"\\n";for(int n:{128,179,4200})std::cout<<trinomial_shifted(n)<<"\\n";for(int v:walk_batch({{0},{2},{512},{1300}}))std::cout<<v<<"\\n";int rejected=0;'+
 'try{trinomial_exact(257);}catch(const std::runtime_error&){rejected++;}try{trinomial_nth(998244353);}catch(const std::runtime_error&){rejected++;}try{trinomial_prefix(2097152);}catch(const std::runtime_error&){rejected++;}try{trinomial_shifted(127);}catch(const std::runtime_error&){rejected++;}if(rejected!=4)return 2;}');
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,funcs.join('\n'));
 const flags=['-std=c++17','-O2'];if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),wanted);
 console.log('PASS central trinomial:',(1+equivalents.length)*201+8,'exact enumeration / factorial checks;',wanted.length,'compiled exact / nth / prefix / shifted / query values with guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

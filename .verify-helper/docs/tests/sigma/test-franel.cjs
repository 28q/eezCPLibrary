'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),F=load('sigma-franel.js');
const source='sum(C(n,k)^3,k,0,n)';

// Franel's recurrence follows from the polynomial certificate below.
// With t_k = C(N,k)^3 and D=N^3(N-1), the difference of
// G_k=k^3 P(N,k) t_k / D is exactly
// N^2 t_k - (7N^2-7N+2) C(N-1,k)^3 - 8(N-1)^2 C(N-2,k)^3.
// G_0 = G_(N+1) = 0; valid for N>=2. The following identities are polynomial
// of degree <=6 in each variable, so 7 by 7 distinct points prove them.
const cert=(n,k)=>4n*k**3n+(6n-18n*n)*k*k+(27n*n*n-15n*n)*k-14n*n**3n+10n*n*n;
for(let n=2n;n<=8n;n++)for(let k=0n;k<=6n;k++)A.equal(
 (n-k)**3n*cert(n,k+1n)-k**3n*cert(n,k),
 n**5n*(n-1n)-(7n*n*n-7n*n+2n)*(n-1n)*(n-k)**3n-8n*(n-k)**3n*(n-k-1n)**3n
);
function brute(n){
 let c=1n,v=1n;const N=BigInt(n);
 for(let k=1n;k<=N;k++){c=c*(N+1n-k)/k;v+=c*c*c;}
 return v;
}
const term=n=>String(brute(n));
const r=Q.run(source,{mode:'sequence',count:48}),equivalent=Q.run('sum(C(n,k)^2*C(n,n-k),k,0,n)',{mode:'sequence',count:48});
A.equal(E.format(r.simple),'franel(n)');
A.equal(E.format(equivalent.simple),'franel(n)');
A.equal(r.fast.kind,'p-recursive');A.equal(r.fast.proven,true);
A.equal(r.g.proven,true);A.equal(r.g.order,2);A.equal(r.g.degree,2);
A.deepEqual(r.seq.map(String),Array.from({length:48},(_,i)=>term(i)));
A.deepEqual(equivalent.seq.map(String),r.seq.map(String));
const ast=E.parse(source),named=E.parse('franel(n)');
for(const n of [0,1,2,6,20,100,255,256,511,512,513,768,1024]){
 A.equal(String(E.evaluate(ast,n)),term(n));
 A.equal(String(E.evaluate(named,n)),term(n));
}
A.equal(String(E.evaluate(ast,-1)),'0');
A.throws(()=>E.evaluate(named,-1),/1024/);
A.throws(()=>E.evaluate(ast,1025),/1024/);
A.throws(()=>E.evaluate(E.parse('franel(n/2)'),5),/整数/);
const long=Q.run(source,{mode:'sequence',start:128,count:768});
A.equal(long.fast.proven,true);A.equal(String(long.seq.at(-1)),term(895));
for(const x of [
 'sum(C(n,k)^3,k,1,n)','sum(C(n,k)^3,k,0,n-1)','sum(C(n,k)^2,k,0,n)',
 'sum(C(n,k)*C(n+1,k)^2,k,0,n)','sum(C(n,k)^4,k,0,n)',
 'sum(C(n,n)^3,n,0,n)','sum(C(n,2*k)^3,k,0,n)','prod(C(n,k)^3,k,0,n)',
])A.equal(F.isFullRow(E.parse(x)),false,x);

const P=998244353n;
function power(a,k){let b=1n;for(;k;k>>=1n,a=a*a%P)if(k&1n)b=b*a%P;return b;}
const N=22000,fact=[1n],ifac=Array(N+1);
for(let i=1;i<=N;i++)fact.push(fact[i-1]*BigInt(i)%P);
ifac[N]=power(fact[N],P-2n);
for(let i=N;i>0;i--)ifac[i-1]=ifac[i]*BigInt(i)%P;
function modularOracle(n){
 let result=0n;
 for(let k=0;k<=n;k++){
  const x=fact[n]*ifac[k]%P*ifac[n-k]%P;
  result=(result+x*x%P*x)%P;
 }
 return String(result);
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-franel-'));
try{
 const exact=C.sequence(r,'direct',false,'franel_exact').code;
 const nth=C.sequence(r,'fast-nth',false,'franel_nth').code;
 const prefix=C.sequence(r,'fast-prefix',false,'franel_prefix').code;
 A.match(exact,/fn_franel/);A.match(nth,/recurrence_bsgs/);A.match(prefix,/recurrence_prefix/);
 const small=[0,1,2,3,6,9,17,40,90,127,256],points=[0,1,6,48,256,4000,4200,5000,8100,12000,15000,22000];
 const expected=small.map(term).concat(points.map(modularOracle),Array.from({length:301},(_,k)=>modularOracle(k)));
 let main='int main(){for(int n:{'+small.join(',')+'})std::cout<<franel_exact(n).str()<<"\\n";'+
  'for(long long n:{'+points.join(',')+'})std::cout<<franel_nth(n)<<"\\n";'+
  'for(int v:franel_prefix(300))std::cout<<v<<"\\n";int bad=0;'+
  'try{franel_nth(998244353);}catch(const std::runtime_error&){bad++;}'+
  'try{franel_prefix(2097152);}catch(const std::runtime_error&){bad++;}if(bad!=2)return 2;}';
 const cpp=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(cpp,[exact,nth,prefix,main].join('\n'));
 const flags=['-std=c++17','-O2'];
 if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,cpp,'-o',exe],{stdio:'inherit'});
 const got=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 A.deepEqual(got,expected);
 console.log('PASS Franel:',got.length,'compiled exact/prefix/BSGS values; full-row recognition, telescoping certificate and range guards');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

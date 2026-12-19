'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),initialAnalyze=E.analyze;
const named='fixed_points(n,k)';
const sigma='C(n,k)*sum((-1)^j*C(n-k,j)*factorial(n-k-j),j,0,n-k)';
const inside='sum((-1)^j*C(n,k)*(n-k-j)!*C(n-k,j),j,0,n-k)';
A.equal(String(E.evaluate(E.parse('rencontres(n,2)'),6)),'135');
A.equal(E.analyze,initialAnalyze); // exact lookup must not install the optimizer
const Q=load('queries.js'),C=load('code-output.js'),F=load('sigma-binomial-range.js').fixedPoints;
const P=998244353n;
const ast=[named,sigma,inside].map(x=>E.parse(x,null));
function permutations(n){
 const out=Array(n+2).fill(0n);
 function dfs(i,mask,fixed){
  if(i===n){out[fixed]++;return;}
  for(let j=0;j<n;j++)if(!(mask>>j&1))dfs(i+1,mask|1<<j,fixed+Number(i===j));
 }
 dfs(0,0,0);return out;
}
let checked=0;
for(let n=0;n<=8;n++)for(const [k,ans] of permutations(n).entries())for(const a of ast){
 A.equal(String(Q.evaluateAt(a,{n,k})),String(ans));checked++;
}
A.equal(String(Q.evaluateAt(ast[0],{n:7,k:-1})),'0');
A.equal(String(Q.evaluateAt(ast[1],{n:-1,k:0})),'0'); // outside natural domain, retain unrewritten empty sum
A.equal(String(Q.evaluateAt(ast[1],{n:1000000000000,k:999999999997})),String(Q.evaluateAt(ast[0],{n:1000000000000,k:999999999997})));
A.throws(()=>Q.evaluateAt(ast[0],{n:1025,k:0}),/1024/);
A.throws(()=>Q.evaluateAt(ast[0],{n:30,k:new E.Q(1,2)}),/整数/);
for(const expr of [
 'C(n,k)*sum((-1)^j*C(n-k,j)*factorial(n-k-j),j,1,n-k)',
 'C(n,k)*sum((-1)^j*C(n-k,j)*factorial(n-k-j),j,0,n-k-1)',
 'C(n,k)*sum((-1)^(j+1)*C(n-k,j)*factorial(n-k-j),j,0,n-k)',
 'C(n,k)*sum((-1)^j*C(n-k,j)*factorial(n-j),j,0,n-k)',
 'C(n,k)*sum((-1)^j*C(n,j)*factorial(n-k-j),j,0,n-k)',
 'C(n,k)*sum((-1)^j*C(n-k,j)*factorial(n-k-j-1),j,0,n-k)',
 'C(n,j)*sum((-1)^j*C(n-j,j)*factorial(n-j-j),j,0,n-j)',
 'C(n,k+1)*sum((-1)^j*C(n-k,j)*factorial(n-k-j),j,0,n-k)'
])A.equal(F.sigmaArgs(E.parse(expr,null)),null,expr);
for(const expr of [named,sigma,inside]){
 const q=Q.run(expr,{mode:'queries',queries:'0 0\n6 2\n9 3\n1025 0'});
 A.equal(q.choices[0].id,F.ID);A.equal(q.choices[0].proven,true);
 A.deepEqual(q.values.slice(0,3).map(x=>String(x.value)),['1','135','22260']);
 A.match(q.values[3].error,/1024/);
}
const small=17000,mod=x=>(x%P+P)%P,fac=[1n],inv=Array(small+1),der=[1n,0n],derExact=[1n,0n];
function pow(x,n){let a=1n;for(;n;n>>=1n,x=x*x%P)if(n&1n)a=a*x%P;return a;}
for(let i=1;i<=small;i++){
 fac.push(fac[i-1]*BigInt(i)%P);
 if(i>1)der.push(BigInt(i-1)*(der[i-1]+der[i-2])%P); // independent positive recurrence
 if(i>1&&i<=300)derExact.push(BigInt(i-1)*(derExact[i-1]+derExact[i-2]));
}
inv[small]=pow(fac[small],P-2n);for(let i=small;i>0;i--)inv[i-1]=inv[i]*BigInt(i)%P;
function choose(n,k){
 if(k<0||k>n)return 0n;k=k<n-k?k:n-k;
 let a=1n;for(let j=1n;j<=k;j++)a=a*(n-k+j)/j;
 return a;
}
function chooseMod(n,k){
 let a=1n;
 while(n||k){
  const t=n%P,s=k%P;if(s>t)return 0n;
  a=a*(t<=small?fac[t]*inv[s]%P*inv[t-s]:choose(t,s)%P)%P;n/=P;k/=P;
 }
 return a;
}
const rows=Array.from({length:580},(_,i)=>[16000n,7900n+BigInt(i*19%185)]);
rows.push([0n,0n],[0n,1n],[1n,0n],[1n,1n],[4n,2n],[9n,3n],[13n,13n],[13n,14n],
 [P+5n,5n], // D_p ≡ −1
 [2n*P+7n,7n], // D_(2p) ≡ +1
 [P+7n,5n],[P+10n,P+3n],[P+2n,1n],[P,1n], // zero Lucas before out-of-range residue
 [P+2n,0n],[1000n*P+20n,900n*P+2n],[1000000000000n,999999999997n]);
function oracle(n,k){
 if(k>n)return '0';const c=chooseMod(n,k);if(!c)return '0';
 const m=n-k,r=m%P; // use independent D_{qp}=(-1)^(qp) initial value, then positive recurrence
 return String(mod(c*(r<301n?derExact[r]:der[r])*((m-r)&1n?-1n:1n)));
}
A.equal(oracle(P+5n,5n),String(P-1n));
A.equal(oracle(2n*P+7n,7n),'1');
A.equal(oracle(P+7n,5n),String(P-21n));
const q=(s,name)=>C.queries(Q.run(s,{mode:'queries'}),F.ID,'queries',false,name).code;
const exact=C.sequence(Q.run('C(n,3)*sum((-1)^j*C(n-3,j)*(n-3-j)!,j,0,n-3)',{count:28}),'direct',false,'fixed_exact').code;
A.match(exact,/return fn_fixed_points/);
const nums=[0,2,3,4,7,80,256],want=rows.map(a=>oracle(...a));
want.push(...rows.map(a=>oracle(...a)),...nums.map(n=>n<3?'0':String(choose(BigInt(n),3n)*derExact[n-3])));
const vector='{'+rows.map(t=>'{'+t.map(x=>x+'LL').join(',')+'}').join(',')+'}';
const cpp=[q(named,'fixed_count'),q(inside,'fixed_sigma'),exact].join('\n')+'int main(){'+
 'for(int v:fixed_count('+vector+'))std::cout<<v<<"\\n";for(int v:fixed_sigma('+vector+'))std::cout<<v<<"\\n";'+
 'for(int n:{'+nums.join(',')+'})std::cout<<fixed_exact(n).str()<<"\\n";int guards=0;'+
 'try{fixed_count({{2097152,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("2^21")!=std::string::npos)guards++;}'+
 'try{fixed_count({{1000000000001LL,1}});}catch(const std::runtime_error&){guards++;}if(guards!=2)return 2;}';
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-fixed-points-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,cpp);
 const flags=['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all'];if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS fixed-point permutations:',checked,'enumeration parity checks;',want.length,'compiled exact, sigma, Lucas, modular resets and guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

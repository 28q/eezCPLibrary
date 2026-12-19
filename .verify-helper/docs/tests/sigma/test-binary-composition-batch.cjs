'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const Q=load('queries.js'),C=load('code-output.js');
const P=998244353n;
function power(x,n){let r=1n;for(;n;n/=2n,x=x*x%P)if(n%2n)r=r*x%P;return r;}
function factorialOracle(n) {
 const fac=[1n],inv=Array(n+1);
 for(let i=1;i<=n;++i)fac[i]=fac[i-1]*BigInt(i)%P;
 inv[n]=power(fac[n],P-2n);
 for(let i=n;i>0;--i)inv[i-1]=inv[i]*BigInt(i)%P;
 return k=>k<0||k>n?0n:fac[n]*inv[k]%P*inv[n-k]%P;
}
const expression='sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,min(n,floor(t/f)))';
const sample=Q.run(expression,{mode:'queries',variables:'n f t',queries:'200000 2 90000\n4 6 12'});
A.equal(sample.choices[0]?.id,'bounded-composition');
const source=C.queries(sample,'auto','queries',false,'binary_batch').code;
A.match(source,/bc_binomial_cost/);
const main='int main(){for(auto x:binary_batch({ROWS}))std::cout<<x<<"\\n";'+
 'for(auto x:binary_batch({ORDERED_ROWS}))std::cout<<x<<"\\n";'+
 'std::vector<eez_sigma_binary_batch_query> repeated;for(int i=0;i<1024;i++)repeated.push_back({200000,2,i%2?90000:110000});'+
 'for(auto x:binary_batch(repeated))std::cout<<x<<"\\n";'+
 'bool rejected=false;try{binary_batch({{0,2,0}});}catch(const std::runtime_error&){rejected=true;}if(!rejected)return 2;}';
// Moderate N: the old sparse implementation attempted >12M independent
// multiplication steps for this workload. Half the targets are mirrored,
// and the scrambled order verifies results still match the original rows.
const ordered=[];
const c200k=factorialOracle(200000);
for(let i=0;i<170;i++){
 const t=90000+(i*43)%170;
 ordered.push([[200000,2,i%2?t:200000-t],c200k(t)]);
}
// The scan should stop at N mod P, not walk through irrelevant zeroes.
const c601=factorialOracle(601);
for(let i=0;i<365;i++){
 const t=380+(i*127)%365;
 ordered.push([[Number(P)+601,2,t],c601(t)]);
}
// Sparse paths remain available, including the near-MOD reflected-row
// shortcut, which can make a huge T cheaper than any scan.
ordered.push([[Number(P)-1,2,150000001],P-1n],[[Number(P)-1,2,150000002],1n],
 [[200002,2,1],200002n],[[4,6,12],125n],[[5,3,9],5n]);
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-binary-composition-batch-'));
try{
 const file=path.join(dir,'g.cpp'),exe=path.join(dir,'g');
 const target=([n,f,t])=>Math.min(t,n*(f-1)-t);
 const sorted=[...ordered].sort(([a],[b])=>a[0]-b[0]||a[1]-b[1]||target(a)-target(b));
 const args=items=>items.map(([row])=>'{'+row.map(x=>x+'LL').join(',')+'}').join(',');
 fs.writeFileSync(file,source+'\n'+main.replace('ORDERED_ROWS',args(sorted)).replace('ROWS',args(ordered)));
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe],{stdio:'inherit'});
 const actual=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 A.deepEqual(actual,[...ordered,...sorted].map(([,v])=>String(v)).concat(Array(1024).fill(String(c200k(90000)))));
 console.log('PASS binary composition batching:',actual.length,'values; ordered and shuffled batches, adjacent and sparse branches, modulo boundary and guard');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

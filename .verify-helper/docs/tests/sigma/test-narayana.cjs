'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),N=load('sigma-binomial-range.js').narayana;
const mod=998244353n,BIG=1000000000000n,ast=E.parse('narayana(n,k)',null);
function dyck(n) {
 const out=Array(n+1).fill(0n);
 function visit(up,down,lastUp,k){
  if(down===n){out[k]++;return;}
  if(up<n)visit(up+1,down,true,k);
  if(down<up)visit(up,down+1,false,k+Number(lastUp));
 }
 visit(0,0,false,0);
 return out;
}
const dp=[];
for(let n=0;n<=10;n++){
 const counts=dyck(n);dp.push(counts);
 for(let k=0;k<=n+2;k++)A.equal(String(Q.evaluateAt(ast,{n,k})),String(counts[k]??0n));
}
const source='narayana(n,k)',result=Q.run(source,{mode:'queries',queries:'0 0\n4 2\n8 3\n998244353 2\n3000 1500'});
A.equal(result.choices[0].id,N.ID);A.equal(result.choices[0].proven,true);
A.deepEqual(result.values.slice(0,4).map(x=>String(x.value)),['1','6','196','498245893649072128']);
A.match(result.values[4].error,/短い辺1024/);
A.equal(Q.run('narayana(-1,k)',{mode:'queries'}).choices.length,0);
A.equal(Q.run('narayana(n+1,k)',{mode:'queries'}).choices.length,0); // narrow exact matcher
A.throws(()=>E.parse('narayana(n)'),/引数/);
A.throws(()=>Q.evaluateAt(ast,{n:-1,k:1}),/0 ≤ n,k/);
A.throws(()=>Q.evaluateAt(ast,{n:1,k:new E.Q(1,2)}),/整数/);
const reordered=Q.run('narayana(x,h)',{mode:'queries',variables:'x h',queries:'8 3\n0 0'});
A.deepEqual(reordered.values.map(x=>String(x.value)),['196','1']);
const exactChoose=(n,k)=>{
 if(k<0n||k>n)return 0n;
 k=k<n-k?k:n-k;let c=1n;for(let i=1n;i<=k;i++)c=c*(n-k+i)/i;
 return c;
};
function exact(n,k){
 if(!n)return k===0n?1n:0n;if(!k||k>n)return 0n;
 k=k<n+1n-k?k:n+1n-k; // symmetry lets the exact oracle divide in Z.
 return exactChoose(n,k)*exactChoose(n,k-1n)/n;
}
function pow(x,n){let y=1n;for(;n;n>>=1n,x=x*x%mod)if(n&1n)y=y*x%mod;return y;}
const limit=12000,fac=[1n],inv=Array(limit+1);
for(let i=1;i<=limit;i++)fac.push(fac[i-1]*BigInt(i)%mod);
inv[limit]=pow(fac[limit],mod-2n);for(let i=limit;i>0;i--)inv[i-1]=inv[i]*BigInt(i)%mod;
const digit=(n,k)=>k>n?0n:n<=limit?fac[n]*inv[k]%mod*inv[n-k]%mod:exactChoose(n,k)%mod;
function lucas(n,k){
 let c=1n;
 while(n||k){c=c*digit(n%mod,k%mod)%mod;n/=mod;k/=mod;}
 return c;
}
// The original closed form divided by N is independent of the exported
// determinant. For N≡0 mod p, perform the original division in Z.
function oracle(n,k){
 if(n<1n||k<1n||k>n||n%mod===0n)return String(exact(n,k)%mod);
 return String(lucas(n,k)*lucas(n,k-1n)%mod*pow(n%mod,mod-2n)%mod);
}
const dense=Array.from({length:301},(_,i)=>[12000n,5900n+(BigInt(i)*127n)%200n]);
const sparse=[
 [0n,0n],[0n,1n],[1n,1n],[5n,8n],[4n,2n],[8n,3n],[mod,2n],[mod,mod-1n],[2n*mod,17n],
 [2n*mod-1n,mod],[mod+4n,2n],[mod-1n,3n],[2n*mod-1n,1n],[BIG,3n],[BIG,BIG-17n],
 [3n*mod+19n,mod+2n],[2n*mod+1n,mod+1n]
];
A.equal(oracle(2n*mod-1n,mod),String(mod-1n));
for(let n=0n;n<dp.length;n++)for(let k=0n;k<=n+2n;k++)sparse.push([n,k]);
for(const [n,k] of [[BIG,3n],[BIG,BIG-17n],[mod,mod-1n]])A.equal(String(Q.evaluateAt(ast,{n,k})),String(exact(n,k)));
const args=xs=>'{'+xs.map(a=>'{'+a.map(x=>x+'LL').join(',')+'}').join(',')+'}';
const nara=C.queries(result,'narayana-peaks','queries',false,'dyck_peaks').code;
const ans=C.sequence(Q.run('narayana(n,2)',{count:28}),'direct',false,'two_peaks').code;
A.match(nara,/nar_lucas/);A.match(nara,/Comb comb/);A.match(ans,/fn_narayana/);
const xp=[0,1,4,32,255,256],want=[...dense,...sparse].map(([n,k])=>oracle(n,k)).concat(xp.map(n=>String(exact(BigInt(n),2n))));
const main='int main(){for(int v:dyck_peaks('+args(dense)+'))std::cout<<v<<"\\n";'+
 'for(int v:dyck_peaks('+args(sparse)+'))std::cout<<v<<"\\n";for(int n:{'+xp.join(',')+'})std::cout<<two_peaks(n).str()<<"\\n";'+
 'int guard=0;try{dyck_peaks({{12000000,6000000}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("work limit")!=std::string::npos)guard++;}'+
 'try{dyck_peaks({{1000000000001LL,2}});}catch(const std::runtime_error&){guard++;}'+
 'try{two_peaks(257);}catch(const std::runtime_error&){guard++;}if(guard!=3)return 2;}';
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-narayana-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,[nara,ans,main].join('\n'));
 const flags=['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all'];if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS Narayana: 88 direct Dyck-enumeration comparisons; '+want.length+' C++ exact, dense, Lucas, singular-modulus and guard checks.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

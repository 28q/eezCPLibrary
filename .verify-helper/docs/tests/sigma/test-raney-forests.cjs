'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),R=load('sigma-binomial-range.js').raney,QC=load('query-cpp.js');
const ast=E.parse('raney(n,p,r)',null),source='raney(n,p,r)',MOD=998244353n;
const con='sum(raney(k,3,2)*raney(n-k,3,3),k,0,n)',rev='sum(raney(n-k,3,3)*raney(k,3,2),k,0,n)';
// Independent small enumeration by branching at the root, multiplying
// truncated distributions of ordered subtrees, not the closed form.
function multiply(a,b,n){
 const out=Array(n+1).fill(0n);
 for(let i=0;i<a.length&&i<=n;i++)for(let j=0;j<b.length&&i+j<=n;j++)out[i+j]+=a[i]*b[j];
 return out;
}
function forests(p,r,n){
 const tree=[1n];
 for(let i=1;i<=n;i++){
  let children=[1n];
  for(let j=0;j<p;j++)children=multiply(children,tree,i-1);
  tree.push(children[i-1]);
 }
 let ans=[1n];for(let j=0;j<r;j++)ans=multiply(ans,tree,n);
 return ans;
}
let checks=0;
for(const p of [2,3,4,5,16])for(const r of [1,2,3,8,64])for(const [n,a] of forests(p,r,12).entries()){
 A.equal(String(Q.evaluateAt(ast,{n,p,r})),String(a));checks++;
}
for(let n=0;n<=128;n++){
 A.equal(String(Q.evaluateAt(ast,{n,p:2,r:1})),String(E.fn('catalan',[E.q(n)])));checks++;
}
const conSeq=Q.run(con,{count:30}),rSeq=Q.run('raney(n,3,5)',{count:30});
A.equal(E.format(conSeq.simple),'raney(n,3,5)');
A.deepEqual(conSeq.seq.map(String),rSeq.seq.map(String));
A.deepEqual(conSeq.seq.map(String),forests(3,5,29).map(String));
A.equal(rSeq.fast,null);A.equal(rSeq.gf.proven,true); // no generic BSGS claim at singular residues
A.deepEqual(Q.run(rev,{count:30}).seq.map(String),conSeq.seq.map(String));
A.equal(String(E.evaluate(E.parse(con),1024)),String(Q.evaluateAt(ast,{n:1024,p:3,r:5})));
A.equal(String(E.evaluate(E.parse(con),-1)),'0');
A.throws(()=>E.evaluate(E.parse(con),1025),/1024/);
A.throws(()=>Q.evaluateAt(ast,{n:1,p:1,r:5}),/2 ≤ p/);
A.throws(()=>Q.evaluateAt(ast,{n:1,p:3,r:65}),/1 ≤ r/);
A.throws(()=>Q.evaluateAt(ast,{n:1,p:3,r:new E.Q(1,2)}),/整数/);
for(const s of [
 'sum(raney(k,3,2)*raney(n-k,3,3),k,1,n)',
 'sum(raney(k,3,2)*raney(n-k,3,3),k,0,n-1)',
 'sum(raney(k,3,2)*raney(n+1-k,3,3),k,0,n)',
 'sum(raney(k,3,2)*raney(n-k,4,3),k,0,n)',
 'sum(raney(k,3,33)*raney(n-k,3,32),k,0,n)',
 'sum(raney(k,3,0)*raney(n-k,3,3),k,0,n)',
 'sum(raney(k,3,k)*raney(n-k,3,3),k,0,n)',
 'sum(raney(n,3,2)*raney(n-n,3,3),n,0,n)',
 'sum(raney(k,3,2)*raney(n-k,3,3)*2,k,0,n)',
])A.equal(R.convolution(E.parse(s,null)),null,s);
A.ok(R.convolution(E.parse('sum(raney(k,16,31)*raney(n-k,16,33),k,0,n)')));
const qr=Q.run(source,{mode:'queries',queries:'0 3 2\n5 3 2\n7 2 1\n1025 3 2'});
A.equal(qr.choices[0].id,R.ID);A.equal(qr.choices[0].proven,true);A.equal(QC.supportsGrid(qr.choices[0]),false);
A.deepEqual(qr.values.slice(0,3).map(x=>String(x.value)),['1','728','429']);A.match(qr.values[3].error,/1024/);
const qc=Q.run(con,{mode:'queries',queries:'0\n5\n8'});
A.equal(qc.choices[0].id,R.ID);A.equal(QC.supportsGrid(qc.choices[0]),true);A.equal(String(qc.values[1].value),'3876');
const fac=[1n],inv=Array(25001),norm=x=>(x%MOD+MOD)%MOD;
const pow=(x,n)=>{let y=1n;for(;n;n>>=1n,x=x*x%MOD)if(n&1n)y=y*x%MOD;return y;};
for(let i=1;i<=25000;i++)fac.push(fac[i-1]*BigInt(i)%MOD);
inv[25000]=pow(fac[25000],MOD-2n);for(let i=25000;i>0;i--)inv[i-1]=inv[i]*BigInt(i)%MOD;
function choose(n,k){
 if(k<0n||k>n)return 0n;k=k<n-k?k:n-k;
 let c=1n;for(let j=1n;j<=k;j++)c=c*(n-k+j)/j;
 return c;
}
function lucas(n,k){
 let z=1n;
 while(n||k){
  const t=n%MOD,s=k%MOD;if(t<s)return 0n;
  z=z*(t<=25000n?fac[t]*inv[s]%MOD*inv[t-s]:choose(t,s)%MOD)%MOD;n/=MOD;k/=MOD;
 }
 return z;
}
function exact(n,p,r){return r*choose(p*n+r,n)/(p*n+r);}
function mod(n,p,r){
 const M=p*n+r;
 if(M%MOD===0n){A.equal(M,MOD);return String(norm((n&1n?-1n:1n)*p));}
 return String(r*lucas(M,n)%MOD*pow(M%MOD,MOD-2n)%MOD);
}
const singular=(MOD-2n)/3n,alsoSingular=(MOD-1n)/2n;
const small=[[0n,16n,64n],[5n,3n,2n],[7n,2n,1n],[350n,4n,3n],[1000n,5n,32n]];
const dense=Array.from({length:380},(_,i)=>[6000n+BigInt(i%32),3n,1n+BigInt(i%64)]);
const sparse=[[singular,3n,2n],[alsoSingular,2n,1n],[MOD,3n,2n],[MOD+3n,4n,2n],
 [1000n*MOD,16n,64n],[10000n,8n,40n]];
const conRows=[0n,5n,8n,700n,1000n,12n*MOD],direct=[0,1,6,19,128,256];
const args=x=>'{'+x.map(t=>'{'+t.map(x=>x+'LL').join(',')+'}').join(',')+'}';
const wanted=small.concat(dense,sparse).map(x=>mod(...x)).concat(conRows.map(n=>mod(n,3n,5n)),direct.map(n=>String(exact(BigInt(n),3n,5n))));
const cpp=[C.queries(qr,R.ID,'queries',false,'raney_count').code,C.queries(qc,R.ID,'queries',false,'raney_convolved').code,
 C.sequence(conSeq,'direct',false,'raney_exact').code];
A.match(cpp[0],/bw_lucas/);A.match(cpp[2],/fn_raney/);
cpp.push('int main(){for(int v:raney_count('+args(small.concat(dense,sparse))+'))std::cout<<v<<"\\n";'+
 'for(int v:raney_convolved('+args(conRows.map(n=>[n]))+'))std::cout<<v<<"\\n";'+
 'for(int n:{'+direct.join(',')+'})std::cout<<raney_exact(n).str()<<"\\n";int guard=0;'+
 'try{raney_count({{1,1,3}});}catch(const std::runtime_error&){guard++;}try{raney_count({{2,16,65}});}catch(const std::runtime_error&){guard++;}'+
 'try{raney_count({{1000000000001LL,3,2}});}catch(const std::runtime_error&){guard++;}try{raney_count({{16000000,3,2}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("work limit")!=std::string::npos)guard++;}'+
 'try{raney_exact(257);}catch(const std::runtime_error&){guard++;}if(guard!=5)return 2;}');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-raney-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,cpp.join('\n'));
 const flags=['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all'];if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),wanted);
 console.log('PASS Raney: '+checks+' independent tree enumeration / Catalan checks; '+wanted.length+' C++ dense, sparse, convolution, full exact and modulus-singularity comparisons.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

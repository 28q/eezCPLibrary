'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),BW=load('sigma-bounded-walk.js'),S=BW.stayed;
const weighted=h=>'sum(C(n,m)*(s-u)^(n-m)*bounded_walk(m,'+h+',a,b)*(t-v)^m,m,0,n)';
const plain='sum(bounded_walk(m,2,a,b)*C(n,m),m,0,n)';
const w3=weighted(3),w0=weighted(0),w63=weighted(63);
const empty=weighted(4).replaceAll('n-m','(n-1)-m').replace('C(n,m)','C(n-1,m)').replace('m,0,n)','m,0,n-1)');
const plan=s=>Q.run(s,{mode:'queries'}).choices.find(x=>x.id===S.ID);
for(const s of [w3,w0,w63,plain,empty])A.equal(plan(s)?.id,S.ID);
for(const s of [
 weighted(64),weighted('h'),
 w3.replace('m,0,n)','m,1,n)'),w3.replace('m,0,n)','m,0,n-1)'),
 w3.replace('C(n,m)','C(n-1,m)'),w3.replace('bounded_walk(m,','bounded_walk(n,'),
 w3.replace('bounded_walk(m,3,a,b)','bounded_walk(m,3,a+m,b)'),
 w3.replace('(t-v)^m','(t-v)^(m+1)'),w3.replace('(t-v)^m','(t+m)^m'),
 w3.replace('(t-v)^m','(s-u)^(n-m)'),w3.replace('(t-v)^m','(t-v)^m*(s-u)'),
 w3.replace('^(n-m)','^(n+m)'),w3.replace('C(n,m)','C(n,m)^2'),
])A.equal(plan(s),undefined,s);
const P=998244353n,T=1000000000000n,mod=x=>(x%P+P)%P,norm=x=>String(mod(x));
function enumerate(n,H,A,B,s,t){
 let out=0n;
 function walk(i,h,weight){
  if(i===n){if(h===B)out+=weight;return;}
  if(h>0)walk(i+1,h-1,weight*t);
  if(h<H)walk(i+1,h+1,weight*t);
  walk(i+1,h,weight*s);
 }
 walk(0,A,1n);return out;
}
function dp(n,H,a,b,s,t,modular=false){
 let row=Array(H+1).fill(0n);row[a]=1n;
 for(let j=0;j<n;j++)row=row.map((x,i)=>{
  const v=x*s+((row[i-1]||0n)+(row[i+1]||0n))*t;
  return modular?mod(v):v;
 });
 return row[b];
}
function matrix(n,H,a,b,s,t){
 // Independent modular oracle: explicit full transition-matrix squaring.
 const d=H+1;
 let T=Array.from({length:d},(_,i)=>Array.from({length:d},(_,j)=>i===j?mod(s):Math.abs(i-j)===1?mod(t):0n));
 let row=Array.from({length:d},(_,i)=>i===a?1n:0n);
 while(n){
  if(n%2n)row=Array.from({length:d},(_,j)=>mod(row.reduce((x,v,i)=>x+v*T[i][j],0n)));
  T=T.map(r=>Array.from({length:d},(_,j)=>mod(r.reduce((x,v,k)=>x+v*T[k][j],0n))));
  n/=2n;
 }
 return row[b];
}
let seed=158632;const rnd=k=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>8)%k;
const data3=[],data0=[],data63=[],dataPlain=[];
for(let q=0;q<360;q++){
 const n=rnd(9),a=rnd(4),b=rnd(4),s=rnd(7),t=rnd(7),u=rnd(7),v=rnd(7),x=[n,a,b,s,t,u,v].map(BigInt);
 data3.push([x,enumerate(n,3,a,b,BigInt(s-u),BigInt(t-v))]);
}
for(let n=0;n<=9;n++)for(let a=0;a<=2;a++)for(let b=0;b<=2;b++)
 dataPlain.push([[BigInt(n),BigInt(a),BigInt(b)],enumerate(n,2,a,b,1n,1n)]);
for(const [n,a,b,s,t,u,v] of [
 [T,0,0,1n,2n,0n,0n],[T+(-1n),3,2,0n,3n,1n,0n],
 [T,3,0,4n,0n,0n,7n],[T,0,3,P,1n,0n,0n],
 [T,3,3,2n,P,0n,0n],[T,2,1,2n,P,0n,0n],
 [T,1,1,0n,0n,0n,0n],[T-2n,1,0,1n,2n,7n,8n],
 [T,1,0,1n,2n,0n,0n],[T,1,1,1n,2n,0n,0n],[T,1,2,1n,2n,0n,0n]
]){
 data3.push([[n,BigInt(a),BigInt(b),s,t,u,v],matrix(n,3,a,b,s-u,t-v),true]);
}
data0.push(
 [[0n,0n,0n,0n,0n,0n,0n],1n],[[3n,0n,0n,0n,1n,0n,0n],0n],
 [[T,0n,0n,0n,T,1n,0n],1n],[[T-1n,0n,0n,0n,T,1n,0n],-1n],
 [[50n,0n,0n,8n,1n,4n,3n],4n**50n]
);
for(const [n,a,b,s,t,u,v] of [[2000,0,63,2,1,0,0],[2041,41,20,2,3,2,1],[91,63,12,1,1,5,2],[98,42,42,3,5,0,0]]){
 data63.push([[n,a,b,s,t,u,v].map(BigInt),dp(n,63,a,b,BigInt(s-u),BigInt(t-v))]);
}
const keys='n a b s t u v';
const scenarios=[
 [w3,'sw_three',keys,data3],[w0,'sw_zero',keys,data0],[w63,'sw_max',keys,data63],
 [plain,'sw_implicit','n a b',dataPlain],
 [empty,'sw_empty',keys,[[[0n,90n,90n,0n,0n,0n,0n],0n]]],
];
const expected=[],generated=[];
for(const [source,name,cols,data] of scenarios){
 const p=plan(source),vars=cols.split(' ');
 for(const [x,y,modOnly] of data){
  if(!modOnly){
   const z=S.evalAt(p,Object.fromEntries(vars.map((k,i)=>[k,x[i]])));
   A.equal(String(z),String(y),source+': '+x.join(','));
  }
  expected.push(norm(y));
 }
 const pending=data.filter(x=>!x[2]).slice(-3);
 const preview=Q.run(source,{mode:'queries',variables:cols,queries:pending.map(x=>x[0].join(' ')).join('\n')});
 A.equal(preview.choices[0]?.id,S.ID);
 A.deepEqual(preview.values.map(x=>String(x.value)),pending.map(x=>String(x[1])));
 const out=C.queries(preview,'auto','queries',false,name);
 A.match(out.code,/sw_reduce_power/);A.match(out.code,/28q.github.io\/eezCPLibrary/);
 generated.push({out,name,d:vars.length,data});
}
const prior=Q.run('bounded_walk(n,3,0,1)',{mode:'queries',queries:'5'});
A.equal(prior.choices[0]?.id,BW.ID);
A.equal(String(prior.values[0].value),String(dp(5,3,0,1,0n,1n)));
A.throws(()=>S.evalAt(plan(w3),{n:0,a:4,b:2,s:0,t:0,u:0,v:0}),/0 ≤ A,B ≤ H/);
A.throws(()=>S.evalAt(plan(w3),{n:T,a:0,b:2,s:1,t:1,u:0,v:0}),/70万DPセル/);
const input=generated.map(x=>x.data.length+'\n'+x.data.map(y=>y[0].join(' ')).join('\n')).join('\n');
const main=`template<class Row,size_t D,class F,size_t... I>void read_impl(F f,std::index_sequence<I...>){
 int n;std::cin>>n;std::vector<Row> rows;
 while(n--){std::array<long long,D> a{};for(long long& x:a)std::cin>>x;rows.push_back({a[I]...});}
 for(int value:f(rows))std::cout<<value<<"\\n";
}
int main(){${generated.map(({out,d,name})=>'read_impl<'+out.symbols.query+','+d+'>('+name+',std::make_index_sequence<'+d+'>{});').join('')}
 int guards=0;
 try{sw_three({{0,4,2,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("0 <= A,B <= H")!=std::string::npos)guards++;}
 std::vector<${generated[2].out.symbols.query}> many;
 for(int i=0;i<48;i++)many.push_back({1000000000000LL-i,31,43,1,1,0,0});
 try{sw_max(many);}catch(const std::runtime_error& e){if(std::string(e.what()).find("12000000")!=std::string::npos)guards++;}
 if(guards!=2)return 2;
}`;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-weighted-stay-walk-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,generated.map(x=>x.out.code).join('\n')+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{input,encoding:'utf8'}).trim().split(/\s+/),expected);
 console.log('PASS weighted stay/move walk:',expected.length,'independent enumeration, DP and matrix-power comparisons; signed/zero weights, empty, endpoint and budget guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

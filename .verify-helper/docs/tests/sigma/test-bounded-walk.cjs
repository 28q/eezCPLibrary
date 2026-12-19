'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),W=load('sigma-bounded-walk.js');
const P=998244353n;
function direct(n,h,a,mod=null){
 let p=Array(h+1).fill(0n);p[a]=1n;
 // Explicitly distribute each source state's count to allowed next heights.
 for(let i=0;i<n;i++){
  const q=Array(h+1).fill(0n);
  for(let x=0;x<=h;x++)if(p[x]){
   if(x>0)q[x-1]+=p[x];if(x<h)q[x+1]+=p[x];
  }
  p=mod?q.map(z=>z%mod):q;
 }
 return p;
}
function pow(x,n){let r=1n;for(;n;n/=2n,x=x*x%P)if(n%2n)r=r*x%P;return r;}
function chooseModSmall(n,k){
 let a=1n,b=1n;
 for(let i=1n;i<=k;++i){a=a*(n+1n-i)%P;b=b*i%P;}
 return a*pow(b,P-2n)%P;
}
// Independent oracle for large step counts: square the literal adjacency
// matrix instead of obtaining or reducing by any characteristic polynomial.
function denseMatrix(n,h){
 const d=h+1,matrix=f=>Array.from({length:d},(_,i)=>Array.from({length:d},(_,j)=>BigInt(f(i,j))));
 let b=matrix((i,j)=>Math.abs(i-j)===1),p=matrix((i,j)=>i===j);
 function mul(x,y){
  return matrix((i,j)=>{let value=0n;for(let k=0;k<d;k++)value+=x[i][k]*y[k][j];return value%P;});
 }
 for(;n;n/=2n,b=mul(b,b))if(n%2n)p=mul(p,b);
 return p;
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-bounded-walk-')),want=[];
let code='',main='int main(){\n',exact=0;
function test(formula,name,vars,items){
 for(let i=0;i<items.length;i+=128){
  const batch=items.slice(i,i+128), r=Q.run(formula,{mode:'queries',variables:vars,queries:batch.map(v=>v[0].join(' ')).join('\n')});
  A.equal(r.choices[0]?.id,W.ID,formula);
  if(!i){
   const s=C.queries(r,'auto','queries',false,name).code;
   A.match(s,/bw_path_power/);A.match(s,/bw_reflect_walk/);A.match(s,/28q.github.io\/eezCPLibrary/);code+=s+'\n';
  }
  batch.forEach(([row,ans,modOnly],j)=>{
   if(modOnly){
    if(r.values[j].error)A.match(r.values[j].error,/9万|4万|40,000/);
    else {A.equal(r.values[j].value.a%P,ans%P,formula+': '+row);++exact;}
   }else{
    A.equal(String(r.values[j].value),String(ans),formula+': '+row);++exact;
   }
   want.push(String(ans%P));
  });
  main+='for(auto v:'+name+'({'+batch.map(([row])=>'{'+row.map(x=>x+'LL').join(',')+'}').join(',')+'}))std::cout<<v<<"\\n";\n';
 }
}
try{
 const items=[];
 for(let n=0;n<=14;n++)for(let h=0;h<=8;h++)for(let a=0;a<=h;a++){
  const p=direct(n,h,a);for(let b=0;b<=h;b++)items.push([[n,a,b,h],p[b]]);
 }
 for(const [steps,h] of [[Number(P-1n),2],[Number(P),3],[Number(P+2n),6],[1000000000000,7]]){
  const p=denseMatrix(BigInt(steps),h);
  for(let a=0;a<=h;a++)for(let b=0;b<=h;b++)items.push([[steps,a,b,h],p[a][b],true]);
 }
 const moderate=direct(120000,63,20,P);
 for(let b=0;b<64;b++)items.push([[120000,20,b,63],moderate[b],true]);
 // Many large-width queries share the binomial table. No wall can be hit.
 let wide=chooseModSmall(200000n,100000n);
 for(let i=0;i<60;i++){
  items.push([[200000,200001,200001+2*i,900000],wide,true]);
  wide=wide*BigInt(100000-i)%P*pow(BigInt(100001+i),P-2n)%P;
 }
 items.push([[1000000000000,0,1000000000000,1000000000000],1n],
  [[1000000000000,0,999999999998,1000000000000],999999999999n],
  [[1000000000000,1000000000000,2,1000000000000],999999999999n],
  [[1000000000000,0,0,1],1n],[[999999999999,0,1,1],1n],[[999999999999,0,0,1],0n]);
 test('bounded_walk(n,h,a,b)','walk_generic','n a b h',items);
 test('bounded_walk(2*n,6,a,b)','walk_even','b n a',Array.from({length:20},(_,n)=>[[n%7,n,3],direct(2*n,6,3)[n%7]]));
 A.throws(()=>E.parse('bounded_walk(1,2,3)',null),/4 個/);
 A.equal(String(E.evaluate(E.parse('bounded_walk(6,2,0,0)+bounded_walk(4,2,0,0)',null),0)),'6');
 A.throws(()=>E.evaluate(E.parse('bounded_walk(1,2,1/2,0)',null),0),/整数/);
 const bad=Q.run('bounded_walk(n,h,a,b)',{mode:'queries',variables:'n a b h',queries:'20 3 0 2'});
 A.match(bad.values[0].error,/0 ≤ a,b ≤ h/);
 main+='int got=0;try{walk_generic({{20,3,0,2}});}catch(const std::runtime_error&){got++;}'
  +'try{walk_generic({{900000000LL,500000000000LL,500000000000LL,1000000000000LL}});}catch(const std::runtime_error&){got++;}if(got!=2)return 3;\n}\n';
 const f=path.join(dir,'generated.cpp'),exe=path.join(dir,'generated');
 fs.writeFileSync(f,code+'\n'+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',f,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS bounded walk:',want.length,'compiled values,',exact,'exact previews, three generation paths, independent matrix and wide-band checks');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),M=load('sigma-mahonian.js'),Input=load('sigma-input.js');
const P=998244353n;
const mod=x=>(x%P+P)%P;
function brute(n) {
 const p=[],used=new Set(),row=Array(n*(n-1)/2+1).fill(0n);
 function visit(k){
  if(p.length===n){row[k]++;return;}
  for(let i=0;i<n;i++)if(!used.has(i)){
   const next=k+p.filter(x=>x>i).length;p.push(i);used.add(i);visit(next);used.delete(i);p.pop();
  }
 }
 visit(0);return row;
}
// Independently sum over insertion positions for small/moderate exact cases.
function insert(n,k){
 let p=Array(k+1).fill(0n);p[0]=1n;
 for(let i=2;i<=n;i++){
  const out=Array(k+1).fill(0n);
  for(let j=0;j<=k;j++)if(p[j])for(let a=0;a<i&&a+j<=k;a++)out[a+j]+=p[j];
  p=out;
 }
 return p;
}
// Medium modulo oracle uses independent prefix differences.
function prefixDP(n,k){
 let p=Array(k+2).fill(1);p[0]=0;
 for(let i=2;i<=n;i++){
  const q=Array(k+2).fill(0);
  for(let j=1;j<=k+1;j++){
   const z=p[j]-p[Math.max(0,j-i)]+q[j-1];
   q[j]=(z+998244353)%998244353;
  }
  p=q;
 }
 return p.slice(1).map((v,i)=>BigInt((v-p[i]+998244353)%998244353));
}
// Small K with a huge N: explicitly multiply every (1-x^j) before
// combining the independent binomial factors. No pentagonal coefficients.
function explicitHuge(n,k){
 const num=Array(k+1).fill(0n),b=[1n];num[0]=1n;
 for(let i=1;i<=k;i++)for(let j=k;j>=i;j--)num[j]-=num[j-i];
 for(let i=1;i<=k;i++)b[i]=b[i-1]*(n+BigInt(i-1))/BigInt(i);
 return num.reduce((sum,x,i)=>sum+x*b[k-i],0n);
}
function moduloHuge(n,k) {
 const inverse=[0n,1n],b=[1n];
 for(let j=2;j<=k;++j)inverse[j]=mod(-(P/BigInt(j))*inverse[Number(P%BigInt(j))]);
 for(let i=1;i<=k;++i)b[i]=mod(b[i-1]*(n+BigInt(i-1))*inverse[i]);
 return x=>{
  let v=0n;const w=Math.ceil(Math.sqrt(x))+1;
  for(let j=-w;j<=w;j++){
   const i=j*(3*j-1)/2;if(i<=x)v+=(j%2?-1n:1n)*b[x-i];
  }
  return mod(v);
 };
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-mahonian-')),wants=[];
let code='',main='int main(){\n',exact=0;
function test(formula,name,vars,items){
 for(let i=0;i<items.length;i+=128){
  const batch=items.slice(i,i+128);
  const r=Q.run(formula,{mode:'queries',variables:vars,queries:batch.map(v=>v[0].join(' ')).join('\n')});
  A.equal(r.choices[0]?.id,M.ID,formula);
  if(!i){
   const s=C.queries(r,'auto','queries',false,name).code;
   A.match(s,/fps_exp/);A.match(s,/mh_fps/);A.match(s,/28q.github.io\/eezCPLibrary/);code+=s+'\n';
  }
  batch.forEach(([row,v,modOnly],j)=>{
   if(modOnly)A.match(r.values[j].error,/45万|1500|4万|40,000/);
   else {A.equal(String(r.values[j].value),String(v),formula+': '+row);++exact;}
   wants.push(String(v%P));
  });
  main+='for(auto v:'+name+'({'+batch.map(([row])=>'{'+row.map(v=>v+'LL').join(',')+'}').join(',')+'}))std::cout<<v<<"\\n";\n';
 }
}
try{
 const rows=[];
 for(let n=0;n<=8;n++){
  const rel=brute(n);for(let k=0;k<=rel.length+1;k++)rows.push([[n,k],rel[k]||0n]);
 }
 for(let n=9;n<=24;n++){
  const rel=insert(n,n*(n-1)/2);
  for(let k=0;k<rel.length;k++)rows.push([[n,k],rel[k]]);
 }
 for(const n of [1_000_000,Number(P-1n),Number(P),Number(P+1n),1_000_000_000_000])
  for(let k=0;k<=25;++k)rows.push([[n,k],explicitHuge(BigInt(n),k)]);
 const medium=prefixDP(400,6500);
 for(const k of [4800,5000,6321,6406,6500])rows.push([[400,k],medium[k],true],[[400,400*399/2-k],medium[k],true]);
 test('mahonian(n,k)','permutation_by_inversions','n k',rows);
 test('mahonian(2*n,3)','even_permutations','n',Array.from({length:13},(_,n)=>[[n],explicitHuge(BigInt(2*n),3)]).map((v,i)=>i<2?[v[0],0n]:v));
 const targets=[0,1,2,9,17,1234,56789,119999,120000];
 const value=moduloHuge(120001n,120000);
 main+='std::vector<eez_sigma_permutation_by_inversions_query> many;for(int k=0;k<=120000;k++)many.push_back({120001,k});'+
  'auto dense=permutation_by_inversions(many);for(int k:{'+targets.join(',')+'})std::cout<<dense[k]<<"\\n";\n';
 for(const k of targets)wants.push(String(value(k)));
 const bad=Q.run('mahonian(n,k)',{mode:'queries',variables:'n k',queries:'1000000000000 262144'});
 A.match(bad.values[0].error,/2\^18/);
 A.equal(Input.inspect('mahonian(n,3)').mode,'queries');
 A.equal(String(E.evaluate(E.parse('mahonian(5,3)+mahonian(4,3)',null),0)),'21');
 A.throws(()=>E.parse('mahonian(3,4,0)',null),/2 個/);
 main+='bool caught=false;try{permutation_by_inversions({{1000000000000LL,262144}});}catch(const std::runtime_error&){caught=true;}if(!caught)return 3;\n}\n';
 const file=path.join(dir,'generated.cpp'),exe=path.join(dir,'generated');
 fs.writeFileSync(file,code+'\n'+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe],{stdio:'inherit'});
 const got=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 A.equal(got.length,wants.length);
 for(let i=0;i<got.length;i++)A.equal(got[i],wants[i],'compiled result '+i);
 console.log('PASS Mahonian:',wants.length,'compiled comparisons,',exact,'exact previews, 120001-query convolution dispatch, independent permutation and DP checks');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

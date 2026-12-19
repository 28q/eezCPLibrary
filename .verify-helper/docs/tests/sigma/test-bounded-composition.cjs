'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),B=load('sigma-bounded-composition.js');
const P=998244353n;
function dieRows(n,f){
 let row=[1n];
 // Independent oracle: explicit outcomes and one DP transition per die.
 for(let i=0;i<n;i++){
  const out=Array(row.length+f-1).fill(0n);
  for(let j=0;j<row.length;j++)for(let k=0;k<f;k++)out[j+k]+=row[j];
  row=out;
 }
 return row;
}
function choose(n,k){let c=1n;for(let i=1n;i<=k;++i)c=c*(n-i+1n)/i;return c;}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-composition-')),seen=[];
let code='',main='int main(){\n',exact=0;
function check(formula,name,variables,items){
 for(let i=0;i<items.length;i+=128){
  const batch=items.slice(i,i+128),rows=batch.map(v=>v[0]);
  const report=Q.run(formula,{mode:'queries',variables,queries:rows.map(x=>x.join(' ')).join('\n')});
  A.equal(report.choices[0]?.id,B.ID,formula);
  if(!i){
   const s=C.queries(report,'auto','queries',false,name).code;
   A.match(s,/bc_dense/);A.match(s,/bc_sparse/);A.match(s,/28q.github.io\/eezCPLibrary/);code+=s+'\n';
  }
  for(let j=0;j<batch.length;j++){
   const [row,v,modOnly]=batch[j],x=report.values[j];
   if(modOnly){if(x.error)A.match(x.error,/9万|40,000|4万/);else{A.equal(x.value.a%P,v%P,formula+': '+row);++exact;}}
   else {A.equal(String(x.value),String(v),formula+': '+row);++exact;}
   seen.push(String(v%P));
  }
  main+='for(auto v:'+name+'({'+rows.map(row=>'{'+row.map(x=>x+'LL').join(',')+'}').join(',')+'}))std::cout<<v<<"\\n";\n';
 }
}
try{
 const cover=[];
 for(let n=1;n<=12;n++)for(let f=1;f<=8;f++){
  const row=dieRows(n,f);
  for(let t=0;t<=row.length+1;t++)cover.push([[n,f,t],row[t]||0n]);
 }
 cover.push([[1000000000000,2,128],choose(1000000000000n,128n)],
  [[1000000000000,3,300],choose(1000000000000n,0n),true]); // Filled with a direct short-support modular oracle below.
 {
  // N has two base-P digits. Here target <=300 and F=3, so high
  // terms contribute no factor below the queried degree. A separate
  // BigInt coefficient identity verifies this row via independent products.
  const x=cover.pop()[0];let want=0n;
  const n=BigInt(x[0])%P;for(let j=0n;j<=100n;j++)want+=(j%2n?-1n:1n)*choose(n,j)*choose(n+299n-3n*j,300n-3n*j);
  cover.push([x,(want%P+P)%P,true]);
 }
 cover.push([[Number(P),6,1234],0n,true],[[Number(P+1n),6,2000],0n,true],
  [[1000000000000,1000000000000,200],choose(1000000000000n+199n,200n)],
  [[2,1000000000000,1000000000000],999999999999n],
  [[1,1000000000000,999999999999],1n],[[1,1000000000000,1000000000000],0n]);
 check('sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,min(n,floor(t/f)))','bounded_generic','n f t',cover);
 const shifted=[], fixed=6;
 for(let n=1;n<=10;n++){
  const row=dieRows(n,fixed);
  for(let t=0;t<=n*fixed+2;t++)shifted.push([[t,n],row[t-n]||0n]);
 }
 check('sum((-1)^j*C(n,j)*C(t-6*j-1,n-1),j,0,floor((t-n)/6))','bounded_distinct_rows','t n',shifted);
 const source='sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,min(n,floor(t/f)))';
 const invalid=Q.run(source,{mode:'queries',variables:'n f t',queries:'0 2 3\n2 0 3\n1000000000000 3 1000000000000'});
 invalid.values.slice(0,2).forEach(x=>A.match(x.error,/1以上/));
 A.match(invalid.values[2].error,/9万/);
 for(const bad of [
  source.replace('min(n,floor(t/f))','floor(t/(f+1))'),source.replace('t-f*k+n-1','t-f*k+n'),
  source.replace('(-1)^k','1^k'),source.replace('k,0,min','k,1,min'),
  source.replace('min(n,floor(t/f))','max(n,floor(t/f))'),source.replace('t-f*k+n-1,n-1','t-f*k+n-1,n'),
  'sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,n)',
 ])A.equal(B.match(E.parse(bad,null)),null,bad);
 main+='int caught=0;try{bounded_generic({{0,2,3}});}catch(const std::runtime_error&){caught++;}'
  +'try{bounded_generic({{2,0,3}});}catch(const std::runtime_error&){caught++;}'
  +'try{bounded_generic({{1000000000000LL,3,1000000000000LL}});}catch(const std::runtime_error&){caught++;}if(caught!=3)return 3;\n}\n';
 const file=path.join(dir,'generated.cpp'),exe=path.join(dir,'generated');
 fs.writeFileSync(file,code+'\n'+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/),seen);
 console.log('PASS bounded composition:',seen.length,'compiled values,',exact,'exact previews, both generation paths, affine shifts and guards');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

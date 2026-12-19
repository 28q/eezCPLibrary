'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const Q=load('queries.js'),C=load('code-output.js');
const P=998244353n;
function power(x,n){let r=1n;for(;n;n/=2n,x=x*x%P)if(n%2n)r=r*x%P;return r;}
function chooseSmallSide(n,k){
 let a=1n,b=1n;
 for(let i=1n;i<=k;++i){a=a*(n+1n-i)%P;b=b*i%P;}
 return a*power(b,P-2n)%P;
}
function die(n,f,t){
 let row=Array(t+1).fill(0n);row[0]=1n;
 for(let i=0;i<n;i++){
  const next=Array(t+1).fill(0n);
  for(let x=0;x<=t;x++)for(let j=0;j<f&&x+j<=t;j++)next[x+j]+=row[x];
  row=next;
 }
 return row[t];
}
function walk(n,h,a,b){
 let row=Array(h+1).fill(0n);row[a]=1n;
 for(let i=0;i<n;i++){
  const next=Array(h+1).fill(0n);
  for(let x=0;x<=h;x++){
   if(x>0)next[x-1]+=row[x];
   if(x<h)next[x+1]+=row[x];
  }
  row=next;
 }
 return row[b];
}
function inv(n,k){
 let count=0n;
 const search=(r,a)=>{
  if(!r.length){
   let x=0;for(let i=0;i<a.length;++i)for(let j=i+1;j<a.length;++j)if(a[i]>a[j])x++;
   if(x===k)count++;return;
  }
  for(let i=0;i<r.length;i++)search(r.slice(0,i).concat(r.slice(i+1)),[...a,r[i]]);
 };
 search(Array.from({length:n},(_,i)=>i),[]);return count;
}
const dice='sum((-1)^j*C(n,j)*C(t-f*j+n-1,n-1),j,0,min(n,floor(t/f)))';
const pathFormula='bounded_walk(n,h,a,b)', mahonian='mahonian(n,k)';
let code='',main='int main(){\n',expected=[];
function emit(formula,mode,name,vars,items){
 const rows=items.map(([row])=>row);
 const report=Q.analyze(formula,{variables:vars,queries:rows.map(row=>row.join(' ')).join('\n')});
 A.equal(report.choices[0]?.id,mode);
 code+=C.queries(report,'auto','queries',false,name).code+'\n';
 main+='for(auto x:'+name+'({'+rows.map(row=>'{'+row.map(a=>a+'LL').join(',')+'}').join(',')+'})) std::cout<<x<<"\\n";\n';
 expected.push(...items.map(([,value])=>String(value%P)));
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-combination-audit-'));
try {
 // 41 repeats previously exceeded 12M work units although a single
 // binomial was under the cap. Complementary totals share the same count.
 const huge=1000000000000,k=300001,coeff=chooseSmallSide(BigInt(huge),BigInt(k));
 const diceRows=Array.from({length:46},(_,i)=>[[huge,2,i%2?k:huge-k],coeff]);
 diceRows.splice(7,0,[[4,6,12],125n],[[8,2,8],1n],[[6,3,6],141n]);
 emit(dice,'bounded-composition','audit_dice','n f t',diceRows);
 // Neither wall can be reached. End B corresponds to exactly 320000 up
 // steps; the binomial below is independent of the two-wall formula.
 const n=900000000,a=1000000000,b=100640000,h=1000000000000;
 const weight=chooseSmallSide(BigInt(n),320000n);
 const walkRows=Array.from({length:46},()=>[[n,a,b,h],weight]);
 walkRows.splice(19,0,[[4,0,0,2],2n],[[8,0,0,3],13n],[[n,a,b+1,h],0n],[[n,a,a-n,h],1n]);
 emit(pathFormula,'bounded-walk','audit_walk','n a b h',walkRows);
 const combo=[];
 for(let n=1;n<=7;n++)for(let h=0;h<=4;h++){
  const a=n%(h+1),b=(n+2)%(h+1),f=n%4+1,t=n+h,k=n-1;
  const row=[n,a,b,f,h,k,t];combo.push([row,walk(n,h,a,b)*die(n,f,t)+inv(n,k)]);
 }
 emit(pathFormula+'*'+dice+'+'+mahonian,'compose','audit_combined','n a b f h k t',combo);
 const source=path.join(dir,'checks.cpp'),exe=path.join(dir,'checks');
 fs.writeFileSync(source,code+'\n'+main+'\n}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',source,'-o',exe],{stdio:'inherit'});
 const actual=cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/);
 A.deepEqual(actual,expected);
 console.log('PASS combinatorics batch:',actual.length,'compiled values; repeated/reflectively equivalent large queries and mixed W3–W5 composition');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

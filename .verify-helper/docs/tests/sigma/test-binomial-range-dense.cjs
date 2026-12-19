'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),O=load('optimize.js');
const mod=998244353n,norm=x=>(x%mod+mod)%mod;
const power=(x,n)=>{let a=1n;for(x=norm(x);n;n>>=1n,x=x*x%mod)if(n&1n)a=a*x%mod;return a;};
const factory=[];
function source(expression,name,base,weight){
 const q=Q.run(expression,{mode:'queries',queries:'12 2 5\n4 0 1',variables:'n l r'});
 const p=q.choices.find(x=>x.id==='binomial-weighted-range');A.ok(p);A.ok(p.proven);
 const c=C.queries(q,p.id,'queries',false,name);factory.push(c.code);
 return {q,name,base,weight,query:c.symbols.query};
}
const f=source('sum((k^3+2*k+1)*C(n,k)*2^k,k,l,r)','dense_weighted',2n,k=>k*k*k+2n*k+1n);
const a=source('sum((k^2+1)*C(n,k)*(-1)^k,k,l,r)','dense_alternating',-1n,k=>k*k+1n);
const third=power(3n,mod-2n);
const b=source('sum(((k^2-1)/3)*C(n,k)*(3/2)^k,k,l,r)','dense_rational',3n*power(2n,mod-2n),k=>(k*k-1n)*third);
const z=source('sum((k+7)*C(n,k)*0^k,k,l,r)','zero_base',0n,k=>k+7n);
const zz=source('sum((k+7)*C(n,k)*998244353^k,k,l,r)','field_zero_base',0n,k=>k+7n);
const limit=25000,fac=[1n],ifac=Array(limit+1);
for(let i=1;i<=limit;i++)fac.push(fac[i-1]*BigInt(i)%mod);
ifac[limit]=power(fac[limit],mod-2n);for(let i=limit;i>0;i--)ifac[i-1]=ifac[i]*BigInt(i)%mod;
// Oracle: factorial-based coefficients and ordinary monomial arithmetic,
// not emitted adjacent binomial recurrence / falling-basis Horner.
function oracleMaker(s){
 const seen=new Map();
 return ([n,l,r])=>{
  r=Math.min(r,n);if(l>r)return '0';
  if(!seen.has(n)){
   let a=1n;const prefix=[0n];
   for(let k=0;k<=n;k++){
    const t=fac[n]*ifac[k]%mod*ifac[n-k]%mod*a%mod;
    prefix.push(norm(prefix.at(-1)+t*s.weight(BigInt(k))));a=norm(a*s.base);
   }
   seen.set(n,prefix);
  }
  const prefix=seen.get(n);return String(norm(prefix[r+1]-prefix[l]));
 };
}
const baseCases=[[0,0,0],[0,1,3],[12,0,2],[7,8,9],[9,8,7],[21,0,21],[30,15,99],[45,0,0],[49,49,49]];
const small=baseCases.concat(Array.from({length:300},(_,i)=>[4+i%23,(i*23)%48,(i*17)%51]));
let count=0;
for(const s of [f,a,b,z]){
 const oracle=oracleMaker(s);
 for(const row of small){
  const [n,l,r]=row;
  A.equal(String(O.residue(Q.evaluateAt(s.q.ast,{n,l,r}))),oracle(row));
  count++;
 }
}
const dense=Array.from({length:750},(_,i)=>[25000,1000+(i%251),18000+((i*107)%5700)]).reverse();
const otherRow=Array.from({length:280},(_,i)=>[17900,2900+(i*7%132),14500+(i*29%340)]);
const duplicates=Array.from({length:600},()=>[24999,1050,20333]);
const alternate=Array.from({length:880},(_,i)=>[18000,6500+(i*7%1300),11400+(i*19%3600)]);
const fractional=Array.from({length:550},(_,i)=>[12000,1200+(i*13%400),7500+(i*29%3700)]);
const mix=[...dense,...otherRow,...duplicates,...small];
// Preserve original result order for deliberately interleaved groups.
mix.sort((x,y)=>x[1]%7-y[1]%7);
const vector=rows=>'{'+rows.map(x=>'{'+x.join(',')+'}').join(',')+'}';
function block(s,rows){return 'for(int v:'+s.name+'('+vector(rows)+'))std::cout<<v<<"\\n";';}
const big=640000;
const split=Array.from({length:650},(_,i)=>[big,7000+i%241,12000+i*91%1920]);
split.splice(200,0,[big,big-2,big-1]); // a full row prefix here does not fit the work guard
const cases=[[f,mix],[a,alternate],[b,fractional],[z,small],[zz,small],[f,[[60000,5,9],[4,0,500]]]];
const want=[];
for(const [s,rows] of cases.slice(0,-1)){const o=oracleMaker(s);want.push(...rows.map(o));}
want.push(String(O.residue(Q.evaluateAt(f.q.ast,{n:4,l:0,r:500})))); // only the second row uses small exact range
// Big n with a tiny r: independent integer product for C(60000,k), avoids factorial table.
function choose(n,k){let c=1n;for(let j=1n;j<=k;j++)c=c*(n-k+j)/j;return c;}
const v=Array.from({length:5},(_,i)=>BigInt(i+5)).reduce((acc,k)=>norm(acc+choose(60000n,k)*power(2n,k)*f.weight(k)),0n);
want.splice(want.length-1,0,String(v));
let factN=1n;for(let j=1n;j<=BigInt(big);j++)factN=factN*j%mod;
let invTail=power(factN,mod-2n),two=1n;const prefix=[0n];
for(let k=0;k<=14000;k++){
 const K=BigInt(k),t=factN*invTail%mod*ifac[k]%mod*two%mod;
 prefix.push(norm(prefix.at(-1)+t*f.weight(K)));
 invTail=invTail*(BigInt(big)-K)%mod;two=two*2n%mod;
}
for(const [,l,r] of split){
 if(r<14000)want.push(String(norm(prefix[r+1]-prefix[l])));
 else {
  const a=BigInt(big),x=BigInt(l),y=BigInt(r);
  want.push(String(norm(a*(a-1n)/2n*power(2n,x)*f.weight(x)+a*power(2n,y)*f.weight(y))));
 }
}
cases.push([f,split]);
const guard='int guarded=0;try{dense_weighted({{600000000LL,290000000LL,290000001LL}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("4000000")!=std::string::npos)guarded++;}if(guarded!=1)return 2;';
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-bw-dense-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');
 fs.writeFileSync(src,factory.join('\n')+'\nint main(){'+cases.map(x=>block(...x)).join('')+guard+'}');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS shared binomial prefixes: '+count+' exact small queries; '+want.length+' compiled overlap, duplicate, alternating and rational comparisons with budget guard.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

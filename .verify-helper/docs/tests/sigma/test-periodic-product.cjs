'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const id='periodic-finite-product',MOD=998244353n,U=1000000000000n;
const mod=(x,m=MOD)=>(x%m+m)%m;
function gcd(x,y){while(y)[x,y]=[y,x%y];return x<0n?-x:x;}
function modularPow(x,n){let y=1n;for(x=mod(x);n;n>>=1n,x=x*x%MOD)if(n&1n)y=y*x%MOD;return y;}
function exactFactorChain({L,R,step,at}){
 let n=1n,d=1n;
 for(let k=L;step>0n?k<=R:k>=R;k+=step){const [a,b]=at(k);n*=a;d*=b;const g=gcd(n,d);n/=g;d/=g;}
 return d===1n?String(n):n+'/'+d;
}
// Independent modular oracle: exponent for each individual residue is
// the number of step ordinals in that residue, not a cycle/tail product.
function expectMod({L,R,step,at,period}){
 if(step>0n?L>R:L<R)return 1n;
 const K=(R-L)/step;
 let answer=1n;
 for(let r=0n;r<period&&r<=K;++r){
  const [a,b]=at(L+r*step);
  const count=(K-r)/period+1n;
  answer=answer*modularPow(a*modularPow(b,MOD-2n),count)%MOD;
 }
 return answer;
}
let seed=890761,checks=0;
function draw(d){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return BigInt((seed>>>9)%d);}
const cases=[
 {
  source:'prod((a-3*mod(k,2))^2/2,k,l,r)',names:'a l r',
  decode:([a,L,R])=>({L,R,step:1n,at:k=>[(a-3n*mod(k,2n))**2n,2n],period:2n}),
  random:()=>[draw(8),draw(70),draw(90)],
  wide:[[2n,0n,U],[1n,0n,U],[1n,0n,U-1n],[2n,1n,U],[3n,0n,U],[0n,0n,U],[0n,U-1n,U-1n],[MOD,0n,U],[MOD+3n,0n,U],[5n,0n,U],[0n,U-3n,0n]],
  exactWide:['2','1/2','1','1','0','0','9/2',null,null,null,'1']
 },
 {
  source:'prod(((2+mod(2*k+a,6))*(-1)^(3*k-b)+c)/3,k,l-20,r-25)',names:'a b c l r',
  decode:([a,b,c,l,r])=>({L:l-20n,R:r-25n,step:1n,period:6n,at:k=>[(2n+mod(2n*k+a,6n))*(mod(3n*k-b,2n)?-1n:1n)+c,3n]}),
  random:()=>[draw(16),draw(8),draw(12),draw(70),draw(85)],
  wide:[[1n,2n,3n,0n,U],[0n,0n,2n,0n,U],[2n,3n,0n,0n,U],[U,U,U,0n,U],[U,U,U,U-10n,0n],[U,5n,2n,U-24n,U]]
 },
 {
  source:'prod((mod(5*k+a,8)+1)*(-1)^k for k in range(l,r,3))',names:'a l r',
  decode:([a,L,r])=>({L,R:r-1n,step:3n,period:8n,at:k=>[(1n+mod(5n*k+a,8n))*(mod(k,2n)?-1n:1n),1n]}),
  random:()=>[draw(18),draw(54),draw(100)],
  wide:[[2n,0n,U],[U,12n,U],[U,U-12n,U],[U,U,0n]]
 },
 {
  source:'prod((1+mod(k+a,5))*(-1)^k for k in range(r,l,-2))',names:'r a l',
  decode:([L,a,l])=>({L,R:l+1n,step:-2n,period:5n,at:k=>[(1n+mod(k+a,5n))*(mod(k,2n)?-1n:1n),1n]}),
  random:()=>[draw(110),draw(20),draw(40)],
  wide:[[U,2n,0n],[U-1n,2n,0n],[U,U,U-14n],[0n,0n,U]]
 },
 {
  source:'prod((a-1)/2,k,min(l,r),max(l,r)-1)',names:'a l r',
  decode:([a,l,r])=>({L:l<r?l:r,R:(l>r?l:r)-1n,step:1n,period:1n,at:()=>[a-1n,2n]}),
  random:()=>[draw(9),draw(60),draw(80)],
  wide:[[0n,0n,U],[1n,0n,U],[2n,0n,U],[3n,0n,U],[4n,0n,U],[MOD+1n,0n,U],[1n,U,U]],
  exactWide:[null,'0',null,'1',null,null,'1']
 },
 {
  source:'prod((2+mod((a-2*c)*k+b,6))*(-1)^(c*k+1)/2,k,0,n)',names:'a b c n',
  decode:([a,b,c,R])=>({L:0n,R,step:1n,period:6n,at:k=>[(2n+mod((a-2n*c)*k+b,6n))*(mod(c*k+1n,2n)?-1n:1n),2n]}),
  random:()=>[draw(10),draw(10),draw(8),draw(110)],
  wide:[[0n,0n,0n,U],[1n,3n,7n,U],[6n,6n,0n,U],[2n,0n,1n,U],[U,U,U,U],[6n,0n,0n,U-1n]],
  exactWide:['-1',null,'-1','-1',null,'1']
 }
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-periodic-product-'));
try{
 for(const [i,test] of cases.entries()){
  const small=Array.from({length:144},test.random),total=[...small,...test.wide];
  let analysis;
  for(let start=0;start<total.length;start+=72){
   const rows=total.slice(start,start+72);
   analysis=Q.run(test.source,{mode:'queries',variables:test.names,queries:rows.map(row=>row.join(' ')).join('\n')});
   const plan=analysis.choices.find(x=>x.id===id);
   assert.ok(plan?.proven,test.source);
   if(start<small.length){
    const want=rows.map(test.decode).map(exactFactorChain);
    assert.deepEqual(analysis.values.map(x=>x.error??String(x.value)),want,test.source+' exact');
    const names=test.names.split(' ');
    assert.deepEqual(rows.map(row=>String(Q.evaluateAt(analysis.ast,Object.fromEntries(row.map((v,i)=>[names[i],v]))))),want,test.source+' direct AST');
    checks+=rows.length;
   }else{
    for(const [j,x] of analysis.values.entries()){
     const wanted=test.exactWide?.[j];
     if(typeof wanted==='string')assert.equal(String(x.value),wanted);
     if(wanted===null)assert.match(x.error,/厳密値が大きすぎます/);
     if(x.value!==null){
      const [n,d='1']=String(x.value).split('/');
      assert.equal(mod(BigInt(n)*modularPow(BigInt(d),MOD-2n)),expectMod(test.decode(rows[j])));
     }else assert.match(x.error,/厳密値が大きすぎます/);
    }
    checks+=rows.length;
   }
  }
  const cpp=path.join(tmp,'generated'+i+'.cpp'),binary=path.join(tmp,'generated'+i);
  const code=C.generate(analysis,'auto');assert.match(code,/mint cycle=1,tail=1/);if(i===5)assert.match(code,/std::lcm/);
  fs.writeFileSync(cpp,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',cpp,'-o',binary]);
  const got=cp.execFileSync(binary,{input:total.length+'\n'+total.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:9000}).trim().split('\n');
  assert.deepEqual(got,total.map(test.decode).map(expectMod).map(String),test.source+' modular C++');
  checks+=total.length;
 }
 const cancel=Q.run('prod(2+mod(k,17)-mod(k,17),k,l,r)',{mode:'queries',queries:'1 30000\n1 50000'});
 assert.equal(cancel.choices[0].period,1n);
 assert.equal(String(cancel.values[0].value),String(2n**30000n));
 assert.match(cancel.values[1].error,/厳密値が大きすぎます/);
 const bound=Q.run('prod(1+mod(k,3),k,0,2*n)',{mode:'queries',queries:'1000000000000'});
 assert.match(bound.values[0].error,/端点式/);
 for(const source of [
  'prod(2^k,k,l,r)',
  'prod(k*(mod(k,4)+1),k,l,r)',
  'prod(1+mod(k,n),k,l,r)',
  'prod(1+mod(k,17)+mod(k,19),k,l,r)',
  'prod(mod(k,3)/(a-1),k,l,r)',
  'prod(mod(1/0+k,3),k,l,r)'
 ])assert.ok(!Q.plan(E.parse(source,null)).some(x=>x.id===id),source);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('periodic products: '+checks+' exact and modular comparisons passed');

'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const id='affine-floor-moments',MOD=998244353n,U=1000000000000n;
const mod=a=>(a%MOD+MOD)%MOD;
function pow(a,n){let v=1n;for(a=mod(a);n;n>>=1n,a=a*a%MOD)if(n&1n)v=v*a%MOD;return v;}
function gcd(a,b){a=a<0n?-a:a;while(b)[a,b]=[b,a%b];return a;}
const exact=(a,b)=>{const g=gcd(a,b);return b===g?String(a/g):(a/g)+'/'+(b/g);};
function floor(n,d){if(d<0n){d=-d;n=-n;}return n/d-(n<0n&&n%d!==0n?1n:0n);}
const ceil=(n,d)=>-floor(-n,d);
function countBinomial(n,k){
 let a=1n;
 for(let i=0n;i<k;++i)a=a*(n-i)/(i+1n);
 return a;
}
function sumPolynomialRun(start,step,amount,fn,maxDegree){
 const row=Array.from({length:maxDegree+1},(_,i)=>fn(start+step*BigInt(i)));
 let result=0n;
 for(let k=0;k<=maxDegree;++k){
  result+=row[0]*countBinomial(amount,BigInt(k+1));
  for(let i=0;i<maxDegree-k;++i)row[i]=row[i+1]-row[i];
 }
 return result;
}
// For large widths and a small denominator, partition indices by the
// denominator's residue. Each resulting sequence is an ordinary polynomial,
// so use discrete differences and the binomial summation identity as oracle.
function oracle({L,R,d,fn,degree,den=1n,largeSegments}){
 if(L>R)return [0n,den];
 const width=R-L+1n;
 if(width<=64n){
  let value=0n;for(let i=L;i<=R;++i)value+=fn(i);
  return [value,den];
 }
 if(largeSegments)return [largeSegments.reduce((sum,[l,r,polynomial])=>sum+sumPolynomialRun(l,1n,r-l+1n,polynomial,degree),0n),den];
 const period=d<0n?-d:d;
 assert(period>0n&&period<=64n);
 let value=0n;
 for(let phase=0n;phase<period&&phase<width;++phase)value+=sumPolynomialRun(L+phase,period,(width-1n-phase)/period+1n,fn,degree);
 return [value,den];
}
let seed=91769,count=0;
const rand=n=>{seed=(Math.imul(seed,1103515245)+12345)>>>0;return BigInt((seed>>>8)%n);};
const p1={
 source:'sum((k+1)*floor((a*k+b)/d)^2,k,l,r)',names:'a b d l r',
 make:()=>[rand(20),rand(21),rand(29)+1n,rand(21),rand(71)],
 decode:([a,b,d,L,R])=>({L,R,d,fn:k=>(k+1n)*floor(a*k+b,d)**2n,degree:3,
  largeSegments:a===1n&&b===0n&&d===U&&L===0n&&R===U?[[L,U-1n,()=>0n],[U,U,k=>k+1n]]:null}),
 wide:[[1n,0n,1n,0n,U],[U,U,31n,0n,U],[0n,U,17n,U-150n,U],[U,U,U-1n,U-59n,U],[1n,0n,U,0n,U],[1n,0n,0n,U,U-1n]]
};
const p2={
 source:'sum((2*k^3+3*a)*ceil(((a-17)*k+b-20)/(d-9))^3/7+(k-3)^2*ceil(((a-17)*k+b-20)/(d-9))+a,k,l-20,r-20)',names:'a b d l r',
 make:()=>{const d=rand(30);return [rand(40),rand(40),d===9n?3n:d,rand(35),rand(75)];},
 decode:([a,b,d,L,R])=>({L:L-20n,R:R-20n,d:d-9n,den:7n,degree:6,fn:k=>{
  const y=ceil((a-17n)*k+b-20n,d-9n);return (2n*k**3n+3n*a)*y**3n+7n*((k-3n)**2n*y+a);
 }}),
 wide:[[0n,0n,2n,0n,U],[12n,9n,25n,0n,U],[20n,U,0n,U-64n,U],[U,0n,U,U-45n,U],[15n,20n,8n,0n,U],[17n,20n,7n,0n,U]]
};
const p3={
 source:'sum((floor(((n-5)*k+3)/7)+2*k)^4,k,-3,m-4)',names:'m n',
 make:()=>[rand(70),rand(18)],
 decode:([m,n])=>({L:-3n,R:m-4n,d:7n,degree:4,fn:k=>(floor((n-5n)*k+3n,7n)+2n*k)**4n}),
 wide:[[U,U],[U,5n],[U,0n],[0n,U],[U,7n]]
};
const p4={
 source:'sum(floor(((a-6)*k+b-9)/(d-4))^2,k,l-25,r-25)',names:'a b d l r',
 make:()=>{const d=rand(12);return [rand(16),rand(17),d===4n?1n:d,rand(40),rand(60)];},
 decode:([a,b,d,L,R])=>({L:L-25n,R:R-25n,d:d-4n,degree:2,fn:k=>floor((a-6n)*k+b-9n,d-4n)**2n}),
 wide:[[0n,0n,0n,0n,U],[U,U,33n,U-1234n,U],[7n,9n,11n,0n,U]]
};
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-floor-moments-test-'));
try{
 for(const [i,config] of [p1,p2,p3,p4].entries()){
  const rows=Array.from({length:180},config.make);
  const tests=[...rows,...config.wide];
  let analysis;
  for(let start=0;start<tests.length;start+=60){
   const group=tests.slice(start,start+60);
   analysis=Q.run(config.source,{mode:'queries',variables:config.names,queries:group.map(row=>row.join(' ')).join('\n')});
   assert.ok(analysis.choices.some(c=>c.id===id&&c.proven),config.source);
   const want=group.map(config.decode).map(oracle).map(([s,d])=>exact(s,d));
   assert.deepEqual(analysis.values.map(x=>x.error??String(x.value)),want,config.source+' exact');
   if(start<rows.length){
    const names=config.names.split(' ');
    assert.deepEqual(group.map(row=>String(Q.evaluateAt(analysis.ast,Object.fromEntries(row.map((x,i)=>[names[i],x]))))),want,config.source+' brute engine');
    count+=group.length;
   }
   count+=group.length;
  }
  const source=path.join(tmp,'floor'+i+'.cpp'),output=path.join(tmp,'floor'+i);
  const code=C.generate(analysis,'auto');
  assert.match(code,/fm_moments/);
  fs.writeFileSync(source,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',output]);
  const want=tests.map(config.decode).map(oracle).map(([s,d])=>String(mod(s*pow(d,MOD-2n))));
  const received=cp.execFileSync(output,{input:tests.length+'\n'+tests.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:9000}).trim().split('\n');
  assert.deepEqual(received,want,config.source+' C++ UBSan');
  count+=tests.length;
 }
 const zero=Q.run(p1.source,{mode:'queries',variables:p1.names,queries:'1 2 0 1 2'});
 assert.match(zero.values[0].error,/ゼロ/);
 assert.equal(cp.spawnSync(path.join(tmp,'floor0'),{input:'1\n1 2 0 1 2\n',encoding:'utf8'}).status,1);
 const overflow=Q.run('sum(k*floor((2*a*k+b)/d),k,l,r)',{mode:'queries',variables:p1.names,queries:'1000000000000 0 1 0 10'});
 assert.match(overflow.values[0].error,/10\^12/);
 for(const source of [
  'sum(floor((a*k+b)/d),k,l,r)',
  'sum(k^6*floor((a*k+b)/d),k,l,r)',
  'sum(floor((a*k+b)/(d+k))^2,k,l,r)',
  'sum(k*floor((a*k+b)/d)+ceil((a*k+b)/d)^2,k,l,r)',
  'sum((k+1)/(a-1)*floor((a*k+b)/d)^2,k,l,r)'
 ])assert.ok(!Q.plan(E.parse(source,null)).some(x=>x.id===id),source);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('affine floor moments: '+count+' exact, brute and modular comparisons passed');

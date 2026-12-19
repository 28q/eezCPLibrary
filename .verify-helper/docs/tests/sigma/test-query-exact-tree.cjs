'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js')),T=require(path.join(dir,'sigma-query-exact-tree.js'));
const M=998244353n,U=1000000000000n;
const F='sum((k+1)*floor((k+1)/2)^2,k,0,n)';
const G='sum(sum(abs(i-j)^3,j,0,m),i,0,n)';
const P='prod((2-3*mod(k,2))^2/2,k,0,m)';
const mod=x=>(x%M+M)%M;
function pow(x,n){let y=1n;for(x=mod(x);n;n>>=1n,x=x*x%M)if(n&1n)y=y*x%M;return y;}
function gcd(x,y){while(y)[x,y]=[y,x%y];return x<0n?-x:x;}
const exact=(a,b)=>{if(b<0n){a=-a;b=-b;}const g=gcd(a,b);return b===g?String(a/g):(a/g)+'/'+(b/g);};
const S2=x=>x*(x+1n)*(2n*x+1n)/6n;
const S3=x=>(x*(x+1n)/2n)**2n;
const S4=x=>x*(x+1n)*(2n*x+1n)*(3n*x*x+3n*x-1n)/30n;
const H=x=>x>0n?(x+1n)*S3(x)-S4(x):0n;
// Closed forms use parity and two cumulative cube sums, independently of
// geometric block, reciprocal floor, or piecewise-polynomial evaluation.
function parts(n,m){
 const f=2n*S3((n+1n)/2n)+2n*S3(n/2n)+S2(n/2n);
 const g=H(n)+H(m)-H(n-m-1n)-H(m-n-1n);
 const p=m%2n?1n:2n;
 return [f,g,p];
}
let seed=290701,checks=0;
function draw(n){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return BigInt((seed>>>7)%n);}
const variants=[
 {source:F+'+'+G+'-'+P,transform:([f,g,p])=>[f+g-p,1n]},
 {source:'-('+F+'/2-'+G+')*'+P,transform:([f,g,p])=>[(2n*g-f)*p,2n]},
 {source:'(1+'+G+')/('+P+'+9)-'+F+'/7',transform:([f,g,p])=>[7n*(1n+g)-f*(p+9n),7n*(p+9n)]}
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-exact-tree-test-'));
try{
 for(const [k,test] of variants.entries()){
  const small=[[20n,24n],...Array.from({length:70},()=>[draw(32),draw(37)])];
  const wide=[[U,U],[U,0n],[0n,U-1n],[U-100n,U-3n],[U-51n,U-150n],[12n,U]];
  const all=[...small,...wide];
  for(let start=0;start<all.length;start+=small.length){
   const rows=all.slice(start,start+small.length);
   const data=Q.run(test.source,{mode:'queries',variables:'m n',queries:rows.map(([n,m])=>m+' '+n).join('\n')});
   assert.equal(data.choices[0].id,'compose');
   const expected=rows.map(([n,m])=>parts(n,m)).map(test.transform).map(([a,b])=>exact(a,b));
   assert.deepEqual(data.values.map(x=>x.error??String(x.value)),expected,test.source);
   if(start===0)assert.deepEqual(rows.map(([n,m])=>String(Q.evaluateAt(data.ast,{n,m}))),expected);
   checks+=rows.length;
  }
  const data=Q.run(test.source,{mode:'queries',variables:'m n',queries:'0 0'});
  const src=path.join(tmp,'compose'+k+'.cpp'),bin=path.join(tmp,'compose'+k);
  const code=C.generate(data,'auto');
  fs.writeFileSync(src,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',bin]);
  const actual=cp.execFileSync(bin,{input:all.length+'\n'+all.map(([n,m])=>m+' '+n).join('\n')+'\n',encoding:'utf8',timeout:9000}).trim().split('\n');
  const wanted=all.map(([n,m])=>parts(n,m)).map(test.transform).map(([a,b])=>String(mod(a*pow(b,M-2n))));
  assert.deepEqual(actual,wanted,test.source+' compiled queries');
  checks+=all.length;
 }
 const zero=Q.run(F+'/('+P+'-1)',{mode:'queries',queries:'1000000000000 999999999999'});
 assert.match(zero.values[0].error,/ゼロ/);
 const nonunit=Q.run(F+'/998244353',{mode:'queries',queries:'1000000000000'});
 assert.equal(String(nonunit.values[0].value),exact(parts(U,0n)[0],M));
 assert.equal(nonunit.values[0].value.b,M);
 const smallValid=Q.run('sum(2^k,k,0,n-2)+'+F,{mode:'queries',queries:'0\n1'});
 assert.deepEqual(smallValid.values.map(x=>x.error??String(x.value)),['0','2']);
 const fallback=Q.run(F+'+sum(divisors(k),k,1,n)',{mode:'queries',queries:'1000000000000'});
 assert.match(fallback.values[0].error,/直接検算/);
 // Structural checks: recursively preserve projected coordinate order, and
 // never turn a modular-only child into an exact preview.
 const plan={id:'project-check',kind:'project',coordinates:['y','x'],child:{id:'compose',op:'-',
  parts:[{choice:{id:'known'}},{choice:{id:'polynomial',terms:[{coefficient:E.q(3),powers:{m:1}}]}}]}};
 const resolve=T.compile([plan],{known:(p,env)=>E.q(env.n).mul(2)});
 assert.equal(String(resolve({x:8n,y:20n})),'16');
 assert.equal(T.compile([plan],{}),null);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('exact query composition: '+checks+' independent exact and generated modular comparisons passed');

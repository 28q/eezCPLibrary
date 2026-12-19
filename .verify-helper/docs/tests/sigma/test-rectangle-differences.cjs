'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=process.argv[2]?path.resolve(process.argv[2]):fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const E=require(path.join(dir,'engine.js')),Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const id='rectangle-difference-kernel',Mod=998244353n,U=1000000000000n;
const min=(a,b)=>a<b?a:b,max=(a,b)=>a>b?a:b,abs=x=>x<0n?-x:x;
const mod=x=>(x%Mod+Mod)%Mod;
function exp(x,n){let y=1n;for(x=mod(x);n;n>>=1n,x=x*x%Mod)if(n&1n)y=y*x%Mod;return y;}
function gcd(a,b){a=abs(a);while(b)[a,b]=[b,a%b];return a;}
const exact=(a,b)=>{const g=gcd(a,b);return b===g?String(a/g):(a/g)+'/'+(b/g);};
let seed=546789,checks=0;
function rand(n){seed=(Math.imul(seed,1103515245)+12345)>>>0;return BigInt((seed>>>10)%n);}
function brute({A,B,C,D,evalPair,den=1n}){
 let total=0n;for(let i=A;i<=B;++i)for(let j=C;j<=D;++j)total+=evalPair(i,j);
 return [total,den];
}
// An independent closed form for sums of positive-part cubes over a
// rectangle: H(t)=sum_{x=1}^t (t+1-x)*x^3, with a four-corner difference.
function H(t){
 if(t<1n)return 0n;
 const s3=(t*(t+1n)/2n)**2n;
 const s4=t*(t+1n)*(2n*t+1n)*(3n*t*t+3n*t-1n)/30n;
 return (t+1n)*s3-s4;
}
function positiveCubes(A,B,C,D){return H(B-C)-H(A-1n-C)-H(B-D-1n)+H(A-D-2n);}
function oracle(view){
 const {A,B,C,D,evalPair,den=1n,abs3,windows,closed}=view;
 if(A>B||C>D)return [0n,den];
 if(closed)return [closed(),den];
 if(abs3)return [positiveCubes(A,B,C,D)+positiveCubes(C,D,A,B),den];
 if(windows){
  let sum=0n;
  const [lo,hi]=windows;
  for(let x=lo;x<=hi;++x){
   const first=max(A,C+x),last=min(B,D+x);
   if(first<=last)sum+=(last-first+1n)*evalPair(x,0n);
  }
  return [sum,den];
 }
 return brute(view);
}
const configs=[
 {
  source:'sum(sum(max(0,min(i+a,j+b)-max(i,j)+1)^2,j,0,m),i,0,n)',names:'n m a b',
  make:()=>[rand(21),rand(22),rand(11),rand(15)],
  decode:([B,D,a,b])=>({A:0n,B,C:0n,D,evalPair:(i,j)=>max(0n,min(i+a,j+b)-max(i,j)+1n)**2n,windows:[-a,b]}),
  wide:[[U,U,0n,0n],[U,U,3n,9n],[U,U-100n,3n,9n],[0n,U,7n,10n],[U,0n,7n,10n]]
 },
 {
  source:'sum(sum(abs(i-j)^3,j,c-29,d-29),i,a-23,b-23)',names:'a b c d',
  make:()=>[rand(26),rand(60),rand(33),rand(60)],
  decode:([a,b,c,d])=>({A:a-23n,B:b-23n,C:c-29n,D:d-29n,evalPair:(i,j)=>abs(i-j)**3n,abs3:true}),
  wide:[[0n,U,0n,U],[1n,U,0n,1n],[U,U,0n,U],[U,0n,0n,U],[0n,U-1000n,U-80n,U]]
 },
 {
  source:'sum(sum(max(0,h-abs(2*i-2*j+1))^2*(i-j-2)/3,j,lc-17,rc-17),i,la-21,ra-21)',names:'h la ra lc rc',
  make:()=>[rand(20),rand(30),rand(50),rand(34),rand(57)],
  decode:([h,a,b,c,d])=>({A:a-21n,B:b-21n,C:c-17n,D:d-17n,den:3n,evalPair:(i,j)=>max(0n,h-abs(2n*i-2n*j+1n))**2n*(i-j-2n),windows:[-h,h]}),
  wide:[[9n,0n,U,0n,U],[20n,0n,U,0n,U-33n],[0n,0n,U,0n,U],[63n,10n,U,60n,U],[7n,0n,17n,U-5n,U]]
 },
 {
  source:'sum(sum((max(3*i-j,j+i)-i-j)^2/2+min(0,i-j),j,c,d),i,a,b)',names:'a b c d',
  make:()=>[rand(19),rand(32),rand(15),rand(41)],
  decode:([A,B,C,D])=>({A,B,C,D,den:2n,evalPair:(i,j)=>(max(3n*i-j,j+i)-i-j)**2n+2n*min(0n,i-j)}),
  wide:[[U-11n,U,0n,23n],[0n,45n,U-9n,U]]
 },
 {
  source:'sum(sum(min(i,j)-j,j,1,m),i,1,n)',names:'m n',
  make:()=>[rand(25),rand(25)],
  decode:([D,B])=>({A:1n,B,C:1n,D,evalPair:(i,j)=>min(i,j)-j,
    closed:()=>{const K=min(B,D);return -(K*D*(D+1n)-(2n*D+1n)*K*(K+1n)/2n+K*(K+1n)*(2n*K+1n)/6n)/2n;}}),
  wide:[[U,U],[1n,U],[U,1n],[U,U-1n],[U-1n,U]]
 }
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-rectangle-differences-'));
try{
 for(const [k,test] of configs.entries()){
  const sample=Array.from({length:144},test.make);
  const all=[...sample,...test.wide];
  let analysis;
  for(let i=0;i<all.length;i+=72){
   const rows=all.slice(i,i+72);
   analysis=Q.run(test.source,{mode:'queries',variables:test.names,queries:rows.map(row=>row.join(' ')).join('\n')});
   assert.ok(analysis.choices.some(p=>p.id===id&&p.proven),test.source);
   const want=rows.map(test.decode).map(oracle).map(([a,b])=>exact(a,b));
   if(i<sample.length){
    assert.deepEqual(rows.map(test.decode).map(brute).map(([a,b])=>exact(a,b)),want,test.source+' independent closed form');
    const names=test.names.split(' ');
    assert.deepEqual(rows.map(row=>String(Q.evaluateAt(analysis.ast,Object.fromEntries(row.map((x,i)=>[names[i],x]))))),want,test.source+' AST evaluator');
    checks+=rows.length;
   }
   assert.deepEqual(analysis.values.map(v=>v.error??String(v.value)),want,test.source+' exact preview');
   checks+=rows.length;
  }
  const cpp=path.join(tmp,'generated'+k+'.cpp'),program=path.join(tmp,'generated'+k);
  const code=C.generate(analysis,'auto');assert.match(code,/rd_line/);
  fs.writeFileSync(cpp,code);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',cpp,'-o',program]);
  const values=cp.execFileSync(program,{input:all.length+'\n'+all.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:9000}).trim().split('\n');
  assert.deepEqual(values,all.map(test.decode).map(oracle).map(([a,b])=>String(mod(a*exp(b,Mod-2n)))),test.source+' modular C++');
  checks+=all.length;
 }
 for(const source of [
  'sum(sum(abs(i+j),j,0,m),i,0,n)',
  'sum(sum(abs(i-j)+i,j,0,m),i,0,n)',
  'sum(sum(max(i-j,j),j,0,m),i,0,n)',
  'sum(sum(abs(i*i-j*j),j,0,m),i,0,n)',
  'sum(sum(abs(i-j),j,0,i),i,0,n)',
  'sum(sum(max(0,abs(i-j)^2-1),j,0,m),i,0,n)'
 ])assert.ok(!Q.plan(E.parse(source,null)).some(p=>p.id===id),source);
 const literal=Q.run('sum(sum(max(0,(i-j)*1000000000-a),j,-m,m),i,-n,n)',{mode:'queries',variables:'n m a',queries:'2 4 5\n1 1 1000000000'});
 assert.ok(literal.values.every(x=>x.error===null));
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('rectangle difference kernels: '+checks+' exact, brute and modular comparisons passed');

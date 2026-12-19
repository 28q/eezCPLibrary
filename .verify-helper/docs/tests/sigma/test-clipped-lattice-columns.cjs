'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),P=load('sigma-piecewise.js'),O=load('optimize.js');
const s='sum(sum(1,j,max(-d,b-r+abs(i-a)),min(u,b+r-abs(i-a))),i,-l,h)';
const w=s.replace('sum(1,j,','sum((i^2+2*i+3)/3,j,');
const skew='sum(sum(i+2,j,max(0,t-2*i),min(u,s-i)),i,-l,n)';
const key=['a','b','d','h','l','r','u'],sk=['n','l','s','t','u'];
const named=(keys,xs)=>Object.fromEntries(keys.map((x,i)=>[x,xs[i]]));
const p=P.match(E.parse(s,null)),wp=P.match(E.parse(w,null)),sp=P.match(E.parse(skew,null));
A.ok(p.nestedColumns&&wp.nestedColumns&&sp.nestedColumns);
A.equal(p.vars.length,7);A.ok(p.lines.length<=13);
const x='sum(sum(1,j,b+i,c-i),i,0,n)';
A.equal(P.match(E.parse(x,null)),null);
A.ok(Q.run(x,{mode:'queries'}).choices.some(p=>p.id==='nested-affine-clip'));
for(const x of [
 'sum(sum(j,j,max(-d,b-r+abs(i-a)),min(u,b+r-abs(i-a))),i,-l,h)',
 'sum(sum(1,j,min(-d,b-r+abs(i-a)),min(u,b+r-abs(i-a))),i,-l,h)',
 'sum(sum(1,j,max(-d,b-r+abs(i-a)),max(u,b+r-abs(i-a))),i,-l,h)',
 'sum(sum(1/n,j,max(0,-r+abs(i)),min(m,r-abs(i))),i,0,n)',
 'sum(sum(1,j,max(j,-r+abs(i)),min(m,r-abs(i))),i,0,n)',
 'sum(sum(1,i,max(0,-r+abs(i)),min(m,r-abs(i))),i,0,n)',
 'sum(sum(1,j,max(0,floor(i/2)),min(m,r-i)),i,0,n)'
])A.equal(P.match(E.parse(x,null)),null,x);
let state=821;
const random=n=>((state=(Math.imul(1664525,state)+1013904223)>>>0)>>>8)%n;
// Independent point membership, not endpoint min/max or envelope columns.
function diamond([a,b,d,h,l,r,u]){
 let count=0n,tripled=0n;
 for(let i=-l;i<=h;i++)for(let j=-d;j<=u;j++)if(Math.abs(i-a)+Math.abs(j-b)<=r){
  count++;tripled+=BigInt(i*i+2*i+3);
 }
 return [E.q(count),new E.Q(tripled,3)];
}
function strip([n,l,s,t,u]){
 let value=0n;for(let i=-l;i<=n;i++)for(let j=0;j<=u;j++)if(2*i+j>=t&&i+j<=s)value+=BigInt(i+2);
 return E.q(value);
}
const rows=[[0,0,0,0,0,0,0],[3,2,0,0,0,0,0],[0,0,0,4,0,4,0],[2,1,3,6,4,5,7],[0,0,10,10,10,5,10]];
for(let i=0;i<540;i++)rows.push(Array.from({length:7},()=>random(12)));
const strips=Array.from({length:210},()=>Array.from({length:5},()=>random(17)));
for(const x of rows){
 const [a,b]=diamond(x),env=named(key,x);
 A.equal(String(P.evaluate(p,env)),String(a));A.equal(String(P.evaluate(wp,env)),String(b));
}
for(const x of strips)A.equal(String(P.evaluate(sp,named(sk,x))),String(strip(x)));
const R=1000000000000n;
const huge=[
 [0n,0n,R,R,R,R,R], // full diamond
 [0n,0n,0n,R,0n,R,R], // first-quadrant triangle
 [1n,1n,5n,6n,4n,R,7n], // ball contains the rectangle
 [R,R,3n,7n,5n,9n,4n], // strictly disjoint
];
const squareSum=x=>x*(x+1n)*(2n*x+1n)/6n,cubeSum=x=>(x*(x+1n)/2n)**2n;
const count=2n*R*(R+1n)+1n,quad=(R+1n)*(R+2n)/2n;
const m2=2n*((2n*R+1n)*squareSum(R)-2n*cubeSum(R));
const q1=squareSum(R)*(R+1n)-cubeSum(R)+3n*quad+2n*(R*(R+1n)**2n/2n-squareSum(R));
let fullbox=0n;for(let i=-4n;i<=6n;i++)fullbox+=(i*i+2n*i+3n)*13n;
const hugePlain=[E.q(count),E.q(quad),E.q(143),E.q(0)];
const hugeWeighted=[new E.Q(m2+3n*count,3),new E.Q(q1,3),new E.Q(fullbox,3),E.q(0)];
for(let i=0;i<huge.length;i++){
 const env=named(key,huge[i]);A.equal(String(P.evaluate(p,env)),String(hugePlain[i]));A.equal(String(P.evaluate(wp,env)),String(hugeWeighted[i]));
}
const preview=Q.run(s,{mode:'queries',queries:'2 1 3 6 4 5 7\n0 0 10 10 10 5 10\n'+huge[0].join(' ')});
A.equal(preview.choices[0].nestedColumns,true);
A.deepEqual(preview.values.map(x=>String(x.value)),['59','61',String(count)]);
const code=(s,name,variables)=>C.queries(Q.run(s,{mode:'queries',variables}),p.id,'queries',false,name).code;
const v=rr=>'{'+rr.map(x=>'{'+x.map(y=>y+'LL').join(',')+'}').join(',')+'}';
const srcCode=[code(s,'diamond_count',key.join(' ')),code(w,'diamond_weight',key.join(' ')),code(skew,'skew_strip',sk.join(' '))];
A.match(srcCode[0],/pw_abs/);A.doesNotMatch(srcCode[0],/prefix-nd/);
const main='int main(){for(int v:diamond_count('+v(rows.concat(huge))+'))std::cout<<v<<"\\n";'+
 'for(int v:diamond_weight('+v(rows.concat(huge))+'))std::cout<<v<<"\\n";'+
 'for(int v:skew_strip('+v(strips)+'))std::cout<<v<<"\\n";'+
 'try{diamond_count({{1000000000001LL,0,0,0,0,0,0}});return 2;}catch(const std::runtime_error&){} }';
const wanted=rows.map(x=>diamond(x)[0]).concat(hugePlain,rows.map(x=>diamond(x)[1]),hugeWeighted,strips.map(strip)).map(x=>String(O.residue(x)));
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-clipped-columns-'));
try{
 const cpp=path.join(dir,'verify.cpp'),bin=path.join(dir,'verify');fs.writeFileSync(cpp,srcCode.join('\n')+'\n'+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',cpp,'-o',bin],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(bin,{encoding:'utf8'}).trim().split(/\s+/),wanted);
 console.log('PASS clipped lattice columns:',wanted.length,'independent exact and C++ comparisons, including signed/rational weights, empty columns, and endpoints 10^12.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

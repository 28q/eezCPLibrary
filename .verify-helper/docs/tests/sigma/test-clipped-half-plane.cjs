'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),H=load('sigma-floor-moments.js').clippedHalfPlane;
const plus='sum(sum(1,j,-d,min(u,floor((b*i+c)/a))),i,-l,r)';
const minus='sum(sum(1,j,-d,min(floor((-b*i-c)/a),u)),i,-l,r)';
const changing='sum(sum(1,j,d-u,min(u,floor(((b-e)*i-c)/a))),i,-l,r)';
const emptyX='sum(sum(1,j,-d,min(u,floor((b*i+c)/a))),i,l,-r)';
const aBad='sum(sum(1,j,-d,min(u,floor((b*i+c)/(a-f)))),i,-l,r)';
const boundBad='sum(sum(1,j,-d,min(u,floor((b*i+2*c)/a))),i,-l,r)';
const col=['a','b','c','d','l','r','u'],varcol=['a','b','c','d','e','l','r','u'];
const modulo=998244353n,norm=x=>String((x%modulo+modulo)%modulo);
const env=(keys,x)=>Object.fromEntries(keys.map((k,i)=>[k,x[i]]));
const plan=s=>H.match(E.parse(s,null)),qp=plan(plus),qm=plan(minus),qv=plan(changing),qe=plan(emptyX),bad=plan(aBad),overflow=plan(boundBad);
for(const p of [qp,qm,qv,qe,bad,overflow])A.ok(p&&p.proven);
function brute(x,Acoef,B,C,D,U,L,R){
 let count=0n;
 for(let i=L;i<=R;i++)for(let j=D;j<=U;j++)if(Acoef*j<=B*i+C)count++;
 return count;
}
const plusOracle=x=>{const [a,b,c,d,l,r,u]=x;return brute(x,a,b,c,-d,u,-l,r);};
const minusOracle=x=>{const [a,b,c,d,l,r,u]=x;return brute(x,a,-b,-c,-d,u,-l,r);};
const variableOracle=x=>{const [a,b,c,d,e,l,r,u]=x;return brute(x,a,b-e,-c,d-u,u,-l,r);};
let seed=711;const rand=n=>((seed=(Math.imul(seed,1664525)+1013904223)>>>0)>>>6)%n;
const vals=[[3,4,2,2,4,5,7],[2,1,0,0,0,10,10],[1,0,0,0,0,0,0],[3,0,1,4,2,3,0],[2,1,0,1,0,0,0]];
for(let i=0;i<480;i++)vals.push([1+rand(8),rand(13),rand(11),rand(8),rand(8),rand(8),rand(9)]);
const varRows=[[2,4,1,0,4,4,4,0],[2,0,0,1,0,2,4,0],[8,4,8,4,10,2,3,1]];
for(let i=0;i<430;i++)varRows.push([1+rand(11),rand(10),rand(10),rand(12),rand(10),rand(7),rand(7),rand(8)]);
for(const x of vals){A.equal(String(H.evalAt(qp,env(col,x))),String(plusOracle(x)));A.equal(String(H.evalAt(qm,env(col,x))),String(minusOracle(x)));}
for(const x of varRows)A.equal(String(H.evalAt(qv,env(varcol,x))),String(variableOracle(x)));
A.equal(String(H.evalAt(qe,env(col,[0,3,6,2,1,1,4]))),'0');
A.equal(String(H.evalAt(qv,env(varcol,[1,0,0,3,0,1,1,1]))),'0');
A.throws(()=>H.evalAt(qp,env(col,[0,0,0,0,0,0,0])),/正の整数/);
A.throws(()=>H.evalAt(bad,{a:0,f:1,b:2,c:3,d:1,l:1,r:1,u:2}),/正の整数/);
A.throws(()=>H.evalAt(overflow,{a:1,b:2,c:1000000000000n,d:1,l:1,r:1,u:2}),/10¹²/);
for(const s of [
 'sum(sum(j,j,-d,min(u,floor((b*i+c)/a))),i,-l,r)',
 'sum(sum(1,j,-d,max(u,floor((b*i+c)/a))),i,-l,r)',
 'sum(sum(1,j,-d,min(u,ceil((b*i+c)/a))),i,-l,r)',
 'sum(sum(1,j,-d,min(u,floor((b*i+c)/(a+i)))),i,-l,r)',
 'sum(sum(1,j,-d+i,min(u,floor((b*i+c)/a))),i,-l,r)',
 'sum(sum(1,j,-d,min(u+i,floor((b*i+c)/a))),i,-l,r)',
 'sum(sum(1,j,-d,min(u,floor((b*i+c)/0))),i,-l,r)',
 'sum(sum(1,j,-d,min(u,floor((b*i+c)/(-2)))),i,-l,r)',
 'sum(sum(1,i,-d,min(u,floor((b*i+c)/a))),i,-l,r)',
 'sum(sum(1,j,-d,min(u,floor((b*i+j)/a))),i,-l,r)',
 'sum(sum(1,j,-d,min(u,floor((b*i*i+c)/a))),i,-l,r)'
])A.equal(plan(s),null,s);
const T=1000000000000n,W=2n*T+1n,M=T/2n;
const plusLarge=[
 [[T,T,1n,T,T,T,T],W*(W+1n)/2n], // shifted squares still have weak diagonal
 [[2n,1n,0n,0n,0n,T,T],(M+1n)**2n],
 [[T,T-1n,0n,0n,0n,T,T],1n+T*(T+1n)/2n],
 [[T,0n,0n,T,T,T,T],W*(T+1n)],
 [[1n,0n,0n,0n,T,T,0n],W],
 [[1n,T,T,T,T,T,T],(T+1n)*W+T+2n],
];
// f(5q+i)=3q+floor((3i+2)/5), nonnegative below the upper cap.
let periodic=0n;for(let i=0n;i<5n;i++){const n=(T-i)/5n+1n;periodic+=3n*n*(n-1n)/2n+n*((3n*i+2n)/5n+1n);}
plusLarge.push([[5n,3n,2n,0n,0n,T,T],periodic]);
const minusLarge=[
 [[T,T,1n,T,T,T,T],W*(W-1n)/2n], // strict reflected diagonal
 [[2n,0n,1n,T,T,T,T],W*T],
 [[T,T,0n,T,T,T,T],W*(W+1n)/2n],
];
for(const [x,y] of plusLarge)A.equal(String(H.evalAt(qp,env(col,x))),String(y));
for(const [x,y] of minusLarge)A.equal(String(H.evalAt(qm,env(col,x))),String(y));
const preview=Q.run(plus,{mode:'queries',queries:'3 4 2 2 4 5 7\n2 1 0 0 0 10 10\n'+plusLarge[0][0].join(' ')});
A.equal(preview.choices[0].id,H.ID);A.equal(preview.choices[0].proven,true);
A.deepEqual(preview.values.map(x=>String(x.value)),['43','36',String(plusLarge[0][1])]);
const code=(s,name)=>C.queries(Q.run(s,{mode:'queries'}),H.ID,'queries',false,name).code;
const list=rows=>'{'+rows.map(x=>'{'+x.map(y=>y+'LL').join(',')+'}').join(',')+'}';
const cpp=[code(plus,'hp_pos'),code(minus,'hp_neg'),code(changing,'hp_switch'),code(emptyX,'hp_empty'),
 code(aBad,'hp_negative_a'),code(boundBad,'hp_bound')];
A.match(cpp[0],/hp_floor_sum/);
const xr=vals.concat(plusLarge.map(x=>x[0])),yr=vals.concat(minusLarge.map(x=>x[0]));
const wanted=vals.map(plusOracle).concat(plusLarge.map(x=>x[1]),vals.map(minusOracle),minusLarge.map(x=>x[1]),varRows.map(variableOracle),[0n]).map(norm);
cpp.push('int main(){for(int v:hp_pos('+list(xr)+'))std::cout<<v<<"\\n";for(int v:hp_neg('+list(yr)+'))std::cout<<v<<"\\n";'+
 'for(int v:hp_switch('+list(varRows)+'))std::cout<<v<<"\\n";for(int v:hp_empty({{0,3,6,2,1,1,4}}))std::cout<<v<<"\\n";'+
 'int rejects=0;try{hp_pos({{0,0,0,0,0,0,0}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("A > 0")!=std::string::npos)rejects++;}'+
 'try{hp_negative_a({{0,2,3,1,1,1,1,2}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("A > 0")!=std::string::npos)rejects++;}'+
 'try{hp_bound({{1,2,1000000000000LL,1,1,1,2}});}catch(const std::runtime_error&){rejects++;}if(rejects!=3)return 2;}');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-half-plane-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,cpp.join('\n'));
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),wanted);
 console.log('PASS clipped rational half-plane:',wanted.length,'exact and compiled direct lattice / independent large formula comparisons plus A/domain guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

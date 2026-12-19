'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const Q=require('./queries'),CPP=require('./code-output');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-poly-array-')),mod=998244353n,N=100;
function residue(x){return Number((x%mod+mod)%mod);}
function inv(x){let a=1n;for(let y=mod-2n;y;y>>=1n,x=x*x%mod)if(y&1n)a=a*x%mod;return a;}
function rng(){state=(state*1664525+1013904223)>>>0;return state;}
let state=313,data=[];
for(let i=0;i<N;++i)data.push((i%8===0?mod:1n)*BigInt((rng()%199)-99));
let source='',driver='',checks=0;
function generate(expr,f,cfg={}){
 const out=Q.analyze(expr,{array:data.join(' '),...cfg}),plan=out.choices.find(x=>x.id==='array-polynomial-moments');
 assert.ok(plan,expr);assert.equal(out.choices[0].id,plan.id);assert.equal(plan.array,true);
 const x=CPP.queries(out,'auto','queries',false,f);
 assert.throws(()=>CPP.queries(out,'auto','grid',false,f),/矩形全表/);
 source+=x.code;return out;
}
function batch(f,astResult,points,reference,divisor=1n){
 const vectors=points.map(x=>'{'+astResult.variables.map(name=>x[name]).join(',')+'}'),values=[];
 for(const env of points){
  const want=reference(env);
  const exact=Q.evaluateAt(astResult.ast,env,data);
  assert.equal(exact.a*divisor,want*exact.b,JSON.stringify(env)); // independent exact arithmetic
  values.push(residue(want*inv(divisor)));++checks;
 }
 driver+='if('+f+'(data,{'+vectors.join(',')+'})!=std::vector<int>{'+values.join(',')+'})return '+(++testId)+';\n';
}
let testId=0;
const weighted=generate('sum((k-l+1)^2*A[k],k,l,r)','range_weighted',{variables:'r l'});
function weightedOracle({l,r}){let a=0n;for(let k=l;k<=r;++k)a+=BigInt(k-l+1)**2n*data[k];return a;}
batch('range_weighted',weighted,[{l:0,r:0},{l:99,r:99},{l:80,r:81},{l:17,r:16}],weightedOracle);
const rows=Array.from({length:330},()=>{const a=rng()%N,b=rng()%N;return {l:Math.min(a,b),r:Math.max(a,b)};});
batch('range_weighted',weighted,rows,weightedOracle);
const mixed=generate('sum(((k-l+a)^2 * array(k)^2 + 3 * array(k) - 2) / 7,k,l+1,r-1)','range_mixed');
batch('range_mixed',mixed,[{l:0,r:0,a:0},{l:5,r:6,a:9},{l:98,r:100,a:0},...rows.map(x=>({...x,a:rng()%100}))],({l,r,a})=>{
 let v=0n;for(let k=l+1;k<r;++k)v+=BigInt(k-l+a)**2n*data[k]**2n+3n*data[k]-2n;
 return v;
},7n);
const rem=generate('sum((array(k)-array(k))^2+array(k)^0,k,min(l,m),max(l,m))','range_cancelled');
batch('range_cancelled',rem,rows.map(({l,r})=>({l:r,m:l})),({l,m})=>BigInt(Math.abs(l-m)+1));
const bound=generate('sum((k-a)^2*array(k),k,3,8)','range_fixed',{parameters:'a=2'});
batch('range_fixed',bound,[{n:0},{n:1000000000000}],()=>data.slice(3,9).reduce((z,x,i)=>z+BigInt(i+1)**2n*x,0n));
const misleading=[
 'sum((A[k+1])^2,k,l,r)', 'sum(A[k]/(k-l),k,l,r)', 'sum(A[k]/998244353,k,l,r)',
 'sum(A[k]^9,k,l,r)', 'sum(floor(A[k]/2),k,l,r)', 'sum(A[k],k,n,m)'
];
for(const s of misleading)assert.ok(!Q.analyze(s).choices.some(x=>x.id==='array-polynomial-moments'),s);
driver+=String.raw`
{
 std::vector<long long> large(262144,2);
 std::vector<eez_sigma_range_weighted_query> query;
 std::vector<int> expect;
 for(int j=0;j<150000;++j){
   int l=j%16384,r=262143-(j*19%16384);
   query.push_back({r,l});
   long long w=r-l+1;
   expect.push_back((2*w*(w+1)*(2*w+1)/6)%998244353);
 }
 if(range_weighted(large,query)!=expect)return 104;
 bool bad=false;try{auto ignored=range_weighted(data,{{100,0}});}catch(const std::runtime_error&){bad=true;}
 if(!bad||!range_weighted({},{{4,5}}).empty()&&range_weighted({},{{4,5}})!=std::vector<int>{0})return 105;
}
`;
try{
 const inFile=path.join(dir,'test.cpp'),bin=path.join(dir,'test');
 fs.writeFileSync(inFile,source+'\nint main(){std::vector<long long> data={'+data.map(x=>x+'LL').join(',')+'};\n'+driver+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',inFile,'-o',bin],{timeout:120000});
 const start=Date.now();cp.execFileSync(bin,[],{timeout:30000});
 console.log('PASS: '+checks+' independent exact evaluated and generated results, 150,000 large-range closed-form comparisons; executable '+(Date.now()-start)+' ms.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

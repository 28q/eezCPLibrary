'use strict';
const assert=require('node:assert/strict'), fs=require('node:fs'), os=require('node:os'), path=require('node:path'), cp=require('node:child_process');
const js=process.argv[2]||__dirname, load=n=>require(path.resolve(js,n));
const Q=load('queries.js'), C=load('query-cpp.js'), E=load('engine.js');
const mod=998244353n, plan='signed-affine-floor-sum';
const rem=x=>Number(((x%mod)+mod)%mod);
let seed=98723;
const rand=n=>(seed=seed*48271%2147483647)%n;
const sample=(source,point,order='')=>Q.analyze(source,{queries:point,variables:order});
const get=r=>{const v=r.values[0];if(v.error)throw Error(v.error);return v.value.a;};
const bad=['sum(floor((k*k+b)/d),k,1,n)','sum(ceil((k+b)/k),k,1,n)',
  'sum(ceil((a*b*k+1)/d),k,1,n)','sum(ceil((k+1)/d),k,1,n*n)',
  'sum(floor((k+1/2)/d),k,1,n)'];
for(const s of bad)assert(!sample(s).choices.some(x=>x.id.includes(plan)),s);
const legacy=sample('sum(floor((3*k+2)/m),k,0,n-1)','5 4');
assert.equal(legacy.choices[0].id,'floor-sum');
const captured=sample('sum(floor((k+n)/m),k,0,n-1)','3 2');
assert(!captured.choices.some(x=>x.id==='floor-sum'));
assert.equal(get(captured),5n);

const cases=[];
function add(source,names,rows,oracle){
 const r=sample(source,rows[0].join(' '),names);
 assert(r.choices.some(x=>x.id===plan),source);
 for(const row of rows){
  const r=sample(source,row.join(' '),names),exact=oracle(...row);
  assert.equal(get(r),exact,source+': '+row);
 }
 cases.push({r,rows,oracle});
}
function naive(a,b,d,l,r,ceil){
 let s=0n;
 for(let k=l;k<=r;k++){
  let num=BigInt(a)*BigInt(k)+BigInt(b),den=BigInt(d);
  if(den<0n){den=-den;num=-num;}
  const truncated=num/den;
  s+=truncated+(num%den?(ceil&&num>0n?1n:!ceil&&num<0n?-1n:0n):0n);
 }
 return s;
}
const rows=Array.from({length:300},()=>[rand(38),rand(36),rand(24),rand(29),rand(30)]);
for(const ceil of [false,true]){
 const source='sum('+(ceil?'ceil':'floor')+'(((a-17)*k+(b-16))/(2*d-23)), k, l-13, r-12)';
 add(source,'l r a b d',rows,(l,r,a,b,d)=>naive(a-17,b-16,2*d-23,l-13,r-12,ceil));
}
add('sum(floor((k+n)/m),k,0,n-1)','n m',[[1,2],[3,2],[7,13],[407,23]],(n,m)=>naive(1,n,m,0,n-1,false));
add('sum(ceil(((-2)*k + n - 11)/(8-m)), k, 2*n-300, 2*n-280)','m n',[[1,301],[6,999],[9,600],[13,100000000]],(m,n)=>naive(-2,n-11,8-m,2*n-300,2*n-280,true));
add('sum(floor(((-a)*a2+(b))/(-1)), a2, -l, r)','a b l r',[[1000000000000,1000000000000,0,1000000000000],[1,0,0,1000000000000],[1000000000000,1,1000000000000,1000000000000]],(a,b,l,r)=>{
 const L=BigInt(-l),R=BigInt(r),N=R-L+1n;
 return BigInt(a)*(L+R)*N/2n-BigInt(b)*N;
});
add('sum(ceil((-k+3)/d), k, -1, n-2)','n d',[[0,0],[10,2],[15,8]],(n,d)=>naive(-1,3,d,-1,n-2,true));
add('sum(ceil(((a+2)*n)/(d)),n,1,n)','a d n',[[1,2,7],[9,6,8],[0,10,2]],(a,d,n)=>naive(a+2,0,d,1,n,true));
add('sum(floor((4*k-5)/10), k, -3, n-8)','n',[[7],[9],[10],[100]],n=>naive(4,-5,10,-3,n-8,false));
assert.match(sample('sum(floor(k/d),k,-ll,rr)','0 3 1','d ll rr').values[0].error,/ゼロ除算/);
assert.match(sample('sum(floor(k/d),k,-2*ll,rr)','1 500000000001 2','d ll rr').values[0].error,/10\^12/);

// Smaller randomized expressions also match the independent rational interpreter.
for(let i=0;i<120;i++){
 const n=1+rand(30), d=(i%2?-1:1)*(1+rand(25)), a=rand(44)-22, b=rand(46)-23;
 const s='sum('+(i%3?'floor':'ceil')+'(('+a+'*k+('+b+'))/('+d+')),k,-n,n)';
 assert.equal(get(sample(s,String(n))),E.evaluate(E.parse(s),n).a,s);
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-affine-floor-'));
try{
 let harness='#include <bits/stdc++.h>\n#define SIGMA_NO_MAIN\n', tests='';
 for(const [i,{r,rows,oracle}] of cases.entries()){
  harness+='namespace T'+i+' {\n'+C.generate(r,plan).split('#ifndef SIGMA_NO_MAIN')[0].replace(/^#include .*$/gm,'')+'\n}\n';
  const initial=rows.map(row=>'{'+row.join(',')+',0}').join(',');
  const expected=rows.map(row=>rem(oracle(...row))).join(',');
  tests+=' { auto got=T'+i+'::solve_queries({'+initial+'}); std::vector<int> expected={'+expected+'};\n'
   +'assert(got.size()==expected.size()); for(size_t j=0;j<expected.size();++j)assert(got[j].v==expected[j]); }\n';
 }
 harness+='int main(){\n'+tests+'\n'
   +'for(auto bad:std::vector<T5::Query>{{5,0,0},{1000000000001LL,1,0}}){bool rejected=false;try{T5::solve_queries({bad});}catch(const std::runtime_error&){rejected=true;}assert(rejected);}\n}\n';
 const source=path.join(dir,'test.cpp'),binary=path.join(dir,'test');
 fs.writeFileSync(source,harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',binary],{timeout:120000});
 cp.execFileSync(binary,[],{timeout:10000});
 console.log('PASS signed affine floor/ceil; exact JS + UBSan C++ oracle: '+cases.reduce((s,c)=>s+c.rows.length,0)+' rows and 120 rational-engine comparisons.');
} finally {fs.rmSync(dir,{recursive:true,force:true});}

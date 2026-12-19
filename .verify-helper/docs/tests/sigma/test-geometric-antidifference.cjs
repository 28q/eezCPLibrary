'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,mod=x=>(x%P+P)%P;
const choose=Array.from({length:13},(_,n)=>{
 const row=[1n];for(let i=1;i<=n;++i)row.push(row[i-1]*BigInt(n-i+1)/BigInt(i));return row;
});
function product(a,b){
 const c=a.map(row=>row.map(()=>0n));
 for(let i=0;i<a.length;++i)for(let k=0;k<a.length;++k)if(a[i][k])
  for(let j=0;j<a.length;++j)if(b[k][j])c[i][j]=(c[i][j]+a[i][k]*b[k][j])%P;
 return c;
}
function power(x,n){let v=1n;for(x=mod(x);n;n>>=1n,x=x*x%P)if(n&1n)v=v*x%P;return v;}
// Independent long-range oracle: evolve a^k*k^j and the cumulative answer
// by matrix powering. No polynomial triangular solve or inverse of a-1.
function prefix(coeff,a,n){
 if(!n)return 0n;
 const size=coeff.length+1,d=coeff.length-1;
 let matrix=Array.from({length:size},()=>Array(size).fill(0n));
 for(let i=0;i<=d;++i)for(let j=0;j<=i;++j)matrix[i][j]=a*choose[i][j]%P;
 for(let j=0;j<=d;++j)matrix[size-1][j]=mod(coeff[j]);
 matrix[size-1][size-1]=1n;
 let v=Array(size).fill(0n);v[0]=1n;
 for(;n;n>>=1n){
  if(n&1n)v=matrix.map(row=>row.reduce((s,x,j)=>(s+x*v[j])%P,0n));
  if(n>1n)matrix=product(matrix,matrix);
 }
 return v[size-1];
}
function direct(coeff,a,l,r){
 let result=0n,w=power(a,l);
 for(let k=l;k<=r;++k){
  let p=0n;
  for(let j=coeff.length-1;j>=0;--j)p=mod(p*k+coeff[j]);
  result=(result+p*w)%P;w=w*a%P;
 }
 return result;
}
function oracle({coeff,a,l,r}){
 if(l>r)return 0n;
 a=mod(a);
 const matrix=mod(prefix(coeff,a,r+1n)-prefix(coeff,a,l));
 if(r-l<=180n)assert.equal(matrix,direct(coeff,a,l,r));
 return matrix;
}
const q=BigInt;
let seed=19031n;
const rng=m=>(seed=48271n*seed%2147483647n)%m;
const varied=Array.from({length:56},()=>{const l=rng(40n);return [l+rng(181n),rng(60n),rng(80n),l];});
const degree2=[
 'sum((b*k^2-2*k+5/3)*(a-7)^k,k,l,r)','r b a l',
 [[127n,11n,9n,0n],[126n,11n,9n,0n],[128n,11n,9n,0n],
  [U,11n,2n,U-90n],[U,17n,9n,9n],[U,0n,15n,0n],[U,P,16n,0n],
  [U,23n,P+7n,0n],[U,23n,P+7n,4n],[U,23n,P+8n,0n],[U,23n,P+6n,2n],
  [77n,21n,3n,100n],...varied],
 ([r,b,a,l])=>({a:a-7n,l,r,coeff:[5n*power(3n,P-2n)%P,-2n,b]})
];
function high(d,coef,intercept) {
 return [
  'sum(('+coef+'*k^'+d+'-3*k^2+'+intercept+')*a^k,k,l,r)','a l r',
  [[0n,0n,U],[0n,3n,U],[1n,0n,U],[P+1n,U-200n,U],[P-1n,0n,U],[P,0n,U],
   [2n,2n,U],[7n,10n,U],[U,100n,U],[123456789n,1234567890n,U-1n],
   [17n,89n,216n],[17n,89n,215n],[9n,100n,99n]],
  ([a,l,r])=>({a,l,r,coeff:Array.from({length:d+1},(_,i)=>i===d?q(coef):i===2?-3n:i===0?q(intercept):0n)})
 ];
}
const low=[
 'sum((3*k+1)*(a+1)^k,k,l,r)','a l r',
 [[0n,0n,U],[P,0n,U],[P-1n,0n,U],[2n,3n,U],[9n,17n,89n]],
 ([a,l,r])=>({a:a+1n,l,r,coeff:[1n,3n]})
];
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-geometric-antidifference-'));
try{
 const snippets=[],checks=[];let cases=0;
 for(const [i,[formula,variables,rows,decode]] of [degree2,high(7,2,4),high(12,7,1),low].entries()){
  const name='geo_opt_'+i;
  const r=Q.run(formula,{mode:'queries',variables,queries:rows[0].join(' ')});
  assert.equal(r.choices[0]?.id,'geometric-moments',formula);
  const gen=C.queries(r,'auto','queries',false,name);
  const probe=/(mint geo_shifted_antidifference\([^)]*\) \{)/;
  assert.equal(probe.test(gen.code),i<3);
  snippets.push(i<3?gen.code.replace(probe,'int geo_selected=0;\n$1++geo_selected;'):gen.code);
  const inputs=rows.map(t=>'{'+t.map(v=>v+'LL').join(',')+'}').join(',');
  const wanted=rows.map(decode).map(oracle).join(',');
  checks.push('check('+name+'({'+inputs+'}),{'+wanted+'});');
  if(i<3){
   const fast=rows.map(decode).filter(({a,l,r})=>r-l+1n>=128n&&mod(a)!==0n&&mod(a)!==1n).length;
   checks.push('if('+gen.symbols.ns+'::geo_selected!='+fast+') throw std::runtime_error("incorrect dispatch");');
  }
  cases+=rows.length;
 }
 const b=Q.run('sum((k^2+1)*(a+3)^k,k,l-3,2*r)',{mode:'queries',variables:'a l r',queries:'2 8 5'});
 assert.equal(b.choices[0]?.id,'geometric-moments');
 snippets.push(C.queries(b,'auto','queries',false,'geo_range_guard').code);
 checks.push('check(geo_range_guard({{2,8,1}}),{0});');
 checks.push('reject([&](){(void)geo_range_guard({{2,1,4}});});');
 checks.push('reject([&](){(void)geo_range_guard({{2,8,500000000001LL}});});');
 checks.push('reject([&](){(void)geo_range_guard({{2,8,1000000000001LL}});});');
 const source=path.join(temp,'check.cpp'),exe=path.join(temp,'check');
 const h=String.raw`
void check(const std::vector<int>& a,const std::vector<int>& b){if(a!=b)throw std::runtime_error("matrix oracle mismatch");}
template<class F> void reject(F fn){try{fn();}catch(const std::runtime_error&){return;}throw std::runtime_error("expected input rejection");}
`;
 fs.writeFileSync(source,snippets.join('\n')+h+'\nint main(){\n'+checks.join('\n')+'\n}');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
 cp.execFileSync(exe,[],{stdio:'inherit'});
 console.log('PASS weighted geometric long intervals:',cases,'generated C++ matrix-oracle values, threshold, singular bases, order and original guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,H=U/2n,mod=x=>(x%P+P)%P;
const abs=x=>x<0n?-x:x;
function gcd(a,b){for(a=abs(a);b;){const c=a%b;a=b;b=c;}return a;}
function floor(x,m){return x/m-(x%m<0n?1n:0n);}
const ceil=(x,m)=>-floor(-x,m);
function binom(n,k){if(BigInt(k)>n)return 0n;let v=1n;for(let j=1n;j<=k;++j)v=v*(n-j+1n)/j;return v;}
function pow(x,n){let r=1n;for(;n;n>>=1n,x=x*x%P)if(n&1n)r=r*x%P;return r;}
function parameters([a,b,d,l,r]){
 let A=2n*a-U,B=2n*b-U,D=2n*d-U;
 if(D<0n){A=-A;B=-B;D=-D;}
 return {A,B,D,L:2n*l-U,R:2n*r-U};
}
function brute({A,B,D,L,R},poly,round){
 let sum=0n;
 for(let k=L;k<=R;++k)sum+=poly(k,round(A*k+B,D));
 return sum;
}
// For small effective periods, k=r+period*t makes both k and the
// rounded ordinate affine in t. Sum each polynomial by Newton differences,
// independently of the generated Euclidean dual/translation recurrences.
function byResidue({A,B,D,L,R},poly,round,d){
 if(L>R)return 0n;
 const p=D/gcd(A,D);assert(p<=25n);
 let result=0n;
 for(let s=0n;s<p;++s){
  const l=ceil(L-s,p),r=floor(R-s,p);
  if(l>r)continue;
  const y0=round(A*s+B,D),ys=A*p/D;
  let diffs=Array.from({length:d+1},(_,i)=>{
   const z=l+BigInt(i);return poly(s+p*z,y0+ys*z);
  });
  for(let i=0;i<=d;++i){
   result+=binom(r-l+1n,i+1)*diffs[0];
   diffs=diffs.slice(1).map((x,j)=>x-diffs[j]);
  }
 }
 return result;
}
let seed=67319n;
function rng(m){seed=(seed*48271n)%2147483647n;return seed%m;}
function large(){return (rng(U)*2147483647n+rng(U))%(U+1n);}
const short=Array.from({length:400},(_,i)=>{
 const base=large()%(U-150n),a=large(),b=large(),d=large();
 const len=i%8===0?0n:rng(151n);
 return [a,b,d===H?H+1n:d, i%17===0?base+len:base, i%17===0?base:base+len];
});
const periodic=[];
for(const [A,D] of [[14n,26n],[20n,-34n],[48n,50n],[-18n,32n],[0n,38n],[2n*P,2n]]){
 const scale=D===2n?1n:17900000000n;
 for(const [l,r] of [[0n,U],[U/5n,U-17n],[U/2n,U-329n],[0n,U/2n],[U/2n-5n,U/2n+6n]]){
  periodic.push([(U+A*scale)/2n,(periodic.length%5===0?H:large()),(U+D*scale)/2n,l,r]);
 }
}
const formula=(round,poly)=>{
 const y=round+'(((2*a-1000000000000)*k+2*b-1000000000000)/(2*d-1000000000000))';
 return 'sum('+poly(y)+',k,2*l-1000000000000,2*r-1000000000000)';
};
const profiles=[
 {degree:4,round:ceil,den:5n,source:formula('ceil',y=>'(k^2+3)*'+y+'^2+(k-5)*'+y+'^3+'+y+'^4+3*k^4/5'),
  poly:(k,y)=>5n*((k*k+3n)*y*y+(k-5n)*y**3n+y**4n)+3n*k**4n},
 {degree:6,round:floor,den:7n,source:formula('floor',y=>'(k+2)*'+y+'^5+(k*k-3*k+5)*'+y+'^4+('+y+'-2)^6/7+k^6-3*k+k^5*'+y),
  poly:(k,y)=>7n*((k+2n)*y**5n+(k*k-3n*k+5n)*y**4n+k**6n-3n*k+k**5n*y)+(y-2n)**6n},
 {degree:3,round:floor,den:1n,source:formula('floor',y=>'k*'+y+'^2'),poly:(k,y)=>k*y*y}
];
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-floor-moment-projection-'));
try{
 const data=[],harness=[];
 let checked=0;
 for(const [i,k] of profiles.entries()){
  const r=Q.run(k.source,{mode:'queries',variables:'a b d l r',queries:'130 120 3 11 17'});
  assert.equal(r.choices[0]?.id,'affine-floor-moments');
  assert.equal(r.choices[0].degree,k.degree);
  const fn='moments_'+i,code=C.queries(r,'auto','queries',false,fn).code;
  assert.equal(code.includes('fm_projection'),k.degree>=4);
  data.push(code);
  const rows=short.concat(periodic);
  const want=rows.map((row,j)=>{
   const p=parameters(row);
   const exact=j<short.length?brute(p,k.poly,k.round):byResidue(p,k.poly,k.round,k.degree);
   if(j>=short.length&&p.R-p.L<25n)assert.equal(exact,brute(p,k.poly,k.round));
   return String(mod(exact*pow(k.den,P-2n)));
  });
  harness.push('check('+fn+'({'+rows.map(row=>'{'+row.map(x=>x+'LL').join(',')+'}').join(',')+'}),{'+want.join(',')+'});');
  checked+=rows.length;
 }
 harness.push('check(moments_1({{3,5,500000000000LL,7,4}}),{0});'); // Empty: modulo-zero divisor not inspected.
 harness.push('reject([&](){(void)moments_1({{3,5,500000000000LL,4,7}});});');
 harness.push('reject([&](){(void)moments_0({{1000000000001LL,1,1,1,1}});});');
 const source=path.join(tmp,'oracle.cpp'),exe=path.join(tmp,'oracle');
 const helpers='void check(const std::vector<int>& a,const std::vector<int>& b){if(a!=b)throw std::runtime_error("independent moment oracle mismatch");}\n'
  +'template<class F>void reject(F f){try{f();}catch(const std::runtime_error&){return;}throw std::runtime_error("expected rejection");}\n';
 fs.writeFileSync(source,data.join('\n')+'\n'+helpers+'\nint main(){\n'+harness.join('\n')+'\n}');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
 cp.execFileSync(exe,[],{stdio:'inherit'});
 console.log('PASS affine-moment projections:',checked,'independent generated C++ values, signed floor/ceil, direct and residue oracles and original guards.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}

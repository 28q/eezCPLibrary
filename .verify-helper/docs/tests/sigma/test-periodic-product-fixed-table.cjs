'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,mod=(x,m=P)=>(x%m+m)%m;
function pow(a,n){let r=1n;for(a=mod(a);n;n>>=1n,a=a*a%P)if(n&1n)r=r*a%P;return r;}
const inv=(x)=>pow(x,P-2n),two=inv(2n),thirds=2n*inv(3n),seventh=inv(7n);
function floor(a,b){return a/b-(a%b<0n?1n:0n);}
function oracle({lo,hi,period,factor}){
 if(lo>hi)return 1n;
 let value=1n;
 // Count each residue independently, without rotating a period or building a table.
 for(let k=0n;k<period;++k){
  const count=floor(hi-k,period)-floor(lo-1n-k,period);
  if(count)value=value*pow(factor(k),count)%P;
 }
 if(hi-lo<150n){
  let brute=1n;for(let k=lo;k<=hi;++k)brute=mod(brute*factor(k));
  assert.equal(value,brute);
 }
 return value;
}
const translate=(period,factor)=>(l,r)=>({lo:l-32n,hi:r-32n,period,factor});
const stride=(m,c,step,period,factor)=>(l,r)=>{
 const start=m*l+c,dist=step>0n?r-start:start-r,s=step>0n?step:-step;
 return {lo:0n,hi:dist<=0n?-1n:(dist-1n)/s,period,factor:k=>factor(start+step*k)};
};
const std=[
 ['prod((1/2+mod(3*k-2,8))*(2/3+mod(k,8))+1/7,k,l-32,r-32)',
  translate(8n,k=>mod((two+mod(3n*k-2n,8n))*(thirds+mod(k,8n))+seventh))],
 ['prod(998244353+mod(k-3,8),k,l-32,r-32)',translate(8n,k=>P+mod(k-3n,8n))],
 ['prod(mod(k+2,8)-1,k,l-32,r-32)',translate(8n,k=>mod(k+2n,8n)-1n)],
 ['prod(2/3,k,l-32,r-32)',translate(1n,()=>thirds)],
 ['prod(1-2*mod(k,2),k,l-32,r-32)',translate(2n,k=>mod(k,2n)?-1n:1n)]
];
const strideCases=[
 ['prod((1+mod(k,64))*(-1)^k for k in range(64*l+2,r,-3))',
  stride(64n,2n,-3n,64n,k=>(1n+mod(k,64n))*(mod(k,2n)?-1n:1n)),[[U/64n-1n,1n],[1n,U],[9999999n,17n]]],
 ['prod(1+mod(k,7) for k in range(7*l-1,r,3))',
  stride(7n,-1n,3n,7n,k=>1n+mod(k,7n)),[[0n,U],[U/7n,U],[U/7n,0n]]]
];
let seed=91n;
const next=n=>(seed=48271n*seed%2147483647n)%n;
const rows=[[0n,0n],[0n,6n],[30n,32n],[32n,37n],[37n,32n],[36n,41n],[33n,33n],[39n,48n],
 [0n,U],[1n,U-1n],[U-2n,U],[U,0n],[33n,33n]];
for(let i=0;i<168;++i)rows.push([next(91n),next(91n)]);
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-periodic-fixed-'));
try{
 const programs=[],tests=[];
 let checked=0;
 for(const [i,[expr,decode,special]] of [
  ...std.map(([expr,decode])=>[expr,decode,rows]),
  ...strideCases.map(([expr,decode,large])=>[expr,decode,[...rows.filter(row=>row[0]<100n&&row[1]<100n),...large]])
 ].entries()){
  const r=Q.run(expr,{mode:'queries',queries:'0 5\n3 20',variables:'l r'});
  assert.equal(r.choices[0]?.id,'periodic-finite-product',expr);
  assert.equal(r.choices[0]?.fixed,true,expr);
  const name='fixed_'+i,gen=C.queries(r,'auto','queries',false,name);
  assert.match(gen.code,/sigma_fixed_prefix/);
  if(i===1||i===2)assert.match(gen.code,/sigma_fixed_until_zero/);
  programs.push(gen.code);
  const expected=special.map(row=>String(oracle(decode(...row))));
  tests.push('check('+name+'({'+special.map(row=>'{'+row.map(n=>n+'LL').join(',')+'}').join(',')+'}),{'+expected.join(',')+'});');
  checked+=expected.length;
 }
 for(const expr of [
  'prod((1+mod(a*k+b,63))^3+a,k,l,r)',
  'prod(1+mod(k,64) for k in range(l,r,-3))'
 ]){
  const r=Q.run(expr,{mode:'queries'});
  assert.equal(r.choices[0]?.id,'periodic-finite-product');
  assert.equal(r.choices[0]?.fixed,false);
  assert.doesNotMatch(C.queries(r,'auto','queries',false,'dynamic_cycle').code,/sigma_fixed_prefix/);
 }
 const bound=Q.run('prod(1+mod(k,7),k,2*l,r)',{mode:'queries',variables:'l r',queries:'3 0'});
 programs.push(C.queries(bound,'auto','queries',false,'fixed_bound').code);
 tests.push('check(fixed_bound({{5,9},{0,0}}),{1,1});');
 tests.push('reject([&](){(void)fixed_bound({{500000000001LL,3}});});');
 tests.push('reject([&](){(void)fixed_0({{1000000000001LL,3}});});');
 const grid=Q.run(std[0][0],{mode:'queries',variables:'l r',queries:'0 3'});
 programs.push(C.queries(grid,'auto','grid',false,'fixed_grid').code);
 tests.push('const auto table=fixed_grid({4,5}); if(table.size()!=30)throw 1;');
 for(let i=0;i<30;++i){
  const l=Math.floor(i/6),r=i%6,w=oracle(std[0][1](BigInt(l),BigInt(r)));
  tests.push('if(table['+i+'].coordinates!=std::array<long long,2>{'+l+','+r+'}||table['+i+'].value!='+w+')throw 1;');
 }
 const source=path.join(tmp,'verify.cpp'),exe=path.join(tmp,'verify');
 const harness=String.raw`
void check(const std::vector<int>& a,const std::vector<int>& b){if(a!=b)throw std::runtime_error("independent oracle mismatch");}
template<class F> void reject(F run){try{run();}catch(const std::runtime_error&){return;}throw std::runtime_error("expected guard");}
`;
 fs.writeFileSync(source,programs.join('\n')+harness+'\nint main(){\n'+tests.join('\n')+'\n}');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
 cp.execFileSync(exe,[],{stdio:'inherit'});
 console.log('PASS fixed periodic product tables:',checked+32,'compiled oracle values, modular zero, wrap, signed stride, guards and named grid.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}

'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),W=load('sigma-weighted-squares.js');
const row=(a,b)=>'sum(C(n,k)^2*('+a+')^k*('+b+')^(n-k),k,0,n)';
function direct(n,a,b){
 const N=BigInt(n);let c=1n,v=0n;
 for(let k=0n;k<=N;k++){v+=c*c*a**k*b**(N-k);c=c*(N-k)/(k+1n);}
 return v;
}
let compares=0;
for(let a=-4n;a<=4n;a++)for(let b=-4n;b<=4n;b++){
 const ast=E.parse(row(a,b));
 for(let n=0;n<=22;++n){A.equal(String(E.evaluate(ast,n)),String(direct(n,a,b)));compares++;}
}
const main='sum(C(n,k)^2*2^k,k,0,n)',flipped='sum(C(n,n-j)*C(n,j)*2^(n-j),j,0,n)';
const positive=Q.run(main,{count:40}),negative=Q.run(row(-2,3),{count:40}),equal=Q.run(row(3,3),{count:30});
const plus=Q.run(row(1,-1),{count:28}),zero=Q.run(row(0,0),{count:32});
A.deepEqual(Q.run(flipped,{count:40}).seq.map(String),positive.seq.map(String));
for(const r of [positive,negative,equal,plus,zero]){A.equal(r.g.proven,true);A.equal(r.fast.proven,true);}
A.equal(positive.g.order,2);A.equal(positive.g.degree,1);A.equal(equal.g.order,1);A.equal(zero.fast.kind,'rational');
const bothOne=Q.run(row(1,1),{count:40}),unit=Q.run('sum(C(n,k)^2,k,0,n)',{count:40});
A.deepEqual(bothOne.seq.map(String),unit.seq.map(String)); // ordinary Vandermonde stays first order
A.equal(bothOne.g.order,1);A.equal(unit.g.order,1);A.equal(W.match(unit.ast),null);
A.equal(String(E.evaluate(bothOne.ast,1024)),String(direct(1024,1n,1n)));
A.equal(String(E.evaluate(zero.ast,1024)),'0');
A.throws(()=>E.evaluate(zero.ast,1025),/1024/); // exact cap still enforced before dispatch
A.match(positive.gf.formula,/6x/);A.equal(positive.gf.proven,true);
A.equal(String(positive.seq[5]),'1683');A.deepEqual(zero.seq.map(String),['1',...Array(31).fill('0')]);
A.equal(String(E.evaluate(E.parse(main),-2)),'0');A.throws(()=>E.evaluate(E.parse(main),1025),/1024/);
const parametrized=Q.run('sum(C(n,k)^2*a^k*b^(n-k),k,0,n)',{parameters:'a=2,b=-3',count:28});
A.equal(parametrized.fast.proven,true);A.deepEqual(parametrized.seq.map(String),Array.from({length:28},(_,i)=>String(direct(i,2n,-3n))));
for(const x of ['sum(C(n,k)^2*2^k,k,1,n)','sum(C(n,k)^2*2^k,k,0,n-1)','sum(C(n,k)^3*2^k,k,0,n)','sum(C(n,k)*C(n+1,k)*2^k,k,0,n)','sum(C(n,k)^2*k^k,k,0,n)','sum(C(n,k)^2*65^k,k,0,n)','sum(C(n,k)^2*2^(k+1),k,0,n)','sum(C(n,k)^2*2^k*3^k,k,0,n)','sum(C(n,k)^2*(1/2)^k,k,0,n)','sum(C(n,k)^2*2^n,k,0,n)','sum(C(n,n)^2*2^n,n,0,n)'])A.equal(W.match(E.parse(x)),null,x);
const p=998244353n,norm=x=>(x%p+p)%p;
function modular(n,a,b){
 a=norm(a);b=norm(b);let pwA=[1n],pwB=[1n],inv=[0n,1n];
 for(let i=1;i<=n;i++){
  pwA.push(pwA[i-1]*a%p);pwB.push(pwB[i-1]*b%p);
  if(i>1)inv.push(p-p/BigInt(i)*inv[Number(p%BigInt(i))]%p);
 }
 let c=1n,z=0n;
 for(let k=0;k<=n;k++){
  z=(z+c*c%p*pwA[k]%p*pwB[n-k])%p;
  if(k<n)c=c*BigInt(n-k)%p*inv[k+1]%p;
 }
 return String(z);
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-weights-'));
try {
 const seq=(r,mode,name)=>C.sequence(r,mode,false,name).code;
 const order=[1000000000000,2,1000000000000,0,19];
 const query=(source,name)=>{
  const r=Q.run(source,{mode:'queries',queries:'0\n2'});
  A.equal(r.choices[0]?.id,'adaptive-rational-query');A.equal(r.choices[0]?.proven,true);
  return C.queries(r,'adaptive-rational-query','queries',false,name);
 };
 const zeroWeighted=query(row(0,-3),'zero_weighted'),bothZero=query(row(0,0),'both_zero');
 const powmod=(x,n)=>{let r=1n;for(x=norm(x),n=BigInt(n);n;n>>=1n,x=x*x%p)if(n&1n)r=r*x%p;return String(r);};
 const cases=[0,1,3,12,50,800,4200,5000,9901];
 const lines=[seq(positive,'fast-nth','delannoy'),seq(negative,'fast-prefix','signed_prefix'),seq(negative,'direct','signed_exact'),
  seq(equal,'direct','equal_exact'),seq(zero,'direct','zero_exact'),zeroWeighted.code,bothZero.code];
 const want=cases.map(n=>modular(n,2n,1n)).concat(Array.from({length:151},(_,n)=>modular(n,-2n,3n)),[0,1,2,32,129,256].map(n=>String(direct(n,-2n,3n))),
  [2,32,129,256].map(n=>String(direct(n,3n,3n))),['1','0','0'],
  order.map(n=>powmod(-3n,n)),order.map(n=>n===0?'1':'0'));
 lines.push('int main(){ for(long long n:{'+cases.join(',')+'})std::cout<<delannoy(n)<<"\\n"; for(int v:signed_prefix(150))std::cout<<v<<"\\n"; for(int n:{0,1,2,32,129,256})std::cout<<signed_exact(n).str()<<"\\n"; for(int n:{2,32,129,256})std::cout<<equal_exact(n).str()<<"\\n"; for(int n:{0,2,256})std::cout<<zero_exact(n).str()<<"\\n"; for(auto v:zero_weighted({'+order.map(n=>'{'+n+'LL}').join(',')+'}))std::cout<<v<<"\\n"; for(auto v:both_zero({'+order.map(n=>'{'+n+'LL}').join(',')+'}))std::cout<<v<<"\\n";}');
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,lines.join('\n'));
 const flags=['-std=c++17','-O2'];if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,src,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS weighted binomial squares:',compares,'signed/zero direct exact,',want.length,'compiled prefix/nth/exact, guarded matcher and proven GF.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,J=P-1n,mod=(x,m=P)=>(x%m+m)%m;
const factorial=n=>{let x=1n;for(let i=2n;i<=n;++i)x*=i;return x;};
const nativeLimit=d=>((1n<<64n)-1n)/(J*factorial(BigInt(d+1))-1n);
function pow(a,n){let r=1n;for(a=mod(a);n;n>>=1n,a=a*a%P)if(n&1n)r=r*a%P;return r;}
// Exact telescoping from (x+1)^(d+1)-x^(d+1), valid as a
// discrete primitive for all integer endpoints, including negatives.
function moments(t,d){
 const s=[];
 for(let k=0;k<=Math.max(d,1);++k){
  let z=t**BigInt(k+1),b=1n;
  for(let j=0;j<k;++j){z-=b*s[j];b=b*BigInt(k+1-j)/BigInt(j+1);}
  A.equal(z%BigInt(k+1),0n);s.push(z/BigInt(k+1));
 }
 return s;
}
function expected(d,[a,l,r,q,s]){
 const L=5n-l,R=r-7n;if(L>R)return '1';
 const x=moments(R+1n,d),y=moments(L,d),w=R-L+1n;
 const e=(d?x[d]-y[d]:0n)+(d?(q-11n)*(x[1]-y[1]):(q-11n)*w)+(s-17n)*w;
 return String(mod(a-5n)===0n?(!e?1:0):pow(a-5n,mod(e,J)));
}
const degrees=[0,1,2,6];
const generated=degrees.map(d=>{
 const p=d?`k^${d}+(q-11)*k+(s-17)`:'q+s-28';
 const code=Q.run(`prod((a-5)^(${p}),k,5-l,r-7)`,{mode:'queries',variables:'a l r q s',queries:'7 4 12 21 37'});
 A.equal(code.choices[0]?.id,'power-polynomial-product');
 const o=Out.queries(code,'auto','queries',false,'lift_'+d);
 const hit=/const bool narrow\s*=.*?;/;
 A.match(o.code,hit);
 return {...o,code:o.code.replace(hit,x=>x+`std::cerr<<(narrow?'n':'w');`)};
});
const harness=String.raw`
template<class Row,class F> void run(F f){
 int t;if(!(std::cin>>t))return;
 std::vector<Row> qs(t);
 for(auto& q:qs)std::cin>>q.a>>q.l>>q.r>>q.q>>q.s;
 for(int a:f(qs))std::cout<<a<<'\n';
}
int main(){try{
 int d;if(!(std::cin>>d))return 2;
 switch(d){${generated.map((o,i)=>`case ${degrees[i]}: run<${o.symbols.query}>(lift_${degrees[i]});break;`).join('')}
 default:return 2;
 }
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-power-lift-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated.map(x=>x.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(d,rows){return cp.spawnSync(exe,{input:d+'\n'+rows.length+'\n'+rows.map(q=>q.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let seed=37n,checks=0;
 const rng=n=>(seed=seed*10293841n%2147483647n)%n;
 for(const d of degrees){
  const T=nativeLimit(d),L=-5n,bounds=[];
  for(const w of [1n,BigInt(d+1),BigInt(d+2),J-1n,J,J+1n,T-1n,T,T+1n,T+2n,2n*T-1n])
   bounds.push([8n,5n-L,L+w+6n,7n,12n]);
  const zero=[[5n,5n,7n,11n,17n],[P+5n,5n,18n,23n,20n],[6n,U,0n,0n,0n]];
  const wide=[[7n,U,U,3n,10n],[4n,U,0n,17n,6n],[5n+P+1n,U,U,1n,10n],[0n,4n,0n,8n,12n]];
  const mixed=Array.from({length:150},(_,i)=>[4n+rng(19n)+(i%7===0?P:0n),rng(500000001n),rng(600000007n),rng(U),rng(U)]);
  // Randomly generated residue-zero bases may not admit a sign certificate.
  for(const row of mixed)if(mod(row[0]-5n)===0n)row[0]=7n;
  const rows=[...wide,...bounds,...mixed,...zero,...bounds.slice(2,5).reverse()];
  const got=run(d,rows);
  A.equal(got.status,0,got.stderr||got.error);
  A.equal(got.stdout.trim(),rows.map(row=>expected(d,row)).join('\n'));
  A.equal(got.stderr.trim(),rows.map(([a,l,r])=>{
   const w=r+l-11n,b=mod(a-5n);
   return w>BigInt(d+1)&&b>1n?w<=T?'n':'w':'';
  }).join(''));
  const negative=run(d,[[5n,5n,7n,11n,16n]]);
  A.equal(negative.status,1,negative.stderr);A.match(negative.stderr,/zero base requires nonnegative exponents/);
  const outside=run(d,[[7n,U+1n,7n,11n,17n]]);
  A.equal(outside.status,1,outside.stderr);A.match(outside.stderr,/coordinates/);
  checks+=rows.length;
 }
 console.log('PASS shared exponent lift:',checks,'compiled exact moment comparisons, 64-/128-bit switch and original guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

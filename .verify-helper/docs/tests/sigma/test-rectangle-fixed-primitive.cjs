'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,mod=x=>(x%P+P)%P,I5=598946612n;
const min=(a,b)=>a<b?a:b,max=(a,b)=>a>b?a:b,abs=a=>a<0n?-a:a;
const specs=[
 {expr:'min(abs(i-j),17)^6',fixed:true,tail:17n**6n,kernel:k=>min(abs(k),17n)**6n},
 {expr:'min(abs(2*(i-j)+3),19)^2 + max(0,7-abs(i-j+6))^3/5',signed:true,fixed:true,tail:19n**2n,
  kernel:k=>min(abs(2n*k+3n),19n)**2n+I5*max(0n,7n-abs(k+6n))**3n},
 {expr:'min(abs(i-j),t)^2',variable:true,tail:(_,t)=>t*t,kernel:(k,t)=>min(abs(k),t)**2n},
 {expr:Array.from({length:8},(_,i)=>`max(0,2-abs(i-j-${7*i}))^2`).join('+'),tail:0n,
  kernel:k=>Array.from({length:8},(_,i)=>max(0n,2n-abs(k-7n*BigInt(i)))**2n).reduce((a,b)=>a+b,0n)}
];
const generated=specs.map((s,i)=>{
 const e=x=>s.signed?`${x}-(${U}-${x})`:x;
 const source=`sum(sum(${s.expr},j,${e('c')},${e('d')}),i,${e('a')},${e('b')})`;
 const r=Q.run(source,{mode:'queries',variables:'a b c d'+(s.variable?' t':''),queries:'3 7 2 5'+(s.variable?' 6':'')});
 A.equal(r.choices[0]?.id,'rectangle-difference-kernel',source);
 const out=Out.queries(r,'auto','queries',false,'rectangle_'+i);
 const mark=/mint rd_fixed_primitive\(long long t\)\s*\{/;
 if(s.fixed){A.match(out.code,mark);out.code=out.code.replace(mark,x=>x+`std::cerr<<'p';`);}
 else A.doesNotMatch(out.code,mark);
 return out;
});
function coords(s,q){return q.slice(0,4).map(x=>s.signed?2n*x-U:x);}
function literal(s,[a,b,c,d],t){
 let x=0n;
 for(let i=a;i<=b;++i)for(let j=c;j<=d;++j)x+=s.kernel(i-j,t);
 return x;
}
// The scores are constant outside a small support on all of these test
// rows. Count a baseline rectangle plus explicit difference corrections;
// this oracle never builds a discrete primitive or interpolates pieces.
function correction(s,[a,b,c,d],t){
 if(a>b||c>d)return 0n;
 const tail=typeof s.tail==='function'?s.tail(null,t):s.tail;
 let x=tail*(b-a+1n)*(d-c+1n);
 for(let k=-64n;k<=64n;++k){
  const n=max(0n,min(b,d+k)-max(a,c+k)+1n);
  x+=n*(s.kernel(k,t)-tail);
 }
 return x;
}
const harness=String.raw`
int main(){try{
 int mode,n;if(!(std::cin>>mode>>n))return 2;
 switch(mode){${generated.map((o,i)=>`case ${i}: {
  std::vector<${o.symbols.query}> q(n);
  for(auto& r:q)std::cin>>r.a>>r.b>>r.c>>r.d${specs[i].variable?'>>r.t':''};
  for(int x:rectangle_${i}(q))std::cout<<x<<std::endl;
  break;
 }`).join('')}
 default:return 2;
 }
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
let seed=38n;
const rng=n=>(seed=seed*65539n%2147483647n)%n;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-rectangle-primitive-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated.map(x=>x.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(i,rows){return cp.spawnSync(exe,{input:i+' '+rows.length+'\n'+rows.map(q=>q.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checks=0,prim=0;
 for(const [i,s] of specs.entries()){
  const small=Array.from({length:174},()=>{const a=rng(67n),c=rng(67n);return [a,a+rng(15n),c,c+rng(15n),rng(28n)];});
  const edge=[[0n,U,0n,U,19n],[0n,U,U,U,21n],[U,U,0n,0n,1n],[0n,0n,U,U,2n],
   [0n,U,0n,0n,23n],[U,U,0n,U,27n],[0n,42n,13n,U,3n],[U-71n,U,U-59n,U-31n,28n],
   [0n,3n,0n,4n,4n],[0n,3n,0n,5n,5n],[1n,0n,0n,U,6n],[0n,U,U,0n,7n],
   [7n,U-1n,17n,21n,0n],[U/2n-12n,U/2n+9n,U/2n-4n,U/2n+7n,12n]];
  const rows=[...small,...edge,...small.slice(4,12).reverse()];
  const want=[];
  for(const [j,q] of rows.entries()){
   const box=coords(s,q),v=correction(s,box,q[4]);
   if(j<small.length)A.equal(mod(v),mod(literal(s,box,q[4])));
   want.push(String(mod(v)));
  }
  const returned=run(i,s.variable?rows:rows.map(q=>q.slice(0,4)));
  A.equal(returned.status,0,returned.stderr||returned.error);
  A.equal(returned.stdout.trim(),want.join('\n'));
  let using=0;
  if(s.fixed)for(const q of rows){const [a,b,c,d]=coords(s,q);using+=a<=b&&c<=d&&b-a+d-c+1n>8n?4:0;}
  A.equal(returned.stderr,'p'.repeat(using));
  checks+=rows.length;prim+=using;
 }
 const invalid=run(0,[[0n,U+1n,0n,5n]]);
 A.equal(invalid.status,1,invalid.stderr);A.equal(invalid.stdout,'');A.match(invalid.stderr,/coordinates/);
 console.log('PASS fixed rectangle primitive:',checks,'compiled literal-grid and compact-correction comparisons,',prim,'instrumented corner calls, fallback paths and original guard.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

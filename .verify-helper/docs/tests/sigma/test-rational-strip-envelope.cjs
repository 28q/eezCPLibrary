'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js')),S=require(path.join(dir,'sigma-floor-moments.js')).rationalStrip;
const P=998244353n,U=1000000000000n,mod=x=>String((x%P+P)%P),min=(a,b)=>a<b?a:b,max=(a,b)=>a>b?a:b;
const floor=(x,d)=>x/d-(x%d<0n?1n:0n),ceil=(x,d)=>-floor(-x,d);
const g='ceil(((b-7)*i+c-9)/a)',h='floor(((e-7)*i+f-11)/d)';
const specs=[
 [`max(-4,${g})`,`min(${h},7)`,-4n,7n],
 [`max(${g},-4)`,`min(7,${h})`,-4n,7n],
 [`max(-4,${g})`,h,-4n,null],
 [g,`min(7,${h})`,null,7n],
 [g,h,null,null],
 [`max(-4,${g})`,`min(${h},7)`,-4n,7n]
];
const names='a b c d e f l r';
const generated=specs.map(([L,R],i)=>{
 const source=`sum(sum(1,j,${L},${R}),i,${i===5?'l,-r':'-l,r'})`;
 const r=Q.run(source,{mode:'queries',variables:names,queries:'4 3 6 7 2 5 1 2'});
 const plan=r.choices.find(x=>x.id===S.ID);A.ok(plan,source);
 const out=Out.queries(r,S.ID,'queries',false,'strip_'+i);
 if(i===4)A.doesNotMatch(out.code,/const auto envelope/);
 else A.match(out.code,/const auto envelope/);
 return {plan,out};
});
// Sum by each horizontal row instead of splitting x into envelope pieces.
// For a fixed y the two original inequalities restrict x arithmetically.
function byRows([a,b,c,d,e,f,l,r],low,high){
 b-=7n;e-=7n;c-=9n;f-=11n;
 const actualLow=min(ceil(-b*l+c,a),ceil(b*r+c,a));
 const actualHigh=max(floor(-e*l+f,d),floor(e*r+f,d));
 const yl=low===null?actualLow:max(low,actualLow),yh=high===null?actualHigh:min(high,actualHigh);
 A.ok(yh-yl<2000n);
 let total=0n;
 for(let y=yl;y<=yh;++y){
  let start=-l,end=r;
  const p=a*y-c,q=d*y-f;
  if(b>0n)end=min(end,floor(p,b));else if(b<0n)start=max(start,ceil(-p,-b));else if(p<0n)continue;
  if(e>0n)start=max(start,ceil(q,e));else if(e<0n)end=min(end,floor(-q,-e));else if(q>0n)continue;
  total+=max(0n,end-start+1n);
 }
 return total;
}
function byColumns([a,b,c,d,e,f,l,r],low,high){
 let total=0n;
 for(let x=-l;x<=r;++x){
  const g=ceil((b-7n)*x+c-9n,a),h=floor((e-7n)*x+f-11n,d);
  const v=low===null?g:max(g,low),u=high===null?h:min(h,high);
  total+=max(0n,u-v+1n);
 }
 return total;
}
let seed=971n;const rng=n=>(seed=seed*48271n%2147483647n)%n;
const small=Array.from({length:241},()=>[1n+rng(9n),rng(15n),rng(23n),1n+rng(9n),rng(15n),rng(23n),rng(13n),rng(13n)]);
const smallTie=[[1n,8n,9n,1n,8n,11n,4n,7n],[2n,9n,9n,3n,10n,11n,4n,7n],
 [2n,6n,10n,2n,6n,12n,8n,8n],[1n,7n,2n,1n,7n,18n,0n,0n],
 [2n,8n,9n,7n,2n,11n,4n,7n],[1n,8n,1n,1n,6n,21n,12n,12n]];
const wide=[[U,8n,9n,U,8n,11n,U,U],[U-1n,3n,15n,U-2n,13n,1n,U,U-1n],
 [U-1n,15n,19n,U-2n,3n,1n,U,U],[U-11n,7n,0n,U-7n,7n,0n,U,U],
 [U-1n,14n,U,U-11n,14n,U,U-4n,U-1n],[U-19n,6n,7n,U-31n,3n,21n,U,U-17n]];
const extreme=[[1n,U,U,U,0n,1n,U,U],[U,0n,U,1n,U,U,U,U],
 [U,U,0n,U-1n,8n,0n,U,U],[U-3n,U-4n,U,U-5n,U-6n,U,U,U]];
const harness=String.raw`
int main(){try{
 int mode,n;if(!(std::cin>>mode>>n))return 2;
 switch(mode){${generated.map(({out},i)=>`case ${i}: {
  std::vector<${out.symbols.query}> q(n);
  for(auto& r:q)std::cin>>r.a>>r.b>>r.c>>r.d>>r.e>>r.f>>r.l>>r.r;
  for(int x:strip_${i}(q))std::cout<<x<<std::endl;
  break;
 }`).join('')}
 default:return 2;
 }
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-strip-envelope-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated.map(x=>x.out.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(i,rows){return cp.spawnSync(exe,{input:i+' '+rows.length+'\n'+rows.map(q=>q.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checked=0;
 for(let i=0;i<5;++i){
  const [,,lower,upper]=specs[i],rows=[...wide,...small,...smallTie,...(i<2?extreme:[])];
  const want=[];
  for(const row of rows){
   const value=byRows(row,lower,upper);
   if(row[6]<100n&&row[7]<100n)A.equal(value,byColumns(row,lower,upper));
   A.equal(String(S.evalAt(generated[i].plan,Object.fromEntries(names.split(' ').map((k,j)=>[k,row[j]])))),String(value));
   want.push(mod(value));
  }
  const result=run(i,rows);A.equal(result.status,0,result.stderr||result.error);A.equal(result.stdout.trim(),want.join('\n'));checked+=rows.length;
 }
 const empty=run(5,[[0n,0n,0n,0n,0n,0n,1n,1n]]);
 A.equal(empty.status,0,empty.stderr);A.equal(empty.stdout.trim(),'0');
 for(const [i,input] of [[0,[0n,0n,0n,7n,19n,0n,0n,0n]],[1,[7n,19n,0n,0n,0n,0n,0n,0n]]]){
  const result=run(i,[input]);A.equal(result.status,1,result.stderr);A.equal(result.stdout,'');A.match(result.stderr,/positive denominators/);
 }
 console.log('PASS strip envelopes:',checked,'exact and compiled horizontal-row comparisons, both tie orders, signed wide cases and guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

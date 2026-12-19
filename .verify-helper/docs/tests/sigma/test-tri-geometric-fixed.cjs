'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,mod=x=>(x%P+P)%P;
function applyPow(a,n,x){
 const d=x.length;
 const product=(m,o)=>m.map(row=>row.map((_,i)=>row.reduce((v,y,j)=>v+y*o[j][i],0n)%P));
 for(;n;n>>=1n){
  if(n&1n)x=a.map(row=>row.reduce((s,y,j)=>s+y*x[j],0n)%P);
  if(n>1n)a=product(a,a);
 }
 return x;
}
// Direct state evolution: current weighted row, next inner term, sum.
// No division by the bases minus one and no finite-difference formula.
function matrix(a,b,[L,R,low,shift,w]){
 if(L>R)return '0';
 const l=low-2n,c=shift-500n;
 L=L>l-c?L:l-c;
 if(L>R)return '0';
 const pw=(x,n)=>applyPow([[x]],n,[1n])[0];
 const y=L+c-l+1n;
 const sum=applyPow([[a,0n],[1n,1n]],y,[pw(a,l),0n])[1];
 const bL=pw(b,L);
 const T=[[b,b,0n],[0n,a*b%P,0n],[1n,0n,1n]];
 const v=applyPow(T,R-L+1n,[sum*bL%P,pw(a,L+c+1n)*bL%P,0n])[2];
 return String(mod(v*(w-2n)*332748118n));
}
const pairs=[[2n,3n],[-7n,P+1n],[2n,(P+1n)/2n],[-1n,-1n],[P,5n],[P+1n,-3n],[7n,P],[4n,9n]];
const names='lo hi ll sh w';
const formulas=pairs.map(([a,b],i)=>'sum((w-2)/3*('+b+')^i*sum('+ (i===pairs.length-1?'base':'('+a+')') +'^j,j,ll-2,i+sh-500),i,lo,hi)');
const generated=formulas.map((source,i)=>{
 const variable=i===formulas.length-1;
 const r=Q.run(source,{mode:'queries',variables:names+(variable?' base':''),queries:variable?'1 3 2 500 3 4':'1 3 2 500 3'});
 A.equal(r.choices[0]?.id,'triangular-geometric',source);
 const out=Out.queries(r,'auto','queries',false,'triangle_'+i);
 if(i<4){A.match(out.code,/SigmaTriPower/);A.doesNotMatch(out.code,/sigma_tri_block/);}
 else{A.match(out.code,/sigma_tri_block/);A.doesNotMatch(out.code,/SigmaTriPower/);}
 return out;
});
let seed=87;
const rng=n=>{seed=(Math.imul(seed,1103515245)+12345)>>>0;return BigInt((seed>>>12)%n);};
const small=Array.from({length:123},()=>[rng(61),rng(84),rng(12)+2n,rng(82)+452n,rng(8)]);
const boundary=[[0n,U,2n,500n,0n],[11n,U-5n,2n,498n,1n],[U-9n,U-3n,U-10n,503n,3n],
 [U-3n,U-5n,0n,1000n,7n],[0n,U-500n,2n,1000n,77777n],[U-2n,U,2n,500n,2n],
 [U-41n,U-2n,U-6n,498n,10n],[0n,U-1n,2n,501n,0n],[0n,0n,2n,500n,4n],[0n,0n,2n,499n,4n],
 [31n,31n,18n,500n,9n],[0n,13n,2n,500n,5n],[U-6n,U-3n,U-8n,502n,6n]];
const harness=String.raw`
template<class Row,class F> void run(F f){
 int t;if(!(std::cin>>t))return;
 std::vector<Row> qs(t);
 for(auto& q:qs)std::cin>>q.lo>>q.hi>>q.ll>>q.sh>>q.w;
 for(int a:f(qs))std::cout<<a<<'\n';
}
void run_variable(){
 int t;if(!(std::cin>>t))return;
 std::vector<eez_sigma_triangle_7_query> qs(t);
 for(auto& q:qs)std::cin>>q.lo>>q.hi>>q.ll>>q.sh>>q.w>>q.base;
 for(int v:triangle_7(qs))std::cout<<v<<'\n';
}
int main(){try{
 int i;if(!(std::cin>>i))return 2;
 switch(i){${generated.slice(0,-1).map((o,j)=>`case ${j}: run<${o.symbols.query}>(triangle_${j});break;`).join('')}
 case 7:run_variable();break;
 default:return 2;
 }
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-fixed-triangle-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated.map(x=>x.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(k,rows){return cp.spawnSync(exe,{input:k+'\n'+rows.length+'\n'+rows.map(q=>q.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checks=0;
 for(const [i,[a,b]] of pairs.entries()){
  const rows=[...boundary,...small,...boundary.slice(2,6).reverse()];
  const inputs=i===pairs.length-1?rows.map((q,j)=>[...q,j%3===0?P:a]):rows;
  const r=run(i,inputs);
  A.equal(r.status,0,r.stderr||r.error);
  A.equal(r.stdout.trim(),inputs.map(q=>matrix(mod(q[5]??a),mod(b),q)).join('\n'));
  checks+=rows.length;
 }
 for(const [row,err] of [[[0n,U,2n,501n,3n],/inner interval/],[[0n,500n,1n,500n,2n],/inner interval/],[[0n,U+1n,2n,500n,2n],/coordinates/]]){
  const r=run(0,[row]);A.equal(r.status,1,r.stderr);A.equal(r.stdout,'');A.match(r.stderr,err);
 }
 console.log('PASS fixed triangle:',checks,'compiled direct-state matrix comparisons, singular/modular bases and bound guards.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

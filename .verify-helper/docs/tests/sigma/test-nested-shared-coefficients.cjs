'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,I3=332748118n,mod=x=>(x%P+P)%P;
const min=(a,b)=>a<b?a:b,max=(a,b)=>a>b?a:b;
// Exact integer power sums by telescoping (x+1)^(k+1)-x^(k+1).
function moment(t,d){
 const s=[];
 for(let k=0;k<=d;++k){
  let v=t**BigInt(k+1),c=1n;
  for(let j=0;j<k;++j){v-=c*s[j];c=c*BigInt(k+1-j)/BigInt(j+1);}
  A.equal(v%BigInt(k+1),0n);s.push(v/BigInt(k+1));
 }
 return s[d];
}
const range=(a,b,d)=>a>b?0n:moment(b+1n,d)-moment(a,d);
const specs=[
 {src:'sum(sum((i+j+a+b)^6+(i-j+a)^4/3,j,2*i-a,3*i+b),i,-a-2*b,n)',
  span:([a,b,n])=>[-a-2n*b,n],clip:([a,b,n])=>[-a-b,n],col:(i,[a,b])=>[2n*i-a,3n*i+b],
  score:(i,j,[a,b])=>3n*(i+j+a+b)**6n+(i-j+a)**4n,mult:I3,degree:7,
  numeric:(i,L,R,[a,b])=>3n*range(L+i+a+b,R+i+a+b,6)+range(i+a-R,i+a-L,4)},
 {src:'sum(sum((i+j+a)^4,j,2*i+a,i-a),i,-b,n-1)',
  span:([a,b,n])=>[-b,n-1n],clip:([a,b,n])=>[-b,min(n-1n,-2n*a)],col:(i,[a])=>[2n*i+a,i-a],
  score:(i,j,[a])=>(i+j+a)**4n,mult:1n,degree:5,
  numeric:(i,L,R,[a])=>range(L+i+a,R+i+a,4)},
 {src:'sum(sum((i-j+a)^4+(i+j+b)^3,j,i-b,i-a),i,-a,n)',
  span:([a,b,n])=>[-a,n],clip:([a,b,n])=>[-a,b<a?-a-1n:n],col:(i,[a,b])=>[i-b,i-a],
  score:(i,j,[a,b])=>(i-j+a)**4n+(i+j+b)**3n,mult:1n,degree:4,
  numeric:(i,L,R,[a,b])=>range(i+a-R,i+a-L,4)+range(L+i+b,R+i+b,3)},
 {src:'sum(sum(1,j,0,i-a),i,-b,n)',
  span:([a,b,n])=>[-b,n],clip:([a,b,n])=>[max(-b,a),n],col:(i,[a])=>[0n,i-a],
  score:()=>1n,mult:1n,degree:1,numeric:(i,L,R)=>R-L+1n}
];
function brute(s,row){
 const [lo,hi]=s.span(row);let ans=0n;
 for(let i=lo;i<=hi;++i){const [L,R]=s.col(i,row);for(let j=L;j<=R;++j)ans+=s.score(i,j,row);}
 return mod(ans*s.mult);
}
// Evaluate each sampled column by the exact signed power-sum oracle,
// then interpolate the one-variable column function over actual rows.
// No multivariate expansion, shared coordinate powers, Horner, or C++ in this oracle.
function numeric(s,row){
 const [lo,hi]=s.clip(row),w=hi-lo+1n;
 if(w<=0n)return 0n;
 const m=Number(min(w,BigInt(s.degree+1))),diff=[];
 for(let j=0;j<m;++j){const i=lo+BigInt(j),[L,R]=s.col(i,row);A.ok(L<=R);diff.push(s.numeric(i,L,R,row));}
 let ans=0n,c=1n;
 for(let j=0;j<m;++j){
  c=c*(w-BigInt(j))/BigInt(j+1);ans+=c*diff[0];
  for(let k=0;k+1<m-j;++k)diff[k]=diff[k+1]-diff[k];
 }
 return mod(ans*s.mult);
}
const generated=specs.map((s,i)=>{
 const r=Q.run(s.src,{mode:'queries',variables:'a b n',queries:'3 7 2\n2 5 6'});
 const plan=r.choices.find(p=>p.id==='nested-affine-clip');A.ok(plan,s.src);
 const o=Out.queries(r,plan.id,'queries',false,'nested_'+i);
 if(i===3){A.doesNotMatch(o.code,/nested_difference/);A.match(o.code,/nested_antidifference/);}
 else{
  A.match(o.code,/nested_difference/);A.doesNotMatch(o.code,/nested_antidifference/);
  const hit=/if\s*\(a\.v\s*==\s*b\.v\)\s*return 0;/;
  A.match(o.code,hit);o.code=o.code.replace(hit,x=>x.replace('return 0;','{std::cerr<<\'z\';return 0;}'));
 }
 return o;
});
const harness=String.raw`
int main(){try{int mode,n;if(!(std::cin>>mode>>n))return 2;
 switch(mode){${generated.map((o,i)=>`case ${i}: {
  std::vector<${o.symbols.query}> q(n);
  for(auto& r:q)std::cin>>r.a>>r.b>>r.n;
  for(int x:nested_${i}(q))std::cout<<x<<std::endl;
  break;
 }`).join('')}
 default:return 2;
 }
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
let seed=98n;
const rng=n=>(seed=seed*48271n%2147483647n)%n;
const sm=Array.from({length:122},()=>[rng(19n),rng(31n),rng(24n)]);
const edge=[[0n,0n,0n],[U,U,U],[U,0n,U],[0n,U,U],[P-1n,P+1n,U],[U/3n,U/2n,U],
 [2n,5n,P-8n],[2n,5n,P-3n],[1n,P+1n,6n],[P,P,0n],[2n,1n,U],[U,1n,3n]];
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-nested-horner-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated.map(x=>x.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(i,rows){return cp.spawnSync(exe,{input:i+' '+rows.length+'\n'+rows.map(q=>q.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checks=0,zero=0;
 for(const [i,s] of specs.entries()){
  const rows=[...edge,...sm,...edge.slice(2,9).reverse()];
  for(const q of sm)A.equal(numeric(s,q),brute(s,q));
  const r=run(i,rows);
  A.equal(r.status,0,r.stderr||r.error);
  A.equal(r.stdout.trim(),rows.map(q=>numeric(s,q)).join('\n'));
  const z=i===3?0:rows.filter(q=>{const [a,b]=s.clip(q);return a<=b&&(b+1n-a)%P===0n;}).length;
  A.equal(r.stderr,'z'.repeat(z));checks+=rows.length;zero+=z;
 }
 A.ok(zero>0);
 const bad=run(0,[[0n,U+1n,0n]]);
 A.equal(bad.status,1,bad.stderr);A.equal(bad.stdout,'');A.match(bad.stderr,/coordinates/);
 console.log('PASS nested shared coefficients:',checks,'compiled literal and numeric-column comparisons, modular zero and clipping paths.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

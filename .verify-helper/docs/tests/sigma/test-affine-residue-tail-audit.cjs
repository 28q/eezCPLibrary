'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js')),R=require(path.join(dir,'sigma-floor-moments.js')).clippedResidue;
const P=998244353n,U=1000000000000n,mod=(a,m)=>(a%m+m)%m;
const abs=a=>a<0n?-a:a,max=(a,b)=>a>b?a:b,min=(a,b)=>a<b?a:b;
function gcd(a,b){for(a=abs(a);b;[a,b]=[b,a%b]);return a;}
function score(kind,x,m,t){return kind===0?min(x,t):kind===1?max(0n,x-t):kind===2?abs(x-t):min(x,m-x);}
// Count a whole orbit as the increasing arithmetic sequence through the
// occupied congruence class, and explicitly enumerate the short remainder.
// No floor moments or Euclidean reciprocity enter the reference.
function oracle(kind,[a,b,c,d,l,m,r,t]){
 const x=a-d,y=b-c,n=l+r+1n,g=gcd(x,m),period=m/g,b0=mod(y-x*l,g),stop=kind===3?m/2n:t-c;
 const count=min(period,max(0n,(stop-b0>=0n?(stop-b0)/g+1n:0n)));
 const sum=k=>b0*k+g*k*(k-1n)/2n;
 const total=sum(period),left=sum(count),cap=left+(period-count)*stop;
 const block=kind===0?cap:kind===1?total-cap:kind===2?total+period*stop-2n*cap:
  left+m*(period-count)-(total-left);
 let result=block*(n/period);const tail=n%period;
 A.ok(tail<=125n);
 for(let j=0n;j<tail;++j)result+=score(kind,mod(x*(j-l)+y,m),m,t-c);
 return result;
}
const x='mod((a-d)*i+b-c,m)',t='t-c';
const source=[`sum(min(${x},${t}),i,-l,r)`,`sum(max(0,${x}-(${t})),i,-l,r)`,
 `sum(abs(${x}-(${t})),i,-l,r)`,`sum(min(${x},m-${x}),i,-l,r)`,
 `sum(min(mod((a-d)*i+b-c,m-1),${t}),i,l,-r)`,
 'sum(min(mod((a+d)*i+b-c,m),t-c),i,-l,r)',
 'sum(max(0,mod((a-d)*i+b+c,m)-(t+c)),i,-l,r)'];
const generated=source.map((s,i)=>{
 const names='a b c d l m r'+(i===3?'':' t');
 const out=Q.run(s,{mode:'queries',variables:names,queries:'2 3 1 4 3 9 8'+(i===3?'':' 2')});
 A.equal(out.choices[0]?.id,'clipped-affine-residue-sum',s);
 return {o:Out.queries(out,'auto','queries',false,'audit_res_'+i),plan:out.choices[0],names:names.split(' ')};
});
const harness=String.raw`
int main(){try{
 int case_id,n;if(!(std::cin>>case_id>>n))return 2;
 switch(case_id){${generated.map(({o},i)=>`case ${i}:{
  std::vector<${o.symbols.query}> rows(n);
  for(auto& q:rows)std::cin>>q.a>>q.b>>q.c>>q.d>>q.l>>q.m>>q.r${i===3?'':'>>q.t'};
  for(int x:audit_res_${i}(rows))std::cout<<x<<std::endl;
  break;
 }`).join('')}
 default:return 2;
 }
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
let seed=677n;
const rng=n=>(seed=(seed*48271n)%2147483647n)%n;
const rows=[];
for(const n of [1n,7n,8n,9n,10n,17n])for(const m of [1n,2n,21n,64n,P,P+1n,U])for(let z=0;z<3;++z){
 const l=n/3n,r=n-l-1n,A0=z===0?U-rng(771n):z===1?0n:rng(37n),d=z===1?U-rng(791n):rng(50n);
 rows.push([A0,rng(U),z===0?19n:0n,d,l,m,r,z===0?0n:z===1?m-1n:min(m+1n,U)]);
}
for(const m of [1n,97n,P,998244372n,999999999987n,U]){
 for(const slope of [0n,1n,-1n,m/2n,-m/3n]){
  const period=m/gcd(slope,m);
  const n=min(2n,(2n*U-125n)/period)*period+19n,l=n/2n,r=n-l-1n;
  for(const t of [0n,1n,m/2n,m-1n,m,min(U,m+7n)]){
   const c=t===0n?17n:0n;
   rows.push([max(slope,0n),U-19n,c,max(-slope,0n),l,m,r,t]);
  }
 }
}
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-affine-residue-audit-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,generated.map(z=>z.o.code).join('\n')+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(i,rows){return cp.spawnSync(exe,{input:i+' '+rows.length+'\n'+rows.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checks=0;
 const mixed=[...rows.slice(75),...rows.slice(0,75),...rows.slice(37,48).reverse()];
 for(let i=0;i<4;++i){
  const {plan,names}=generated[i],want=[];
  for(const row of mixed){
   const v=oracle(i,row);
   const exact=R.evalAt(plan,Object.fromEntries(names.map((n,k)=>[n,row[k]])));
   A.equal(String(exact),String(v));want.push(String(mod(v,P)));
  }
  const r=run(i,i===3?mixed.map(row=>row.slice(0,7)):mixed);
  A.equal(r.status,0,r.stderr||r.error);A.equal(r.stdout.trim(),want.join('\n'));checks+=mixed.length;
 }
 const empty=run(4,[[U,0n,0n,0n,1n,0n,1n,0n]]);
 A.equal(empty.status,0,empty.stderr);A.equal(empty.stdout.trim(),'0');
 for(const [i,row,error] of [
  [4,[0n,0n,0n,0n,0n,0n,0n,0n],/positive modulus/],
  [5,[U,0n,1n,1n,0n,31n,8n,0n],/abs <= 10/],
  [6,[1n,U,1n,0n,0n,31n,8n,0n],/abs <= 10/],
  [6,[1n,0n,1n,0n,0n,31n,8n,U],/abs <= 10/],
 ]){
  const r=run(i,[row]);A.equal(r.status,1,r.stderr);A.equal(r.stdout,'');A.match(r.stderr,error);
 }
 console.log('PASS affine residue tail audit:',checks,'exact and compiled orbit/remainder comparisons, 8/9 steps, and preserved checks.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

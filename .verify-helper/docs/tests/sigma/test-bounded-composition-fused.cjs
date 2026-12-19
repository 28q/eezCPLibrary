'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,M=Number(P),mod=x=>(x%P+P)%P;
const inv=[0n,1n];for(let i=2n;i<=1500n;++i)inv.push(mod(-(P/i)*inv[P%i]));
function choose(a,b){
 const x=a%P;if(b>x)return 0n;
 let c=1n;for(let i=1n;i<=b;++i)c=c*(x+1n-i)%P*inv[i]%P;
 return c;
}
function pow(a,n){let r=1n;for(a%=P;n;n>>=1n,a=a*a%P)if(n&1n)r=r*a%P;return r;}
// Independent direct modulus evaluation of each inclusion-exclusion sum;
// it uses the small target as the lower digit and never rolls coefficients.
function lucas(n,f,t,prefix){
 const max=n*(f-1n);
 if(t<0n||!prefix&&t>max)return 0n;
 if(prefix&&t>=max)return pow(f,n);
 const mirror=max-t-(prefix?1n:0n),flip=mirror<t;
 if(flip)t=mirror;
 let ans=0n;
 for(let j=0n;j<=n&&j*f<=t;++j){
  const k=t-j*f;
  ans=mod(ans+(j&1n?-1n:1n)*choose(n,j)*choose(n+k-(prefix?0n:1n),k));
 }
 return prefix&&flip?mod(pow(f,n)-ans):ans;
}
// Enumerate one allowed factor by a window of the previous row. This
// independent convolution oracle neither differentiates nor divides by i.
function small(n,f,u){
 let old=new Array(u+1).fill(0);old[0]=1;
 for(let j=0;j<n;++j){
  const next=new Array(u+1);let w=0;
  for(let i=0;i<=u;++i){w=(w+old[i]-(i>=f?old[i-f]:0)+M)%M;next[i]=w;}
  old=next;
 }
 return old;
}
const anchor=/Poly bc_dense\(long long n,\s*long long f,\s*int u,\s*Poly\s*&\s*inverse\)\s*\{/;
function exported(prefix){
 const s=prefix?'sum((-1)^k*C(n,k)*C(t-f*k+n,n),k,0,min(n,floor(t/f)))':
  'sum((-1)^k*C(n,k)*C(t-f*k+n-1,n-1),k,0,min(n,floor(t/f)))';
 const r=Q.run(s,{mode:'queries',variables:'n f t',queries:'12 4 14\n16 3 11'});
 A.equal(r.choices[0]?.id,'bounded-composition'+(prefix?'-prefix':''));
 const c=Out.queries(r,'auto','queries',false,prefix?'fused_prefix':'fused_row').code;
 A.match(c,anchor);
 return c.replace(anchor,x=>x+String.raw`std::cerr<<n<<' '<<f<<' '<<u<<'\n';`);
}
const harness=String.raw`
template<class Row,class F> void run(F f){
 int t;if(!(std::cin>>t))throw std::runtime_error("test input");
 std::vector<Row> qs(t);for(auto& q:qs)std::cin>>q.n>>q.f>>q.t;
 for(int a:f(qs))std::cout<<a<<'\n';
}
int main(){try{int mode;
 if(!(std::cin>>mode))return 2;
 if(mode)run<eez_sigma_fused_prefix_query>(fused_prefix);
 else run<eez_sigma_fused_row_query>(fused_row);
}catch(const std::runtime_error& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-compose-fused-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,exported(false)+'\n'+exported(true)+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(prefix,batch){return cp.spawnSync(exe,{input:Number(prefix)+'\n'+batch.length+'\n'+batch.map(q=>q.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let checks=0;
 function verify(prefix,batch,answers,dense){
  const r=run(prefix,batch);
  A.equal(r.status,0,r.stderr||r.error);
  A.equal(r.stdout.trim(),answers.join('\n'));
  A.equal(r.stderr.trim(),dense.trim());
  checks+=batch.length;
 }
 for(const prefix of [false,true]){
  for(const [n,f] of [[61,8],[90,6],[120,1600]]){
   const cap=n*(f-1),u=Math.min(800,Math.floor((cap-Number(prefix))/2));
   const table=small(n,f,u);if(prefix)for(let i=1;i<=u;++i)table[i]=(table[i]+table[i-1])%M;
   const totals=pow(BigInt(f),BigInt(n)),seen=new Set([0,1,2,u,f-1,f,f+1]);
   for(let i=0;i<=100;++i)seen.add(1+i*137%u);
   const batch=[],want=[];
   for(let t of seen)if(t<=u){
    batch.push([n,f,cap-t-Number(prefix)],[n,f,t],[n,f,t]);
    const v=BigInt(table[t]);want.push(prefix?mod(totals-v):v,v,v);
   }
   batch.push([n,f,cap+1]);want.push(prefix?totals:0n);
   verify(prefix,batch,want,`${n} ${f} ${u}`);
  }
  const nfs=[[P-7n,7n],[P-1n,3n],[P+2n,7n],[5n*P+5n,11n],[P-6n,U]];
  const U0=79n,high=[];
  for(const [n,f] of nfs){
   const max=n*(f-1n),s=[0n,1n,U0,5n,6n,7n,8n,9n];
   if(f<U)s.push(...s.map(t=>max-t-BigInt(prefix)));
   else for(let t=10n;t<U0;++t)s.push(t);
   for(const t of s)high.push([n,f,t]);
  }
  high.reverse();
  verify(prefix,high,high.map(q=>lucas(...q,prefix)),[...nfs].sort((a,b)=>a[0]<b[0]?-1:1).map(([n,f])=>`${n} ${f} ${U0}`).join('\n'));
  // Frobenius: below z^p the row at p+5 equals that at 5. Everything
  // after degree 10 below z^p is 0, and the prefix stays at 3^5.
  const last=2097151n,large=[[P+5n,3n,last],[P+5n,3n,10n],[P+5n,3n,11n]];
  verify(prefix,large,prefix?[243,243,243]:[0,1,0],`${P+5n} 3 ${last}`);
  const bypass=[[1n,3n,0n],[1n,1n,1n],[4n,3n,1n]];
  verify(prefix,bypass,bypass.map(q=>lucas(...q,prefix)),'');
  for(const [row,err] of [[[0,3,1],/must be positive/],[[U,3,U/2n],/12000000 step/]]){
   const r=run(prefix,[row]);A.equal(r.status,1,r.stderr);A.equal(r.stdout,'');A.match(r.stderr,err);
  }
 }
 console.log('PASS fused bounded compositions:',checks,'compiled literal convolution, modular Lucas and Frobenius comparisons.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

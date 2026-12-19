'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),Out=require(path.join(dir,'code-output.js'));
const P=998244353n,U=1000000000000n,M=Number(P);
const mod=x=>(x%P+P)%P;
function pow(a,n){let v=1n;for(;n;n>>=1n,a=a*a%P)if(n&1n)v=v*a%P;return v;}
// Direct alternating sum per answer, without a shared power or factor table.
function direct(n,k){
 if(n===0n)return String(k===0n?1:0);
 if(k>=n)return '0';
 if(k>n-1n-k)k=n-1n-k;
 const digit=(n+1n)%P,limit=digit<k?digit:k;
 let ans=0n,choose=1n;
 for(let j=0n;j<=limit;++j){
  ans=mod(ans+choose*pow(k+1n-j,n));
  if(j<limit)choose=mod(-choose*(digit-j)*pow(j+1n,P-2n));
 }
 return String(ans);
}
// Independent insertion recurrence keeps all k, without reflection or
// the generated alternating sum. Values stay exactly representable.
function insertion(n){
 let row=[1];
 for(let m=1;m<=n;++m){
  const v=new Array(m);
  for(let k=0;k<m;++k)v[k]=((k+1)*(row[k]||0)+(m-k)*(row[k-1]||0))%M;
  row=v;
 }
 return row;
}
const native=Q.run('eulerian(n,k)',{mode:'queries',variables:'n k',queries:'5 2\n7 3'});
A.equal(native.choices[0]?.id,'eulerian-coefficients');
const raw=Out.queries(native,'auto','queries',false,'shared_euler').code;
const factorStart=/vector<EuFactor> eu_factors\(int limit\)\s*\{/;
const nttStart=/if\s*\(use_ntt\)\s*\{/;
A.match(raw,factorStart);A.match(raw,nttStart);
const diagnostic=raw.replace(factorStart,x=>x+String.raw`cerr<<"factors:"<<limit<<'\n';`)
 .replace(nttStart,x=>x+String.raw`cerr<<"ntt:"<<h<<'\n';`);
const harness=String.raw`
int main(){try{
 int t;if(!(std::cin>>t))return 2;
 std::vector<eez_sigma_shared_euler_query> qs(t);
 for(auto& q:qs)if(!(std::cin>>q.n>>q.k))return 2;
 auto ans=shared_euler(qs);
 for(int a:ans)std::cout<<a<<'\n';
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
`;
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-eu-powers-'));
try{
 const src=path.join(temp,'oracle.cpp'),exe=path.join(temp,'oracle');
 fs.writeFileSync(src,diagnostic+'\n'+harness);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',src,'-o',exe],{stdio:'inherit'});
 function run(a){return cp.spawnSync(exe,{input:a.length+'\n'+a.map(v=>v.join(' ')).join('\n')+'\n',encoding:'utf8',timeout:20000});}
 let cases=0;
 function check(rows,want,trace){
  const r=run(rows);
  A.equal(r.status,0,r.stderr||r.error);
  A.equal(r.stderr.trim(),trace);
  A.equal(r.stdout.trim(),want.join('\n'));
  cases+=rows.length;
 }
 const N=1041,row=insertion(N),dense=Array.from({length:N},(_,i)=>[N,i*137%N]);
 check(dense,dense.map(a=>String(row[a[1]])),'factors:521\nntt:520');
 const sparse=[];
 for(let i=0;i<34;++i){
  const n=i%3===0?U-BigInt(i):(1000n-BigInt(i))*P+BigInt(i%11);
  const k=BigInt(511+i%5);
  sparse.push([n,k],[n,n-1n-k],[n,3n],[n,k]);
 }
 sparse.reverse();
 check(sparse,sparse.map(a=>direct(...a)),'factors:516');
 const bypass=[[U,511n],[P-1n,262143n],[0n,0n],[0n,1n],[5n,5n],[8n,7n],[U,511n]];
 check(bypass,bypass.map(a=>direct(...a)),'');
 const cap=Array.from({length:6},(_,i)=>[(1000n-BigInt(i))*P+1n,262143n]);
 check(cap.slice(0,5),cap.slice(0,5).map(a=>direct(...a)),'factors:262144');
 check([],[],'');
 for(const [input,err] of [[cap,/^Eulerian batch exceeds 120000000/],[[[U,262144n]],/2\^18/],[[[U+1n,1n]],/coordinates/],[[[U,-1n]],/coordinates/]]){
  const r=run(input);A.equal(r.status,1,r.stderr);A.equal(r.stdout,'');A.match(r.stderr,err);A.doesNotMatch(r.stderr,/factors:/);
 }
 console.log('PASS Eulerian shared powers:',cases,'compiled insertion/direct comparisons and dense, sparse, bypass and work-limit probes.');
}finally{fs.rmSync(temp,{recursive:true,force:true});}

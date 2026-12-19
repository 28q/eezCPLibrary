'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const r=Q.run('mahonian(n,k)',{mode:'queries',variables:'n k',queries:'100 2200\n1000000000000 9'});
assert.equal(r.choices[0]?.id,'mahonian-inversions');
const P=998244353,U=1000000000000n;
function far(n,k){
 const num=Array(k+1).fill(0n),bin=[1n];num[0]=1n;
 // Build the numerator product directly, without pentagonal taps.
 for(let i=1;i<=k;++i)for(let j=k;j>=i;--j)num[j]-=num[j-i];
 for(let i=1;i<=k;++i)bin[i]=bin[i-1]*(n+BigInt(i-1))/BigInt(i);
 const out=num.reduce((a,v,i)=>a+v*bin[k-i],0n),p=BigInt(P);
 return String((out%p+p)%p);
}
function oracle(points){
 const answer=[],groups=new Map();let limit=0,maxN=0;
 points.forEach(([n,k],i)=>{
  const max=n*(n-1n)/2n;
  if(k>max){answer[i]='0';return;}
  if(k>max-k)k=max-k;
  if(!k){answer[i]='1';return;}
  if(n>1000n){answer[i]=far(n,Number(k));return;}
  const row=Number(n),column=Number(k);
  if(!groups.has(row))groups.set(row,[]);
  groups.get(row).push([column,i]);limit=Math.max(limit,column);maxN=Math.max(maxN,row);
 });
 let p=new Int32Array(limit+1).fill(1),next=new Int32Array(limit+1);
 for(let n=1;n<=maxN;++n){
  if(n>1){
   let running=0;
   for(let k=0;k<=limit;++k){running=(running+p[k]-(k>=n?p[k-n]:0)+P)%P;next[k]=running;}
   [p,next]=[next,p];
  }
  for(const [k,i] of groups.get(n)||[])answer[i]=String((p[k]-(k?p[k-1]:0)+P)%P);
 }
 return answer;
}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-mahonian-shared-'));
try{
 const original=C.generate(r,'auto').split('#ifndef SIGMA_NO_MAIN')[0];
 const generated='long long test_budget=120000000;\n'+original
  .replace('long long left=120000000,first_dp=-1;','long long left=test_budget,first_dp=-1;')
  .replace('const int width=widths[next_dp++];mh_spend(left,(N-dp_n)*(width+1));',
    'const int width=widths[next_dp++];std::cerr<<N<<" "<<width<<"\\n";mh_spend(left,(N-dp_n)*(width+1));')+
  'int main(){try{int count;if(!(std::cin>>test_budget>>count))return 2;std::vector<Query> rows;for(int i=0;i<count;++i){long long n,k;std::cin>>n>>k;rows.push_back({n,k,i});}for(auto x:solve_queries(rows))std::cout<<x.v<<"\\n";}catch(const std::exception& e){std::cerr<<e.what()<<"\\n";return 1;}}';
 const source=path.join(tmp,'mah.cpp'),exe=path.join(tmp,'mah');
 fs.writeFileSync(source,generated);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
 function send(rows,budget=120000000){return cp.spawnSync(exe,{input:budget+' '+rows.length+'\n'+rows.map(x=>x.join(' ')).join('\n'),encoding:'utf8'});}
 function check(rows,budget,trace){
  const out=send(rows,budget);
  assert.equal(out.status,0,out.stderr);
  assert.deepEqual(out.stdout.trim().split(/\s+/),oracle(rows));
  if(trace!==undefined)assert.equal(out.stderr.trim(),trace);
 }
 const reflected=121n*120n/2n-940n;
 const rows=[[U,9n],[135n,600n],[100n,4950n-1100n],[126n,3n],[100n,2200n],
  [0n,0n],[121n,reflected],[1n,U],[121n,940n],[135n,600n],[4n,0n]];
 const trace='100 2200\n121 940\n135 600';
 check(rows,248301,trace);
 check([...rows,[400n,6500n]],120000000,trace); // independent FPS row
 const over=send(rows,248300);
 assert.equal(over.status,1);
 assert.equal(over.stdout,'');
 assert.match(over.stderr,/estimated 120M work limit exceeded/);
 check([[U,0n],[U,91n],[U-1n,4n],[U,91n]],120000000,'');
 check([[100n,2100n],[100n,1000n]],120000000,'');
 // Previously the sum of independent rectangular DP costs exceeded the
 // hard 120M estimate; this batch now fits by sharing already-built rows.
 const many=Array.from({length:91},(_,i)=>{
  const n=200+i,limit=Math.floor(n*(n-1)/4);
  return [BigInt(n),BigInt(Math.min(limit,9200+(i*227)%4500))];
 }).reverse();
 assert(many.reduce((s,[n,k])=>s+n*(k+1n),0n)>120000000n);
 check(many,120000000);
 for(const [value,msg] of [[-1n,/coordinates must be in/],[262144n,/requires reflected K < 2\^18/]]){
  const error=send([[U,value]]);
  assert.equal(error.status,1,error.stderr);
  assert.equal(error.stdout,'');
  assert.match(error.stderr,msg);
 }
 for(const q of [[],[[0n,1n]]])assert.equal(send(q).stdout.trim(),q.length?'0':'');
 console.log('PASS shared Mahonian DP: varying/reflected widths, unsorted duplicates, DP/FPS/far, exact cumulative guard, large admitted batch and existing domain.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}

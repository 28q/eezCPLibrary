'use strict';
const fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process'),assert=require('node:assert/strict');
const dir=fs.existsSync(path.join(__dirname,'queries.js'))?__dirname:path.resolve(__dirname,'../../static/sigma');
const Q=require(path.join(dir,'queries.js')),C=require(path.join(dir,'query-cpp.js'));
const P=998244353n,U=1000000000000n,mod=x=>(x%P+P)%P;
const formula='sum((k^8+3*k^5-2*k+5/3)*C(n,k)*C(m,r-k),k,max(0,r-m),min(n,r))';
const analysis=Q.run(formula,{mode:'queries',variables:'n m r',queries:'17 11 12\n4000000 2000000 90'});
assert.equal(analysis.choices[0]?.id,'weighted-vandermonde');
assert.equal(analysis.choices[0].coeff.length,9);
assert(analysis.choices[0].coeff.every(x=>x.a%P!==0n));
function pow(a,e){let x=1n;for(a=mod(a);e;e>>=1n,a=a*a%P)if(e&1n)x=x*a%P;return x;}
function lucas(n,k){
 if(k<0n||k>n)return 0n;
 let v=1n;
 for(;k;n/=P,k/=P){
  const a=n%P,b=k%P;
  if(b>a)return 0n;
  const t=b<a-b?b:a-b;
  let exact=1n;
  for(let i=1n;i<=t;++i)exact=exact*(a-i+1n)/i;
  v=v*(exact%P)%P;
 }
 return v;
}
const c0=5n*pow(3n,P-2n)%P;
function oracle([n,m,r]){
 let out=0n;
 for(let k=r>m?r-m:0n;k<=n&&k<=r;++k){
  const w=mod(pow(k,8n)+3n*pow(k,5n)-2n*k+c0);
  out=mod(out+lucas(n,k)*lucas(m,r-k)*w);
 }
 return String(out);
}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-vandermonde-chain-'));
try{
 const raw=C.generate(analysis,'auto').split('#ifndef SIGMA_NO_MAIN')[0];
 let generated='long long test_budget=4000000,test_anchors=0,test_shifts=0;\n'+raw
    .replace('sparse_work=0,remaining=4000000;','sparse_work=0,remaining=test_budget;')
    .replace('mint vdm_sparse_choose(long long n,long long k,long long& left){','mint vdm_sparse_choose(long long n,long long k,long long& left){++test_anchors;')
    .replace('left-=gap;','left-=gap;++test_shifts;');
 generated+='int main(){try{int count;if(!(std::cin>>test_budget>>count))return 2;std::vector<Query> qs;for(int i=0;i<count;++i){long long n,m,r;std::cin>>n>>m>>r;qs.push_back({n,m,r,i});}auto a=solve_queries(qs);for(auto x:a)std::cout<<x.v<<"\\n";std::cerr<<test_anchors<<" "<<test_shifts<<"\\n";}catch(const std::exception& e){std::cerr<<e.what()<<"\\n";return 1;}}';
 const source=path.join(tmp,'verify.cpp'),exe=path.join(tmp,'verify');
 fs.writeFileSync(source,generated);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',source,'-o',exe],{stdio:'inherit'});
 function run(rows,b=4000000){return cp.spawnSync(exe,{input:b+' '+rows.length+'\n'+rows.map(row=>row.join(' ')).join('\n')+'\n',encoding:'utf8'});}
 function compare(rows,b=4000000,trace){
  const got=run(rows,b);assert.equal(got.status,0,got.stderr);
  assert.deepEqual(got.stdout.trim().split(/\s+/),rows.map(oracle));
  if(trace!==undefined)assert.equal(got.stderr.trim(),trace);
 }
 const long=[4000000n,3000000n,90n];
 compare([long],98,'1 8');
 const short=[4000000n,3000000n,4n];
 compare([short],10,'5 0');
 const shortOver=run([short],9);
 assert.equal(shortOver.status,1,shortOver.stderr);
 assert.match(shortOver.stderr,/sparse product exceeds 4000000 terms/);
 const over=run([long],97);
 assert.equal(over.status,1,over.stderr);assert.equal(over.stdout,'');
 assert.match(over.stderr,/sparse product exceeds 4000000 terms/);
 // Each isolated product after the denominator wrap must be recomputed.
 compare([[P-70n,75n,70n]],4000000,'2 2');
 compare([[P-70n,75n,P+3n]],4000000,'9 0');
 // Low positive denominator but numerator wraps, so the Lucas value becomes zero.
 compare([[100n*P+195n,5n,50n*P+3n]],4000000,'1 3');
 compare([[P,3n,2n],[U,5n,2n],[long[0],long[1],long[2]],[183n,217n,235n],[P-70n,75n,70n],long,
  [5n,7n,15n],[5000000n,5n,4n],[0n,3n,2n]]);
 let seed=17;
 const rng=m=>(seed=seed*48271%2147483647)%m;
 const small=Array.from({length:144},()=>[BigInt(rng(32)),BigInt(rng(47)),BigInt(rng(85))]);
 compare(small);
 const rows=Array.from({length:1000},()=>[4010000n,3000000n,1000n]);
 const many=run(rows);
 assert.equal(many.status,0,many.stderr);assert.equal(many.stderr.trim(),'1000 8000');
 assert.deepEqual(many.stdout.trim().split(/\s+/),Array(1000).fill(oracle(rows[0])));
 for(const [row,msg] of [[[-1n,0n,0n],/coordinates must be in/],[[U+1n,1n,1n],/coordinates must be in/],
  [[600000000n,200000000n,400000000n],/sparse product exceeds 4000000 terms/]]){
  const t=run([row]);assert.equal(t.status,1,t.stderr);assert.equal(t.stdout,'');assert.match(t.stderr,msg);
 }
 console.log('PASS Vandermonde sparse chain: independent Lucas convolution, both kinds of digit wrap, dense/sparse mixing, order, exact work gate and original caps.');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}

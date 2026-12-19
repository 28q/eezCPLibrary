(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const ID='eulerian-coefficients',LIMIT=1000000000000n,KMAX=(1<<18)-1,BUDGET=120000000;
const integer=(a,n)=>a?.type==='num'&&a.value.eq(n);
const same=(a,b)=>E.format(a)===E.format(b);
const natural=x=>x?.type==='var'||x?.type==='num'&&x.value.b===1n&&x.value.a>=0n&&x.value.a<=LIMIT;
const varNamed=(a,b)=>a?.type==='var'&&b?.type==='var'&&a.name===b.name;
const addOne=(a,b)=>a?.type==='bin'&&a.op==='+'&&(
 integer(a.left,1)&&same(a.right,b)||integer(a.right,1)&&same(a.left,b)
)||a?.type==='num'&&b?.type==='num'&&a.value.eq(b.value.add(1));
const factors=a=>a.type==='bin'&&a.op==='*'?[...factors(a.left),...factors(a.right)]:[a];

// [x^K](1−x)^(N+1)Σ_{i>=0}(i+1)^N x^i. Starting with N=0,
// applying 1+x·d/dx to the right-hand series proves the usual Eulerian
// recurrence after multiplication by (1−x)^(N+2).
function sumArgs(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [body,j,L,K]=ast.args;
 if(j.type!=='var'||!integer(L,0)||!natural(K)||varNamed(K,j))return null;
 const fs=factors(body);
 if(fs.length!==3)return null;
 const B=fs.find(a=>a.type==='call'&&a.name==='binomial'&&varNamed(a.args[1],j));
 const sign=fs.find(a=>a.type==='bin'&&a.op==='^'&&varNamed(a.right,j)&&
  (integer(a.left,-1)||a.left.type==='neg'&&integer(a.left.x,1)));
 const power=fs.find(a=>a!==B&&a!==sign);
 if(!B||!sign||power?.type!=='bin'||power.op!=='^')return null;
 const N=power.right,base=power.left;
 if(!natural(N)||varNamed(N,j)||!addOne(B.args[0],N))return null;
 if(base.type!=='bin'||base.op!=='-'||!varNamed(base.right,j)||!addOne(base.left,K))return null;
 return [N,K];
}
function match(ast){
 const formula=sumArgs(ast);
 const args=formula||(ast?.type==='call'&&ast.name==='eulerian'&&ast.args.length===2&&ast.args.every(natural)?ast.args:null);
 if(!args)return null;
 return {id:ID,name:formula?'交代二項和 → 降下数別の順列数':'降下数別の順列数 → 有限和 / 畳み込み',args,proven:true,
  cost:'整列 O(Q log Q)。同じ N では長さ H+1 の係数列を共有。係数準備 O((H+1) log(N+2))。残りは異なる K の有限和、または O(H log(H+2)) の畳み込み。追加メモリ O(Q+H)。',
  condition:'0≤N,K≤10¹²。空の順列は K=0 で1通り。N>0 では K≥N の値は0。対称性で K←min(K,N−1−K) とした後 K<2¹⁸。C++ の推定作業量は呼び出し全体で1.2億まで。画面の非自明な厳密値は N≤4096、縮めた K≤512。',
  definition:'N 要素の順列で、隣接する p[i]>p[i+1] をちょうど K 個持つものを数える。',
  derivation:'通常母関数 (1−x)^(N+1) Σᵢ(i+1)^N xⁱ の x^K の係数。小さい入力では有限和、多数の K では畳み込みを使う。長い係数列のべき乗は、素数の結果から積で再利用する。順列の大小を反転すると降下数 K と N−1−K が入れ替わる。'};
}
function exact(args,budget){
 if(args.length!==2||args.some(x=>x.b!==1n)||args[0].a<0n||args[0].a>LIMIT||args[1].a < -LIMIT||args[1].a>LIMIT)
  throw Error('eulerian は整数 0 ≤ n ≤ 10¹²、|k| ≤ 10¹² が必要です');
 const [n,k]=args.map(x=>x.a);
 if(n===0n)return E.q(k===0n?1:0);
 if(k<0n||k>=n)return E.q(0);
 const r=k<n-1n-k?k:n-1n-k;
 if(!r)return E.q(1);
 if(n>4096n||r>512n)throw Error('Eulerian 数の厳密検算は n≤4096、対称化後の k≤512 です');
 if(budget&&(budget.steps+=Number(r+1n)*(2*n.toString(2).length+1))>600000)
  throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 let ans=0n,coef=1n;
 for(let j=0n;j<=r;j++){
  const x=coef*(r+1n-j)**n;ans+=j%2n?-x:x;
  if(j<r)coef=coef*(n+1n-j)/(j+1n);
 }
 return E.q(ans);
}
function evalAt(plan,env){return exact(plan.args.map(x=>x.type==='num'?x.value:E.q(env[x.name])));}

const defs=String.raw`
int eu_bits(long long n){int b=0;for(;n;n>>=1)++b;return b;}
struct EuFactor {int p=0,q=0;};
vector<EuFactor> eu_factors(int limit){
 vector<EuFactor> f(limit+1);vector<int> primes;
 for(int i=2;i<=limit;++i){
  if(!f[i].p){f[i].p=i;primes.push_back(i);}
  const int room=limit/i;
  for(int p:primes){
   if(p>room)break;
   f[i*p]={p,i};
   if(p==f[i].p)break;
  }
 }
 return f;
}
`;
function cpp(plan,{integer,bindings}){
 const [n,k]=plan.args.map(x=>'checked_nonnegative('+integer(x)+')');
 const body=String.raw`
constexpr int E_KMAX=${KMAX},E_SIEVE_MIN=512;long long budget=${BUDGET}LL;
struct Row {long long n;int k,id;};
vector<Row> rows;rows.reserve(qs.size());
for(auto q:qs){${bindings}long long N=${n},K=${k};
 if(!N){answer[q.id]=mint(!K);continue;}
 if(K>=N)continue;
 K=min(K,N-1-K);
 if(!K){answer[q.id]=mint(1);continue;}
 if(K>E_KMAX)throw runtime_error("Eulerian reflected k must be < 2^18");
 rows.push_back({N,int(K),q.id});
}
auto compare=[](const Row& a,const Row& b){return a.n!=b.n?a.n<b.n:a.k<b.k;};
if(!is_sorted(rows.begin(),rows.end(),compare))sort(rows.begin(),rows.end(),compare);
struct Batch {size_t i,end;int h,cap;bool use_ntt;};
vector<Batch> batches;int factor_limit=0;
for(size_t i=0;i<rows.size();){
 const long long N=rows[i].n;size_t end=i+1;
 while(end<rows.size()&&rows[end].n==N)++end;
 const int h=rows[end-1].k;
 // For j<MOD, the other digits of j are zero: coefficients beyond the
 // low digit of N+1 vanish. No factorial or inverse of N is taken.
 const int cap=min<long long>(h,(N+1)%MOD);
 long long sparse=0;
 for(size_t j=i;j<end;++j)if(j==i||rows[j].k!=rows[j-1].k)sparse+=min(cap,rows[j].k)+1LL;
 int width=1,lg=0;while(width<h+cap+1){width<<=1;++lg;}
 const long long dense=cap<32?(h+1LL)*(cap+1):1LL*width*(3*lg+1);
 const bool use_ntt=dense<sparse;
 // Upper bound estimate for exponentiation, coefficient setup, and
 // the selected finite-sum or convolution work; bounded over the batch.
 const long long work=(cap?h+1LL:sparse)*(2*eu_bits(N)+1)+4LL*(cap+1)+(use_ntt?dense:sparse);
 if(work>budget)throw runtime_error("Eulerian batch exceeds 120000000 estimated operations");
 budget-=work;
 if(cap&&h>=E_SIEVE_MIN)factor_limit=max(factor_limit,h+1);
 batches.push_back({i,end,h,cap,use_ntt});i=end;
}
const auto factors=factor_limit?eu_factors(factor_limit):vector<EuFactor>{};
Poly inverse{0,1};
for(const Batch& batch:batches){
 const auto [i,end,h,cap,use_ntt]=batch;
 const long long N=rows[i].n;
 if(!cap){
  // When N+1 is a multiple of MOD, the truncated signed binomial
  // series is 1: only the requested powers are needed.
  for(size_t j=i;j<end;){
   const int k=rows[j].k;const mint v=mint(k+1).pow(N);
   do{answer[rows[j].id]=v;++j;}while(j<end&&rows[j].k==k);
  }
  continue;
 }
 int old=(int)inverse.size();if(cap>=old)inverse.resize(cap+1);
 for(int j=old;j<=cap;++j)inverse[j]=-mint(MOD/j)*inverse[MOD%j];
 Poly choose(cap+1),powers(h+1);choose[0]=1;
 for(int j=1;j<=cap;++j)choose[j]=-choose[j-1]*mint(N+2-j)*inverse[j];
 if(h<E_SIEVE_MIN){
  for(int j=0;j<=h;++j)powers[j]=mint(j+1).pow(N);
 }else{
  // (pq)^N=p^N*q^N. Linear-sieve factors are smaller than pq;
  // the same factor table works for every exponent N in this batch.
  powers[0]=1;
  for(int j=2;j<=h+1;++j){
   const auto [p,q]=factors[j];
   powers[j-1]=q?powers[p-1]*powers[q-1]:mint(j).pow(N);
  }
 }
 if(use_ntt){
  Poly coefficients=mul(std::move(choose),std::move(powers));
  for(size_t j=i;j<end;++j)answer[rows[j].id]=coefficients[rows[j].k];
 }else{
  for(size_t j=i;j<end;){
   const int k=rows[j].k;mint v=0;
   for(int t=0;t<=min(cap,k);++t)v+=choose[t]*powers[k-t];
   do{answer[rows[j].id]=v;++j;}while(j<end&&rows[j].k==k);
  }
 }
}
`;
 return {defs,body};
}
const api={ID,match,sumArgs,exact,evalAt,cpp,LIMIT};root.SigmaEulerianCoefficients=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);

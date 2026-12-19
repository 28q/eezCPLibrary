(function(root){
'use strict';

const E = root.SigmaEngine || (typeof require !== 'undefined' ? require('./engine.js') : null);
const ID = 'binomial-weighted-range';
const BUDGET = 4000000;
const DEGREE_LIMIT = 6;
const one = () => ({type:'num',value:E.q(1)});
const flatten = a => a.type === 'neg' ? [{type:'num',value:E.q(-1)},...flatten(a.x)] :
 a.type === 'bin' && a.op === '*' ? [...flatten(a.left),...flatten(a.right)] : [a];

function fallingCoefficients(poly) {
 const values = poly.map((_,k) => poly.reduceRight((r,c) => r.mul(k).add(c),E.q(0)));
 const ret = [];
 let fac = 1;
 for (let j=0; j<poly.length; ++j) {
  ret.push(values[0].div(fac));
  for (let i=0; i+1<values.length; ++i) values[i] = values[i+1].sub(values[i]);
  values.pop();
  fac *= j+1;
 }
 return ret;
}

function match(ast, scalar) {
 if (ast.type !== 'call' || ast.name !== 'sum') return null;
 const [body, index, lo, hi] = ast.args;
 if (!scalar(lo) || !scalar(hi)) return null;
 // Exact-count kernels also use this module. Installing the optimizer
 // here keeps evaluating a sum from replacing the standalone analyzer.
 const O = root.SigmaOptimize || (typeof require !== 'undefined' ? require('./optimize.js') : null);
 const divideMod = x => x.b % BigInt(O.MOD) !== 0n;
 const isK = a => a.type === 'var' && a.name === index.name;
 let upper = null, base = E.q(1), w = one();
 for (const term of flatten(body)) {
  if (term.type === 'call' && term.name === 'binomial' && isK(term.args[1]) &&
      !O.free(term.args[0], index.name) && scalar(term.args[0])) {
   if (upper) return null;
   upper = term.args[0];
  } else if (term.type === 'bin' && term.op === '^' && isK(term.right) &&
             !E.freeVariables(term.left).length) {
   const p = O.polynomial(term.left);
   if (!p || p.length !== 1 || !divideMod(p[0])) return null;
   base = base.mul(p[0]);
  } else {
   if (E.freeVariables(term).some(name => name !== index.name)) return null;
   w = {type:'bin',op:'*',left:w,right:term};
  }
 }
 if (!upper) return null;
 const poly = O.polynomial(O.substitute(w,index.name,{type:'var',name:'n'}));
 if (!poly || poly.length > DEGREE_LIMIT + 1 || !poly.every(divideMod)) return null;
 return {
  id:ID, name:'重み付き二項係数の区間和 → 行ごとの累積和 / Lucas 分解',
  cost:'適格なクエリを行・区間で整列 O(Q log Q)。累積和の合計 O(D Σ(U+1))、残りは区間走査・初期係数構築の合計 O(W + DQ)。D は重みの次数+1、U は各行で作る累積和の末尾。追加メモリ O(Q+max U)。',
  condition:'0 ≤ N ≤ 10¹²、空でない区間は L ≥ 0（R>N の部分は 0）。底 a は固定有理数、重み w(k) は6次以下。法 p で各分母は非零。N<2²¹ の行だけ累積和の候補。C++ 1回の呼出しで、走査・初期係数構築・累積和の推定作業量は合計400万まで。',
  derivation:'(k)ⱼ C(N,k)=(N)ⱼ C(N−j,k−j)。桁で分けた後、各桁の部分和は区間を直接走査するか、短い補集合を全和から引く。同じ小さい行では隣接する二項項を漸化式で生成する。累積和は共有すると安い範囲まで作り、遠い区間は直接計算する。',
  definition:'行の全和は (1+a)^N。交代和と p−1 行の区間には閉形式を使う。定数底0の場合は k=0 の項だけ。',
  upper, lo, hi, base, coefficients:fallingCoefficients(poly), constant:poly[0], proven:true,
 };
}

const chooseHelpers=String.raw`
void bw_spend(long long& budget,long long cost) {
 if(cost>budget)throw runtime_error("binomial range exceeds the 4000000-step work limit");
 budget-=cost;
}
int bw_seed_cost(int n,int k) {
 return min(min(k,n-k),MOD-1-n);
}
// For v=p-1-n, C(n,k)=(-1)^k C(v+k,v) mod p. This third
// side of Pascal's triangle also gives a short seed near row p-1.
mint bw_choose(int n,int k,long long& budget) {
 if(k<0||k>n)return 0;
 int side=min(k,n-k),v=MOD-1-n;
 bool complement=v<side;
 int take=complement?v:side, top=complement?v+k:n;
 bw_spend(budget,take);
 mint num=1,den=1;
 for(int j=1;j<=take;++j){num*=top-j+1;den*=j;}
 if(take)num*=den.inv();
 return complement&&k%2?-num:num;
}
`;
const helpers=chooseHelpers+String.raw`
mint bw_scan(int n,int l,int r,mint a,bool down,long long& budget) {
 if(l>r)return 0;
 bw_spend(budget,r-l+1);
 int k=down?r:l,end=down?l:r,step=down?-1:1;
 mint term=bw_choose(n,k,budget)*a.pow(k),ans=term;
 if(k==end)return ans;
 mint advance=down?a.inv():a;
 // Batch the consecutive nonzero denominators; only one inversion per block.
 mint prefix[257],inv[256];
 while(k!=end) {
  int size=min(256,abs(end-k));prefix[0]=1;
  for(int j=0;j<size;++j)prefix[j+1]=prefix[j]*mint((down?n-k:k)+j+1);
  mint back=prefix[size].inv();
  for(int j=size-1;j>=0;--j){
   inv[j]=back*prefix[j];back*=mint((down?n-k:k)+j+1);
  }
  for(int j=0;j<size;++j){
   term*=mint(down?k:n-k)*inv[j]*advance;
   ans+=term;k+=step;
  }
 }
 return ans;
}
mint bw_alt_prefix(int n,int x,long long& budget) {
 if(x<0)return 0;
 if(n==0)return 1;
 if(x>=n)return 0;
 mint v=bw_choose(n-1,x,budget);
 return x%2?-v:v;
}
mint bw_digit_range(int n,int l,int r,mint a,long long& budget) {
 r=min(r,n);if(l>r)return 0;
 if(!a.v)return l==0?mint(1):mint(0);
 if(l==0&&r==n)return (a+1).pow(n);
 if(a.v==MOD-1)return bw_alt_prefix(n,r,budget)-bw_alt_prefix(n,l-1,budget);
 if(n==MOD-1){
  mint b=-a;int len=r-l+1;
  return b.pow(l)*(mint(1)-b.pow(len))/(mint(1)-b);
 }
 int lc=bw_seed_cost(n,l),rc=bw_seed_cost(n,r);
 long long inside=1LL+r-l+min(lc,rc),outside=1LL*l+n-r;
 if(inside<=outside)return bw_scan(n,l,r,a,rc<lc,budget);
 return (a+1).pow(n)-bw_scan(n,0,l-1,a,false,budget)-bw_scan(n,r+1,n,a,true,budget);
}
mint bw_range(long long n,long long l,long long r,mint a,long long& budget) {
 l=max(0LL,l);r=min(n,r);if(l>r)return 0;
 if(l==0&&r==n)return (a+1).pow(n);
 int u=int(n/MOD),v=int(n%MOD), h=int(l/MOD), j=int(r/MOD), x=int(l%MOD),y=int(r%MOD);
 // N≤10^12<p^2. Lucas separates the two digits, and a^p=a.
 if(h==j)return bw_choose(u,h,budget)*a.pow(h)*bw_digit_range(v,x,y,a,budget);
 mint ans=bw_choose(u,h,budget)*a.pow(h)*bw_digit_range(v,x,v,a,budget);
 ans+=bw_choose(u,j,budget)*a.pow(j)*bw_digit_range(v,0,y,a,budget);
 if(h+1<j)ans+=bw_digit_range(u,h+1,j-1,a,budget)*(a+1).pow(v);
 return ans;
}
`;

const batchHelpers=String.raw`
// Exact charge of the existing sparse route when the whole row fits in
// one MOD digit below 2^21. Power and constant overhead are not charged.
long long bw_falling_cost(int n,int l,int r,mint a,const mint* coeff,int d){
 long long work=0;
 for(int j=0;j<d&&j<=n;++j)if(coeff[j].v){
  int row=n-j,left=max(0,l-j),right=min(row,r-j);
  if(left>right||(left==0&&right==row))continue;
  if(a.v==MOD-1){
   if(right<row)work+=bw_seed_cost(row-1,right);
   if(left>0)work+=bw_seed_cost(row-1,left-1);
  }else{
   long long inside=1LL+right-left+min(bw_seed_cost(row,left),bw_seed_cost(row,right));
   long long outside=1LL*left+row-right;
   work+=min(inside,outside);
  }
 }
 return work;
}
mint bw_weighted_sparse(long long n,long long l,long long r,mint a,const mint* coeff,int d,long long& budget){
 mint answer=0,factor=1;
 for(int j=0;j<d&&j<=n&&factor.v;++j){
  if(coeff[j].v)answer+=coeff[j]*factor*bw_range(n-j,l-j,r-j,a,budget);
  factor*=mint(n-j)*a;
 }
 return answer;
}
// C(n,k+1)a^(k+1)=C(n,k)a^k*(n-k)a/(k+1); 1 <= k+1 <= 2^21 < MOD.
Poly bw_weighted_prefix(int n,int hi,mint a,const mint* coeff,int d,Poly& inverse){
 int old=(int)inverse.size();if(hi>=old)inverse.resize(hi+1);
 for(int i=old;i<=hi;++i)inverse[i]=-mint(MOD/i)*inverse[MOD%i];
 Poly prefix(hi+2);mint term=1;
 for(int k=0;k<=hi;++k){
  mint weight=coeff[d-1];
  for(int j=d-1;j>0;--j)weight=weight*mint(k-j+1)+coeff[j-1];
  prefix[k+1]=prefix[k]+weight*term;
  if(k<hi)term*=mint(n-k)*a*inverse[k+1];
 }
 return prefix;
}
`;

function cpp(plan,{integer,lit,bindings}) {
 const terms=plan.coefficients.map(lit),base=lit(plan.base);
 while(terms.length>1&&terms.at(-1)==='0')terms.pop();
 const init='long long L=checked_signed('+integer(plan.lo)+'),R=checked_signed('+integer(plan.hi)+');if(L>R)continue;'+
  'long long N=checked_signed('+integer(plan.upper)+');';
 const body='constexpr long long BW_BUDGET='+BUDGET+'LL;long long budget=BW_BUDGET;'+
  'constexpr int d='+terms.length+';const mint coeff[d]={'+terms.join(',')+'};const mint base('+base+');'+String.raw`
struct Row {int n,l,r,id;};
vector<Row> rows; // only small rows are candidates for prefix sharing
for(auto q:qs){${bindings}${init}
 if(L<0||N<0)throw runtime_error("binomial range requires nonnegative N and L");
 if(L>N)continue;
 if(!base.v){if(!L)answer[q.id]=mint(${lit(plan.constant)});continue;}
 R=min(R,N);
 if(qs.size()<4||N>=(1LL<<21)||(L==0&&(R==0||R==N))||(L==N&&R==N)){answer[q.id]=bw_weighted_sparse(N,L,R,base,coeff,d,budget);continue;}
 rows.push_back({int(N),int(L),int(R),q.id});
}
if(rows.empty())return answer;
auto order=[](const Row& a,const Row& b){
 if(a.n!=b.n)return a.n<b.n;
 if(a.r!=b.r)return a.r<b.r;
 return a.l<b.l;
};
if(!is_sorted(rows.begin(),rows.end(),order))sort(rows.begin(),rows.end(),order);
auto same_interval=[](const Row& a,const Row& b){return a.l==b.l&&a.r==b.r;};
Poly inverse{0,1};
for(size_t i=0;i<rows.size();){
 size_t end=i;int hi=-1;long long sparse=0,saving=0,charge=0;
 for(;end<rows.size()&&rows[end].n==rows[i].n;++end){
  if(end>i&&same_interval(rows[end],rows[end-1]))continue;
  const auto& q=rows[end];
  sparse=min(1LL<<60,sparse+bw_falling_cost(q.n,q.l,q.r,base,coeff,d));
  // For a cutoff q.r, preceding distinct intervals need no sparse work.
  // Charge the weighted prefix, adjacent updates, and any new inverses.
  const long long dense=(d+3LL)*(q.r+1)+max(0LL,q.r+1LL-(long long)inverse.size());
  if(dense<=budget&&sparse-dense>saving){hi=q.r;saving=sparse-dense;charge=dense;}
 }
 size_t j=i;
 if(hi>=0){
  bw_spend(budget,charge);
  const auto prefix=bw_weighted_prefix(rows[i].n,hi,base,coeff,d,inverse);
  for(;j<end&&rows[j].r<=hi;++j)answer[rows[j].id]=prefix[rows[j].r+1]-prefix[rows[j].l];
 }
 for(;j<end;){
  const auto& q=rows[j];const mint value=bw_weighted_sparse(q.n,q.l,q.r,base,coeff,d,budget);
  do{answer[rows[j].id]=value;++j;}while(j<end&&same_interval(q,rows[j]));
 }
 i=end;
}
`;
 return {defs:helpers+batchHelpers,body};
}

// Marked-subset absorption:
// C(N,k) C(k,M) = C(N,M) C(N-M,k-M). Choose the M marks first,
// then choose the remaining k−M elements. For negative k the first
// factor is 0 and for k>N it is 0; M>N makes the whole sum empty.
const SC_ID='marked-subset-chain',SC_LIMIT=1000000000000n,SC_EXACT=2048n;
function scLiteral(a){
 if(a?.type==='num'&&a.value.b===1n)return a.value.a;
 if(a?.type==='neg'&&a.x.type==='num'&&a.x.value.b===1n)return -a.x.value.a;
 return null;
}
function scMatch(ast) {
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [body,k,lo,hi]=ast.args;
 const same=(a,b)=>E.format(a)===E.format(b),isK=x=>x?.type==='var'&&x.name===k.name;
 const arg=x=>x?.type==='var'&&!isK(x)||scLiteral(x)!==null&&scLiteral(x)>=-SC_LIMIT&&scLiteral(x)<=SC_LIMIT;
 const endpoint=x=>arg(x)||x?.type==='neg'&&x.x.type==='var'&&!isK(x.x);
 if(k.type!=='var'||!endpoint(lo)||!endpoint(hi))return null;
 const factors=flatten(body),picks=factors.filter(x=>x.type==='call'&&x.name==='binomial'&&x.args.length===2);
 if(picks.length!==2||factors.length>3)return null;
 const others=factors.filter(x=>!picks.includes(x));
 if(others.length&&!others.every(x=>x.type==='bin'&&x.op==='^'&&scLiteral(x.left)===-1n&&isK(x.right)))return null;
 function pair(a,b){
  const N=a.args[0],ank=a.args[1],bkm=b.args[1];
  if(!arg(N)||!isK(b.args[0]))return null;
  if(!(isK(ank)||ank.type==='bin'&&ank.op==='-'&&same(ank.left,N)&&isK(ank.right)))return null;
  const M=bkm.type==='bin'&&bkm.op==='-'&&isK(bkm.left)?bkm.right:bkm;
  if(!arg(M))return null;
  const fixed=scLiteral(M);
  // Small fixed ordinary orders are already served by polynomial-weighted binomial range.
  if(fixed!==null&&(fixed<0n||fixed<=BigInt(DEGREE_LIMIT)&&isK(ank)&&bkm===M))return null;
  const alternating=others.length===1;
  return {id:SC_ID,upper:N,marked:M,lo,hi,alternating,proven:true,
   name:alternating?'印付き部分集合の交代和（Pascal の恒等式）':'印付き部分集合の区間和',
   cost:'O(W+Q log(U+2))、追加メモリ O(1)（入出力を除く）。W は Lucas の各桁の走査・初期係数構築の合計、U は最大の N。全範囲は区間走査なし。',
   condition:'0≤N,M≤10¹²、区間は両端を含み、端点の絶対値も10¹²以下。L>R または M>N なら0。法998244353、呼び出し全体で走査・初期係数構築は400万ステップまで。画面の厳密値は1行2048ステップと4万bitまで。',
   definition:'N 要素の集合から大きさ k∈[L,R] の部分集合を選び、その中から M 要素に印を付ける。'+(alternating?'選んだ k が奇数なら −1、偶数なら +1 を足す。':'すべての選び方を数える。'),
   derivation:'印付き M 要素を先に選び、残りの N−M 要素から k−M 要素を選ぶ。C(N,k)C(k,M)=C(N,M)C(N−M,k−M)。'+(alternating?'許される各桁では Σⱼ₌₀ʰ(−1)ʲC(U,j)=(−1)ʰC(U−1,h)（U>0）で区間をまとめる。':'全範囲なら残りの選び方は 2^(N−M)。部分範囲は二項係数の区間和。')};
 }
 return pair(picks[0],picks[1])||pair(picks[1],picks[0]);
}
function scExact(plan,env) {
 const read=a=>a.type==='var'?BigInt(env[a.name]):a.type==='neg'&&a.x.type==='var'?-BigInt(env[a.x.name]):scLiteral(a);
 const N=read(plan.upper),M=read(plan.marked),L=read(plan.lo),R=read(plan.hi);
 if(N<0n||M<0n||[N,M,L,R].some(x=>x < -SC_LIMIT||x>SC_LIMIT))throw Error('0 ≤ N,M ≤ 10¹² と、端点の絶対値10¹²以下が必要です');
 const U=N-M,lo=L<M?0n:L-M,hi=R>N?U:R-M;
 if(M>N||lo>hi)return E.q(0);
 let left=SC_EXACT;
 const side=(n,k)=>k<n-k?k:n-k;
 const spend=x=>{if((left-=x)<0n)throw Error('画面での厳密検算は係数構築と走査が1行2048ステップまでです');};
 const choose=(n,k)=>{
  if(k<0n||k>n)return 0n;
  let ans=1n;k=side(n,k);spend(k);
  for(let i=1n;i<=k;i++)ans=ans*(n-k+i)/i;
  return ans;
 };
 const head=choose(N,M);
 if(plan.alternating){
  const prefix=x=>x<0n?0n:U===0n?1n:x>=U?0n:(x&1n?-1n:1n)*choose(U-1n,x);
  return E.q((M&1n?-head:head)*(prefix(hi)-prefix(lo-1n)));
 }
 if(lo===0n&&hi===U){
  if(U>=40000n)throw Error('画面の厳密値は4万bitまで。生成C++では法998244353で計算します');
  return E.q(head*(1n<<U));
 }
 spend(hi-lo);
 let tail=0n;
 if(side(U,lo)<=side(U,hi)){
  let z=choose(U,lo);
  for(let k=lo;k<=hi;k++){tail+=z;if(k<hi)z=z*(U-k)/(k+1n);}
 }else{
  let z=choose(U,hi);
  for(let k=hi;k>=lo;k--){tail+=z;if(k>lo)z=z*k/(U-k+1n);}
 }
 return E.q(head*tail);
}
function scCpp(plan,{integer,bindings}) {
 const arg=a=>'checked_signed('+integer(a)+')';
 const init='long long N='+arg(plan.upper)+',M='+arg(plan.marked)+',L='+arg(plan.lo)+',R='+arg(plan.hi)+';';
 return {defs:helpers,body:'long long budget='+BUDGET+'LL;for(auto q:qs){'+bindings+init+
  'if(N<0||M<0)throw runtime_error("marked subset counts require N,M >= 0");'+
  'if(M>N||L>R||R<M||L>N)continue;'+
  'int nh=N/MOD,nl=N%MOD,mh=M/MOD,ml=M%MOD;if(mh>nh||ml>nl)continue;'+
  'mint head=bw_choose(nh,mh,budget)*bw_choose(nl,ml,budget);'+
  (plan.alternating?'if(M&1)head=-head;':'')+
  'answer[q.id]=head*bw_range(N-M,L-M,R-M,mint('+(plan.alternating?'MOD-1':'1')+'),budget);}'};
}
const subsetChain={ID:SC_ID,match:scMatch,evalAt:scExact,cpp:scCpp};

// A Dyck path with K peaks has K positive up-run lengths and K positive
// down-run lengths, each summing to N. The K−1 internal run endpoints
// give two equal-size subsets of [1,N−1]. A path stays nonnegative iff
// every prefix has no more up-run endpoints than down-run endpoints.
// For a violating pair, swap the suffix after the first prefix with
// up-count − down-count = 1; this bijects to subset sizes K and K−2.
// Subtract their number from all pairs. No modular division by N.
const NARA_ID='narayana-peaks',NARA_LIMIT=1000000000000n,NARA_EXACT=1024n;
function narMatch(ast){
 if(ast?.type!=='call'||ast.name!=='narayana'||ast.args.length!==2)return null;
 const natural=x=>x.type==='var'||x.type==='num'&&x.value.b===1n&&x.value.a>=0n&&x.value.a<=NARA_LIMIT;
 if(!ast.args.every(natural))return null;
 return {id:NARA_ID,args:ast.args,proven:true,name:'山の個数を指定した Dyck 路 → Narayana 数',
  cost:'二項係数の表を使う場合 O(U+Q)、それ以外は O(Q+W)。U は表に載せる最大行、W は Lucas の各桁での積の長さ。追加メモリ O(U)（表なし O(1)、入出力は除く）。',
  condition:'0≤N,K≤10¹²。空の路は K=0 で1通り。N>0 で K∉[1,N] なら0。法998244353。表は N−1<2²¹、表外の係数の積は1呼び出し400万項まで。画面の厳密検算は二項係数の短い辺1024以下かつ4万bitまで。',
  definition:'長さ2Nの ±1 の歩道で、出発点と終点が高さ0、途中の高さも0以上、+1 の直後に −1 が来る位置が K 個のものを数える。',
  derivation:'上り・下りの連続区間を K 本ずつに分ける。最初に負の高さへ落ちることに対応する区切り位置以後を交換して、C(N−1,K−2)C(N−1,K) 通りを除く。残りは C(N−1,K−1)^2 との差。N で割らないため、N が法の倍数でも使える。'};
}
function narExact(args,budget){
 if(args.length!==2||args.some(x=>x.b!==1n||x.a<0n||x.a>NARA_LIMIT))throw Error('narayana は整数 0 ≤ n,k ≤ 10¹² が必要です');
 const [N,K]=args.map(x=>x.a);
 if(!N)return E.q(K===0n?1:0);
 if(K===0n||K>N)return E.q(0);
 if(K===1n||K===N)return E.q(1);
 const m=N-1n,r=K-1n,t=r<m-r?r:m-r;
 if(t>NARA_EXACT)throw Error('Narayana 数の厳密検算は二項係数の短い辺1024以下です');
 if(budget&&(budget.steps+=Number(t))>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 let c=1n;for(let j=1n;j<=t;j++)c=c*(m-t+j)/j;
 const a=c*r/(m-r+1n),b=c*(m-r)/(r+1n);
 return E.q(c*c-a*b);
}
function narEvaluate(plan,env){
 return narExact(plan.args.map(a=>a.type==='num'?a.value:E.q(env[a.name])));
}
// Both guarded count families use exactly two base-MOD digits.
const lucasHelpers=chooseHelpers+String.raw`
mint bw_lucas(long long n,long long k,long long& budget){
 if(k<0||k>n)return 0;
 int uh=n/MOD,ul=n%MOD,vh=k/MOD,vl=k%MOD;
 if(vh>uh||vl>ul)return 0;
 return bw_choose(uh,vh,budget)*bw_choose(ul,vl,budget);
}
`;
function narCpp(plan,{integer,bindings}){
 const init='long long N=checked_signed('+integer(plan.args[0])+'),K=checked_signed('+integer(plan.args[1])+');';
 const defs=lucasHelpers;
 const body='long long upto=-1,estimated=0,budget='+BUDGET+'LL;'+
 'for(auto q:qs){'+bindings+init+
 'if(N<0||K<0)throw runtime_error("Narayana requires N,K >= 0");if(N>(1LL<<21)||K<=1||K>=N)continue;'+
 'int m=N-1,r=K-1;upto=max(upto,(long long)m);'+
 'if(estimated<2*(1LL<<21))estimated+=bw_seed_cost(m,r-1)+bw_seed_cost(m,r)+bw_seed_cost(m,r+1);}'+
 'Comb comb;bool dense=upto>=0&&estimated>=2*(upto+1);if(dense)comb.ensure(upto);'+
 'for(auto q:qs){'+bindings+init+
 'if(!N){answer[q.id]=mint(!K);continue;}if(!K||K>N)continue;if(K==1||K==N){answer[q.id]=mint(1);continue;}'+
 'long long m=N-1,r=K-1;auto choose=[&](long long j){return dense&&m<=upto?comb.choose(m,j):bw_lucas(m,j,budget);};'+
 'mint c=choose(r),a=choose(r-1),b=choose(r+1);answer[q.id]=c*c-a*b;}';
 return {defs,body};
}
const narayana={ID:NARA_ID,match:narMatch,evalArgs:narExact,evalAt:narEvaluate,cpp:narCpp};

// Full ordered p-ary trees satisfy T=1+zT^p. A forest of R ordered roots
// has series T^R. For N>0 Lagrange inversion gives
// R/(PN+R) C(PN+R,N), equivalently C(PN+R−1,N)−(P−1)C(PN+R−1,N−1).
const RANEY_ID='raney-forests',RANEY_LIMIT=1000000000000n;
const rInt=a=>a?.type==='num'&&a.value.b===1n?a.value.a:null;
function rConvolution(ast){
 if(ast?.type!=='call'||ast.name!=='sum'||ast.args.length!==4)return null;
 const [body,k,lo,n]=ast.args;
 if(k.type!=='var'||n.type!=='var'||n.name===k.name||rInt(lo)!==0n||body.type!=='bin'||body.op!=='*')return null;
 const f=body.left,g=body.right;
 if([f,g].some(t=>t.type!=='call'||t.name!=='raney'||t.args.length!==3))return null;
 const isK=x=>x.type==='var'&&x.name===k.name;
 const isNMK=x=>x.type==='bin'&&x.op==='-'&&x.left.type==='var'&&x.left.name===n.name&&isK(x.right);
 if(!(isK(f.args[0])&&isNMK(g.args[0])||isK(g.args[0])&&isNMK(f.args[0])))return null;
 const P=rInt(f.args[1]),Q=rInt(g.args[1]),A=rInt(f.args[2]),B=rInt(g.args[2]);
 if(P===null||P<2n||P>16n||P!==Q||A===null||B===null||A<1n||B<1n||A+B>64n)return null;
 return [n,f.args[1],{type:'num',value:E.q(A+B)}];
}
function rMatch(ast){
 const convolved=rConvolution(ast);
 const args=convolved|| (ast?.type==='call'&&ast.name==='raney'&&ast.args.length===3?ast.args:null);
 if(!args)return null;
 for(let i=0;i<3;i++){
  if(args[i].type==='var')continue;
  const a=rInt(args[i]),lo=[0n,2n,1n][i],hi=[RANEY_LIMIT,16n,64n][i];
  if(a===null||a<lo||a>hi)return null;
 }
 // Grid coordinates start at zero; p or r equal to zero is not in this domain.
 return {id:RANEY_ID,args,proven:true,grid:args[1].type!=='var'&&args[2].type!=='var',name:convolved?'順序森の畳み込み → 根の個数を足す':'完全 p 分木の順序森 → Raney 数',
  cost:'表を使う場合 O(U+Q)、それ以外は O(Q+W)。U は二項係数表の最大行、W は Lucas の各桁での積の長さ。追加メモリ O(U)（表なし O(1)、入出力は除く）。',
  condition:'0≤N≤10¹²、2≤P≤16、1≤R≤64。根の個数を分ける畳み込みは全区間0..N。同じ固定 P、固定の R₁,R₂≥1 と R₁+R₂≤64。法998244353。表の行は2²¹未満、表外の積は1呼び出し400万項まで。画面の厳密検算は N≤1024。',
  definition:'各内部頂点がちょうど P 個の順序付きの子を持つ木 R 本の順序付きリストで、内部頂点の合計が N 個のものを数える。N=0 はすべての根が葉の1通り。',
  derivation:(convolved?'初めの R₁ 本と続く R₂ 本を連結する。内部頂点を k 個と N−k 個に分ける全範囲の和は、根の個数 R₁+R₂ の森を数える。':'完全 P 分木は T=1+xT^P、順序森は T^R。')+' ラグランジュ反転で M=PN+R とすると C(M−1,N)−(P−1)C(M−1,N−1)。M で割らないため、M が法の倍数でも計算する。'};
}
function rExact(args,budget){
 if(args.length!==3||args.some(x=>x.b!==1n))throw Error('raney(n,p,r) の引数は整数です');
 const [N,P,R]=args.map(x=>x.a);
 if(P<2n||P>16n||R<1n||R>64n||N < -RANEY_LIMIT||N>RANEY_LIMIT)throw Error('raney は 2 ≤ p ≤ 16、1 ≤ r ≤ 64、|n| ≤ 10¹² が必要です');
 if(N<0n)return E.q(0); // same as the empty complete convolution
 if(N>1024n)throw Error('Raney 数の厳密検算は n ≤ 1024 です');
 if(budget&&(budget.steps+=Number(N))>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 const M=P*N+R-1n;let c=1n;
 for(let j=1n;j<=N;j++)c=c*(M-N+j)/j;
 return E.q(c-(P-1n)*(c*N/(M-N+1n)));
}
function rEvalAt(plan,env){return rExact(plan.args.map(a=>a.type==='num'?a.value:E.q(env[a.name])));}
function rCpp(plan,{integer,bindings}){
 const [N,P,R]=plan.args.map(a=>'checked_signed('+integer(a)+')');
 const init='long long N='+N+',P='+P+',R='+R+';';
 const body='long long upto=-1,estimate=0,budget='+BUDGET+'LL;'+
 'for(auto q:qs){'+bindings+init+
 'if(N<0||P<2||P>16||R<1||R>64)throw runtime_error("Raney requires N>=0, 2<=P<=16 and 1<=R<=64");'+
 'long long M=P*N+R-1;if(!N||M>=(1LL<<21))continue;upto=max(upto,M);'+
 'if(estimate<2*(1LL<<21))estimate+=bw_seed_cost(M,N)+bw_seed_cost(M,N-1);}'+
 'Comb comb;bool dense=upto>=0&&estimate>=2*(upto+1);if(dense)comb.ensure(upto);'+
 'for(auto q:qs){'+bindings+init+
 'if(!N){answer[q.id]=mint(1);continue;}long long M=P*N+R-1;'+
 'auto choose=[&](long long j){return dense&&M<=upto?comb.choose(M,j):bw_lucas(M,j,budget);};'+
 'mint a=choose(N),b=choose(N-1);answer[q.id]=a-mint(P-1)*b;}';
 return {defs:lucasHelpers,body};
}
function rSeries(ast){
 if(ast?.type!=='call'||ast.name!=='raney'||ast.args.length!==3||ast.args[0].type!=='var'||ast.args[0].name!=='n')return null;
 const p=rInt(ast.args[1]),r=rInt(ast.args[2]);
 return p!==null&&p>=2n&&p<=16n&&r!==null&&r>=1n&&r<=64n?{p,r}:null;
}
const raney={ID:RANEY_ID,match:rMatch,convolution:rConvolution,series:rSeries,evalArgs:rExact,evalAt:rEvalAt,cpp:rCpp};

// Choose K fixed positions, then derange the other N−K positions.
// Inclusion–exclusion gives D_m=Σ_{j=0}^m (−1)^j C(m,j)(m−j)!.
// D_m=mD_(m−1)+(−1)^m implies D_(q·p+r)≡(−1)^(q·p)D_r (mod p).
const FIXED_ID='fixed-point-permutations',FIXED_LIMIT=1000000000000n;
const fpNatural=a=>a?.type==='var'||a?.type==='num'&&a.value.b===1n&&a.value.a>=0n&&a.value.a<=FIXED_LIMIT;
function fpSigma(ast){
 let sum=ast,head=null;
 if(ast?.type==='bin'&&ast.op==='*'){
  const parts=[ast.left,ast.right];
  sum=parts.find(a=>a.type==='call'&&a.name==='sum');
  head=parts.find(a=>a!==sum);
 }
 if(sum?.type!=='call'||sum.name!=='sum'||sum.args.length!==4)return null;
 const [body,j,L,M]=sum.args;
 if(j.type!=='var'||scLiteral(L)!==0n||M.type!=='bin'||M.op!=='-')return null;
 const N=M.left,K=M.right,isJ=a=>a?.type==='var'&&a.name===j.name;
 if(!fpNatural(N)||!fpNatural(K)||isJ(N)||isJ(K))return null;
 const same=(a,b)=>E.format(a)===E.format(b);
 const isHead=a=>a?.type==='call'&&a.name==='binomial'&&same(a.args[0],N)&&same(a.args[1],K);
 const fs=flatten(body);
 if(head){if(!isHead(head)||fs.length!==3)return null;}
 else {
  if(fs.length!==4)return null;
  head=fs.find(isHead);if(!head)return null;
 }
 const inner=fs.filter(a=>a!==head);
 if(inner.length!==3)return null;
 const sign=inner.find(a=>a.type==='bin'&&a.op==='^'&&scLiteral(a.left)===-1n&&isJ(a.right));
 const choose=inner.find(a=>a.type==='call'&&a.name==='binomial'&&same(a.args[0],M)&&isJ(a.args[1]));
 const fact=inner.find(a=>a.type==='call'&&a.name==='factorial'&&a.args[0].type==='bin'&&a.args[0].op==='-'&&
  same(a.args[0].left,M)&&isJ(a.args[0].right));
 return sign&&choose&&fact?[N,K]:null;
}
function fpMatch(ast){
 const sum=fpSigma(ast);
 const args=sum||(ast?.type==='call'&&ast.name==='fixed_points'&&ast.args.length===2&&ast.args.every(fpNatural)?ast.args:null);
 if(!args)return null;
 return {id:FIXED_ID,args,proven:true,name:sum?'包除和 → 固定点を指定した順列数':'固定点を指定した順列数（Rencontres）',
  cost:'O(U+V+W+Q)。U は完全順列の累積計算の末尾、V は使う二項係数表の最大行、W は表外で Lucas の各桁の積を求める長さの合計。追加メモリ O(U+V+Q)。',
  condition:'0≤N,K≤10¹²。K>N なら0、K=N なら1。法 p=998244353。二項係数が0のものを除き、(N−K) mod p < 2²¹。表外の二項係数の積は合計400万項まで。画面の非自明な厳密値は N−K≤1024 と4万bitまで。',
  definition:'N 要素の順列で、p[i]=i となる場所がちょうど K 個あるものの個数。N=0,K=0 では空の順列を1通りと数える。',
  derivation:'固定する位置を先に K 個選び、残りは完全順列にする。包除の全和は D_m=mD_(m−1)+(−1)^m（m=N−K、D₀=1）。法 p の倍数で漸化式がリセットされるので、残りの添字だけで D_m を計算する。'};
}
const fpTerms=[1n,0n];
function fpExact(args,budget){
 if(args.length!==2||args.some(x=>x.b!==1n)||args[0].a<0n||args[0].a>FIXED_LIMIT||
    args[1].a < -FIXED_LIMIT||args[1].a>FIXED_LIMIT)
  throw Error('fixed_points は整数 0 ≤ n ≤ 10¹²、|k| ≤ 10¹² が必要です');
 const [N,K]=args.map(x=>x.a);
 if(K<0n||K>N)return E.q(0);
 const M=N-K;
 if(M===0n)return E.q(1);if(M===1n)return E.q(0);
 if(M>1024n)throw Error('固定点を指定した順列数の厳密検算は n−k≤1024 です');
 const m=Number(M),missing=Math.max(0,m+1-fpTerms.length),t=K<M?K:M;
 if(budget&&(budget.steps+=missing+Number(t))>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 for(let i=fpTerms.length;i<=m;i++)fpTerms.push(BigInt(i)*fpTerms[i-1]+(i%2?-1n:1n));
 let c=1n;for(let j=1n;j<=t;j++)c=c*(N-t+j)/j;
 return E.q(c*fpTerms[m]);
}
function fpEvalAt(plan,env){return fpExact(plan.args.map(x=>x.type==='num'?x.value:E.q(env[x.name])));}
function fpCpp(plan,{integer,bindings}){
 const [n,k]=plan.args.map(x=>'checked_nonnegative('+integer(x)+')');
 const body=String.raw`
long long budget=${BUDGET}LL,upto=-1,estimate=0;
int maximum=0;
struct FixedRow {long long n,k;int r,id;};
vector<FixedRow> rows;
for(auto q:qs){${bindings}long long N=${n},K=${k};
 if(K>N)continue;if(K==N){answer[q.id]=mint(1);continue;}
 long long M=N-K;
 // A zero binomial coefficient needs no derangement prefix.
 if(K%MOD>N%MOD)continue;
 int r=M%MOD;
 if(r==1)continue;
 if(r>=(1<<21))throw runtime_error("fixed point derangement residue must be < 2^21");
 maximum=max(maximum,r);
 rows.push_back({N,K,r,q.id});
 if(N<(1LL<<21)){upto=max(upto,N);if(estimate<2*(1LL<<21))estimate+=bw_seed_cost(N,K);}
}
if(rows.empty())return answer;
Poly d(maximum+1);d[0]=1;
for(int i=1;i<=maximum;++i)d[i]=mint(i)*d[i-1]+mint(i&1?-1:1);
Comb comb;const bool dense=upto>=0&&estimate>=2*(upto+1);if(dense)comb.ensure(upto);
for(const auto& q:rows){
 mint x=d[q.r];if(!x.v)continue;
 if((q.n-q.k-q.r)&1)x=-x;
 const mint c=dense&&q.n<=upto?comb.choose(q.n,q.k):bw_lucas(q.n,q.k,budget);
 answer[q.id]=c*x;
}
`;
 return {defs:lucasHelpers,body};
}
const fixedPoints={ID:FIXED_ID,match:fpMatch,sigmaArgs:fpSigma,evalArgs:fpExact,evalAt:fpEvalAt,cpp:fpCpp,LIMIT:FIXED_LIMIT};

root.SigmaBinomialRange={match,cpp,ID,subsetChain,narayana,raney,fixedPoints};
if (typeof module!=='undefined') module.exports=root.SigmaBinomialRange;
})(typeof globalThis!=='undefined'?globalThis:this);

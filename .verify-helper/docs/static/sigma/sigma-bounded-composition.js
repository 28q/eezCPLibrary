(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const ID='bounded-composition', LIMIT=1000000000000n;
const num=x=>({type:'num',value:E.q(x)}), bin=(op,left,right)=>({type:'bin',op,left,right});
const same=(a,b)=>E.format(a)===E.format(b), is=(a,f)=>a?.type==='call'&&a.name===f;
const integer=(a,n)=>a?.type==='num'&&a.value.eq(n);
const validName=k=>!Object.hasOwn(Object.prototype,k)&&k!=='prototype';
const numeric=(a,k)=>a.type==='num'?a.value.b===1n&&a.value.a>=0n&&a.value.a<=LIMIT:
 a.type==='var'&&a.name!==k&&validName(a.name);
const flat=a=>a.type==='bin'&&a.op==='*'?[...flat(a.left),...flat(a.right)]:[a];
function polynomial(a){
 function safe(a){
  if(a.type==='num')return a.value.b===1n&&a.value.a>=-LIMIT&&a.value.a<=LIMIT;
  if(a.type==='var')return validName(a.name);
  if(a.type==='neg')return safe(a.x);
  return a.type==='bin'&&['+','-','*'].includes(a.op)&&safe(a.left)&&safe(a.right);
 }
 if(!safe(a))return null;
 return O.multivariate(a,E.freeVariables(a));
}
function equalPoly(a,b){
 const x=polynomial(a),y=polynomial(b);
 if(!x||!y||x.length!==y.length)return false;
 const key=t=>Object.entries(t.powers).sort(([a],[b])=>a.localeCompare(b)).map(([k,n])=>k+':'+n).join(',');
 const m=new Map(y.map(t=>[key(t),t.coefficient]));
 return x.every(t=>m.has(key(t))&&t.coefficient.eq(m.get(key(t))));
}

function match(ast){
 if(!is(ast,'sum'))return null;
 const [body,k,lo,hi]=ast.args;
 if(!validName(k.name)||!integer(lo,0))return null;
 const factors=flat(body),choose=factors.filter(a=>is(a,'binomial'));
 const sign=factors.find(a=>a.type==='bin'&&a.op==='^'&&same(a.right,k)&&
  (integer(a.left,-1)||a.left.type==='neg'&&integer(a.left.x,1)));
 if(factors.length!==3||choose.length!==2||!sign)return null;
 const first=choose.find(a=>numeric(a.args[0],k.name)&&same(a.args[1],k));
 if(!first)return null;
 const n=first.args[0],second=choose.find(a=>a!==first);
 let f=hi;
 if(is(hi,'min')){
  if(same(hi.args[0],n))f=hi.args[1];
  else if(same(hi.args[1],n))f=hi.args[0];
  else return null;
 }
 if(!is(f,'floor')||f.args[0].type!=='bin'||f.args[0].op!=='/')return null;
 const {left:target, right:width}=f.args[0];
 if(!numeric(width,k.name)||integer(width,0)||O.free(target,k.name))return null;
 const terms=polynomial(target);
 if(!terms||terms.length>32||terms.some(t=>t.coefficient.b!==1n||t.coefficient.a < -LIMIT||
   t.coefficient.a>LIMIT||Object.values(t.powers).reduce((a,b)=>a+b,0)>1))return null;
 const nMinus=bin('-',n,num(1));
 if(!equalPoly(second.args[1],nMinus)||
    !equalPoly(second.args[0],bin('+',bin('-',target,bin('*',width,k)),nMinus)))return null;
 // A zero-based grid always includes input zero. Free N or F would
 // therefore make every grid violate the strictly positive dimensions.
 return {id:ID, proven:true, n, width, terms,
  grid:n.type==='num'&&n.value.a>0n&&width.type==='num'&&width.value.a>0n,
  name:'範囲付き整数列の総和の数え上げ → 包除原理・係数漸化式',
  cost:'同じ (N,F) を整列 O(Q log Q)、整列済みなら O(Q) の確認だけ。等価な目標和は結果を共有し、包除は異なる目標について項数と二項係数の積の長さに比例。漸化式と F=2 の二項係数の連続計算はまとめて O(U+Q)、追加メモリ O(U+Q)。U は対称性で小さくした最大の目標和。',
  condition:'長さ N、各要素 0..F−1。1 ≤ N,F ≤ 10¹²、目標和 T は絶対値 10¹² 以下の整数アフィン式。0始まりの全表は N,F を正の定数に固定したときだけ。漸化式は U < 2²¹。C++ は1呼出し1200万ステップまで。画面の厳密値は1行あたり9万ステップ・各項と結果4万bitまで。',
  definition:'N 個の 0..F−1 の整数の総和を T にする並べ方の数を求めます。1..F のサイコロは目標値を T−N に移します。範囲外の総和は0。',
  derivation:'(1+x+…+x^(F−1))^N=(1−x^F)^N(1−x)^(-N) の係数を包除で求めます。多点では対数微分を分母で払った係数漸化式を利用します。T と N(F−1)−T の値は等しくなります。'};
}

function evalAt(plan,env) {
 const read=a=>a.type==='num'?a.value.a:BigInt(env[a.name]);
 const n=read(plan.n),f=read(plan.width);
 let t=plan.terms.reduce((acc,u)=>acc+u.coefficient.a*Object.keys(u.powers).reduce((v,k)=>v*BigInt(env[k]),1n),0n);
 if(n<=0n||f<=0n||t < -LIMIT||t>LIMIT)throw Error('N,F は1以上、目標和の絶対値は10¹²以下が必要です');
 const max=n*(f-1n);
 if(t<0n||t>max)return E.q(0);
 if(t>max-t)t=max-t;
 if(!t||n===1n)return E.q(1);
 let budget=90000n;
 function select(N,K){
  if(K<0n||K>N)return 0n;
  if(K>N-K)K=N-K;
  budget-=K;if(budget<0n)throw Error('画面の厳密検算は9万ステップまでです。生成C++には別の上限があります');
  let c=1n;for(let i=1n;i<=K;++i){
   c=c*(N-i+1n)/i;
   if(i%128n===0n&&c.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
  }
  if(c.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
  return c;
 }
 if(f===2n)return E.q(select(n,t));
 const J=t/f;if(J>budget)throw Error('画面の厳密検算は9万ステップまでです。生成C++には別の上限があります');
 let result=0n;
 for(let j=0n;j<=J;++j){
  const offset=t-j*f;
  const v=select(n,j)*select(n+offset-1n,offset);
  if(v.toString(2).length>40000)throw Error('画面の厳密検算は1項4万bitまでです');
  result+=(j%2n?-v:v);
 }
 return E.q(result);
}

const defs=String.raw`
void bc_spend(long long& left,long long count){
 if(count>left)throw runtime_error("bounded composition: 12000000 step budget exceeded");
 left-=count;
}
// Exact count of factors the sparse digit product would multiply.
long long bc_binomial_cost(long long n,long long k){
 if(k<0||k>n)return 0;
 int a[2]={int(n%MOD),int(n/MOD)}, b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 long long work=0;
 for(int i=0;i<2;++i)work+=min({b[i],a[i]-b[i],MOD-1-a[i]});
 return work;
}
mint bc_binomial(long long n,long long k,long long& left){
 if(k<0||k>n)return 0;
 // n<2*10^12, so the two base-MOD digits suffice.
 int a[2]={int(n%MOD),int(n/MOD)}, b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 mint num=1,den=1;
 for(int i=0;i<2;++i){
  int side=min(b[i],a[i]-b[i]), reflected=MOD-1-a[i];
  bool use_reflection=reflected<side;
  int k0=use_reflection?reflected:side,N=use_reflection?reflected+b[i]:a[i];
  bc_spend(left,k0);
  if(use_reflection&&(b[i]&1))num=-num;
  for(int j=1;j<=k0;++j){num*=N-j+1;den*=j;}
 }
 return den.v==1?num:num/den;
}
mint bc_sparse(long long n,long long f,long long t,long long& left){
 if(!t||n==1)return 1;
 if(f==2)return bc_binomial(n,t,left);
 long long count=1+t/f;
 bc_spend(left,count);
 mint value=0;
 for(long long j=0;j<count;++j){
  const long long offset=t-f*j;
  mint term=bc_binomial(n,j,left);
  if(term.v)term*=bc_binomial(n+offset-1,offset,left);
  value+=(j&1)?-term:term;
 }
 return value;
}
void bc_grow_inverse(int u,Poly& inverse){
 int old_size=(int)inverse.size();
 if(u>=old_size){
  inverse.resize(u+1);
  for(int i=old_size;i<=u;++i)inverse[i]=-mint(MOD/i)*inverse[MOD%i];
 }
}
Poly bc_dense(long long n,long long f,int u,Poly& inverse){
 bc_grow_inverse(u,inverse);
 Poly out(u+1);out[0]=1;
 mint n0=n,f0=f, n_times_f=n0*f0;
 for(int i=1;i<=u;++i){
  mint value=(n0+mint(i-1))*out[i-1];
  if(i>=f)value+=(mint(i-f)-n_times_f)*out[i-f];
  if(i>f)value+=(n_times_f-n0-mint(i-f-1))*out[i-f-1];
  out[i]=value*inverse[i];
 }
 return out;
}
`;

function cpp(plan,{integer,field,bindings}) {
 const target=plan.terms.map(t=>'__int128('+t.coefficient.a+'LL)'+
  Object.keys(t.powers).map(k=>'*__int128('+field(k)+')').join('')).join('+')||'0';
 const body='struct Case{long long n,f,t;int id;};vector<Case> rows;rows.reserve(qs.size());'+
  'for(auto q:qs){'+bindings+'long long N=checked_signed('+integer(plan.n)+'),F=checked_signed('+integer(plan.width)+'),'+
  'T=checked_signed('+target+');if(N<1||F<1)throw runtime_error("bounded composition: N and F must be positive");'+
  '__int128 max_T=__int128(N)*(F-1);if(T<0||T>max_T)continue;if(T>max_T-T)T=(long long)(max_T-T);'+
  'rows.push_back({N,F,T,q.id});}'+
  // Rows are grouped by reflected target. Ordered or identical inputs
  // should not pay a comparison sort before reusing the result.
  'const auto row_less=[](const Case& a,const Case& b){if(a.n!=b.n)return a.n<b.n;if(a.f!=b.f)return a.f<b.f;return a.t<b.t;};'+
  'if(!is_sorted(rows.begin(),rows.end(),row_less))sort(rows.begin(),rows.end(),row_less);'+
  'long long budget=12000000;Poly inverse{0,1};'+
  'for(size_t i=0;i<rows.size();){const auto [N,F,_,id]=rows[i];size_t end=i;long long max_T=0,estimated=0;'+
  'for(;end<rows.size()&&rows[end].n==N&&rows[end].f==F;++end){long long t=rows[end].t;max_T=max(max_T,t);if((end==i||rows[end-1].t!=t)&&estimated<12000000)estimated+=F==2?bc_binomial_cost(N,t):(1+t/F)*min(2048LL,1+min(t,N));}'+
  // With F=2 the answer is C(N,T). For T<MOD only the low digit
  // matters once T exceeds N mod MOD; otherwise adjacent ratios are valid.
  'long long active=min(max_T,N%MOD),binary_cost=active+max(0LL,active+1-(long long)inverse.size());'+
  'if(F==2&&active>0&&max_T<(1LL<<21)&&binary_cost<=budget&&estimated>2*binary_cost){'+
  'bc_spend(budget,binary_cost);bc_grow_inverse((int)active,inverse);int j=0;mint value=1;'+
  'for(;i<end;++i){long long target=rows[i].t;if(target>active)continue;'+
  'while(j<target){++j;value*=mint(N-j+1)*inverse[j];}answer[rows[i].id]=value;}'+
  '}else if(N>1&&F>2&&max_T>0&&max_T<(1LL<<21)&&max_T<=budget&&estimated>2*max_T){'+
  'bc_spend(budget,max_T);auto values=bc_dense(N,F,(int)max_T,inverse);for(;i<end;++i)answer[rows[i].id]=values[rows[i].t];}'+
  'else{long long prior=-1;mint value=0;for(;i<end;++i){long long target=rows[i].t;'+
   'if(target!=prior){value=bc_sparse(N,F,target,budget);prior=target;}answer[rows[i].id]=value;}}}';
 return {defs,body};
}
const api={ID,match,evalAt,cpp};root.SigmaBoundedComposition=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);

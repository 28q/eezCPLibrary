(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const ID='mahonian-inversions', NAME='mahonian', LIMIT=1000000000000n, WIDTH=262143;
function match(ast,scalar) {
 if(ast?.type!=='call'||ast.name!==NAME||ast.args.length!==2||!ast.args.every(scalar))return null;
 return {id:ID,name:'転倒数が指定された順列の数 → DP・母関数',args:ast.args,proven:true,
  cost:'同じ N のクエリをまとめ、整列 O(Q log Q)。U=max K とすると、滑動和DP O(NU)、FPS O(U log U)、N≥U の疎な係数抽出 O(U+D√U)、または畳み込み O(U log U)。D はその N で異なる K の数。追加メモリ O(Q+U)。',
  condition:'0 ≤ N,k ≤ 10¹²。0..N(N−1)/2 の外は0。対称性で K=min(k,N(N−1)/2−k) とし、K<2¹⁸。画面の厳密値は DP 45万セル、または N≥K かつ K≤1500（係数と結果4万bitまで）。生成C++は入力全体の推定作業量120Mまで。',
  definition:'長さ N の順列で、i<j かつ p[i]>p[j] を満たす組の数が k となるものの個数を求めます。空の順列は転倒数0で1通りです。',
  derivation:'大きい要素 j の挿入で 0..j−1 個の転倒が増えるので、母関数は ∏[j=1..N](1+x+…+x^(j−1))。小さい入力は滑動和DP。DP を選んだ行どうしは同じ係数列を引き継ぎ、後続の行に必要な次数だけを残します。大きい入力は対数の各項を集約して FPS の exp で復元します。N≥K では分子の無限積を K 次まで置換でき、五角数に対応する次数の係数だけを符号付きで足します。'};
}
function pentagonal(k) {
 const terms=[[0,1]];
 for(let j=1;;++j){
  const a=j*(3*j-1)/2;if(a>k)break;
  const s=j%2?-1:1;
  terms.push([a,s]);if(a+j<=k)terms.push([a+j,s]);
 }
 return terms;
}
function evalArgs(args,shared){
 if(args.length!==2||args.some(a=>a.b!==1n||a.a<0n||a.a>LIMIT))
  throw Error('mahonian は整数 0 ≤ n,k ≤ 10¹² が必要です');
 let [N,K]=args.map(a=>a.a);
 const total=N*(N-1n)/2n;if(K>total)return E.q(0);
 if(K>total-K)K=total-K;if(!K)return E.q(1);
 if(K>BigInt(WIDTH))throw Error('対称性で縮めた転倒数は K < 2^18 が必要です');
 const k=Number(K);
 function account(work){
  if(shared&&(shared.steps+=work)>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');
 }
 if(N*K<=450000n){
  account(Number(N*K));
  let old=Array(k+1).fill(0n),cur=Array(k+1).fill(0n);
  old[0]=1n;
  for(let i=2;i<=Number(N);++i){
   let s=0n;
   for(let j=0;j<=k;++j){
    s+=old[j];if(j>=i)s-=old[j-i];cur[j]=s;
   }
   [old,cur]=[cur,old];
  }
  return E.q(old[k]);
 }
 if(N<K||K>1500n)throw Error('画面の厳密値は DP 45万セル、または n≥K かつ K≤1500 です。より大きい転倒数は生成C++を使ってください');
 account(2*(k+1));
 const b=Array(k+1).fill(0n);b[0]=1n;
 for(let i=1;i<=k;++i){
  b[i]=b[i-1]*(N+BigInt(i-1))/BigInt(i);
  if(i%64===0&&b[i].toString(2).length>40000)throw Error('画面の厳密検算は係数4万bitまでです');
 }
 if(b[k].toString(2).length>40000)throw Error('画面の厳密検算は係数4万bitまでです');
 return E.q(pentagonal(k).reduce((sum,[i,s])=>sum+BigInt(s)*b[k-i],0n));
}
function evalAt(plan,env){
 const scope=Object.fromEntries(Object.entries(env).map(([k,v])=>[k,E.q(v)]));
 return evalArgs(plan.args.map(a=>E.evaluate(a,0,{steps:0},scope)));
}
const defs=String.raw`
void mh_spend(long long& left,long long amount){
 if(amount>left)throw runtime_error("mahonian: estimated 120M work limit exceeded");
 left-=amount;
}
void mh_inverses(Poly& inverse,int k){
 const int old=inverse.size();
 if(k<old)return;
 inverse.resize(k+1);
 for(int i=old;i<=k;++i)inverse[i]=-mint(MOD/i)*inverse[MOD%i];
}
constexpr int MH_DP_PER_BIT=22,MH_DP_NMAX=MH_DP_PER_BIT*18;
bool mh_prefers_dp(long long n,int k){
 // The original DP test is n < k and n <= 22*bit_length(k).
 return n>0&&n<k&&n<=MH_DP_NMAX&&k>=(1<<((n-1)/MH_DP_PER_BIT));
}
template<class Work> vector<int> mh_dp_widths(const vector<Work>& rows){
 vector<int> widths;
 for(auto i=rows.begin();i!=rows.end()&&i->n<=MH_DP_NMAX;){
  auto end=upper_bound(i,rows.end(),i->n,[](long long n,const Work& row){return n<row.n;});
  int k=(end-1)->k;
  if(mh_prefers_dp(i->n,k))widths.push_back(k);
  i=end;
 }
 for(size_t j=widths.size();j>1;--j)widths[j-2]=max(widths[j-2],widths[j-1]);
 return widths;
}
void mh_advance(Poly& from,Poly& to,int start,int n,int k){
 for(int i=max(2,start+1);i<=n;++i){
  mint sum=0;
  for(int j=0;j<=k;++j){
   sum+=from[j];
   if(j>=i)sum-=from[j-i];
   to[j]=sum;
  }
  from.swap(to);
 }
}
Poly mh_dp(int n,int k){
 Poly from(k+1),to(k+1);from[0]=1;
 mh_advance(from,to,0,n,k);
 return from;
}
Poly mh_fps(long long n,int k,const Poly& inverse){
 Poly ell(k+1);
 for(int j=1;j<=k;++j)ell[j]=mint(n)*inverse[j];
 // log((1-x^i)/(1-x)) = sum (x^j - x^(ij))/j.
 for(int i=1;i<=n&&i<=k;++i)for(int j=1,at=i;at<=k;++j,at+=i)ell[at]-=inverse[j];
 return fps_exp(ell,k+1);
}
vector<pair<int,int>> mh_taps(int k){
 vector<pair<int,int>> signs{{0,1}};
 for(int t=1;;++t){
  int a=t*(3*t-1)/2;if(a>k)break;
  int s=t&1?-1:1;
  signs.push_back({a,s});if(a+t<=k)signs.push_back({a+t,s});
 }
 return signs;
}
Poly mh_base(long long n,int k,const Poly& inverse){
 Poly from(k+1);from[0]=1;
 for(int j=1;j<=k;++j)from[j]=from[j-1]*mint(n+j-1)*inverse[j];
 return from;
}
mint mh_sparse(const Poly& from,const vector<pair<int,int>>& signs,int k){
 long long out=0;
 for(auto [i,s]:signs){if(i>k)break;out+=1LL*s*from[k-i].v;}
 return mint(out);
}
`;
function cpp(plan,{integer,bindings}){
 const args=plan.args.map(a=>'(long long)checked_nonnegative('+integer(a)+')').join(',');
 const body='struct Work{long long n;int k,id;};vector<Work> rows;rows.reserve(qs.size());long long left=120000000,first_dp=-1;bool may_share=false;Poly inverse{0,1};'+
  'for(auto q:qs){'+bindings+'const long long args[]={'+args+'};long long N=args[0],K=args[1];__int128 maxK=__int128(N)*(N-1)/2;'+
  'if(K>maxK)continue;if(K>maxK-K)K=(long long)(maxK-K);if(!K){answer[q.id]=1;continue;}'+
  'if(K>='+String(WIDTH+1)+')throw runtime_error("mahonian requires reflected K < 2^18");'+
  'if(!may_share&&N!=first_dp&&mh_prefers_dp(N,(int)K)){may_share=first_dp>=0;first_dp=N;}rows.push_back({N,(int)K,q.id});}'+
  'sort(rows.begin(),rows.end(),[](const Work& a,const Work& b){return a.n==b.n?a.k<b.k:a.n<b.n;});'+
  'const auto widths=may_share?mh_dp_widths(rows):vector<int>{};size_t next_dp=0;int dp_n=0;Poly shared,buffer;'+
  'if(!widths.empty()){shared.resize(widths.front()+1);buffer.resize(widths.front()+1);shared[0]=1;}'+
  'for(size_t i=0;i<rows.size();){size_t end=i+1;const long long N=rows[i].n;'+
  'while(end<rows.size()&&rows[end].n==N)++end;const int U=rows[end-1].k;'+
  'int bits=0;for(int width=U;width;width>>=1)++bits;'+
  'if(N>=U){'+
   'auto signs=mh_taps(U);long long sparse=U+1;int prev=-1;'+
   'for(size_t j=i;j<end;++j)if(rows[j].k!=prev){prev=rows[j].k;sparse+=2*(int)sqrt((double)prev)+2;}'+
   'long long dense=12LL*(U+1)*bits;bool useNTT=dense<sparse;mh_spend(left,min(dense,sparse));'+
   'mh_inverses(inverse,U);auto from=mh_base(N,U,inverse);'+
   'if(useNTT){Poly sparse_factor(U+1);for(auto [k,s]:signs)sparse_factor[k]=mint(s);auto full=mul(from,sparse_factor);for(;i<end;++i)answer[rows[i].id]=full[rows[i].k];}'+
   'else{mint val=0;prev=-1;for(;i<end;++i){if(rows[i].k!=prev){prev=rows[i].k;val=mh_sparse(from,signs,prev);}answer[rows[i].id]=val;}}'+
  '}else{long long dp=N*(U+1),fps=1LL*MH_DP_PER_BIT*(U+1)*bits;bool useDP=dp<=fps;'+
   'if(useDP&&!widths.empty()){'+
    'const int width=widths[next_dp++];mh_spend(left,(N-dp_n)*(width+1));'+
    'mh_advance(shared,buffer,dp_n,(int)N,width);dp_n=(int)N;for(;i<end;++i)answer[rows[i].id]=shared[rows[i].k];'+
   '}else{mh_spend(left,min(dp,fps));Poly row;if(useDP)row=mh_dp((int)N,U);else{mh_inverses(inverse,U);row=mh_fps(N,U,inverse);}'+
    'for(;i<end;++i)answer[rows[i].id]=row[rows[i].k];}}}';
 return {defs,body};
}
const api={ID,NAME,match,evalArgs,evalAt,cpp};root.SigmaMahonian=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);

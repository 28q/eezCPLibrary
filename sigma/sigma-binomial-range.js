(function(root){
'use strict';

const E = root.SigmaEngine || (typeof require !== 'undefined' ? require('./engine.js') : null);
const O = root.SigmaOptimize || (typeof require !== 'undefined' ? require('./optimize.js') : null);
const ID = 'binomial-weighted-range';
const BUDGET = 4000000;
const DEGREE_LIMIT = 6;
const one = () => ({type:'num',value:E.q(1)});
const flatten = a => a.type === 'neg' ? [{type:'num',value:E.q(-1)},...flatten(a.x)] :
 a.type === 'bin' && a.op === '*' ? [...flatten(a.left),...flatten(a.right)] : [a];
const divideMod = x => x.b % BigInt(O.MOD) !== 0n;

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
  id:ID, name:'重み付き二項係数の区間和 → 下降階乗・Lucas 分解',
  cost:'法固定で通算 O(W + DQ)。W は走査と初期係数構築のステップ数、D は重みの次数+1。追加メモリ O(1)（入出力を除く）。',
  condition:'0 ≤ N ≤ 10¹²、空でない区間は L ≥ 0（R>N の部分は 0）。底 a は固定有理数、重み w(k) は6次以下。法 p で各分母は非零。C++ 1回の呼出しにつき走査・初期係数構築は合計400万ステップまで。',
  derivation:'(k)ⱼ C(N,k)=(N)ⱼ C(N−j,k−j)。桁で分けた後、各桁の部分和は区間を直接走査するか、短い補集合を全和から引く。',
  definition:'行の全和は (1+a)^N。交代和と p−1 行の区間には閉形式を使う。定数底0の場合は k=0 の項だけ。',
  upper, lo, hi, base, coefficients:fallingCoefficients(poly), constant:poly[0], proven:true,
 };
}

const helpers=String.raw`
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

function cpp(plan,{integer,lit,bindings}) {
 const terms=plan.coefficients.map(lit),base=lit(plan.base);
 return {
  defs:helpers,
  body:'constexpr long long BW_BUDGET='+BUDGET+'LL;long long budget=BW_BUDGET;'+
   'constexpr int d='+terms.length+';const mint coeff[d]={'+terms.join(',')+'};const mint base('+base+');'+
   'for(auto q:qs){'+bindings+
   'long long L=checked_signed('+integer(plan.lo)+'),R=checked_signed('+integer(plan.hi)+');if(L>R)continue;'+
   'long long N=checked_signed('+integer(plan.upper)+');'+
   'if(L<0||N<0)throw runtime_error("binomial range requires nonnegative N and L");if(L>N)continue;'+
   'if(!base.v){if(!L)answer[q.id]=mint('+lit(plan.constant)+');continue;}'+
   'mint ans=0,factor=1;for(int j=0;j<d&&j<=N&&factor.v;++j){'+
   'if(coeff[j].v)ans+=coeff[j]*factor*bw_range(N-j,L-j,R-j,base,budget);factor*=mint(N-j)*base;}'+
   'answer[q.id]=ans;}'
 };
}

root.SigmaBinomialRange={match,cpp,ID};
if (typeof module!=='undefined') module.exports=root.SigmaBinomialRange;
})(typeof globalThis!=='undefined'?globalThis:this);

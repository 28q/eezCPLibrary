(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q, num=x=>({type:'num',value:q(x)}), bin=(op,left,right)=>({type:'bin',op,left,right});
const is=(t,f)=>t?.type==='call'&&t.name===f;
const same=(a,b)=>E.format(a)===E.format(b), integer=(a,n)=>a?.type==='num'&&a.value.eq(n);
const ID='weighted-vandermonde', keyBad=n=>Object.hasOwn(Object.prototype,n)||n==='prototype';
const FLIMIT=8, P=998244353n;
const factors=a=>a.type==='bin'&&a.op==='*'?[...factors(a.left),...factors(a.right)]:a.type==='neg'?[num(-1),...factors(a.x)]:[a];
const natural=(a,k)=>a.type==='var'?a.name!==k&&!keyBad(a.name):
 a.type==='num'&&a.value.b===1n&&a.value.a>=0n&&a.value.a<=1000000000000n;
function weightShape(a,k){
 if(a.type==='var')return a.name===k;
 if(a.type==='num')return a.value.b%P!==0n;
 if(a.type==='neg')return weightShape(a.x,k);
 if(a.type!=='bin'||!weightShape(a.left,k))return false;
 if(a.op==='/')return a.right.type==='num'&&!a.right.value.zero()&&a.right.value.a%P!==0n&&a.right.value.b%P!==0n;
 if(a.op==='^')return a.right.type==='num'&&a.right.value.b===1n&&a.right.value.a>=0n&&a.right.value.a<=BigInt(FLIMIT);
 return ['+','-','*'].includes(a.op)&&weightShape(a.right,k);
}
function match(ast){
 if(!is(ast,'sum'))return null;
 const [body,kv,lo,hi]=ast.args,k=kv.name;if(keyBad(k))return null;
 const w=[],bs=[];
 for(const f of factors(body)){
  if(is(f,'binomial'))bs.push(f);
  else if(f.type==='bin'&&f.op==='^'&&integer(f.right,2)&&is(f.left,'binomial'))bs.push(f.left,f.left);
  else w.push(f);
 }
 if(bs.length!==2||!w.length||!w.every(t=>weightShape(t,k)))return null;
 if(!bs.every(b=>natural(b.args[0],k)))return null;
 if(!same(bs[0].args[1],kv))bs.reverse();
 if(!same(bs[0].args[1],kv))return null;
 const n=bs[0].args[0],m=bs[1].args[0],other=bs[1].args[1];
 let r;
 if(same(other,kv))r=m; // C(m,k)=C(m,m-k) for m>=0.
 else if(other.type==='bin'&&other.op==='-'&&natural(other.left,k)&&same(other.right,kv))r=other.left;
 else return null;
 // The support of the summand lies in [max(0,r-m),min(n,r)].
 // Deliberately reject intervals that could drop a nonzero summand.
 const pair=(a,f,l,h)=>is(a,f)&&((same(a.args[0],l)&&same(a.args[1],h))||(same(a.args[1],l)&&same(a.args[0],h)));
 const reach=bin('-',r,m);
 if(!(integer(lo,0)||same(lo,reach)||pair(lo,'max',num(0),reach)))return null;
 if(!(same(hi,n)||same(hi,r)||pair(hi,'min',n,r)))return null;
 const poly=O.polynomial(O.substitute(w.reduce((a,b)=>bin('*',a,b)),k,{type:'var',name:'n'}));
 if(!poly||poly.length<2||poly.length>FLIMIT+1||poly.some(c=>c.b%P===0n))return null;
 // Discrete Newton coefficients: [k]_j has forward difference j! at zero.
 let vals=poly.map((_,i)=>poly.reduceRight((x,c)=>x.mul(i).add(c),q(0)));
 let fac=1n;const coeff=[];
 for(let j=0;vals.length;j++) {
  if(j)fac*=BigInt(j);
  coeff.push(vals[0].div(fac));
  vals=vals.slice(1).map((v,i)=>v.sub(vals[i]));
 }
 return {id:ID,n,m,r,coeff,proven:true,name:'重み付き Vandermonde 畳み込み',
  derivation:'P(k)=Σ cⱼ(k)ⱼ と展開し、(k)ⱼ C(n,k)=(n)ⱼ C(n−j,k−j) の後に Vandermonde を適用します。',
  definition:'Σ P(k)C(n,k)C(m,r−k) = Σ cⱼ(n)ⱼ C(n+m−j,r−j)。下側添字が範囲外の項は 0。',
  cost:'次数 d≤8。階乗表を使う行は前処理 O(U)、各クエリ O(d)。表を使わない行は Lucas の各桁の短い辺を積で計算し、長い積を求めた後は分母が非零の範囲で隣接項の比を使います。',
  condition:'n,m,r は非負整数（各10¹²以下）。全ての非零項を含む区間のみ。階乗表 U<2²¹。表外の積は1呼び出し合計400万項まで。画面は二項係数の短い辺1024以下、結果4万bitまで。'};
}
function evalAt(p,env){
 const arg=a=>a.type==='num'?a.value.a:BigInt(env[a.name]);
 const n=arg(p.n),m=arg(p.m),r=arg(p.r),u=n+m;
 if(r>u)return q(0);
 const s=r<u-r?r:u-r;
 if(s>1024n)throw Error('画面の厳密二項係数は短い辺1024以下です。生成C++の上限は計算法を参照してください');
 let c=1n;
 for(let i=1n;i<=s;i++)c=c*(u-s+i)/i;
 let fall=1n,result=q(0);
 for(let j=0;j<p.coeff.length;j++){
  const t=BigInt(j); if(t>n||t>r)break;
  if(!p.coeff[j].zero())result=result.add(p.coeff[j].mul(fall*c));
  if(t===u)break;
  fall*=n-t;c=c*(r-t)/(u-t);
 }
 return result;
}
const defs=String.raw`
long long vdm_cost(long long n,long long k) {
 if(k<0||k>n)return 0;
 long long work=0;
 while(k){int a=n%MOD,b=k%MOD;if(b>a)return 0;work+=min(b,a-b);k/=MOD;n/=MOD;}
 return work;
}
mint vdm_sparse_choose(long long n,long long k,long long& left){
 if(k<0||k>n)return 0;
 int a[2]={int(n%MOD),int(n/MOD)},b[2]={int(k%MOD),int(k/MOD)};
 if(b[0]>a[0]||b[1]>a[1])return 0;
 mint numerator=1,denominator=1;
 for(int i=0;i<2;i++){
  int t=min(b[i],a[i]-b[i]);
  if(t>left)throw runtime_error("weighted Vandermonde: sparse product exceeds 4000000 terms");
  left-=t;
  for(int h=1;h<=t;h++){numerator*=a[i]-t+h;denominator*=h;}
 }
 return numerator/denominator;
}
constexpr int VDM_REUSE_FLOOR=32;
struct VdmSparseChain {
 int previous=-1;
 bool reuse=false;
 mint value=0;
 mint choose(long long n,long long k,int j,long long& left){
  const int gap=j-previous;
  // n C(n-1,k-1)=k C(n,k), valid as a ratio only across nonzero
  // denominators. At a Lucas digit boundary restart with the sparse product.
  if(previous>=0 && n%MOD+gap<MOD){
   previous=j;
   if(!value.v||(k+gap)%MOD<gap)return value=0;
   if(reuse){
    if(gap>left)throw runtime_error("weighted Vandermonde: sparse product exceeds 4000000 terms");
    left-=gap;
    mint num=1,den=1;
    for(int h=1;h<=gap;++h){num*=mint(k+h);den*=mint(n+h);}
    return value=value*num/den;
   }
  }
  previous=j;
  const long long before=left;
  value=vdm_sparse_choose(n,k,left);
  // At most eight shifts remain. With a nonzero result in this digit
  // block, a later short side falls by at most eight, so reuse can't
  // charge more terms than the independent product it replaces.
  reuse=before-left>=VDM_REUSE_FLOOR;
  return value;
 }
};
`;
function cpp(p,{integer,bindings,lit}){
 const co=p.coeff.map(lit);
 const coords='long long N=(long long)('+integer(p.n)+'),M=(long long)('+integer(p.m)+'),S=(long long)('+integer(p.r)+'),U=N+M;';
 // Grow a shared table only if the estimated short products justify its setup.
 // Splitting at MOD digits avoids inversions of zero, including when a moment crosses MOD.
 let body='const mint coeff[]={'+co.map(c=>'mint('+c+')').join(',')+'};constexpr int D='+co.length+';long long small_max=0,sparse_work=0,remaining=4000000;'+
  'for(auto q:qs){'+bindings+coords+'if(S>U||U>=(1LL<<21))continue;small_max=max(small_max,U);if(sparse_work<(1LL<<21))for(int j=0;j<D&&j<=N&&j<=S;++j)if(coeff[j].v)sparse_work+=vdm_cost(U-j,S-j);}\n'+
  'Comb comb;const bool dense=small_max>0 && sparse_work>=max(1LL,small_max/3);if(dense)comb.ensure(small_max);\n'+
  'for(auto q:qs){'+bindings+coords+'if(S>U)continue;'+String.raw`
const auto emit=[&](const auto& choose){
 mint ans=0,fall=1;
 for(int j=0;j<D&&j<=N&&j<=S&&fall.v;++j){
  if(coeff[j].v)ans+=coeff[j]*fall*choose(U-j,S-j,j);
  fall*=mint(N-j);
 }
 answer[q.id]=ans;
};
if(dense&&U<=small_max)emit([&](long long n,long long k,int){return comb.choose(n,k);});
// The sum of digit short sides never exceeds the integer short side.
else if(min(S,U-S)<VDM_REUSE_FLOOR)emit([&](long long n,long long k,int){return vdm_sparse_choose(n,k,remaining);});
else{
 VdmSparseChain chain;
 emit([&](long long n,long long k,int j){return chain.choose(n,k,j,remaining);});
}
`+'}';
 return {defs,body};
}
const api={ID,match,evalAt,cpp};root.SigmaVandermonde=api;if(typeof module!=='undefined')module.exports=api;
})(typeof globalThis!=='undefined'?globalThis:this);

(function(root){
'use strict';
const abs=x=>x<0n?-x:x, gcd=(a,b)=>{a=abs(a);b=abs(b);while(b){[a,b]=[b,a%b]}return a};
class Q{
 constructor(a=0,b=1){if(a instanceof Q){this.a=a.a;this.b=a.b;return}a=BigInt(a);b=BigInt(b);if(!b)throw Error('ゼロ除算です');if(b<0n){a=-a;b=-b}let g=gcd(a,b);this.a=a/g;this.b=b/g;if(abs(this.a).toString(2).length>40000)throw Error('結果が大きすぎます（40,000 bit 制限）')}
 add(y){y=q(y);return new Q(this.a*y.b+y.a*this.b,this.b*y.b)} sub(y){return this.add(q(y).neg())} neg(){return new Q(-this.a,this.b)} mul(y){y=q(y);return new Q(this.a*y.a,this.b*y.b)} div(y){y=q(y);return new Q(this.a*y.b,this.b*y.a)} eq(y){y=q(y);return this.a===y.a&&this.b===y.b} zero(){return this.a===0n} toString(){return this.b===1n?''+this.a:this.a+'/'+this.b} toJSON(){return this.toString()}
}
const q=x=>x instanceof Q?x:new Q(x), zero=()=>q(0), one=()=>q(1);
function integer(x,lo=-10000,hi=10000){x=q(x);if(x.b!==1n||x.a<BigInt(lo)||x.a>BigInt(hi))throw Error(`整数 ${lo}〜${hi} が必要です`);return Number(x.a)}
function pow(x,k){k=integer(k,-1000,1000);if(k<0)return one().div(pow(x,-k));let r=one();for(;k;k=Math.floor(k/2),x=x.mul(x))if(k%2)r=r.mul(x);return r}
// The normalized ordinal range is inclusive, 0..last, or 0..-1 for an
// empty progression. Keep this operation explicit: round(ed) bounds alone
// would silently accept rational start/stop values in Python-style range.
const strideLastName='_sigma_stride_last',strideCap=1000000000000n;
const factorialWeightPrefixName='_sigma_factorial_weight_prefix';
const clipFns=Object.freeze({_sigma_clip_min:'min',_sigma_clip_max:'max'});
const strideClipFns=Object.freeze({_sigma_stride_clip_first:0,_sigma_stride_clip_last:1});
const residueFns=Object.freeze({_sigma_residue_first:true,_sigma_residue_last:false});
const residueCap=64n;
function residueOrdinal(endpoint,m,r,lower){
 if(m<1n||m>residueCap||r<0n||r>=m)throw Error('剰余条件は 1 ≤ M ≤ 64、0 ≤ R < M の整数です');
 const x=endpoint-r,rem=x%m;
 return x/m+(lower?(rem>0n?1n:0n):(rem<0n?-1n:0n));
}
function strideLast(start,stop,step){
 if(step===0n||abs(step)>strideCap)throw Error('range の刻みは絶対値が 1〜10^12 の整数リテラルです');
 const distance=step>0n?stop-start:start-stop;
 return distance<=0n?-1n:(distance-1n)/abs(step);
}
function strideClip(start,stop,step,lower,upper){
 const R=strideLast(start,stop,step),s=abs(step);
 // k=start+step*t. In the direction of travel, filter endpoints give
 // signed distances near/far along that axis. t is already nonnegative.
 const near=step>0n?lower-start:start-upper,far=step>0n?upper-start:start-lower;
 if(R<0n||lower>upper||far<0n)return [0n,-1n];
 const l=near<=0n?0n:(near+s-1n)/s,limit=far/s,r=limit<R?limit:R;
 return l<=r?[l,r]:[0n,-1n];
}
const memo=new Map();
function fact(n){let r=one();for(let i=2;i<=n;i++)r=r.mul(i);return r}
function choose(n,k){if(k<0)return zero();if(n>=0&&k>n)return zero();let r=one();for(let i=1;i<=k;i++)r=r.mul(n-i+1).div(i);return r}
const CATALOG=[
 ['fixed_points','固定点の個数を指定した順列','fixed_points(n,k)','n 要素の順列のうち p[i]=i となる場所がちょうど k 個あるものを数える。残りは完全順列。','組合せ','fixed_points(n,k) = binomial(n,k) derangement(n−k)'],
 ['raney','完全 p 分木の順序森（Raney 数）','raney(n,3,2)','各内部頂点が p 個の順序付きの子を持つ木 r 本の順序森で、内部頂点の合計が n 個のものを数える。p は2〜16、r は1〜64。','組合せ','raney(n,p,r) = r/(pn+r) binomial(pn+r,n)'],
 ['narayana','山の個数を指定した Dyck 路','narayana(n,k)','0 から出発し、負の高さに下りず 2n 歩で 0 に戻る ±1 の歩道で、+1 の直後に −1 が来る位置が k 個のものを数える。','組合せ','narayana(n,k) = binomial(n−1,k−1)^2 − binomial(n−1,k−2) binomial(n−1,k)（n≥1）'],
 ['compositions','使える部分サイズを指定した順序付き分割','compositions(n,1,3,4)','指定した相異なるサイズ（1〜24）を何度でも使い、合計が n になる順序付きの列の個数。n=0 では空列を1通りと数える。','組合せ','compositions(n,s1,...,sk) = [x^n] 1 / (1 − (x^s1 + ... + x^sk))'],
 ['franel','Franel 数（二項係数の三乗和）','franel(n)','要素数 n の集合の部分集合を順番に3つ選び、3つの大きさが等しくなる組の数。','組合せ','franel(n) = Σ[k=0..n] binomial(n,k)^3'],
 ['mahonian','転倒数が指定された順列数','mahonian(n,k)','長さ n の順列で、転倒する添字の組 (i,j) が k 個となるものを数えます。','組合せ','mahonian(n,k) = [x^k] ∏ (1+x+…+x^(j−1))'],
 ['bounded_walk','高さ制限付きの歩道','bounded_walk(n,3,0,0)','高さ 0..h の範囲内だけを通る、n 歩の ±1 歩道を数えます。引数の順は (歩数, 高さ上限, 開始, 終了)。','組合せ','bounded_walk(n,h,a,b) = 高さ a から b に到達する歩道の数'],
 ['array','配列要素','array(n)','クエリモードで入力した配列の0始まりの要素。','配列','array(i) = A[i]'],
 ['distinct','区間の異なる値の個数','distinct(n,m)','配列の閉区間 [n,m] に現れる値の種類数。','配列','distinct(l,r) = |{A[i] : l ≤ i ≤ r}|'],
 ['range_min','区間最小値','range_min(n,m)','配列の閉区間 [n,m] の最小値。','配列','min A[l..r]'],
 ['range_max','区間最大値','range_max(n,m)','配列の閉区間 [n,m] の最大値。','配列','max A[l..r]'],
 ['range_gcd','区間GCD','range_gcd(n,m)','配列の閉区間 [n,m] の最大公約数。','配列','gcd A[l..r]'],
 ['binomial','二項係数','binomial(n,k)','n 個から k 個を選ぶ方法の数。整数 n の一般化にも対応。','組合せ','binomial(n,k) = n(n−1)…(n−k+1)/k!'],
 ['factorial','階乗','factorial(n)','n 個のものを並べる方法の数。0! = 1。','組合せ','n! = n·(n−1)!'],
 ['doublefactorial','二重階乗','doublefactorial(n)','2 ずつ減らして掛ける階乗。(-1)!! = 0!! = 1。','組合せ','n!! = n·(n−2)!!'],
 ['rising','上昇階乗','rising(n,3)','連続する k 個の数を増加方向に掛ける。','組合せ','rising(x,k) = x(x+1)…(x+k−1)'],
 ['falling','下降階乗','falling(n,3)','連続する k 個の数を減少方向に掛ける。','組合せ','falling(x,k) = x(x−1)…(x−k+1)'],
 ['stirling1','第一種スターリング数（符号なし）','stirling1(n,k)','n 個の要素から k 個の巡回を持つ順列を作る方法の数。','組合せ','c(n,k) = c(n−1,k−1)+(n−1)c(n−1,k)'],
 ['stirling1s','第一種スターリング数（符号付き）','stirling1s(n,k)','符号規約 s(n,k) = (−1)^(n−k)c(n,k)。','組合せ','s(n,k) = s(n−1,k−1)−(n−1)s(n−1,k)'],
 ['stirling2','第二種スターリング数','stirling2(n,k)','n 個の要素を k 個の空でない集合に分割する方法の数。','組合せ','S(n,k) = S(n−1,k−1)+kS(n−1,k)'],
 ['bell','ベル数','bell(n)','n 個の要素からなる集合の分割総数。B₀ = 1。','数列','EGF: exp(exp(x)−1)'],
 ['catalan','カタラン数','catalan(n)','正しい括弧列や根付き二分木を数える数列。','数列','Cₙ = binomial(2n,n)/(n+1)'],
 ['fibonacci','フィボナッチ数','fibonacci(n)','F₀ = 0, F₁ = 1 で、前の二つの項の和。','数列','OGF: x/(1−x−x²)'],
 ['lucas','リュカ数','lucas(n)','L₀ = 2, L₁ = 1 のフィボナッチ型数列。','数列','OGF: (2−x)/(1−x−x²)'],
 ['derangement','完全順列数','derangement(n)','元の位置に残る要素が一つもない順列の数。','数列','Dₙ = (n−1)(Dₙ₋₁+Dₙ₋₂)'],
 ['partition','整数分割数','partition(n)','n を正の整数の和に分割する方法の数（順序を区別しない）。','数列','OGF: ∏ⱼ≥₁ 1/(1−xʲ)'],
 ['motzkin','モツキン数','motzkin(n)','水平・上昇・下降の歩幅で高さが負にならない道の数。','数列','M₀=M₁=1; (n+2)Mₙ=(2n+1)Mₙ₋₁+(3n−3)Mₙ₋₂'],
 ['schroeder','大シュレーダー数','schroeder(n)','大シュレーダー数。初項は 1, 2, 6, 22。','数列','Rₙ = Rₙ₋₁ + Σₖ₌₀ⁿ⁻¹ RₖRₙ₋₁₋ₖ'],
 ['eulerian','オイラー数（Eulerian）','eulerian(n,k)','n 要素の順列で降下が k 個あるものの数。Euler 数とは別。','組合せ','A(n,k)=(k+1)A(n−1,k)+(n−k)A(n−1,k−1)'],
 ['lah','ラー数（符号なし）','lah(n,k)','n 要素を k 個の空でない順序付きリストに分割する数。','組合せ','L(n,k)=binomial(n−1,k−1)n!/k!'],
 ['bernoulli','ベルヌーイ数','bernoulli(n)','有理数の数列。ここでは B₁ = −1/2 の規約。','有理数','EGF: x/(exp(x)−1)'],
 ['euler','オイラー数（Euler）','euler(n)','sech(x) の指数型母関数係数。E₂ = −1, E₄ = 5。','有理数','EGF: 1/cosh(x)'],
 ['harmonic','調和数','harmonic(n)','Hₙ = 1 + 1/2 + … + 1/n。H₀ = 0。','有理数','OGF: −log(1−x)/(1−x)'],
 ['harmonic2','一般化調和数','harmonic2(n,2)','Hₙ⁽ʳ⁾ = Σₖ₌₁ⁿ 1/kʳ。整数 r に対応。','有理数','harmonic2(n,r) = Σₖ₌₁ⁿ k^(−r)'],
 ['totient','オイラーのトーシェント','totient(n)','1 から n までの整数で n と互いに素なものの数。n ≥ 1。','整数論','φ(n) = n ∏ₚ∣ₙ (1−1/p)'],
 ['mobius','メビウス関数','mobius(n)','平方因子があれば 0、それ以外は素因子数の偶奇による ±1。n ≥ 1。','整数論','μ(1)=1'],
 ['divisors','約数個数','divisors(n)','正の約数の個数。n ≥ 1。','整数論','τ(n) = Σd|n 1'],
 ['divisorsum','約数和','divisorsum(n)','正の約数の和。n ≥ 1。','整数論','σ(n) = Σd|n d'],
 ['gcd','最大公約数','gcd(n,12)','二つの整数の非負の最大公約数。','整数論','gcd(0,0)=0'],
 ['lcm','最小公倍数','lcm(n,12)','二つの整数の非負の最小公倍数。','整数論','lcm(a,b)=|ab|/gcd(a,b)'],
 ['abs','絶対値','abs(n)','整数または有理数の絶対値。','基本','abs(x) = |x|'],
 ['mod','ユークリッド剰余','mod(n,5)','整数 n と正整数 m について 0 以上 m 未満の剰余。','基本','mod(−1,5) = 4'],
 ['digit_sum','b進法の桁和','digit_sum(n,10)','整数 |n| の b 進表記の桁和。2 ≤ b ≤ 36。','整数論','digit_sum(123,10) = 6'],
 ['digit_count','指定した桁の出現回数','digit_count(n,10,0)','整数 |n| の b 進表記で桁 d の出現回数。先頭の0は数えず、0 は桁0を1個持つ。','整数論','digit_count(100,10,0) = 2'],
 ['floor','床関数','floor(n/2)','与えられた値以下の最大の整数。','基本','floor(−1/2) = −1'],
 ['ceil','天井関数','ceil(n/2)','与えられた値以上の最小の整数。','基本','ceil(1/2) = 1'],
 ['min','最小値','min(n,3)','二つの有理数の小さい方。','基本','min(a,b)'],
 ['max','最大値','max(n,3)','二つの有理数の大きい方。','基本','max(a,b)']
].map(([id,name,example,description,category,formula])=>({id,name,example,description,category,formula}));
const two=new Set(['fixed_points','narayana','mahonian',...Object.keys(clipFns),'distinct','range_min','range_max','range_gcd','binomial','rising','falling','stirling1','stirling1s','stirling2','eulerian','lah','harmonic2','gcd','lcm','min','max','mod','digit_sum']);
const aliases={rencontres:'fixed_points',choose:'binomial',binom:'binomial',c:'binomial',s1:'stirling1',s2:'stirling2',stirlingstirling:'stirling2',stirlings1:'stirling1s',stirlings2:'stirling2',bellb:'bell',catalannumber:'catalan',fibonacci:'fibonacci',fib:'fibonacci',bernoullib:'bernoulli',eulere:'euler',harmonicnumber:'harmonic',partitionsp:'partition',eulerphi:'totient',moebiusmu:'mobius',pochhammer:'rising',product:'prod'};
function squareModule(){return root.SigmaWeightedSquares||(typeof require!=='undefined'?require('./sigma-weighted-squares.js'):null);}
function trinomialModule(){return root.SigmaCentralTrinomial||(typeof require!=='undefined'?require('./sigma-central-trinomial.js'):null);}
function eulerianModule(){return root.SigmaEulerianCoefficients||(typeof require!=='undefined'?require('./sigma-eulerian-coefficients.js'):null);}
function fixedPointsModule(){return (root.SigmaBinomialRange||(typeof require!=='undefined'?require('./sigma-binomial-range.js'):null))?.fixedPoints;}
function raneyModule(){return (root.SigmaBinomialRange||(typeof require!=='undefined'?require('./sigma-binomial-range.js'):null))?.raney;}
function compositionModule(){return root.SigmaOrderedCompositions||(typeof require!=='undefined'?require('./sigma-ordered-compositions.js'):null);}
function franelModule(){return root.SigmaFranel||(typeof require!=='undefined'?require('./sigma-franel.js'):null);}
function fn(name,args,budget){if(name==='fixed_points'){const F=fixedPointsModule();if(!F)throw Error('固定点の計算モジュールを読み込めません');return F.evalArgs(args,budget);}if(name==='eulerian'){const A=eulerianModule();if(!A)throw Error('Eulerian 数の計算モジュールを読み込めません');return A.exact(args,budget);}if(name==='raney'){const R=raneyModule();if(!R)throw Error('Raney 数の計算モジュールを読み込めません');return R.evalArgs(args,budget);}if(name==='narayana'){const B=root.SigmaBinomialRange||(typeof require!=='undefined'?require('./sigma-binomial-range.js'):null);if(!B?.narayana)throw Error('Narayana 数の計算モジュールを読み込めません');return B.narayana.evalArgs(args,budget);}if(name==='compositions'){const O=compositionModule();if(!O)throw Error('順序付き分割の計算モジュールを読み込めません');return O.exact(args,budget);}if(name==='franel'){if(args.length!==1)throw Error('franel の引数の数が違います');const F=franelModule();if(!F)throw Error('Franel 数の計算モジュールを読み込めません');return F.exact(args[0],budget);}if(name==='mahonian'){const MH=root.SigmaMahonian||(typeof require!=='undefined'?require('./sigma-mahonian.js'):null);if(!MH)throw Error('順列数の計算モジュールを読み込めません');return MH.evalArgs(args,budget);}if(name==='bounded_walk'){const BW=root.SigmaBoundedWalk||(typeof require!=='undefined'?require('./sigma-bounded-walk.js'):null);if(!BW)throw Error('歩道の計算モジュールを読み込めません');return BW.evalArgs(args,budget);}
 if(name===factorialWeightPrefixName){
  if(args.length!==1)throw Error('階乗重みの部分和には上限が1個必要です');
  // Preserve the original integer range check, including empty sums.
  const n=integer(args[0],-512,512);
  return n<0?zero():fn('factorial',[q(n)],budget).mul(n+1).sub(1);
 }
 if(name==='digit_sum'||name==='digit_count'){
  const count=name==='digit_count';
  if(args.length!==(count?3:2)||args.some(x=>x.b!==1n))throw Error(name+' の引数は整数が必要です');
  const [x,b,d]=args.map(x=>x.a);
  if(abs(x)>1000000000000n*1000000000001n||b<2n||b>36n||count&&(d<0n||d>=b))
   throw Error('桁計算は |x|≤10²⁴+10¹²、進法2〜36、指定の桁は0以上、進法未満が必要です');
  let n=abs(x),score=0n;
  do{const v=n%b;score+=count?(v===d?1n:0n):v;n/=b;}while(n);
  return q(score);
 }
 if(name===strideLastName){
  if(args.length!==3||args.some(x=>x.b!==1n))throw Error('range の端点と刻みには整数が必要です');
  return q(strideLast(...args.map(x=>x.a)));
 }
 if(Object.hasOwn(residueFns,name)){
  if(args.length!==3||args.some(x=>x.b!==1n))throw Error('range と剰余条件には整数が必要です');
  return q(residueOrdinal(...args.map(x=>x.a),residueFns[name]));
 }
 if(Object.hasOwn(strideClipFns,name)){
  if(args.length!==5||args.some(x=>x.b!==1n))throw Error('range と if の範囲端点には整数が必要です');
  return q(strideClip(...args.map(x=>x.a))[strideClipFns[name]]);
 }
 if(Object.hasOwn(clipFns,name)){
  if(args.length!==2||args.some(x=>x.b!==1n))throw Error('range と if の範囲端点には整数が必要です');
  const [x,y]=args;return (clipFns[name]==='min'?x.a<y.a:x.a>y.a)?x:y;
 }
 let key=name+':'+args.join(',');if(memo.has(key))return memo.get(key);if(args.length!==(two.has(name)?2:1))throw Error(name+' の引数の数が違います');let a=args[0],b=args[1],r;if(['stirling1','stirling1s','stirling2'].includes(name)){let n=integer(a,0,256),k=integer(b,-256,256),row=memo.get(name+':row:'+n);if(row)return k<0||k>n?zero():row[k]}
 if(name==='abs')r=new Q(abs(a.a),a.b);
 else if(name==='mod'){if(a.b!==1n||b.b!==1n||b.a<=0n)throw Error('mod は整数と正整数が必要です');r=q((a.a%b.a+b.a)%b.a);}
 else if(name==='floor')r=q(a.a/a.b-(a.a<0n&&a.a%a.b?1n:0n));
 else if(name==='ceil')r=q(a.a/a.b+(a.a>0n&&a.a%a.b?1n:0n));
 else if(name==='min'||name==='max')r=(a.sub(b).a<0n)===(name==='min')?a:b;
 else if(name==='gcd'||name==='lcm'){if(a.b!==1n||b.b!==1n)throw Error('整数が必要です');let g=gcd(a.a,b.a);r=q(name==='gcd'?g:g?abs(a.a*b.a)/g:0n)}
 else if(name==='rising'||name==='falling'){let k=integer(b,0,256);r=one();for(let i=0;i<k;i++)r=r.mul(a.add(name==='rising'?i:-i))}
 else if(name==='binomial'){r=choose(integer(a,-512,512),integer(b,-512,512))}
 else {let n=integer(a,name==='doublefactorial'?-1:0,256),k=b===undefined?0:integer(b,-256,256);
  const f=(id,i,j)=>fn(id,j===undefined?[q(i)]:[q(i),q(j)]);
  if(name==='factorial')r=fact(n);
  else if(name==='doublefactorial'){r=one();for(let i=n;i>0;i-=2)r=r.mul(i)}
  else if(['stirling1','stirling1s','stirling2'].includes(name)){
   let row=[one(),...Array.from({length:n+1},zero)];for(let i=1;i<=n;i++){let next=Array.from({length:n+2},zero);for(let j=0;j<=i;j++){let left=j?row[j-1]:zero();next[j]=left.add(row[j].mul(name==='stirling2'?j:name==='stirling1s'?1-i:i-1))}row=next}r=k<0||k>n?zero():row[k];memo.set(name+':row:'+n,row);
  }else if(name==='bell'){r=zero();for(let j=0;j<=n;j++)r=r.add(f('stirling2',n,j))}
  else if(name==='catalan')r=choose(2*n,n).div(n+1);
  else if(name==='fibonacci'||name==='lucas'){let x=q(name==='fibonacci'?0:2),y=one();for(let i=0;i<n;i++)[x,y]=[y,x.add(y)];r=x}
  else if(name==='derangement'){let x=one(),y=zero();if(n===0)r=x;else {for(let i=2;i<=n;i++)[x,y]=[y,x.add(y).mul(i-1)];r=y}}
  else if(name==='partition'){let d=Array.from({length:n+1},zero);d[0]=one();for(let i=1;i<=n;i++)for(let j=i;j<=n;j++)d[j]=d[j].add(d[j-i]);r=d[n]}
  else if(name==='motzkin'){let x=one(),y=one();for(let i=2;i<=n;i++)[x,y]=[y,y.mul(2*i+1).add(x.mul(3*i-3)).div(i+2)];r=n===0?x:y}
  else if(name==='schroeder'){r=n===0?one():f(name,n-1);for(let j=0;j<n;j++)r=r.add(f(name,j).mul(f(name,n-1-j)))}
  else if(name==='lah')r=n===0?q(k===0?1:0):k<=0||k>n?zero():choose(n-1,k-1).mul(fact(n)).div(fact(k));
  else if(name==='bernoulli'){r=n===0?one():zero();if(n>0){for(let j=0;j<n;j++)r=r.sub(choose(n+1,j).mul(f(name,j)));r=r.div(n+1)}}
  else if(name==='euler'){r=n===0?one():zero();if(n%2===0&&n>0)for(let j=0;j<n;j+=2)r=r.sub(choose(n,j).mul(f(name,j)))}
  else if(name==='harmonic'||name==='harmonic2'){r=zero();for(let j=1;j<=n;j++)r=r.add(pow(q(j),q(name==='harmonic'?-1:-k)))}
  else if(['totient','mobius','divisors','divisorsum'].includes(name)){if(n<1)throw Error(name+' は n ≥ 1 のみ定義されます');r=zero();if(name==='totient'){for(let i=1;i<=n;i++)if(gcd(BigInt(i),BigInt(n))===1n)r=r.add(1)}else if(name==='mobius'){r=one();let v=n;for(let p=2;p<=v;p++)if(v%p===0){v/=p;r=r.neg();if(v%p===0){r=zero();break}}}else for(let i=1;i<=n;i++)if(n%i===0)r=r.add(name==='divisors'?1:i)}
  else throw Error('未対応の関数: '+name);
 }if(memo.size>30000)memo.clear();memo.set(key,r);return r;
}
/*
 * All input dialects produce the same AST. Keep token offsets in the original
 * string (not a TeX rewrite) so syntax errors point at what the user typed.
 */
function parse(source,variables=['n']){
 if(typeof source!=='string')throw new TypeError('式は文字列で入力してください');
 let operatorEnds;
 function fail(pos,message){
  const err=new SyntaxError((pos+1)+' 文字目: '+message);err.position=pos;
  const end=operatorEnds?.get(pos);
  if(end!==undefined)err.positionEnd=end;
  throw err;
 }
 if(source.length>3000)fail(3000,'入力は 3,000 文字以内にしてください');
 const catalogNames=new Set(CATALOG.map(x=>x.id));
 const known=new Set([...catalogNames,'sum','prod',strideLastName,factorialWeightPrefixName,...Object.keys(clipFns),...Object.keys(strideClipFns),...Object.keys(residueFns)]);
 const functionName=t=>Object.hasOwn(aliases,t)?aliases[t]:t;
 const symbols={'∈':'∈','…':'…','≡':'≡','≤':'<=','≦':'<=','⩽':'<=','≥':'>=','≧':'>=','⩾':'>=','−':'-','×':'*','·':'*','⋅':'*','÷':'/','Σ':'sum','∑':'sum','Π':'prod','∏':'prod','⌊':'floorOpen','⌋':'floorClose','⌈':'ceilOpen','⌉':'ceilClose'};
 const commands={min:'min',max:'max','{':'\\{','}':'\\}',lvert:'absOpen',rvert:'absClose','\\':'substackBreak',substack:'substackOpen',ldots:'…',dots:'…',limits:'\\limits',in:'∈',equiv:'≡',pmod:'pmodTag',bmod:'%',mod:'%',le:'<=',leq:'<=',leqslant:'<=',lt:'<',ge:'>=',geq:'>=',geqslant:'>=',gt:'>',sum:'sum',prod:'prod',frac:'frac2',dfrac:'frac2',tfrac:'frac2',binom:'binom2',dbinom:'binom2',tbinom:'binom2',cdot:'*',times:'*',div:'/',left:'',right:'',lfloor:'floorOpen',rfloor:'floorClose',lceil:'ceilOpen',rceil:'ceilClose'};
 const limitsHint='\\limits は \\sum または \\prod と添字 _{...} の間に指定してください';
 // These TeX commands only size an existing delimiter; skip the command,
 // not the delimiter, so the lexer and diagnostics retain raw offsets.
 const sizedDelimiter=/\s*(\(|\)|\[|\]|\/(?!\/)|\|(?!\|)|[⌊⌋⌈⌉]|\\(?:[lr]floor|[lr]ceil)(?![a-zA-Z]))/y;
 // A named TeX operator contains one catalogue name, not a TeX expression.
 // Optional escaped underscores are interpreted only inside these braces.
 const texOperator=/(\s*\{\s*)([a-zA-Z](?:[a-zA-Z0-9_]|\\_)*)\s*\}/y;
 const texScalableDelimiter=/\s*(\|(?!\|)|\\[{}])/y;
 // Explicit TeX thin spaces are digit separators only in whole groups
 // of three in an integer. Ordinary formula spacing keeps its meaning.
 const texDigitGroup=/\\,(\d+)/y;
 const supers='⁰¹²³⁴⁵⁶⁷⁸⁹',tokens=[],places=new WeakMap();
 // NFKC on a string would destroy superscripts and move error offsets.
 let s=source.replace(/[！-～]/g,c=>String.fromCharCode(c.charCodeAt(0)-0xfee0)),endPosition=source.length;
 // Whole-input TeX math delimiters, not an inner expression syntax. Mask
 // the delimiters without shifting offsets or changing the caller's source.
 const start=source.search(/\S/u);
 if(start>=0){
  const pair=[['\\[','\\]'],['\\(','\\)'],['$$','$$'],['$','$']].find(([open])=>source.startsWith(open,start));
  if(pair){
   const [open,close]=pair,begin=start+open.length,end=source.trimEnd().length,bodyEnd=end-close.length;
   if(bodyEnd<begin||!source.startsWith(close,bodyEnd)||(close==='$'&&bodyEnd>begin&&source[bodyEnd-1]==='$')){
    const wrong=['\\]','\\)','$$','$'].find(mark=>end-mark.length>=begin&&source.startsWith(mark,end-mark.length));
    fail(wrong?end-wrong.length:source.length,'数式全体を '+open+' と '+close+' で囲んでください');
   }
   if(!source.slice(begin,bodyEnd).trim())fail(bodyEnd,'囲みの中に数式を入力してください');
   s=s.slice(0,start)+' '.repeat(open.length)+s.slice(begin,bodyEnd)+' '.repeat(close.length)+s.slice(end);
   endPosition=bodyEnd;
  }
 }
 const lexer=/\s+|\\\\|\\(?:[a-zA-Z]+|[,;:! \[\](){}])|[<>]=|==|\|\||\/\/|\*\*|\.\.|(?:\d+(?:\.\d+)?|\.\d+)|(?:[Ss][Uu][Mm]|[Pp][Rr][Oo][Dd])(?=_[{])|[A-Za-z_][A-Za-z_0-9]*|[⁺⁻]?[⁰¹²³⁴⁵⁶⁷⁸⁹]+|./guy;
 for(let i=0;i<s.length;){
  lexer.lastIndex=i;const a=lexer.exec(s),raw=a[0],pos=i;i=lexer.lastIndex;
  if(/^\s/.test(raw))continue;
  let v=raw,kind='sym',texAggregateEnd;
  if(raw[0]==='\\'){
   const cmd=raw.slice(1);if([',',';',':','!',' ','quad'].includes(cmd))continue;
   if(cmd==='displaystyle'){
    // A whole-formula display style prefix, not a scoped TeX declaration.
    // Outer math delimiters have already been masked without changing offsets.
    if(s.slice(0,pos).trim())fail(pos,'\\displaystyle は数式の先頭で1回だけ指定してください');
    if(!s.slice(i,endPosition).trim())fail(endPosition,'\\displaystyle の後に数式を入力してください');
    continue;
   }
   if(cmd==='sum'||cmd==='prod')texAggregateEnd=i;
   if(cmd==='limits'){
    const last=tokens.at(-1)?.texAggregateEnd;
    if(last===undefined||s.slice(last,pos).trim())fail(pos,limitsHint);
   }
   if(/^(?:[bB]igg?)([lr])?$/.test(cmd)){
    sizedDelimiter.lastIndex=i;const delim=sizedDelimiter.exec(s)?.[1];
    if(delim==='/'&&/[lr]$/.test(cmd))
     fail(pos,'除算記号 / のサイズ変更は l・r のない \\big・\\Big・\\bigg・\\Bigg を指定してください');
    if(delim==='|'){
     // Directed bars form an unambiguous pair; keep bare '|' and mixed
     // sizing families out of the grammar instead of inferring a side.
     const side=cmd.at(-1);
     if(side!=='l'&&side!=='r')fail(pos,'絶対値のサイズ変更は \\bigl| と \\bigr| のように向きを指定してください');
     tokens.push({v:side==='l'?'absSizedOpen':'absSizedClose',kind:'sym',pos,size:raw.slice(0,-1)});
     i=sizedDelimiter.lastIndex;continue;
    }
    const opens=delim&&/^(?:[(\[⌊⌈]|\\l)/.test(delim);
    if(!delim||(cmd.endsWith('l')&&!opens)||(cmd.endsWith('r')&&opens))
     fail(pos,raw+' は対応する向きの括弧、床・天井の区切りの直前に指定してください');
    continue;
   }
   if(cmd==='operatorname'){
    texOperator.lastIndex=i;const match=texOperator.exec(s);
    if(!match)fail(pos,'\\operatorname{関数名} の形式で関数名を1つ指定してください');
    const at=i+match[1].length,name=functionName(match[2].toLowerCase().replace(/\\_/g,'_'));
    // Include raw escaped underscores in errors at this identifier. Width
    // folding above preserves source UTF-16 length.
    (operatorEnds??=new Map()).set(at,at+match[2].length);
    if(!catalogNames.has(name))fail(at,'未対応の関数: '+name);
    tokens.push({v:name,kind:'texFunction',pos:at});i=texOperator.lastIndex;continue;
   }
   if(!Object.hasOwn(commands,cmd))fail(pos,'未対応の TeX コマンド: '+raw);
   if(cmd==='left'||cmd==='right'){
    texScalableDelimiter.lastIndex=i;
    const next=texScalableDelimiter.exec(s)?.[1];
    if(!next)continue; // Keep the existing grouping behavior for other delimiters.
    v=next==='|'?(cmd==='left'?'absLeft':'absRight'):raw+next;
    i=texScalableDelimiter.lastIndex;
   }else{
    v=commands[cmd];
    if(cmd==='min'||cmd==='max')kind='texExtremum';
   }
  }else if(/^[⁰¹²³⁴⁵⁶⁷⁸⁹⁺⁻]/.test(raw)){v=Array.from(raw,c=>c==='⁻'?'-':c==='⁺'?'+':String(supers.indexOf(c))).join('');kind='sup'}
  else if(/^(?:\d|\.\d)/.test(raw)){
   kind='number';
   texDigitGroup.lastIndex=i;let group;
   while((group=texDigitGroup.exec(s))){
    if(!/^\d{1,3}$/.test(raw))fail(pos,'整数の桁区切りは先頭を1〜3桁で指定してください');
    if(group[1].length!==3)fail(group.index+2,'桁区切りの後は3桁ずつ指定してください');
    v+=group[1];i=texDigitGroup.lastIndex;
    if(/^\.\d/.test(s.slice(i,i+2)))fail(i,'桁区切りは整数リテラルでのみ指定できます');
   }
  }
  else if(/^[A-Za-z_]/.test(raw)){v=raw.toLowerCase();kind='id'}
  else if(Object.hasOwn(symbols,raw))v=symbols[raw];
  else if(raw==='**')v='^';
  else if(!['+','-','*','/','//','%','^','(',')','[',']','{','}',',','!','=','==','..','<','>','<=','>=','|'].includes(raw))fail(pos,'読み取れない文字「'+raw+'」です');
  if(kind!=='sup'&&['sum','prod'].includes(v))kind='id';
  tokens.push(texAggregateEnd===undefined?{v,kind,pos}:{v,kind,pos,texAggregateEnd});
 }
 tokens.push({v:'<end>',kind:'end',pos:endPosition});let i=0,depth=0;
 const peek=()=>tokens[i],take=()=>tokens[i++],eat=(t,msg)=>{if(peek().v!==t)fail(peek().pos,msg||('「'+t+'」が必要です'));return take()};
 const node=(value,pos)=>{places.set(value,pos);return value};
 const callAt=(name,args,pos)=>node({type:'call',name,args},pos);
 const variable=t=>{if(t.kind!=='id'||t.v==='_')fail(t.pos,'添字変数を指定してください');return node({type:'var',name:t.v},t.pos)};
 const number=(v,pos)=>{const [whole,dec='']=v.split('.');return node({type:'num',value:new Q((whole||'0')+dec,10n**BigInt(dec.length))},pos)};
 const close={'(':')','[':']','{':'}','\\{':'\\}','\\left\\{':'\\right\\}'},starts=t=>t.kind==='number'||t.kind==='id'||t.kind==='texFunction'||t.kind==='texExtremum'||['(','{','floorOpen','ceilOpen','frac2','binom2','absOpen','absLeft','absSizedOpen'].includes(t.v);
 // Raw bars denote absolute value only at an operand start. Do not infer
 // multiplication around them (a|b|c can mean a divisibility chain).
 const bareBarEnds=new WeakSet();let inBareAbs=false;
 function group(){const open=take();const x=expr();eat(close[open.v]);return x}
 function requiredGroup(label){if(peek().v!=='{')fail(peek().pos,label+'は { } で囲んでください');return group()}
 function bounded(name,first){
  // TeX: braces make the summand boundary explicit. Without them the next
  // multiplicative term is consumed, e.g. ∑_{i=1}^n i² + 1.
  eat('_');eat('{','下限は _{k=下限} または _{下限 ≤ k < 上限} の形式で入力してください');
  const stacked=peek().v==='substackOpen';
  if(stacked){take();eat('{','\\substack の2行を { } で囲んでください');}
  if(stacked||peek().kind!=='id'||tokens[i+1]?.v!=='='){
   const spec=tokens[i+1]?.v==='∈'?interval():chain(expr());let residue=null;
   if(stacked){
    eat('substackBreak','\\substack は1行目に範囲、2行目に合同条件を書き、\\\\ で区切ってください');
    residue=mathResidue(spec[0]);eat('}','\\substack で指定できるのは範囲と合同条件の2行です');
   }else if(peek().v===','){take();residue=mathResidue(spec[0]);}
   eat('}');const body=peek().v==='{'?group():expr(20),a=callAt(name,[body,...spec],first.pos);
   if(residue){strides.set(a,{step:1n,filter:null,residue});hasStrides=true;}
   return a;
  }
  const k=variable(take());eat('=');const lo=expr();eat('}');eat('^','上限を ^{上限} で指定してください');
  let hi;if(peek().v==='{')hi=group();else {const t=peek();if(t.kind==='number'){take();hi=number(t.v,t.pos)}else if(t.kind==='id'){hi=variable(take())}else fail(t.pos,'上限を { } で囲んでください')}
  let body=peek().v==='{'?group():expr(20);
  return callAt(name,[body,k,lo,hi],first.pos);
 }
 const relation=t=>['<','<=','>','>='].includes(t.v);
 // Integer k: lo < k iff floor(lo)+1 <= k, and k < hi iff
 // k <= ceil(hi)-1. Inclusive endpoints use ceil(lo), floor(hi).
 // Keep rounding in the raw AST because fixed parameters can be rational.
 // For a filter, bounds must be independent of the newly-bound index.
 // Keep its initial syntax to total arithmetic on integers; evaluating the
 // intersection eagerly must not introduce e.g. division by zero on empties.
 function filterEndpoint(x,index){
  if(x.type==='num')return x.value.b===1n;
  if(x.type==='var')return x.name!==index;
  if(x.type==='neg')return filterEndpoint(x.x,index);
  if(x.type==='bin')return ['+','-','*'].includes(x.op)&&filterEndpoint(x.left,index)&&filterEndpoint(x.right,index);
  return x.type==='call'&&['min','max'].includes(x.name)&&x.args.length===2&&x.args.every(y=>filterEndpoint(y,index));
 }
 function chain(left,index=null){
  if(!relation(peek()))fail(peek().pos,'下限 ≤ k < 上限 のような2つの不等号が必要です');
  const a=take(),k=variable(take()),b=peek();
  if(!relation(b))fail(b.pos,'添字の両側を不等号で挟んでください');
  if(a.v[0]!==b.v[0])fail(b.pos,'範囲の不等号は同じ向きにそろえてください');
  take();const right=expr(),asc=a.v[0]==='<';
  if(index!==null){
   if(k.name!==index)fail(places.get(k),'if の不等号の中央には直前の range の添字を指定してください');
   for(const x of [left,right])if(!filterEndpoint(x,index))fail(places.get(x)??a.pos,
    'if の端点は添字に依存しない整数式（+、−、*、min、max）で指定してください');
  }
  function endpoint(x,op,lower){
   const inclusive=op.v.length===2;
   // In an if clause the clip operation checks both original (possibly
   // shifted by ±1) operands before choosing either; never round rationals.
   if(index!==null)return inclusive?x:shiftIntegerBound(x,lower?1:-1,op.pos);
   return roundedEndpoint(x,inclusive,lower,op.pos);
  }
  return [k,endpoint(asc?left:right,asc?a:b,true),endpoint(asc?right:left,asc?b:a,false)];
 }
 function roundedEndpoint(x,inclusive,lower,pos){
  const fn=lower===inclusive?'ceil':'floor';
  let y=callAt(fn,[x],pos);y.rangeRound=true;
  if(!inclusive){y=shiftIntegerBound(y,lower?1:-1,pos);y.rangeNudge=lower?1:-1;}
  return y;
 }
 // Only a bounded Sigma/Pi subscript can use k∈[L,H), etc. Its
 // inequalities round real bounds; {L,…,H} uses integer bounds directly.
 function interval(){
  const k=variable(take());eat('∈');
  const open=take(),sequence=['{','\\{','\\left\\{'].includes(open.v);
  if(!sequence&&open.v!=='['&&open.v!=='(')fail(open.pos,'添字は区間 [下限,上限] または連続する整数範囲 {下限,…,上限} で指定してください');
  const lo=expr();eat(',','添字の区間の下限と上限を , で区切ってください');
  if(sequence){eat('…','連続する整数範囲は {下限,…,上限} の形式で指定してください');eat(',');}
  const hi=expr();
  if(sequence){eat(close[open.v]);return [k,lo,hi];}
  const end=take();
  if(end.v!==']'&&end.v!==')')fail(end.pos,'添字の区間を ] または ) で閉じてください');
  return [k,roundedEndpoint(lo,open.v==='[',true,open.pos),roundedEndpoint(hi,end.v===']',false,end.pos)];
 }
 function iterSpec(){eat('{');const k=variable(take());eat(',');const lo=expr();eat(',');const hi=expr();eat('}');return [k,lo,hi]}
 // Python-style generator/list syntax is parsed as a finite aggregate, never
 // evaluated as Python. Range endpoints must be integers (as for native sums).
 // Canonicalize a literal endpoint offset: range(n+1) ends at n, not
 // (n+1)-1, so the *same* existing identity planner and emitter can match.
 const shiftIntegerBound=(a,delta,pos)=>{
  if(a.type==='num')return node({type:'num',value:a.value.add(delta)},pos);
  if(a.type==='neg'&&a.x.type==='num')return node({type:'num',value:a.x.value.neg().add(delta)},pos);
  if(a.type==='bin'&&(a.op==='+'||a.op==='-')&&a.right.type==='num'&&
     a.right.value.eq(a.op==='+'?-delta:delta))return a.left;
  if(a.type==='bin'&&a.op==='+'&&a.left.type==='num'&&a.left.value.eq(-delta))return a.right;
  return node({type:'bin',op:delta===1?'+':'-',left:a,right:number('1',pos)},pos);
 };
 // Only stop at an actual top-level clause token inside this aggregate.
 // Outside a comprehension, for/in/range remain ordinary variables.
 const forClauses=new WeakSet(),isForClause=()=>forClauses.has(peek());
 function markForClauses(){
  let nested=0;
  for(let j=i;j<tokens.length;j++){
   const z=tokens[j];
   if(Object.hasOwn(close,z.v)||['floorOpen','ceilOpen','absOpen','absLeft','absSizedOpen'].includes(z.v))nested++;
   else if([')',']','}','\\}','\\right\\}','floorClose','ceilClose','absClose','absRight','absSizedClose'].includes(z.v)){if(!nested)break;nested--;}
   else if(!nested&&z.v==='for'&&tokens[j+1]?.kind==='id'&&tokens[j+2]?.v==='in'&&
           tokens[j+3]?.v==='range'&&tokens[j+4]?.v==='(')forClauses.add(z);
  }
 }
 const strides=new WeakMap();
 let hasStrides=false;
 function checkedResidue(modulus,residue,pos){
  if(modulus.type!=='num'||modulus.value.b!==1n||modulus.value.a<1n||modulus.value.a>residueCap)
   fail(places.get(modulus)??pos,'剰余条件の M は 1〜64 の整数リテラルです');
  if(residue.type!=='num'||residue.value.b!==1n||residue.value.a<0n||residue.value.a>=modulus.value.a)
   fail(places.get(residue)??pos,'剰余条件の R は 0 ≤ R < M の整数リテラルです');
  return {modulus,residue};
 }
 // One interval and one fixed residue in a Sigma/Pi subscript. The interval
 // already supplies closed integer bounds; reuse the same ordinal lowering
 // as a unit-range comprehension, rather than introducing a predicate AST.
 function mathResidue(index){
  const k=variable(take()),pos=places.get(k);
  // A second inequality is not a malformed residue on the wrong index.
  // Diagnose its unsupported form before checking the residue binder.
  eat('≡','添字の追加条件は k ≡ R (mod M) の固定合同条件だけです。複数の上下限は min / max でまとめてください');
  if(k.name!==index.name)fail(pos,'剰余条件には区間と同じ添字を指定してください');
  function literal(label){
   const t=peek();
   if(t.kind!=='number')fail(t.pos,'剰余条件の '+label+' は整数リテラルです');
   return number(take().v,t.pos);
  }
  const r=literal('R'),mark=peek();let m;
  // \mod is still the infix remainder everywhere except this fixed
  // congruence suffix. Keep the same literal validation for both spellings.
  if(mark.v==='pmodTag'||mark.v==='%'&&s.startsWith('\\mod',mark.pos)){
   take();
   const grouped=peek().v==='{';if(grouped)take();
   m=literal('M');if(grouped)eat('}');
  }else{
   eat('(','R は整数リテラルで、その直後に (mod M)、\\pmod{M} または \\mod M を指定してください');
   eat('mod','法は (mod M) の形式で指定してください');
   m=literal('M');eat(')');
  }
  return checkedResidue(m,r,pos);
 }
 function comprehension(name,first,body,list,end){
  const specs=[];
  do {
   take();const k=variable(take());eat('in');eat('range','有限の range(...) のみ指定できます');const par=eat('(');
   let lo=number('0',par.pos),hi=expr(),step=1n;
   if(peek().v===','){
    take();lo=hi;hi=expr();
    if(peek().v===','){
     take();const at=peek().pos,value=expr(),literal=value.type==='neg'?value.x:value;
     if(literal.type==='num'&&literal.value.b===1n)step=value.type==='neg'?-literal.value.a:literal.value.a;
     else step=0n;
     if(step===0n||abs(step)>strideCap)fail(at,'range の刻みは絶対値が 1〜10^12 の整数リテラルです');
    }
   }
   eat(')');
   // The -1 case visits the same integer set in reverse. Addition and
   // multiplication of the exact scalar summands used here are commutative.
   let bounds=step===1n?[lo,shiftIntegerBound(hi,-1,par.pos)]:step===-1n?[shiftIntegerBound(hi,1,par.pos),lo]:[lo,hi],filter=null,residue=null;
   if(peek().v==='if'){
    const at=take().pos,left=expr();
    if(peek().v==='=='){
     take();const right=expr(),lhs=left.args?.[0],m=left.args?.[1];
     if(abs(step)!==1n)fail(at,'剰余条件を付ける range の刻みは 1 または -1 です');
     if(left.type!=='call'||left.name!=='mod'||left.args.length!==2||lhs.type!=='var'||lhs.name!==k.name)
      fail(at,'剰余条件は、直前の添字を使って if k % M == R と指定してください');
     residue=checkedResidue(m,right,at);
    }else{
     const [,fl,fh]=chain(left,k.name);
     if(abs(step)===1n)bounds=[callAt('_sigma_clip_max',[bounds[0],fl],at),callAt('_sigma_clip_min',[bounds[1],fh],at)];
     else filter=[fl,fh];
    }
   }
   specs.push({args:[k,...bounds],step,filter,residue});
   if(specs.length>32)fail(first.pos,'range は 32 節までです');
  }while(isForClause());
  if(list)eat(']');eat(end);
  return specs.reduceRight((inner,{args,step,filter,residue})=>{
   const a=callAt(name,[inner,...args],first.pos);
   if(abs(step)>1n||residue){strides.set(a,{step,filter,residue});hasStrides=true;}
   return a;
  },body);
 }
 // A square-bracket operand followed by a subscript is not the
 // bracketed Python-style list which the aggregate parser handles below.
 function squareWithSubscript(){
  const closers=new Set(Object.values(close));let level=0;
  for(let j=i;j<tokens.length;j++){
   const z=tokens[j].v;
   if(Object.hasOwn(close,z))level++;
   else if(closers.has(z)&&--level===0)return z===']'&&tokens[j+1]?.v==='_';
  }
  return false;
 }
 function application(name,first){
  const open=take(),end=close[open.v],args=[];
  const extremaSet=first.kind==='texExtremum'&&(open.v==='\\{'||open.v==='\\left\\{');
  if(peek().v!==end){
   const agg=name==='sum'||name==='prod',list=agg&&open.v==='('&&peek().v==='['&&!squareWithSubscript();
   if(list)take();
   if(agg&&open.v==='(')markForClauses();
   args.push(expr());
   if(agg&&open.v==='('&&isForClause())return comprehension(name,first,args[0],list,end);
   if(list)fail(peek().pos,'リスト内包表記には for k in range(...) が必要です');
   if(agg&&peek().v===','){
    take();
    if(peek().v==='{'){
     const specs=[iterSpec()];while(peek().v===','){take();specs.push(iterSpec())}eat(end);
     // Mathematica's first iterator is the outermost one.
     return specs.reduceRight((body,spec)=>callAt(name,[body,...spec],first.pos),args[0]);
    }
    args.push(expr());
    if(relation(peek())){const spec=chain(args[1]);eat(end);return callAt(name,[args[0],...spec],first.pos);}
    if(peek().v==='='){
     take();const lo=expr();eat('..','範囲は k=下限..上限 の形式で入力してください');const hi=expr();eat(end);
     return callAt(name,[args[0],args[1],lo,hi],first.pos);
    }
   }
   while(peek().v===','){
    take();
    if(extremaSet&&args.length===6)fail(peek().pos,'TeX の集合の最小・最大は引数を2〜6個指定してください');
    args.push(expr());
   }
  }
  eat(end);
  // Only visible native-TeX set braces accept 3–6 listed operands.
  // Build the existing binary AST, preserving written evaluation order.
  if(extremaSet&&args.length>2)return args.slice(1).reduce((left,right)=>callAt(name,[left,right],first.pos),args[0]);
  return callAt(name,args,first.pos);
 }
 const wordStop=new Set();
 // A range keyword inside parentheses is just an ordinary identifier.
 function hasEnglishRange(){let level=0;for(let j=1;j<tokens.length;j++){const z=tokens[j];if(['(','[','{'].includes(z.v))level++;else if([')',']','}'].includes(z.v))level--;else if(level===0&&['from','for'].includes(z.v)&&tokens[j+1]?.kind==='id'&&tokens[j+2]?.v==='=')return true}return false}
 function wordExpr(words){
  for(const w of words)wordStop.add(w);
  try{return expr()}finally{for(const w of words)wordStop.delete(w)}
 }
 function english(name,first){
  if(peek().v==='of')take();
  const body=wordExpr(['from','for']);
  if(peek().v!=='from'&&peek().v!=='for')fail(peek().pos,'from k=下限 to 上限 を指定してください');
  take();const k=variable(take());eat('=');const lo=wordExpr(['to']);
  if(peek().v!=='to'&&peek().v!=='..')fail(peek().pos,'上限の前に to または .. が必要です');
  take();const hi=expr();return callAt(name,[body,k,lo,hi],first.pos)
 }
 function expr(min=0){
  const t=peek();if(++depth>80)fail(t.pos,'式の入れ子が深すぎます');let x;
  if(t.v==='-'||t.v==='+'){take();x=expr(25);if(t.v==='-')x=node({type:'neg',x},t.pos)}
  else if(t.v==='('||t.v==='{')x=group();
  else if(t.v==='['){
   const val=group(),hint='角括弧の正部分は [式]_+ または [式]_{+} と書いてください';
   eat('_',hint);
   const braced=peek().v==='{';if(braced)take();
   eat('+',hint);if(braced)eat('}',hint);
   x=callAt('max',[number('0',t.pos),val],t.pos);
  }
  else if(t.kind==='number'){take();x=number(t.v,t.pos)}
  else if(t.v==='floorOpen'||t.v==='ceilOpen'){
   take();const floor=t.v==='floorOpen';x=callAt(floor?'floor':'ceil',[expr()],t.pos);eat(floor?'floorClose':'ceilClose',floor?'床括弧を閉じてください（⌋）':'天井括弧を閉じてください（⌉）')
  }else if(t.v==='|'||t.v==='absOpen'||t.v==='absLeft'||t.v==='absSizedOpen'){
   take();const bare=t.v==='|',sized=t.v==='absSizedOpen';
   const end=bare?'|':sized?'absSizedClose':t.v==='absOpen'?'absClose':'absRight';
   if(bare&&inBareAbs)fail(t.pos,'縦線の絶対値を入れ子にする場合は内側を abs(式) で指定してください');
   if(bare)inBareAbs=true;
   const val=expr();
   if(bare)inBareAbs=false;
   const hint='絶対値の閉じ記号 '+(bare?'|':sized?t.size+'r|':t.v==='absOpen'?'\\rvert':'\\right|')+' が必要です';
   if(sized&&peek().v===end&&peek().size!==t.size)fail(peek().pos,hint);
   const right=eat(end,hint);
   if(bare)bareBarEnds.add(right);
   x=callAt('abs',[val],t.pos);
  }else if(t.kind==='sym'&&(t.v==='frac2'||t.v==='binom2')){
   take();const a=requiredGroup('第1引数'),b=requiredGroup('第2引数');
   x=t.v==='frac2'?node({type:'bin',op:'/',left:a,right:b},t.pos):callAt('binomial',[a,b],t.pos);
  }else if(t.kind==='texFunction'||t.kind==='texExtremum'){
   take();const open=peek().v,extremum=t.kind==='texExtremum';
   if(open!=='('&&open!=='['&&!(extremum&&(open==='\\{'||open==='\\left\\{')))
    fail(peek().pos,extremum?'最小・最大の引数を ( )、[ ] または \\{ \\} で囲んでください':'関数の引数を ( ) または [ ] で囲んでください');
   x=application(t.v,t);
  }else if(t.kind==='id'){
   take();const name=functionName(t.v),isAgg=name==='sum'||name==='prod';
   // In TeX \limits only changes where the visual scripts appear. The
   // bounded-aggregate parser below remains the sole authority on bounds.
   if(t.texAggregateEnd!==undefined&&peek().v==='\\limits'){
    const mode=take(),end=mode.pos+mode.v.length,next=peek();
    const skipped=s.slice(end,next.pos).search(/\S/u);
    if(skipped>=0)fail(end+skipped,limitsHint);
    if(next.v!=='_')fail(next.pos,limitsHint);
   }
   if(isAgg&&peek().v==='_')x=bounded(name,t);
   else if(isAgg&&t===tokens[0]&&hasEnglishRange())x=english(name,t);
   else if(t.v==='a'&&peek().v==='[')x=application('array',t);
   else if((peek().v==='('||peek().v==='[')&&(known.has(name)||peek().v==='['||t.v.length>1))x=application(name,t);
   // A native TeX aggregate cannot stand for an input coordinate. In
   // particular, malformed _k or _0 must not become implicit products.
   else if(t.texAggregateEnd!==undefined)fail(peek().pos,'TeX の和・積の添字は _{k=下限} または _{下限 ≤ k ≤ 上限} で指定してください');
   else x=variable(t);
  }else fail(t.pos,'数・変数・関数または括弧で囲んだ式が必要です');
  while(true){
   const z=peek();if(z.v==='!'){
    take();const twice=peek().v==='!'&&peek().pos===z.pos+1;if(twice)take();x=callAt(twice?'doublefactorial':'factorial',[x],z.pos);continue;
   }
   if(z.kind==='sup'){take();x=node({type:'bin',op:'^',left:x,right:number(z.v,z.pos)},z.pos);continue}
   const prec={'+':10,'-':10,'*':20,'/':20,'//':20,'%':20,'^':30};let p,op=z.v,implicit=false;
   if(Object.hasOwn(prec,op))p=prec[op];
   else if(starts(z)&&!wordStop.has(z.v)&&!isForClause()){
    if(bareBarEnds.has(tokens[i-1]))fail(z.pos,'縦線の絶対値と隣の式の間に * を指定してください');
    if(z.kind==='number'&&tokens[i-1].kind==='number')fail(z.pos,'数の間には演算子が必要です');
    op='*';p=20;implicit=true;
   }else break;
   if(p<min)break;if(!implicit)take();
   const y=expr(p+(op==='^'?0:1));
   // Lower directly to the existing exact floor and Euclidean-mod ASTs.
   // '%' deliberately requires integer operands and a strictly positive modulus.
   if(op==='//')x=callAt('floor',[node({type:'bin',op:'/',left:x,right:y},z.pos)],z.pos);
   else if(op==='%')x=callAt('mod',[x,y],z.pos);
   else x=node({type:'bin',op,left:x,right:y},z.pos);
  }
  depth--;return x;
 }
 const ast=expr();if(peek().kind!=='end')fail(peek().pos,'余分な「'+peek().v+'」があります');
 let checked=0;
 const validated=(a,scope,d=0)=>{
  const pos=places.get(a)??0;
  if(d>160||++checked>6000)fail(pos,'式が長すぎます。部分式を分けてください');
  if(a.type==='var'){if(scope&&!scope.has(a.name))fail(pos,'未定義の変数: '+a.name+'（計算対象と固定パラメータを確認してください）')}
  else if(a.type==='neg')validated(a.x,scope,d+1);
  else if(a.type==='bin'){validated(a.left,scope,d+1);validated(a.right,scope,d+1)}
  else if(a.type==='call'){
   if(a.name==='sum'||a.name==='prod'){
    if(a.args.length!==4||a.args[1].type!=='var')fail(pos,a.name+'(式, k, 下限, 上限) の形式で入力してください');
    const [body,k,lo,hi]=a.args;validated(lo,scope,d+1);validated(hi,scope,d+1);
    validated(body,scope?new Set([...scope,k.name]):null,d+1)
   }else{
    if(!known.has(a.name))fail(pos,'未対応の関数: '+a.name);
    if(a.name==='compositions'){
     if(a.args.length<2||a.args.length>25)fail(pos,'compositions(n, s1, ...) には合計と1〜24種類の部分サイズが必要です');
    }else{
     const n=a.name===strideLastName||Object.hasOwn(residueFns,a.name)||a.name==='raney'||a.name==='digit_count'?3:Object.hasOwn(strideClipFns,a.name)?5:a.name==='bounded_walk'?4:two.has(a.name)?2:1;if(a.args.length!==n)fail(pos,a.name+' の引数は '+n+' 個です');
    }
    for(const arg of a.args)validated(arg,scope,d+1);
   }
  }
 };
 const scope=variables===null?null:new Set(variables);
 validated(ast,scope);
 if(!hasStrides)return ast;
 // Resolve original variable names against their lexical binders before
 // lowering. A fresh ordinal and fresh nested binders avoid capturing any
 // variable used by the original start expression. Bounds have the old
 // scope even if an inner clause reuses an outer variable name.
 const used=new Set(tokens.map(t=>t.v));let serial=0;
 function lower(a,bindings=new Map(),inStride=false){
  const pos=places.get(a)??0,E=x=>lower(x,bindings,inStride);
  if(a.type==='var')return bindings.get(a.name)??a;
  if(a.type==='neg')return node({...a,x:E(a.x)},pos);
  if(a.type==='bin')return node({...a,left:E(a.left),right:E(a.right)},pos);
  if(a.type!=='call')return a;
  if(a.name!=='sum'&&a.name!=='prod')return node({...a,args:a.args.map(E)},pos); // keep implicit range rounding metadata
  const [body,v,lo,hi]=a.args,start=E(lo),stop=E(hi),stride=strides.get(a);
  let index=v,first=start,last=stop,replacement=v;
  if(stride||inStride){
   let name;do{name='_sigma_range_'+serial++;}while(used.has(name));used.add(name);
   index=node({type:'var',name},places.get(v)??pos);replacement=index;
  }
  if(stride){
   let base,n;
   if(stride.residue){
    const {modulus,residue}=stride.residue;
    first=callAt('_sigma_residue_first',[start,modulus,residue],pos);
    last=callAt('_sigma_residue_last',[stop,modulus,residue],pos);
    base=residue;n=modulus;
   }else{
    base=start;n=node({type:'num',value:q(stride.step)},pos);
    if(stride.filter){
     const args=[start,stop,n,...stride.filter.map(E)];
     first=callAt('_sigma_stride_clip_first',args,pos);last=callAt('_sigma_stride_clip_last',args,pos);
    }else{first=number('0',pos);last=callAt(strideLastName,[start,stop,n],pos);}
   }
   const off=node({type:'bin',op:'*',left:n,right:index},pos);
   replacement=node({type:'bin',op:'+',left:base,right:off},pos);
  }
  return callAt(a.name,[lower(body,new Map(bindings).set(v.name,replacement),inStride||Boolean(stride)),index,first,last],pos);
 }
 const normalized=lower(ast);
 checked=0;validated(normalized,scope);
 return normalized;
}
// At this Query boundary fixed rational parameters have already been bound.
 // Remaining coordinates, and finite-sum/product indices, are integers.
 // Remove only the implicit rounding we introduced for a range inequality;
 // ordinary user-written floor/ceil expressions are *never* rewritten here.
function specializeIntegerRanges(ast){
 function integral(x){
  if(x.type==='num')return x.value.b===1n;
  if(x.type==='var')return true;
  if(x.type==='neg')return integral(x.x);
  if(x.type==='bin')return (['+','-','*'].includes(x.op)&&integral(x.left)&&integral(x.right))||
   x.op==='^'&&integral(x.left)&&x.right.type==='num'&&x.right.value.b===1n&&x.right.value.a>=0n;
  if(x.type==='call')return ['ceil','floor'].includes(x.name)||
   ['min','max','abs'].includes(x.name)&&x.args.every(integral);
  return false;
 }
 function visit(a){
  if(a.type==='call'){
   const args=a.args.map(visit),x=args[0];
   if(a.rangeRound){if(x.type==='num')return {type:'num',value:fn(a.name,[x.value])};if(integral(x))return x;}
   return args.every((v,j)=>v===a.args[j])?a:{...a,args};
  }
  if(a.type==='neg'){const x=visit(a.x);return x===a.x?a:{...a,x};}
  if(a.type!=='bin')return a;
  const left=visit(a.left),right=visit(a.right),n=a.rangeNudge;
  if(n){
   if(left.type==='num')return {type:'num',value:left.value.add(n)};
   if(left.type==='bin'&&['+','-'].includes(left.op)&&left.right.type==='num'&&left.right.value.eq(left.op==='+'?-n:n))return left.left;
   if(left.type==='bin'&&left.op==='+'&&left.left.type==='num'&&left.left.value.eq(-n))return left.right;
  }
  return left===a.left&&right===a.right?a:{...a,left,right};
 }
 return visit(ast);
}
function freeVariables(ast){const names=new Set();function visit(a,bound){if(a.type==='var'){if(!bound.has(a.name))names.add(a.name);}else if(a.type==='neg')visit(a.x,bound);else if(a.type==='bin'){visit(a.left,bound);visit(a.right,bound);}else if(a.type==='call'){if(a.name==='sum'||a.name==='prod'){if(a.args.length!==4||a.args[1].type!=='var')throw Error('和・積は4引数で添字変数を指定してください');visit(a.args[2],bound);visit(a.args[3],bound);visit(a.args[0],new Set([...bound,a.args[1].name]));}else for(const x of a.args)visit(x,bound);}}visit(ast,new Set());return [...names].sort((a,b)=>{const rank=x=>x==='n'?0:x==='m'?1:2;return rank(a)-rank(b)||a.localeCompare(b);});}
function evaluate(ast,n,budget={steps:0},env={n:q(n)}){if(++budget.steps>600000)throw Error('計算量の上限に達しました。項数または式を小さくしてください');let E=x=>evaluate(x,n,budget,env);
 if(ast.name==='sum'||ast.type==='bin'&&ast.op==='*'&&(ast.left.name==='sum'||ast.right.name==='sum')){
  const F=fixedPointsModule(),match=F?.sigmaArgs(ast);
  if(match){const v=match.map(E);if(v.every(x=>x.b===1n&&x.a>=0n&&x.a<=F.LIMIT))return F.evalArgs(v,budget);}
 }
 if(ast.type==='num')return ast.value;if(ast.type==='var'){if(env[ast.name]===undefined)throw Error('変数 '+ast.name+' の値が必要です');return env[ast.name];}if(ast.type==='neg')return E(ast.x).neg();if(ast.type==='bin'){let a=E(ast.left),b=E(ast.right);return ast.op==='+'?a.add(b):ast.op==='-'?a.sub(b):ast.op==='*'?a.mul(b):ast.op==='/'?a.div(b):pow(a,b)}
 if(ast.name==='sum'){const A=eulerianModule(),desc=A?.sumArgs(ast);if(desc){const v=desc.map(E);if(v.every(x=>x.b===1n&&x.a>=0n&&x.a<=A.LIMIT))return A.exact(v,budget);}const R=raneyModule(),forest=R?.convolution(ast);if(forest)return R.evalArgs(forest.map(E),budget);const T=trinomialModule(),tn=T?.match(ast);if(tn)return T.exact(E(tn),budget);const W=squareModule(),weights=W?.match(ast);if(weights)return W.exact(E(ast.args[3]),...weights,budget);const F=franelModule();if(F?.isFullRow(ast))return F.exact(E(ast.args[3]),budget,true);}
 if(ast.name==='sum'||ast.name==='prod'){let [body,v,lo,hi]=ast.args,l=integer(E(lo),-512,512),h=integer(E(hi),-512,512);if(h-l>512)throw Error('和・積は 513 項までです');let r=q(ast.name==='sum'?0:1);for(let i=l;i<=h;i++){let x=evaluate(body,n,budget,{...env,[v.name]:q(i)});r=ast.name==='sum'?r.add(x):r.mul(x)}return r}return budget.functions&&budget.functions[ast.name]?budget.functions[ast.name](...ast.args.map(E)):fn(ast.name,ast.args.map(E),budget);
}
// Canonical text preserves grouping when parsed again: a signed/fractional
// literal or unary minus must remain one operand, e.g. (-3)^2 and n/(1/2),
// not -3^2 or n/1/2.
function format(a){
 if(a.type==='num'){const v=a.value.toString();return a.value.a<0n||a.value.b!==1n?'('+v+')':v;}
 if(a.type==='var')return a.name;
 if(a.type==='neg')return '(-'+format(a.x)+')';
 if(a.type==='bin')return '('+format(a.left)+a.op+format(a.right)+')';
 return a.name+'('+a.args.map(format).join(',')+')';
}
const num=x=>({type:'num',value:q(x)}),call=(name,...args)=>({type:'call',name,args}),v=name=>({type:'var',name}),bin=(op,left,right)=>({type:'bin',op,left,right});
function simplify(a,steps=[],allowIdentities=true){let old=format(a);if(a.type==='neg'){a={...a,x:simplify(a.x,steps,allowIdentities)};if(a.x.type==='num')a=num(a.x.value.neg())}
 if(a.type==='bin'){a={...a,left:simplify(a.left,steps,allowIdentities),right:simplify(a.right,steps,allowIdentities)};let l=a.left,r=a.right;if(l.type==='num'&&r.type==='num')a=num(evaluate(a,0));else if((a.op==='+'||a.op==='-')&&r.type==='num'&&r.value.zero())a=l;else if(a.op==='*'&&r.type==='num'&&r.value.eq(1))a=l;else if(a.op==='*'&&l.type==='num'&&l.value.eq(1))a=r;else if(a.op==='/'&&r.type==='num'&&r.value.eq(1))a=l}
 if(a.type==='call'){a={...a,args:a.args.map((x,i)=>simplify(x,steps,allowIdentities&&!(i===0&&(a.name==='sum'||a.name==='prod')&&a.args[1].name==='n')))};if(a.name==='sum'||a.name==='prod'){let [body,k,lo,hi]=a.args,N=v('n');let bounds=allowIdentities&&k.name!=='n'&&lo.type==='num'&&hi.type==='var'&&hi.name==='n';if(bounds&&lo.value.eq(0)&&a.name==='sum'&&body.type==='call'&&body.args.length===2&&format(body.args[0])==='n'&&format(body.args[1])===format(k)){if(body.name==='binomial')a=bin('^',num(2),N);if(body.name==='stirling2')a=call('bell',N);if(body.name==='stirling1')a=call('factorial',N)}
 if(bounds&&lo.value.eq(0)&&a.name==='sum'&&body.type==='bin'&&body.op==='^'&&format(body.right)==='2'&&body.left.type==='call'&&body.left.name==='binomial'&&format(body.left.args[0])==='n'&&format(body.left.args[1])===format(k))a=call('binomial',bin('*',num(2),N),N);
 if(bounds&&a.name==='sum'&&franelModule()?.isFullRow(a))a=call('franel',N);
 if(bounds&&a.name==='sum'){const forest=raneyModule()?.convolution(a);if(forest)a=call('raney',...forest);}
 if(bounds&&lo.value.eq(1)&&format(body)===format(k)&&a.name==='prod')a=call('factorial',N);
 if(bounds&&lo.value.eq(1)&&format(body)===format(k)&&a.name==='sum')a=bin('/',bin('*',N,bin('+',N,num(1))),num(2));
 }}if(format(a)!==old)steps.push(old+' → '+format(a));return a;
}
// Exact rational nullspace. At least eight equations beyond the parameter count.
function nullVector(rows,cols){let a=rows.map(r=>r.map(q)),piv=[],row=0;for(let c=0;c<cols&&row<a.length;c++){let k=a.findIndex((r,i)=>i>=row&&!r[c].zero());if(k<0)continue;[a[row],a[k]]=[a[k],a[row]];let d=a[row][c];for(let j=c;j<cols;j++)a[row][j]=a[row][j].div(d);for(let i=0;i<a.length;i++)if(i!==row&&!a[i][c].zero()){let f=a[i][c];for(let j=c;j<cols;j++)a[i][j]=a[i][j].sub(f.mul(a[row][j]))}piv.push(c);row++}if(piv.length!==cols-1)return null;let free=Array.from({length:cols},(_,i)=>i).find(i=>!piv.includes(i)),x=Array.from({length:cols},zero);x[free]=one();for(let i=piv.length-1;i>=0;i--)x[piv[i]]=a[i][free].neg();let den=1n;for(let y of x)den=den/gcd(den,y.b)*y.b;let z=x.map(y=>y.a*(den/y.b)),g=z.reduce(gcd,0n);z=z.map(y=>y/g);if(z[z.length-1]<0n)z=z.map(y=>-y);return z.map(q)}
function polyEval(p,n){return p.reduceRight((s,c)=>s.mul(n).add(c),zero())}
function guess(seq,start=0){if(seq.every(x=>x.zero()))return {order:1,degree:0,p:[[q(0)],[q(1)]],train:seq.length-8,holdout:8};let train=seq.length-8;
 for(let cost=2;cost<=12;cost++)for(let d=0;d<=3;d++)for(let r=1;r<=4;r++){let cols=(r+1)*(d+1);if(cols!==cost||train-r<cols+2)continue;let rows=[];for(let i=0;i<train-r;i++){let row=[];for(let j=0;j<=r;j++)for(let k=0;k<=d;k++)row.push(seq[i+j].mul(pow(q(start+i),q(k))));rows.push(row)}let x=nullVector(rows,cols);if(!x)continue;let p=Array.from({length:r+1},(_,j)=>x.slice(j*(d+1),(j+1)*(d+1)));if(p[r].every(c=>c.zero()))continue;let good=true;for(let i=train-r;i<seq.length-r;i++){let s=zero();for(let j=0;j<=r;j++)s=s.add(polyEval(p[j],start+i).mul(seq[i+j]));if(!s.zero()){good=false;break}}if(good)return {order:r,degree:d,p,train,holdout:8}}return null;
}
function polyText(p,variable='n'){let s='';p.forEach((c,k)=>{if(c.zero())return;let positive=c.a>0n,magnitude=c.a<0n?c.neg():c,term=(k&&magnitude.eq(1)?'':magnitude.toString())+(k?variable+(k>1?['','','²','³'][k]||'^'+k:''):'');s+=(s?(positive?' + ':' − '):(positive?'':'−'))+term});return s||'0'}
function recurrenceText(g){return g.p.map((p,j)=>'['+polyText(p)+'] a(n'+(j?'+'+j:'')+')').join(' + ')+' = 0'}
// The old 128-coefficient search used 120 to fit and eight to check.
// Keep that fit budget, but never accept a relation that conflicts with
// later coefficients already evaluated from the expression.
const algebraicFitCap=120,algebraicSizeLimit=1n<<4096n;
function extendedAlgebraicCheck(seq,polynomials,train){
 if(seq.length>768)return {status:'budget'};
 const deadline=Date.now()+2000;
 const fits=x=>x>-algebraicSizeLimit&&x<algebraicSizeLimit;
 let D=1n;
 for(const x of seq){
  D=D/gcd(D,x.b)*x.b;
  if(!fits(D))return {status:'budget'};
 }
 const a=seq.map(x=>x.a*(D/x.b));
 if(a.some(x=>!fits(x))||polynomials.some(p=>p.some(x=>x.b!==1n||!fits(x.a))))return {status:'budget'};
// F(x,G)=P0+P1 G+P2 G²; replace G by A/D and clear D² exactly.
// At most 768²/4 pair products, each on integers of at most 4096 bits.
 const [p0,p1,p2]=polynomials.map(p=>p.map(x=>x.a));
 const degree=p2.length-1,squared=[];
 for(let n=train-degree;n<seq.length;n++){
  if(n%16===0&&Date.now()>deadline)return {status:'budget'};
  let v=0n;
  for(let i=0;i*2<n;i++)if(a[i]&&a[n-i])v+=a[i]*a[n-i];
  v*=2n;
  if(n%2===0)v+=a[n/2]*a[n/2];
  squared[n]=v;
  if(n<train)continue;
  let residual=(p0[n]??0n)*D*D;
  for(let j=0;j<=degree;j++)residual+=D*p1[j]*a[n-j]+p2[j]*squared[n-j];
  if(residual!==0n)return {status:'mismatch',n};
 }
 return {status:Date.now()>deadline?'budget':'matched'};
}
function algebraicGF(seq,report={}){
 const length=seq.length,train=Math.min(algebraicFitCap,length-8),squared=[];
 function square(n){
  if(squared[n]!==undefined)return squared[n];
  let s=zero();for(let k=0;k<=n;k++)s=s.add(seq[k].mul(seq[n-k]));
  return squared[n]=s;
 }
 const row=(n,dx)=>Array.from({length:3*(dx+1)},(_,k)=>{
  const d=n-k%(dx+1);
  return d<0?zero():k<dx+1?q(d===0?1:0):k<2*(dx+1)?seq[d]:square(d);
 });
 let c=null,dx;
 for(dx=1;dx<=2;dx++){
  const cols=3*(dx+1);
  if(train<cols+4)continue;
  const fit=nullVector(Array.from({length:train},(_,n)=>row(n,dx)),cols);
  if(fit&&fit.slice(2*(dx+1)).some(x=>!x.zero())){c=fit;break;}
 }
 if(!c)return null;
// Freeze both degree and coefficients before reading any reserved value.
 const polynomials=Array.from({length:3},(_,j)=>c.slice(j*(dx+1),(j+1)*(dx+1)));
 let check={status:'matched'};
 if(length>128)check=extendedAlgebraicCheck(seq,polynomials,train);
 else for(let n=train;n<length;n++){
  if(!row(n,dx).reduce((s,x,i)=>s.add(x.mul(c[i])),zero()).zero()){
   check={status:'mismatch',n};break;
  }
 }
 const validation={train,holdout:length-train};
 Object.assign(report,validation,check);
 if(check.status!=='matched')return null;
 const formula=[];
 for(let j=0;j<3;j++){
  const p=polynomials[j];if(p.every(x=>x.zero()))continue;
  formula.push('('+polyText(p,'x')+')'+(j?' G(x)'+(j===2?'²':''):''));
 }
 return {kind:'代数的な通常母関数（推測）',formula:formula.join(' + ')+' = 0',proven:false,algebraic:true,coefficients:polynomials,validation};
}
function generating(ast,g,seq){const f=ast?.name==='raney'?raneyModule()?.series(ast):null;if(f)return {kind:'通常母関数',formula:'T(x)^'+f.r+'、T(x)=1+x T(x)^'+f.p,proven:true};const O=compositionModule(),parts=O?.partSet(ast);if(parts)return {kind:'通常母関数',formula:'1 / ('+polyText(O.denominator(parts),'x')+')',proven:true};const T=trinomialModule();if(T?.match(ast))return {kind:'通常母関数',formula:T.formula,proven:true};const w=squareModule()?.match(ast);if(w){const [a,b]=w;return {kind:'通常母関数',formula:'1 / √('+polyText([q(1),q(-2n*(a+b)),q((a-b)**2n)],'x')+')',proven:true};}let s=format(ast),known={ 'bell(n)':['指数型母関数','exp(exp(x) − 1)'],'factorial(n)':['指数型母関数','1 / (1 − x)'],'fibonacci(n)':['通常母関数','x / (1 − x − x²)'],'lucas(n)':['通常母関数','(2 − x) / (1 − x − x²)'],'catalan(n)':['通常母関数','(1 − √(1 − 4x)) / (2x)'],'partition(n)':['通常母関数','∏ⱼ≥₁ (1 − xʲ)⁻¹'],'bernoulli(n)':['指数型母関数','x / (exp(x) − 1)'],'euler(n)':['指数型母関数','1 / cosh(x)'],'harmonic(n)':['通常母関数','−log(1 − x) / (1 − x)'],'derangement(n)':['指数型母関数','exp(−x) / (1 − x)']};if(known[s])return {kind:known[s][0],formula:known[s][1],proven:true};if(g&&g.degree===0){let den=g.p.map(p=>p[0]).reverse(),numer=[];for(let i=0;i<g.order;i++){let x=zero();for(let j=0;j<=i;j++)x=x.add(den[j].mul(seq[i-j]));numer.push(x)}return {kind:'通常母関数（推測）',formula:'('+polyText(numer,'x')+') / ('+polyText(den,'x')+')',proven:false}}return null}
// A bound AST supplied internally by the query entry point has already passed
// both input and normalized-tree validation. Only raw text needs parsing here.
function analyze(source,{count=40,start=0,skipGuess=false}={},boundAst=null){if(!Number.isInteger(count)||count<24||count>768)throw Error('項数は 24〜768 の整数です');if(!Number.isInteger(start)||start<0||start>128)throw Error('開始 n は 0〜128 の整数です');let ast=boundAst??parse(source),steps=[],simple=simplify(ast,steps),seq=[];let budget={steps:0};for(let n=start;n<start+count;n++){try{seq.push(evaluate(ast,n,budget))}catch(e){throw Error('n = '+n+': '+e.message)}}let g=skipGuess?null:guess(seq,start),gf=start===0?generating(simple,g,seq):null;if(start===0){let extra={'binomial((2*n),n)':'1 / √(1 − 4x)','(2^n)':'1 / (1 − 2x)'};if(extra[format(simple)])gf={kind:'通常母関数',formula:extra[format(simple)],proven:true}}if(start===0&&!gf&&!skipGuess)gf=algebraicGF(seq);return {source,ast,simple,steps,seq,g,gf,start,count}}
root.SigmaEngine={Q,q,strideLast,strideLastName,factorialWeightPrefixName,strideClip,strideClipFns,clipFns,residueFns,residueCap,residueOrdinal,freeVariables,parse,specializeIntegerRanges,evaluate,format,fn,CATALOG,analyze,recurrenceText,polyText,polyEval,simplify,nullVector,algebraicGF};if(typeof module!=='undefined')module.exports=root.SigmaEngine;
})(typeof globalThis!=='undefined'?globalThis:this);

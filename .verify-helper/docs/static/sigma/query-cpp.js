(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine.js'):null),O=root.SigmaOptimize||(typeof require!=='undefined'?require('./optimize.js'):null),F=root.SigmaFastCPP||(typeof require!=='undefined'?require('./fast-cpp.js'):null);
const lit=x=>String(O.residue(x));
// Runtime selection is deterministic and bounded; thresholds estimate cost, not wall time.
function resolvePlan(result,id){
 const choices=result.choices||[],first=choices[0],has=x=>choices.some(p=>p.id===x);
 if(id==='auto'){const pw=choices.find(p=>p.id==='piecewise-affine-polynomial');if(pw)return pw;}
 if(id==='auto'){const periodic=choices.find(p=>p.id==='periodic-polynomial-sum');if(periodic)return periodic;}
 if((id==='auto'||id==='auto-stirling2')&&has('stirling-fps')&&has('row-dp'))return {
  id:'auto-stirling2',name:'第二種 Stirling 数 → DP と行ごとの畳み込みを併用',
  cost:'整列 O(Q log Q)。先頭の DP は O(UV)、残りの畳み込みは O(Σ (Kᵣ+1)(log(Kᵣ+2)+log(r+2)))。U,V は DP 部分の最大行・列、Kᵣ は残りの行 r の最大列。追加メモリ O(Q+最大列)。',
  condition:'0 ≤ n,k ≤ 10¹²。自明な値を除き、列 k は 2²¹ 未満。DP は 3×10⁷ セル以内。全行とも畳み込みの場合も含め、見積もりが最小の位置で分ける。',
  derivation:'n の小さい行をまとめる場合は、1つの DP 列を順に更新する。残りは、各行で包除原理の係数を畳み込み、必要な列を取り出す。答えは入力順に返す。'};
 if((id==='auto'||id==='auto-distinct')&&has('distinct-fenwick'))return {
  id:'auto-distinct',name:'入力別に選択：区間内の整列 / オフライン Fenwick 木',array:true,
  cost:'幅 w の短い区間だけなら O(L+Q+Σ w log(w+1))、それ以外は O((L+Q) log(L+Q))。メモリ O(L+Q)。',
  condition:'静的配列、0 ≤ n ≤ m < L。区間幅の合計が max(64, L/2) 以下なら区間ごとに直接数える。'};
 return !id||id==='auto'?first:choices.find(p=>p.id===id);
}
function supportsGrid(plan){
 const blocked=x=>x.grid===false||x.parts?.some(k=>blocked(k.choice));
 return !!plan&&!plan.array&&!blocked(plan)&&!['prefix','product-prefix','floor-sum'].includes(plan.id);
}
// Interpolate an exact rational polynomial for P(t)=sum_{k=1}^t w(k)
// by forward differences at 0,1,...,d+1; embed only its modular Horner coefficients.
function quotientMomentPrefix(w){
 const q=E.q, d=w.length, values=[q(0)];
 for(let x=1;x<=d;++x)values.push(values[x-1].add(w.reduceRight((r,c)=>r.mul(x).add(c),q(0))));
 const out=Array.from({length:d+1},()=>q(0));let basis=[q(1)];
 for(let k=0;k<=d;++k){
  for(let j=0;j<basis.length;++j)out[j]=out[j].add(basis[j].mul(values[0]));
  for(let j=0;j<d-k;++j)values[j]=values[j+1].sub(values[j]);
  if(k===d)break;
  const next=Array.from({length:k+2},()=>q(0));
  for(let j=0;j<basis.length;++j){next[j]=next[j].sub(basis[j].mul(k).div(k+1));next[j+1]=next[j+1].add(basis[j].div(k+1));}
  basis=next;
 }
 return out;
}
function quotientMomentHorner(w){
 const coefficients=w.map(lit);while(coefficients.length>1&&coefficients[coefficients.length-1]==='0')coefficients.pop();
 let out='mint('+coefficients.pop()+')';
 while(coefficients.length){const c=coefficients.pop();out='('+out+'*x'+(c==='0'?'':'+mint('+c+')')+')';}
 return out;
}
function generate(result,id,target='queries'){const p=resolvePlan(result,id);if(!p)throw Error('この式に対するクエリ高速化は未検出です。対応例・適用条件を確認してください。');let defs='',body='',seqSerial=0;
 const names=result.variables||['n','m'],legacy=names.length===2&&names.includes('n')&&names.includes('m'),fields=names.map((x,i)=>legacy?x:'coordinate_'+i),mapping=Object.fromEntries(names.map((x,i)=>[x,fields[i]]));let aliases={...mapping};const field=x=>{if(!aliases[x])throw Error('未束縛の変数: '+x);return aliases[x]},bindings=fields.map(f=>'auto '+f+'=q.'+f+';').join('');
 function embed(ast,choice,variables){let code=generate({source:E.format(ast),ast,choices:[choice],variables,params:result.params},choice.id).split('#ifndef SIGMA_NO_MAIN')[0].replace(/^#include .*$/gm,'');let name='subquery_'+seqSerial++;defs+='\nnamespace '+name+' {\n'+code+'\n}\n';return {name,fields:variables.length===2&&variables[0]==='n'&&variables[1]==='m'?variables:variables.map((_,i)=>'coordinate_'+i)};}

 const useNTT=['stirling-fps','auto-stirling2'].includes(p.id),library=F.library(p.id==='mahonian-inversions'?['exp']:p.id==='eulerian-coefficients'?['ntt']:useNTT?['ntt','factorials']:['mod']);
 function seq(plan){const name='sequence_'+seqSerial++;const code=F.generate({source:'required sequence',fast:{...plan,start:0,method:'Sequence precomputation',nthComplexity:'see caller',prefixComplexity:'see caller'}},'prefix').split('#ifndef SIGMA_NO_MAIN')[0].replace(/^#include .*$/gm,'');defs+='\nnamespace '+name+' {\n'+code+'\n}\n';return N=>'[&](){auto tmp='+name+'::coefficients('+N+'); Poly out;out.reserve(tmp.size());for(auto x:tmp)out.push_back(mint(x.v));return out;}()';}
 function integer(a){if(a.type==='num'&&a.value.b===1n){if(a.value.a < -1000000000000n||a.value.a>1000000000000n)throw Error('整数引数の定数は絶対値10^12以下です');return '(__int128('+a.value.a+'))';}if(a.type==='var')return '(__int128('+field(a.name)+'))';if(a.type==='neg')return '(-'+integer(a.x)+')';if(a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2)return 'std::'+a.name+'('+a.args.map(integer).join(',')+')';if(a.type==='bin'&&['+','-','*'].includes(a.op))return '(__int128(checked_signed('+integer(a.left)+a.op+integer(a.right)+')))';throw Error('整数の添字に変換できません: '+E.format(a));}
 function expr(a){if(a.type==='num')return 'mint('+lit(a.value)+')';if(a.type==='var')return 'mint('+field(a.name)+')';if(a.type==='neg')return '(-'+expr(a.x)+')';if(a.type==='bin'){if(a.op==='^')return '('+expr(a.left)+').pow(checked_nonnegative('+integer(a.right)+'))';return '('+expr(a.left)+a.op+expr(a.right)+')'}let args=a.args.map(integer),small=args.map(x=>'checked_signed('+x+')');switch(a.name){case 'factorial':return 'comb.factorial('+small[0]+')';case 'binomial':return 'comb.choose('+small.join(',')+')';case 'rising':return 'comb.rising('+small.join(',')+')';case 'falling':return 'comb.falling('+small.join(',')+')';case 'gcd':return 'mint(std::gcd('+small.join(',')+'))';case 'lcm':return 'lcm_mod('+small.join(',')+')';case 'mod':return 'sigma_euclidean_mod('+small.join(',')+')';case 'min':case 'max':return 'mint(std::'+a.name+'('+small.join(',')+'))';case 'abs':return 'mint(llabs('+small[0]+'))';default:throw Error('セルの高速評価は未対応です: '+a.name)}}
 if(p.id==='triangular-geometric'){
  const Tri=root.SigmaTriGeometric||(typeof require!=='undefined'?require('./sigma-tri-geometric.js'):null);
  const generated=Tri.cpp(p,{field,lit});defs+=generated.defs;body=generated.body;
 }
 if(['affine-floor-moments','clipped-half-plane-lattice','rational-strip-lattice','clipped-affine-residue-sum','affine-radix-digit-sum'].includes(p.id)){
  const FM=root.SigmaFloorMoments||(typeof require!=='undefined'?require('./sigma-floor-moments.js'):null);
  const backend=p.id==='clipped-half-plane-lattice'?FM.clippedHalfPlane:p.id==='rational-strip-lattice'?FM.rationalStrip:p.id==='clipped-affine-residue-sum'?FM.clippedResidue:p.id==='affine-radix-digit-sum'?FM.radixDigits:FM;
  const generated=backend.cpp(p,{field,lit,bindings});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='rectangle-difference-kernel'||p.id==='independent-interval-selector-sum'){
  const RD=root.SigmaRectangleDifferences||(typeof require!=='undefined'?require('./sigma-rectangle-differences.js'):null);
  const generated=(p.id==='rectangle-difference-kernel'?RD:RD.latticeSelector).cpp(p,{field,integer,bindings,lit});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='periodic-finite-product'){
  const PP=root.SigmaPeriodicProduct||(typeof require!=='undefined'?require('./sigma-periodic-product.js'):null);
  const generated=PP.cpp(p,{field,integer,bindings,lit});defs+=generated.defs;body=generated.body;
 }
 if(['power-polynomial-product','telescoping-rational-product','reciprocal-affine-progression-sum','affine-input-power-sum'].includes(p.id)){
  const POWP=root.SigmaPowerProduct||(typeof require!=='undefined'?require('./sigma-power-product.js'):null);
  const backend=p.id==='power-polynomial-product'?POWP:p.id==='telescoping-rational-product'?POWP.telescoping:p.id==='reciprocal-affine-progression-sum'?POWP.reciprocal:POWP.affinePowerSum;
  const generated=backend.cpp(p,{field,integer,bindings,lit});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='nested-affine-clip'||p.id==='heterogeneous-box-total'){
  const N=root.SigmaNested||(typeof require!=='undefined'?require('./sigma-nested.js'):null);
  const generated=(p.id==='nested-affine-clip'?N:N.boxTotal).cpp(p,{field,lit,bindings});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='piecewise-affine-polynomial'||p.id==='correlated-two-coordinate-selector'){
  const PW=root.SigmaPiecewise||(typeof require!=='undefined'?require('./sigma-piecewise.js'):null);
  const generated=(p.id==='piecewise-affine-polynomial'?PW:PW.correlatedSelector).cpp(p,{field,integer,lit,bindings});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='periodic-polynomial-sum'){
  const Periodic=root.SigmaPeriodic||(typeof require!=='undefined'?require('./sigma-periodic.js'):null);
  const generated=Periodic.cpp(p,{field,integer,lit,bindings});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='geometric-moments'){
  const G=root.SigmaGeometric||(typeof require!=='undefined'?require('./sigma-geometric.js'):null);
  const generated=G.cpp(p,{field,integer,lit,bindings});defs+=generated.defs;body=generated.body;
 }
 if(['weighted-vandermonde','reversed-top-binomial-convolution','two-population-selection-range'].includes(p.id)){
  const VDM=root.SigmaVandermonde||(typeof require!=='undefined'?require('./sigma-vandermonde.js'):null);
  const backend=p.id==='weighted-vandermonde'?VDM:p.id==='reversed-top-binomial-convolution'?VDM.reverse:VDM.partial;
  const generated=backend.cpp(p,{integer,field,bindings,lit});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='binomial-progression'){
  const BP=root.SigmaBinomialProgression||(typeof require!=='undefined'?require('./sigma-binomial-progression.js'):null);
  const generated=BP.cpp(p,{integer,bindings,lit});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='bounded-composition'||p.id==='bounded-composition-prefix'){
  const BC=root.SigmaBoundedComposition||(typeof require!=='undefined'?require('./sigma-bounded-composition.js'):null);
  const generated=(p.id==='bounded-composition-prefix'?BC.prefix:BC).cpp(p,{integer,field,bindings});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='bounded-walk'||p.id==='weighted-stay-binomial-walk'){
  const BWALK=root.SigmaBoundedWalk||(typeof require!=='undefined'?require('./sigma-bounded-walk.js'):null);
  const generated=(p.id==='bounded-walk'?BWALK:BWALK.stayed).cpp(p,{integer,bindings});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='mahonian-inversions'){
  const MH=root.SigmaMahonian||(typeof require!=='undefined'?require('./sigma-mahonian.js'):null);
  const generated=MH.cpp(p,{integer,bindings});defs+=generated.defs;body=generated.body;
 }
 if(['binomial-weighted-range','marked-subset-chain','narayana-peaks','raney-forests','fixed-point-permutations'].includes(p.id)){
  const BW=root.SigmaBinomialRange||(typeof require!=='undefined'?require('./sigma-binomial-range.js'):null);
  const backend=p.id==='marked-subset-chain'?BW.subsetChain:p.id==='narayana-peaks'?BW.narayana:p.id==='raney-forests'?BW.raney:p.id==='fixed-point-permutations'?BW.fixedPoints:BW;
  const generated=backend.cpp(p,{integer,lit,bindings});defs+=generated.defs;body=generated.body;
 }
 const maxcoord='long long U=0,V=0;for(auto q:qs){U=max(U,q.n);V=max(V,q.m);}';
 if(p.id==='polynomial'){const terms=p.terms.map(t=>'mint('+lit(t.coefficient)+')'+Object.entries(t.powers).map(([x,k])=>'*mint('+field(x)+').pow('+k+')').join(''));body='for(auto q:qs){'+bindings+'answer[q.id]='+ (terms.join('+')||'mint(0)')+';}';}
 if(p.id==='direct')body='Comb comb;for(auto q:qs){'+bindings+'answer[q.id]='+expr(p.expression)+';}';
 if(['prefix','product-prefix','fenwick','segment','sparse','distinct-mo','distinct-fenwick','auto-distinct'].includes(p.id)){
  let arr;if(p.array)arr='Poly values;for(auto x:data)values.push_back(mint(x));';else{let make=seq(p.sequence);arr='long long U=0;for(auto q:qs)U=max(U,q.m);check_prefix(U);Poly values='+make('int(U)')+';';}
  if(['prefix','product-prefix'].includes(p.id)){body=arr+'int L=int(values.size());validate_ranges(qs,L);';if(p.id==='prefix')body+='Poly pref(L+1);for(int i=0;i<L;i++)pref[i+1]=pref[i]+values[i];for(auto q:qs)answer[q.id]=pref[q.m+1]-pref[q.n];';else body+='Poly pref(L+1,1),inv(L+1);vector<int> zeros(L+1);for(int i=0;i<L;i++){zeros[i+1]=zeros[i]+(values[i].v==0);pref[i+1]=pref[i]*(values[i].v?values[i]:mint(1));}inv[L]=pref[L].inv();for(int i=L-1;i>=0;i--)inv[i]=inv[i+1]*(values[i].v?values[i]:mint(1));for(auto q:qs)answer[q.id]=zeros[q.m+1]>zeros[q.n]?mint(0):pref[q.m+1]*inv[q.n];';}
  if(p.id==='fenwick'){defs+=fenwick;body='validate_ranges(qs,int(data.size()));Fenwick tree(data);for(auto q:qs)answer[q.id]=tree.prefix(q.m+1)-tree.prefix(q.n);';}
  if(p.id==='segment'){
   let identity=p.op==='product'?'1':p.op==='min'?'LLONG_MAX':p.op==='max'?'LLONG_MIN':'0',combine=p.op==='sum'?'(mint(a)+mint(b)).v':p.op==='product'?'(mint(a)*mint(b)).v':p.op==='gcd'?'std::gcd(a,b)':'std::'+p.op+'(a,b)',normalize=p.op==='gcd'?'llabs(x)':p.op==='sum'||p.op==='product'?'mint(x).v':'x';
   defs+=`struct SegmentTree {int size=1,length;vector<long long> t;static long long identity(){return ${identity};}static long long op(long long a,long long b){return ${combine};}static long long normalize(long long x){if(x < -1000000000000LL||x>1000000000000LL)throw runtime_error("array value out of range");return ${normalize};}SegmentTree(const vector<long long>& a):length(int(a.size())){while(size<length)size*=2;t.assign(2*size,identity());for(int i=0;i<length;i++)t[size+i]=normalize(a[i]);for(int i=size-1;i;i--)t[i]=op(t[2*i],t[2*i+1]);}void set(int i,long long x){if(i<0||i>=length)throw runtime_error("index out of range");i+=size;t[i]=normalize(x);while(i>>=1)t[i]=op(t[2*i],t[2*i+1]);}long long query(int l,int r)const{if(l<0||r<l||r>length)throw runtime_error("invalid half-open range");long long a=identity(),b=identity();for(l+=size,r+=size;l<r;l>>=1,r>>=1){if(l&1)a=op(a,t[l++]);if(r&1)b=op(t[--r],b);}return op(a,b);}};\n`;
   body='validate_ranges(qs,int(data.size()));SegmentTree tree(data);for(auto q:qs)answer[q.id]=mint(tree.query(q.n,q.m+1));';
  }
  if(p.id==='sparse'){const op=p.op==='gcd'?'std::gcd(a,b)':'std::'+p.op+'(a,b)';body=`validate_ranges(qs,int(data.size()));int L=int(data.size());auto op=[](long long a,long long b){return ${op};};vector<int> lg(L+1);for(int i=2;i<=L;i++)lg[i]=lg[i/2]+1;vector<vector<long long>> st(lg[L]+1,vector<long long>(L));st[0]=data;${p.op==='gcd'?'for(auto& x:st[0])x=llabs(x);':''}for(int k=1;k<=lg[L];k++)for(int i=0;i+(1<<k)<=L;i++)st[k][i]=op(st[k-1][i],st[k-1][i+(1<<(k-1))]);for(auto q:qs){int k=lg[q.m-q.n+1];answer[q.id]=mint(op(st[k][q.n],st[k][q.m-(1<<k)+1]));}`;}
  if(['distinct-mo','distinct-fenwick','auto-distinct'].includes(p.id)){
   body='validate_ranges(qs,int(data.size()));int L=int(data.size());auto sorted=data;sort(sorted.begin(),sorted.end());sorted.erase(unique(sorted.begin(),sorted.end()),sorted.end());vector<int> a(L);for(int i=0;i<L;i++)a[i]=lower_bound(sorted.begin(),sorted.end(),data[i])-sorted.begin();';
   if(p.id==='distinct-mo')body+='int B=max(1,int(L/sqrt(max(1,int(qs.size())))));sort(qs.begin(),qs.end(),[&](Query a,Query b){int x=a.n/B,y=b.n/B;return x!=y?x<y:(x&1?a.m>b.m:a.m<b.m);});vector<int> freq(sorted.size());int l=0,r=-1,count=0;auto add=[&](int i){if(freq[a[i]]++==0)count++;};auto remove=[&](int i){if(--freq[a[i]]==0)count--;};for(auto q:qs){while(l>q.n)add(--l);while(r<q.m)add(++r);while(l<q.n)remove(l++);while(r>q.m)remove(r--);answer[q.id]=count;}';
   else {if(p.id==='auto-distinct'){
    body=body.replace('auto sorted=data;',`long long work=0;for(auto q:qs)work+=q.m-q.n+1;
if(work<=max(64LL,(long long)L/2)){vector<long long> slice;for(auto q:qs){slice.assign(data.begin()+q.n,data.begin()+q.m+1);sort(slice.begin(),slice.end());answer[q.id]=mint(unique(slice.begin(),slice.end())-slice.begin());}return answer;}auto sorted=data;`);
   }defs+=fenwick;body+='sort(qs.begin(),qs.end(),[](Query a,Query b){return a.m<b.m;});Fenwick bit(vector<long long>(L,0));vector<int> last(sorted.size(),-1);int r=-1;for(auto q:qs){while(r<q.m){r++;if(last[a[r]]>=0)bit.add(last[a[r]],-1);bit.add(r,1);last[a[r]]=r;}answer[q.id]=bit.prefix(q.m+1)-bit.prefix(q.n);}';}
  }
 }
 if(p.id==='binomial-mo')body=maxcoord+'check_prefix(U);Comb comb;comb.ensure(U);for(auto& q:qs)q.m=min(q.m,q.n);int B=max(1,int((U+1)/sqrt(max(1,int(qs.size())))));sort(qs.begin(),qs.end(),[&](Query a,Query b){int x=a.n/B,y=b.n/B;return x!=y?x<y:(x&1?a.m>b.m:a.m<b.m);});long long n=0,m=0;mint value=1,half=mint(2).inv();for(auto q:qs){while(n<q.n){value=mint(2)*value-comb.choose(n,m);n++;}while(n>q.n){n--;value=(value+comb.choose(n,m))*half;}while(m<q.m){m++;value+=comb.choose(n,m);}while(m>q.m){value-=comb.choose(n,m);m--;}answer[q.id]=value;}';
 if(p.id==='catalan-convolution-prefix')body=String.raw`
long long U=0;
for(const auto& q:qs){
 if(q.m>q.n)throw runtime_error("Catalan convolution requires 0 <= m <= n");
 U=max(U,q.n);
}
check_prefix(U);
// C_0=1 and C_i/C_(i-1)=(4i-2)/(i+1); all denominators are below MOD.
Poly catalan(U+1,1),inverse(U+3,1);
for(int i=2;i<=U+2;++i)inverse[i]=-mint(MOD/i)*inverse[MOD%i];
for(int i=1;i<=U;++i)catalan[i]=catalan[i-1]*mint(4*i-2)*inverse[i+1];
for(const auto& q:qs){
 long long n=q.n,m=q.m;
 if(!m){answer[q.id]=catalan[n];continue;}
 mint full=catalan[n]*mint(4*n+2)*inverse[n+2];
 if(m==n){answer[q.id]=full;continue;}
 if(m==n-1){answer[q.id]=full-catalan[n];continue;}
 mint border=mint(2*m+1)*mint(n-m+1)*mint(2*m-n+1)*catalan[m]*catalan[n-m];
 const mint half=(MOD+1)/2;
 answer[q.id]=full*half+border*inverse[n+1]*inverse[n+2];
}
`;
 if(p.id==='eulerian-coefficients'){
  const A=root.SigmaEulerianCoefficients||(typeof require!=='undefined'?require('./sigma-eulerian-coefficients.js'):null);
  const generated=A.cpp(p,{integer,bindings});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='row-dp'){
  let formula=p.function==='stirling2'?'prev[j-1]+mint(j)*prev[j]':p.function==='stirling1'?'prev[j-1]+mint(i-1)*prev[j]':p.function==='stirling1s'?'prev[j-1]-mint(i-1)*prev[j]':'mint(j+1)*prev[j]+mint(i-j)*prev[j-1]';
  body=maxcoord+'V=min(U,V);if((__int128(U)+1)*(V+1)>30000000)throw runtime_error("DP work limit exceeded; select NTT for Stirling second kind");sort(qs.begin(),qs.end(),[](Query a,Query b){return a.n<b.n;});Poly prev(V+1);prev[0]=1;long long i=0;for(auto q:qs){while(i<q.n){i++;Poly next(V+1);'+(p.function==='eulerian'?'next[0]=1;':'')+'for(int j=1;j<=min(i,V);j++)next[j]='+formula+';prev=move(next);}answer[q.id]=q.m>V?mint(0):prev[q.m];}';
 }
 if(p.id==='stirling-fps')body='long long V=0;for(auto q:qs)V=max(V,min(q.n,q.m));'+'check_prefix(V);Poly fac,ifac;factorial_tables(int(V),fac,ifac);sort(qs.begin(),qs.end(),[](Query a,Query b){return a.n<b.n;});for(size_t begin=0;begin<qs.size();){size_t end=begin;long long n=qs[begin].n,K=0;while(end<qs.size()&&qs[end].n==n){K=max(K,min(n,qs[end].m));end++;}Poly a(K+1),b(K+1);for(int i=0;i<=K;i++){a[i]=mint(i).pow(n)*ifac[i];b[i]=(i%2?-ifac[i]:ifac[i]);}Poly row=mul(a,b);for(size_t i=begin;i<end;i++)answer[qs[i].id]=qs[i].m>n?mint(0):row[qs[i].m];begin=end;}';
 if(p.id==='auto-stirling2')body=String.raw`
qs.erase(remove_if(qs.begin(),qs.end(),[&](const Query& q) {
 if(q.m==q.n){answer[q.id]=1;return true;} if(q.m>q.n||!q.m){answer[q.id]=0;return true;}
 if(q.m==1){answer[q.id]=1;return true;} return false;
}),qs.end());
if(qs.empty())return answer;
sort(qs.begin(),qs.end(),[](const Query& a,const Query& b){return a.n<b.n;});
long long V=0,dp_width=0;size_t dp_end=0;
long double transform_cost=0,best_saving=0;
// Compare every complete prefix of rows with solving those rows by convolution.
// Later large n or k then cannot force otherwise cheap early rows off DP.
for(size_t i=0;i<qs.size();){
 size_t j=i;long long K=0;
 while(j<qs.size()&&qs[j].n==qs[i].n){K=max(K,qs[j].m);++j;}
 V=max(V,K);
 transform_cost+=(K+1)*(8.0L*(2+log2((long double)K+1))+2*log2((long double)qs[i].n+1));
 const long double dp_cost=((long double)qs[i].n+1)*(V+1);
 if(dp_cost<=30000000 && transform_cost-dp_cost>=best_saving){
  best_saving=transform_cost-dp_cost;dp_end=j;dp_width=V;
 }
 i=j;
}
check_prefix(V);
if(dp_end){
 // dp_width <= V; restate its bound so the inner-loop range is visible.
 check_prefix(dp_width);
 Poly row(dp_width+1);row[0]=1;long long n=0;
 for(size_t i=0;i<dp_end;++i){
  const auto& q=qs[i];
  while(n<q.n){++n;for(long long k=min(n,dp_width);k>0;--k)row[k]=row[k-1]+mint(k)*row[k];row[0]=0;}
  answer[q.id]=row[q.m];
 }
}
if(dp_end==qs.size())return answer;
long long tail_width=V;
if(dp_end){tail_width=0;for(size_t i=dp_end;i<qs.size();++i)tail_width=max(tail_width,qs[i].m);}
Poly fac,ifac;factorial_tables(int(tail_width),fac,ifac);
for(size_t i=dp_end;i<qs.size();){
 size_t j=i;long long n=qs[i].n,K=0;
 while(j<qs.size()&&qs[j].n==n){K=max(K,qs[j].m);++j;}
 Poly a(K+1),b(K+1);
 for(int k=0;k<=K;++k){a[k]=mint(k).pow(n)*ifac[k];b[k]=(k%2?-ifac[k]:ifac[k]);}
 Poly row=mul(a,b);for(size_t t=i;t<j;++t)answer[qs[t].id]=row[qs[t].m];i=j;
}
`;
 if(p.id==='floor-sum'){
  defs+=`mint floor_sum_mod(unsigned long long n,unsigned long long m,unsigned long long a,unsigned long long b){if(!m)throw runtime_error("m must be positive");using Wide=unsigned __int128;Wide answer=0;for(;;){if(a>=m){answer+=Wide(n)*(n? n-1:0)/2*(a/m);a%=m;}if(b>=m){answer+=Wide(n)*(b/m);b%=m;}Wide top=Wide(a)*n+b;if(top<m)break;n=(unsigned long long)(top/m);b=(unsigned long long)(top%m);swap(a,m);}return mint((long long)(answer%MOD));}\n`;
  body='for(auto q:qs)answer[q.id]=floor_sum_mod(q.n,q.m,'+p.a.a+'ULL,'+p.b.a+'ULL);';
 }
 if(p.id==='signed-affine-floor-sum'){
  // Only affine forms are emitted. With at most 64 signed terms and validated
  // coordinates, evaluation fits in Wide; checked values fit in signed 64-bit.
  const affine=f=>['(__int128('+f.constant+'))',...f.coefficients.map(t=>'__int128('+t.coefficient+')*'+field(t.name))].join('+');
  defs+=`// For |lo|, |hi|, |a|, |b|, |m| <= 1e12, all exact Wide intermediates fit.
long long sigma_checked_affine(__int128 x) {
 if(x < -1000000000000LL || x > 1000000000000LL)
  throw runtime_error("affine floor-sum parameters must have absolute value <= 10^12");
 return (long long)x;
}
mint sigma_signed_affine_floor_sum(long long lo,long long hi,long long a,long long b,long long m,bool ceil_mode) {
 if(!m)throw runtime_error("floor-sum denominator must be nonzero");
 using Wide=__int128;using UWide=unsigned __int128;
 const int sign=ceil_mode?-1:1;
 if(m<0){m=-m;a=-a;b=-b;}
 a*=sign;b*=sign;
 const Wide shifted=Wide(a)*lo+b;
 long long qa=a/m,ar=a%m,br;Wide qb;
 if(ar<0){ar+=m;--qa;}
 if(shifted>=LLONG_MIN && shifted<=LLONG_MAX){
  const long long shifted64=(long long)shifted;qb=shifted64/m;br=shifted64%m;
 }else{qb=shifted/m;br=(long long)(shifted%m);}
 if(br<0){br+=m;--qb;}
 u64 A=ar,B=br,M=m,N=hi-lo+1;
 Wide ans=Wide(N)*(N-1)/2*qa+Wide(N)*qb;
 // Remainders and Euclidean quotients fit 64 bits. Keep the product
 // exact, using a native division when it fits and a wide division otherwise.
 for(;;) {
  const UWide top=UWide(A)*N+B;
  if(top<M)break;
  if(top<=~u64(0)){const u64 small=(u64)top;N=small/M;B=small%M;}
  else{N=(u64)(top/M);B=(u64)(top%M);}
  swap(A,M);
  const u64 qa=A/M,qb=B/M;A%=M;B%=M;
  ans+=Wide(N)*(N-1)/2*qa+Wide(N)*qb;
 }
 return mint((long long)((sign*ans)%MOD));
}
`;
  body='for(auto q:qs){'+bindings+
   'long long lower=sigma_checked_affine('+affine(p.lower)+'),upper=sigma_checked_affine('+affine(p.upper)+');'+
   'if(lower>upper){answer[q.id]=mint(0);continue;}'+
   'answer[q.id]=sigma_signed_affine_floor_sum(lower,upper,'+
   [p.slope,p.offset,p.divisor].map(x=>'sigma_checked_affine('+affine(x)+')').join(',')+
   ','+(p.rounding==='ceil'?'true':'false')+');}';
 }
 if(p.id==='quotient-moments'){
  const w=p.coefficients, sourceWeight=p.remainder?[E.q(0),...w]:w;
  defs+='mint quotient_moment_term(mint x){return '+quotientMomentHorner(sourceWeight)+';}\n';
  defs+='mint quotient_moment_prefix(mint x){return '+quotientMomentHorner(quotientMomentPrefix(sourceWeight))+';}\n';
  if(p.remainder)defs+='mint remainder_weight_prefix(mint x){return '+quotientMomentHorner(quotientMomentPrefix(w))+';}\n';
  // The full first moment has a faster hyperbola split; for arbitrary
  // subintervals use quotient blocks rather than computing two full sums.
  const hyperbola=p.exponent===1&&!p.remainder;
  if(hyperbola){
   const unit=w.length===1;
   defs+='mint quotient_moment_full(long long A){long long t=(long long)sqrt(double(A));'+
    'while((t+1)*(t+1)<=A)++t;while(t*t>A)--t;mint ans=0;'+
    (unit?'for(long long d=1;d<=t;++d)ans+=mint(A/d);return quotient_moment_term(0)*(mint(2)*ans-mint(t)*mint(t));':
      'for(long long d=1;d<=t;++d){long long c=A/d;ans+=quotient_moment_term(d)*mint(c)+quotient_moment_prefix(c);}return ans-mint(t)*quotient_moment_prefix(t);')+'}\n';
   defs+=String.raw`
struct QuotientFullCache {
 static constexpr unsigned bits=6,size=1U<<bits;
 u64 key[size]{};
 mint value[size]{};
 mint get(long long n) {
  // Only cache the expensive full sums. A collision replaces one entry.
  if(n<4096)return quotient_moment_full(n);
  const u64 k=n;
  const auto i=(k*u64(11400714819323198485ULL))>>(64-bits);
  if(key[i]!=k){value[i]=quotient_moment_full(n);key[i]=k;}
  return value[i];
 }
};
`;
  }
  const endpoints='long long L=checked_signed('+integer(p.lo)+'),R=checked_signed('+integer(p.hi)+');'+
   'if(L>R)continue;if(L<1)throw runtime_error("quotient moments require L >= 1");';
  if(p.divisorAggregate)body='QuotientFullCache full;for(auto q:qs){'+bindings+endpoints+
   'const mint before=full.get(L-1);answer[q.id]=full.get(R)-before;}';
  else{
   const value=['','c','c*c','c*c*c','(c*c)*(c*c)'][p.exponent||1];
   body=(hyperbola?'QuotientFullCache full;':'')+'for(auto q:qs){'+bindings+endpoints+
    'long long A=checked_signed('+integer(p.numerator)+');if(A<0)throw runtime_error("quotient moments require A >= 0");'+
    (hyperbola?'if(L==1&&R>=A){answer[q.id]=full.get(A);continue;}':'')+
    (p.remainder?'mint ans=mint(A)*(remainder_weight_prefix(R)-remainder_weight_prefix(L-1));':'mint ans=0;')+
    // floor(A/k) is zero for k>A. A positive quotient q>=k gives a
    // one-element block, so skip both the second division and Faulhaber there.
    'R=min(R,A);for(long long l=L;l<=R;){long long quotient=A/l;mint c=quotient;long long r=quotient>=l?l:min(R,A/quotient);'+
    'mint weight=l==r?quotient_moment_term(l):quotient_moment_prefix(r)-quotient_moment_prefix(l-1);'+
    'ans'+(p.remainder?'-=':'+=')+'weight*('+value+');l=r+1;}answer[q.id]=ans;}';
  }
 }
 if(p.id==='quotient'){
  if(p.weight!=='one'){defs+=sieve;body='long long U=0;for(auto q:qs)U=max(U,min(q.n,q.m));check_prefix(U);auto weights=arithmetic_sieve(int(U),'+(p.weight==='totient'?'true':'false')+');Poly pref(U+1);for(int i=1;i<=U;i++)pref[i]=pref[i-1]+weights[i];';}
  body+='for(auto q:qs){mint value=0;long long limit=min(q.n,q.m);for(long long l=1,r;l<=limit;l=r+1){long long a=q.n/l,b=q.m/l;r=min(q.n/a,q.m/b);mint weight='+(p.weight==='one'?'mint(r-l+1)':'pref[r]-pref[l-1]')+';value+=weight*mint(a)*mint(b);}answer[q.id]=value;}';
 }
 if(p.id==='separable'){const a=seq(p.left),b=seq(p.right);body=maxcoord+'check_prefix(U);check_prefix(V);Poly left='+a('int(U)')+',right='+b('int(V)')+';for(int i=1;i<=U;i++)left[i]+=left[i-1];for(int j=1;j<=V;j++)right[j]+=right[j-1];for(auto q:qs)answer[q.id]=left[q.n]*right[q.m];';}
 if(p.id==='prefix2d'){
  aliases={...mapping,i:'i',j:'j'};body=maxcoord+String.raw`
constexpr long long grid_cap=4000000;
// The first row and first column are present in every feasible union.
if(2*(U+V)+4>grid_cap)throw runtime_error("2D table exceeds 4000000 cells");
const __int128 box=(__int128(U)+2)*(V+2);
const bool full_box=box<=4096||any_of(qs.begin(),qs.end(),[&](const Query& q){return q.n==U&&q.m==V;});
Comb comb;
const auto cell=[&](int i,int j){return ${expr(p.cell)};};
if(full_box){
 if(box>grid_cap)throw runtime_error("2D table exceeds 4000000 cells");
 const int stride=int(V)+2;Poly pref((U+2)*stride);
 for(int i=0;i<=U;++i)for(int j=0;j<=V;++j)
  pref[(i+1)*stride+j+1]=cell(i,j)+pref[i*stride+j+1]+pref[(i+1)*stride+j]-pref[i*stride+j];
 for(const auto& q:qs)answer[q.id]=pref[(q.n+1)*stride+q.m+1];
}else{
 vector<int> head(U+1,-1),next(qs.size()),frontier_need(U+1);
 for(const auto& q:qs){
  const int i=int(q.n);next[q.id]=head[i];head[i]=q.id;
  frontier_need[i]=max(frontier_need[i],int(q.m));
 }
 for(int i=int(U);i>0;--i)frontier_need[i-1]=max(frontier_need[i-1],frontier_need[i]);
 // Count the original padding on the first row and at each row end.
 long long cells=V+2;
 for(int need:frontier_need)cells+=need+2;
 if(cells>grid_cap)throw runtime_error("2D table exceeds 4000000 cells");
 Poly pref(V+1);
 for(int i=0;i<=U;++i){
  mint row_sum=0;
  for(int j=0;j<=frontier_need[i];++j){row_sum+=cell(i,j);pref[j]+=row_sum;}
  for(int id=head[i];id>=0;id=next[id])answer[id]=pref[qs[id].m];
 }
}
`;
 }
 if(p.id==='adaptive-rational-query'){
  const RQ=root.SigmaRationalQuery||(typeof require!=='undefined'?require('./sigma-rational-query.js'):null);
  const generated=RQ.cpp(p,{field});defs+=generated.defs;body=generated.body;
 }
 if(p.id==='sequence-expression'){
  let pre='',serial=0,lookups=new Set();function emit(node){if(node.kind==='direct')return expr(node.ast);if(node.kind==='constant')return 'mint('+lit(node.value)+')';if(node.kind==='neg')return '(-'+emit(node.child)+')';if(node.kind==='combine')return '('+emit(node.left)+node.op+emit(node.right)+')';let name='cached_'+serial++,make=seq(node.sequence),limit='maximum_'+mapping[node.variable];lookups.add(mapping[node.variable]);pre+='Poly '+name+'='+make('int('+limit+')')+';';return name+'[q.'+mapping[node.variable]+']';}
  let expression=emit(p.expression);body=[...lookups].map(f=>'long long maximum_'+f+'=0;for(auto q:qs)maximum_'+f+'=max(maximum_'+f+',q.'+f+');check_prefix(maximum_'+f+');').join('')+pre+(/\bcomb\b/.test(expression)?'Comb comb;':'')+'for(auto q:qs){'+bindings+'answer[q.id]='+expression+';}';
 }

 if(p.id==='expression-prefix'){
  let make=p.array?null:seq(p.sequence);body='vector<pair<long long,long long>> ranges(qs.size());long long U=0;for(auto q:qs){'+bindings+'long long l=checked_signed('+integer(p.lo)+'),r=checked_signed('+integer(p.hi)+');if(l<0)throw runtime_error("lower endpoint must be nonnegative");ranges[q.id]={l,r};if(l<=r)U=max(U,r);}check_prefix(U);'+(p.array?'Poly values;for(auto x:data)values.push_back(mint(x));':'Poly values='+make('int(U)')+';')+'int L=int(values.size());';
  if(p.op==='sum')body+='Poly pref(L+1);for(int i=0;i<L;i++)pref[i+1]=pref[i]+values[i];for(auto q:qs){auto [l,r]=ranges[q.id];if(l>r){answer[q.id]=0;continue;}if(r>=L)throw runtime_error("array range outside data");answer[q.id]=pref[r+1]-pref[l];}';
  else body+='Poly pref(L+1,1),inv(L+1);vector<int> zeros(L+1);for(int i=0;i<L;i++){zeros[i+1]=zeros[i]+(values[i].v==0);pref[i+1]=pref[i]*(values[i].v?values[i]:mint(1));}inv[L]=pref[L].inv();for(int i=L-1;i>=0;i--)inv[i]=inv[i+1]*(values[i].v?values[i]:mint(1));for(auto q:qs){auto [l,r]=ranges[q.id];if(l>r){answer[q.id]=1;continue;}if(r>=L)throw runtime_error("array range outside data");answer[q.id]=zeros[r+1]>zeros[l]?mint(0):pref[r+1]*inv[l];}';
 }
 if(p.id==='binomial-min-mo'){
  defs+=`struct PrefixQuery {long long n,m;int id;};
vector<mint> binomial_prefix_queries(vector<PrefixQuery> qs,Comb& comb,long long U){vector<mint> answer(qs.size());for(auto& q:qs)q.m=min(q.m,q.n);int B=max(1,int((U+1)/sqrt(max(1,int(qs.size())))));sort(qs.begin(),qs.end(),[&](PrefixQuery a,PrefixQuery b){int x=a.n/B,y=b.n/B;return x!=y?x<y:(x&1?a.m>b.m:a.m<b.m);});long long n=0,m=0;mint value=1,half=mint(2).inv();for(auto q:qs){while(n<q.n){value=mint(2)*value-comb.choose(n,m);n++;}while(n>q.n){n--;value=(value+comb.choose(n,m))*half;}while(m<q.m){m++;value+=comb.choose(n,m);}while(m>q.m){value-=comb.choose(n,m);m--;}answer[q.id]=value;}return answer;}
`;
  body='long long U=0;for(auto q:qs)U=max(U,q.n+q.m);check_prefix(U);Comb comb;comb.ensure(U);Poly power(U+1,1);for(int i=1;i<=U;i++)power[i]=power[i-1]*mint(2);vector<PrefixQuery> sub;for(auto q:qs){sub.push_back({q.n+q.m,q.m,int(sub.size())});'+(p.truncated?'sub.push_back({q.m,q.n,int(sub.size())});':'')+'}auto partial=binomial_prefix_queries(sub,comb,U);mint half=mint(2).inv();for(auto q:qs){long long N=q.n+q.m;mint H=0;if(N)H=mint(q.m)*power[N]*half+mint(q.n-q.m)*partial['+(p.truncated?'2*':'')+'q.id]*half-mint(N)*comb.choose(N-1,q.m)*half;answer[q.id]=H'+(p.truncated?'-mint(q.n)*power[q.n]*half*(power[q.m]-partial[2*q.id+1])':'')+';}';
 }
 if(p.kind==='project'){
  const child=embed(p.childAst,p.child,['n','m']);body='vector<'+child.name+'::Query> sub;for(auto q:qs)sub.push_back({q.'+mapping[p.coordinates[0]]+',q.'+mapping[p.coordinates[1]]+',q.id});auto values='+child.name+'::solve_queries(sub,data);for(size_t i=0;i<qs.size();i++)answer[i]=mint(values[i].v);';
 }
 if(p.kind==='rewrite'){const child=embed(p.childAst,p.child,p.coordinates);body='vector<'+child.name+'::Query> sub;for(auto q:qs)sub.push_back({'+p.coordinates.map(x=>mapping[x]?'q.'+mapping[x]:'0').join(',')+',q.id});auto values='+child.name+'::solve_queries(sub,data);for(size_t i=0;i<qs.size();i++)answer[i]=mint(values[i].v);';}
 if(p.id==='compose'){
  const values=p.parts.map((part,i)=>{const c=embed(part.ast,part.choice,part.variables);body+='vector<'+c.name+'::Query> sub'+i+';for(auto q:qs)sub'+i+'.push_back({'+part.variables.map(x=>mapping[x]?'q.'+mapping[x]:'0').join(',')+',q.id});auto values'+i+'='+c.name+'::solve_queries(sub'+i+',data);';return 'mint(values'+i+'[i].v)'});
  body+='for(size_t i=0;i<qs.size();i++)answer[i]='+ (p.op==='neg'?'-'+values[0]:values.join(p.op))+';';
 }
 if(p.id==='array-polynomial-moments'){
  // A single prefix buffer is amortized across moment groups. Allow empty intervals
  // before checking data bounds: the summand was never evaluated in that case.
  body='vector<pair<int,int>> ranges(qs.size());int upper=0;long long work=0;for(auto q:qs){'+bindings+'long long left=checked_signed('+integer(p.lo)+'),right=checked_signed('+integer(p.hi)+');if(left>right)continue;if(left<0||right>=static_cast<long long>(data.size()))throw runtime_error("array range outside data");ranges[q.id]={int(left),int(right+1)};upper=max(upper,int(right+1));work+=right-left+1;}if(!upper)return answer;';
  const power=(base,p)=>p===0?'mint(1)':p===1?'mint('+base+')':'mint('+base+').pow('+p+')';
  const hasMoments=p.moments.some(g=>g.indexPower||g.valuePower);
  const coefficient=terms=>terms.map(t=>['mint('+lit(t.coefficient)+')',...Object.entries(t.powers).map(([x,d])=>power(field(x),d))].join('*')).join('+');
  if(hasMoments)body+='const bool small=work<=upper;';
  if(p.moments.filter(g=>g.indexPower||g.valuePower).length>=6){
   const locals=[],seen=new Set(),add=[],sums=[],dot=[];
   function shared(base,e){
    const name='moment_'+base+'_'+e;
    if(!seen.has(name)){
     const rhs=e===1?(base==='index'?'mint(at)':'mint(cell)'):shared(base,e>>1)+'*'+shared(base,e-(e>>1));
     seen.add(name);locals.push('const mint '+name+'='+rhs+';');
    }
    return name;
   }
   for(const [i,{indexPower,valuePower,terms}] of p.moments.entries()){
    const term=[indexPower?shared('index',indexPower):null,valuePower?shared('data',valuePower):null].filter(Boolean).join('*');
    const name='acc_'+i;
    if(term){sums.push('mint '+name+'=0;');add.push(name+'+='+term+';');}
    dot.push('('+coefficient(terms)+')*'+(term?name:'mint(length)'));
   }
   defs+=String.raw`
struct MomentAccumulator{
 ${sums.join('\n ')}
 void append(int at,long long cell){
  ${locals.join('\n  ')}
  ${add.join('\n  ')}
 }
 mint value(const Query& q,int length)const{
  ${bindings}
  return ${dot.join('+')};
 }
};
void moment_direct_scan(const vector<Query>& qs,const vector<pair<int,int>>& ranges,
                        const vector<long long>& data,vector<mint>& answer){
 for(const auto& q:qs){
  const auto [l,r]=ranges[q.id];if(l==r)continue;
  MomentAccumulator state;
  for(int k=l;k<r;++k)state.append(k,data[k]);
  answer[q.id]=state.value(q,r-l);
 }
}
void moment_sparse_scan(const vector<Query>& qs,const vector<pair<int,int>>& ranges,
                        const vector<long long>& data,vector<mint>& answer){
 // Sort sparse endpoints instead of materializing a prefix array per
 // moment. Their number is small enough for even the sorting to be O(upper).
 struct MomentEndpoint{int at,id;bool right;};
 vector<MomentEndpoint> events;events.reserve(2*qs.size());
 for(const auto& q:qs){const auto [l,r]=ranges[q.id];if(l==r)continue;
  if(l)events.push_back({l,q.id,false});events.push_back({r,q.id,true});
 }
 sort(events.begin(),events.end(),[](const MomentEndpoint& a,const MomentEndpoint& b){return a.at<b.at;});
 MomentAccumulator state;
 int at=0;
 for(const auto& event:events){
  for(;at<event.at;++at)state.append(at,data[at]);
  const mint value=state.value(qs[event.id],event.at);
  if(event.right)answer[event.id]+=value;else answer[event.id]-=value;
 }
}
`;
   body+='if(qs.size()<=size_t(upper)/32){if(!small){moment_sparse_scan(qs,ranges,data,answer);return answer;}if(work>=4096){moment_direct_scan(qs,ranges,data,answer);return answer;}}';
  }
  if(hasMoments)body+='Poly prefix;if(!small)prefix.resize(upper+1);';
  for(const {indexPower,valuePower,terms} of p.moments){
   const groupCoefficient=coefficient(terms);
   body+='{';
   if(indexPower||valuePower){
    const moment=[indexPower?power('k',indexPower):null,valuePower?power('data[k]',valuePower):null].filter(Boolean).join('*');
    body+='const auto term=[&](int k){return '+moment+';};if(!small)for(int k=0;k<upper;++k)prefix[k+1]=prefix[k]+term(k);';
   }
   body+='for(auto q:qs){'+bindings+'auto [l,r]=ranges[q.id];if(l==r)continue;mint coefficient='+groupCoefficient+';if(coefficient.v==0)continue;'+(indexPower||valuePower?'mint value=0;if(small){for(int k=l;k<r;++k)value+=term(k);}else value=prefix[r]-prefix[l];':'mint value=r-l;')+'answer[q.id]+=coefficient*value;}}';
  }
 }
 if(p.id==='prefix-nd'){
  const D=p.axes.length;aliases={...mapping,...Object.fromEntries(p.indices.map((x,i)=>[x,'cell_'+i]))};
  body='vector<long long> dims('+D+',1),stride('+D+',1);for(auto q:qs){'+p.axes.map((x,i)=>'dims['+i+']=max(dims['+i+'],q.'+mapping[x]+'+1);').join('')+'}long long total=1;for(int d='+D+'-1;d>=0;d--){if(dims[d]>4000000/total)throw runtime_error("ND table exceeds 4000000 cells");stride[d]=total;total*=dims[d];}Comb comb;Poly pref(total);for(long long flat=0;flat<total;flat++){'+p.indices.map((x,i)=>'long long cell_'+i+'=(flat/stride['+i+'])%dims['+i+'];').join('')+'pref[flat]='+expr(p.cell)+';}for(int d=0;d<'+D+';d++)for(long long flat=0;flat<total;flat++)if((flat/stride[d])%dims[d])pref[flat]+=pref[flat-stride[d]];for(auto q:qs)answer[q.id]=pref['+p.axes.map((x,i)=>'q.'+mapping[x]+'*stride['+i+']').join('+')+'];';
 }
 if(!body)throw Error('未対応の生成プラン: '+p.id);
 const comment='// C++17 (GCC / Clang: __int128), modulo 998244353.\n// Expression: '+String(result.source).replace(/[\x00-\x1f\x7f\u2028\u2029]/g,' ').replace(/(\\|\?\?\/)\s*$/,'$1 [end]')+'\n// Fixed parameters: '+Object.entries(result.params||{}).map(([k,v])=>k+'='+v).join(', ')+'\n// Algorithm: '+p.name+'\n// Cost: '+p.cost+'\n// Conditions: '+p.condition+'\n// Queries are inclusive [n,m] for array/range expressions.\n// Coordinate order: '+names.join(' ')+'\n// Input: '+(target==='grid'?'One inclusive upper limit per coordinate; output coordinates and value.':(p.array?'L, L array values, ':'')+'Q, then Q rows in coordinate order.')+'\n// All query coordinates: 0..10^12; Q <= 10^6. Method-specific limits are checked.\n// Answers retain input order. solve_queries accepts an optional data vector.\n';
 let helpers=common.replace('long long n,m;','long long '+fields.join(',')+';');if(!legacy){helpers=helpers.replace(/^void validate_ranges.*\n/m,'');helpers=helpers.replace('q.n<0||q.m<0||q.n>1000000000000LL||q.m>1000000000000LL',fields.map(f=>'q.'+f+'<0||q.'+f+'>1000000000000LL').join('||'));}if(!/\bcomb\b/.test(body))helpers=helpers.replace(/^struct Comb .*\n/m,'');if(!/sigma_euclidean_mod\(/.test(body))helpers=helpers.replace(/^mint sigma_euclidean_mod.*\n/m,'');if(!/lcm_mod\(/.test(body))helpers=helpers.replace(/^mint lcm_mod.*\n/m,'');if(!/checked_signed\(/.test(body))helpers=helpers.replace(/^long long checked_signed.*\n/m,'');if(!/checked_nonnegative\(/.test(body))helpers=helpers.replace(/^u64 checked_nonnegative.*\n/m,'');
 let output=comment+'#include <climits>\n#include <cmath>\n#include <numeric>\n#include <utility>\n'+library+'\n'+helpers+'\n'+defs+'\nvector<mint> solve_queries(vector<Query> qs,const vector<long long>& data={}){validate_queries(qs);if(data.size()>=(1<<21))throw runtime_error("array length limit");for(auto x:data)if(x < -1000000000000LL||x>1000000000000LL)throw runtime_error("array value out of range");vector<mint> answer(qs.size());if(qs.empty())return answer;'+body+'return answer;}\n#ifndef SIGMA_NO_MAIN\nint main(){try{vector<long long> data;'+(p.array?'int L;if(!(cin>>L)||L<=0||L>=(1<<21))throw runtime_error("invalid array length");data.resize(L);for(auto& x:data)if(!(cin>>x)||x < -1000000000000LL||x>1000000000000LL)throw runtime_error("invalid array value");':'')+'int Q;if(!(cin>>Q)||Q<0||Q>1000000)throw runtime_error("invalid Q");vector<Query> qs(Q);for(int i=0;i<Q;i++){if(!(cin>>'+fields.map(f=>'qs[i].'+f).join('>>')+'))throw runtime_error("invalid query");qs[i].id=i;}for(auto x:solve_queries(qs,data))cout<<x.v<<"\\n";}catch(const exception& e){cerr<<e.what()<<"\\n";return 1;}}\n#endif\n';
 if(target==='grid'){
  if(!supportsGrid(p))throw Error('この手法は0始まりの矩形全表に対応しません。クエリ列を選択してください。');
  output=output.split('#ifndef SIGMA_NO_MAIN')[0]+'#ifndef SIGMA_NO_MAIN\nint main(){try{vector<long long> limit('+names.length+'),stride('+names.length+');long long total=1;for(auto& x:limit)if(!(cin>>x)||x<0||x>=1000000)throw runtime_error("invalid grid limit");for(int d='+names.length+'-1;d>=0;d--){if(limit[d]+1>1000000/total)throw runtime_error("table limit: 1000000 cells");stride[d]=total;total*=limit[d]+1;}vector<Query> qs;for(int flat=0;flat<total;flat++)qs.push_back({'+fields.map((f,i)=>'(flat/stride['+i+'])%(limit['+i+']+1)').join(',')+',flat});auto a=solve_queries(qs);for(size_t i=0;i<a.size();i++)cout'+fields.map(f=>'<<qs[i].'+f+'<<" "').join('')+'<<a[i].v<<"\\n";}catch(const exception& e){cerr<<e.what()<<"\\n";return 1;}}\n#endif\n';
 }
 return output.replace(/\n{3,}/g,'\n\n');
}
const common=String.raw`
struct Query {long long n,m;int id;};
void check_prefix(long long n){if(n<0||n>=(1LL<<21))throw runtime_error("precomputation requires index < 2^21");}
void validate_queries(vector<Query>& qs){if(qs.size()>1000000)throw runtime_error("Q exceeds 1000000");for(size_t i=0;i<qs.size();i++){auto& q=qs[i];if(q.n<0||q.m<0||q.n>1000000000000LL||q.m>1000000000000LL)throw runtime_error("coordinates must be in 0..10^12");q.id=int(i);}}
void validate_ranges(const vector<Query>& qs,int L){if(L<=0||L>=(1<<21))throw runtime_error("invalid array length");for(auto q:qs)if(q.n>q.m||q.m>=L)throw runtime_error("range requires 0 <= n <= m < length");}
long long checked_signed(__int128 x){if(x< -1000000000000LL||x>1000000000000LL)throw runtime_error("integer expression outside supported range");return (long long)x;}
u64 checked_nonnegative(__int128 x){if(x<0||x>1000000000000LL)throw runtime_error("power must be in 0..10^12");return (u64)x;}
mint sigma_euclidean_mod(long long x,long long m){if(m<=0)throw runtime_error("mod requires a positive modulus");long long r=x%m;return mint(r<0?r+m:r);}
mint lcm_mod(long long a,long long b){long long g=std::gcd(a,b);return g?mint(llabs(a/g))*mint(llabs(b)):mint(0);}
struct Comb {Poly fac{1},ifac{1};void ensure(long long n){check_prefix(n);if(n<(long long)fac.size())return;int old=int(fac.size()),N=max((int)n,min((1<<21)-1,old*2));fac.resize(N+1);ifac.resize(N+1);for(int i=old;i<=N;i++)fac[i]=fac[i-1]*mint(i);ifac[N]=fac[N].inv();for(int i=N;i>0;i--)ifac[i-1]=ifac[i]*mint(i);}mint factorial(long long n){ensure(n);return fac[n];}mint choose(long long n,long long k){if(k<0||(n>=0&&k>n))return 0;if(!k)return 1;bool negative=n<0;if(negative)n=k-n-1;ensure(n);mint ans=fac[n]*ifac[k]*ifac[n-k];return negative&&(k&1)?-ans:ans;}mint falling(long long n,long long k){if(n<0||k<0)throw runtime_error("falling requires nonnegative arguments");if(k>n)return 0;ensure(n);return fac[n]*ifac[n-k];}mint rising(long long n,long long k){if(n<0||k<0)throw runtime_error("rising requires nonnegative arguments");if(!k)return 1;if(!n)return 0;ensure(n+k-1);return fac[n+k-1]*ifac[n-1];}};
`;
const fenwick=String.raw`struct Fenwick {int length;Poly t;Fenwick(const vector<long long>& a):length(int(a.size())),t(length+1){for(int i=1;i<=length;i++){t[i]+=mint(a[i-1]);if(i+(i&-i)<=length)t[i+(i&-i)]+=t[i];}}void add(int i,mint x){if(i<0||i>=length)throw runtime_error("index out of range");for(i++;i<=length;i+=i&-i)t[i]+=x;}mint prefix(int end)const{if(end<0||end>length)throw runtime_error("prefix endpoint out of range");mint r=0;for(;end;end-=end&-end)r+=t[end];return r;}};
`;
const sieve=String.raw`Poly arithmetic_sieve(int N,bool phi){vector<int> primes,least(N+1),f(N+1);if(N)f[1]=1;for(int i=2;i<=N;i++){if(!least[i]){least[i]=i;primes.push_back(i);f[i]=phi?i-1:-1;}for(int p:primes){if(1LL*i*p>N)break;least[i*p]=p;if(i%p==0){f[i*p]=phi?f[i]*p:0;break;}f[i*p]=phi?f[i]*(p-1):-f[i];}}Poly out(N+1);for(int i=1;i<=N;i++)out[i]=f[i];return out;}
`;
root.SigmaQueryCPP={generate,resolvePlan,supportsGrid};if(typeof module!=='undefined')module.exports=root.SigmaQueryCPP;
})(typeof globalThis!=='undefined'?globalThis:this);

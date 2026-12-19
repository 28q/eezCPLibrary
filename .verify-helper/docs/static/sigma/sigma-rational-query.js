(function(root){
'use strict';
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const F=root.SigmaFastCPP||(typeof require==='function'?require('./fast-cpp.js'):null);
const ID='adaptive-rational-query',MAX_ORDER=24,MAX_NUMERATOR=32,SPARSE_BUDGET=120000000;
// Consume only already-certified univariate series from the symbolic
// optimizer; query dispatch never guesses a recurrence from samples.
function match(expression){
 const part=expression?.sequence;
 if(expression?.kind!=='lookup'||part?.kind!=='rational'||part.proven!==true||(part.start??0)!==0||!part.P?.length||!part.Q?.length)return null;
 if(part.Q.length>MAX_ORDER+1||part.P.length>MAX_NUMERATOR)return null;
 function reduced(values){
  const out=values.map(O.residue);
  while(out.length>1&&!out[out.length-1])out.pop();
  return out;
 }
 let p,q;
 try{p=reduced(part.P);q=reduced(part.Q);}catch{return null;}
 if(!q[0])return null;
 const degree=q.length-1,taps=q.slice(1).filter(x=>x!==0n).length;
 const common={id:ID,sequence:part,variable:expression.variable,degree,taps,numerator:p.length,proven:true};
 const domain='添字は 0〜10¹²。C++ は法 998244353。画面の厳密検算は従来の直接評価の範囲内。';
 if(degree===0)return {...common,
  name:'有限個の係数を直接参照',
  cost:'O(Q)。Q はクエリ数。整列・前計算は不要。',
  condition:'証明済みの一変数母関数が法 998244353 で多項式に簡約される場合。'+domain,
  derivation:'分母の定数項で分子を割る。分子の範囲内だけ係数を参照し、それより先は 0 を返す。'
 };
 const growth=degree===1?'O(H+1+K log(U+2)+Q)':'O((H+1)·(t+1)+K·s² log(U+2)+Q)';
 const symbols=degree===1?'':' t は非零ラグ数、s は分子・分母の係数列の大きい方の長さ。';
 return {...common,
  name:degree===1?'等比型の係数を累乗 / 一括前計算':'有理母関数のクエリ列 → 係数の単項計算 / 一括前計算',
  cost:'整列 O(Q log Q)（入力順が昇順なら O(Q)）。密な先頭区間と疎な残りに分け、'+growth+'。Q はクエリ数、U は最大添字、H は前計算の末尾（なしなら −1）、K は残りの異なる添字数。'+symbols,
  condition:'証明済みの一変数の有理母関数。分母次数≤24、分子の係数列の長さ≤32。前計算の末尾 H は 2²¹ 未満、疎計算は推定1.2億演算まで。'+domain,
  derivation:'クエリを添字で整列して同じ添字をまとめる。推定演算量を比べ、密な先頭区間だけを一度前計算する。'+(degree===1?'残りは初期係数を参照するか、二分累乗で等比型の末尾の係数を求める。':'残りは証明済み母関数に Bostan–Mori / 漸化式を適用し、必要な係数だけを取り出す。')+'結果は入力順に戻す。'
 };
}
function cpp(plan,{field}){
 const make=target=>F.generate({source:'certified rational generating function',
  fast:{...plan.sequence,start:0,method:'Certified rational coefficient engine',nthComplexity:plan.degree===0?'O(1)':plan.degree===1?'O(log(N+2))':'O(s^2 log(N+2)) for coefficient-vector length s',prefixComplexity:'O((N+1)(1+#nonzero lags))'}},target)
  .split('#ifndef SIGMA_NO_MAIN')[0].replace(/^#include .*$/gm,'');
 const coordinate='query.'+field(plan.variable);
 const nth='namespace sigma_rq_nth {\n'+make('nth')+'\n}\n';
 if(!plan.degree)return {defs:nth,body:'for(const auto& query:qs)answer[query.id]=mint(sigma_rq_nth::coefficient('+coordinate+').v);'};
 const dense='namespace sigma_rq_dense {\n'+make('prefix')+'\n}\n';
 const dimension=Math.max(plan.numerator,plan.degree+1);
 // Mirrors the existing nth generator's near-origin recurrence threshold.
 const cutoff=Math.max(1,Math.min(4096,Math.floor(12*plan.degree*plan.degree/plan.taps)));
 const work=plan.degree===1
  ?'return n < '+plan.numerator+' ? 1ULL : 2ULL*sigma_rq_bits(n)+2;'
  :'if(n <= '+cutoff+')return (n+1)*'+(plan.taps+1)+'ULL; return '+(2*dimension*dimension)+'ULL*(sigma_rq_bits(n)+1);';
 const defs=nth+dense+String.raw`
unsigned sigma_rq_bits(unsigned long long n){
 unsigned b=0;while(n){++b;n>>=1;}return b;
}
unsigned long long sigma_rq_work(unsigned long long n){
 ${work}
}
`;
 const body=String.raw`
// A single coordinate needs neither range scans nor dispatch estimation.
if(qs.size()==1){answer[0]=mint(sigma_rq_nth::coefficient(qs.front().${field(plan.variable)}).v);return answer;}
long long upper=0;
for(const auto& query:qs)upper=max(upper,${coordinate});
constexpr long long prefix_max=(1LL<<21)-1;
constexpr unsigned long long sparse_budget=${SPARSE_BUDGET}ULL;
const auto emit_prefix=[&](long long end){return sigma_rq_dense::coefficients(static_cast<int>(end));};
// A tiny dense batch is cheaper to answer directly than to sort.
if(upper<=64 && qs.size()>=4){
 const auto prefix=emit_prefix(upper);
 for(const auto& query:qs)answer[query.id]=mint(prefix[${coordinate}].v);
 return answer;
}
const auto by_index=[](const Query& a,const Query& b){return a.${field(plan.variable)}<b.${field(plan.variable)};};
if(!is_sorted(qs.begin(),qs.end(),by_index))sort(qs.begin(),qs.end(),by_index);
unsigned long long work=0,best_saving=0,covered_work=0;
long long last=-1,split=-1;
for(const auto& query:qs)if(${coordinate}!=last){
 last=${coordinate};
 work+=sigma_rq_work(last);
 if(last<=prefix_max){
  const auto dense_work=(last+1)*${plan.taps+1}ULL;
  if(dense_work<=work && work-dense_work>=best_saving){best_saving=work-dense_work;split=last;covered_work=work;}
 }
}
if(work-covered_work>sparse_budget)throw runtime_error("sparse rational query work limit exceeded (120000000 estimated operations)");
// Minimize estimated total work: prefix work + distinct sparse-tail work.
const auto prefix=split<0?sigma_rq_dense::Poly{}:emit_prefix(split);
last=-1;
mint value=0;
for(const auto& query:qs){
 if(${coordinate}<=split){answer[query.id]=mint(prefix[${coordinate}].v);continue;}
 if(${coordinate}!=last){last=${coordinate};value=mint(sigma_rq_nth::coefficient(last).v);}
 answer[query.id]=value;
}
`;
 return {defs,body};
}
root.SigmaRationalQuery={match,cpp};
if(typeof module!=='undefined')module.exports=root.SigmaRationalQuery;
})(typeof globalThis!=='undefined'?globalThis:this);

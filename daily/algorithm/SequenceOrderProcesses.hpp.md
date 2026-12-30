---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/sequence_order_processes.cpp
    title: tests/sequence_transforms/sequence_order_processes.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SequenceOrderProcesses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SequenceOrderProcesses.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SequenceOrderProcesses.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SequenceOrderProcesses.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SequenceOrderProcesses.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <deque>\n#include <limits>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n\nnamespace eez::daily::arrangement\
    \ {\n// All single omitted slots transforming p into q; equal-valued swaps stay\
    \ distinct.\ntemplate<class T> std::vector<int> single_omission_swaps(const std::vector<T>&\
    \ p,const std::vector<T>& q,\n                                               \
    \          const std::vector<Swap>& swaps){\n    const int n=detail::size(p.size()),m=detail::size(swaps.size());\n\
    \    std::vector<int> at(n),pos(n);std::iota(at.begin(),at.end(),0);std::vector<Swap>\
    \ tokens;tokens.reserve(m);\n    for(auto [i,j]:swaps){if(i<0||j<0||i>=n||j>=n)throw\
    \ std::invalid_argument(\"swap endpoint\");\n        tokens.emplace_back(at[i],at[j]);std::swap(at[i],at[j]);}\n\
    \    if(p.size()!=q.size())return {};\n    int bad=0;for(int i=0;i<n;++i){bad+=!(p[at[i]]==q[i]);pos[at[i]]=i;}\n\
    \    std::vector<int> valid;\n    for(int t=0;t<m;++t){auto [x,y]=tokens[t];int\
    \ i=pos[x],j=pos[y],d=bad;\n        if(i!=j){d-=!(p[x]==q[i]);d-=!(p[y]==q[j]);d+=!(p[y]==q[i]);d+=!(p[x]==q[j]);}\n\
    \        if(!d)valid.push_back(t);}\n    return valid;\n}\n\n// CF559B-style:\
    \ at any even-length node swap its equal halves. Choices are restricted to the\
    \ recursive tree.\ntemplate<class T> std::optional<std::vector<Interval>> recursive_half_swaps(const\
    \ std::vector<T>& p,const std::vector<T>& q){\n    if(p.size()!=q.size())return\
    \ {};\n    const int n=detail::size(p.size());std::vector<Interval> plan;if(!n)return\
    \ plan;\n    int width=n,leaves=1;while(width%2==0){width/=2;leaves*=2;}\n   \
    \ std::map<std::vector<T>,int> words;std::vector<int> x(2*leaves),y(2*leaves);\n\
    \    auto assign=[&](const std::vector<T>& a,std::vector<int>& ids){for(int i=0;i<leaves;++i){\n\
    \        std::vector<T> key(a.begin()+i*width,a.begin()+(i+1)*width);\n      \
    \  auto it=words.try_emplace(std::move(key),static_cast<int>(words.size())).first;ids[i+leaves]=it->second;}};\n\
    \    assign(p,x);assign(q,y);\n    for(int start=leaves/2;start;start/=2){std::map<Swap,int>\
    \ codes;\n        for(auto* ids:{&x,&y})for(int i=start;i<2*start;++i){\n    \
    \        auto [a,b]=std::minmax((*ids)[2*i],(*ids)[2*i+1]);auto v=codes.try_emplace({a,b},static_cast<int>(codes.size())).first;\n\
    \            (*ids)[i]=v->second;}}\n    if(x[1]!=y[1])return {};\n    auto go=[&](auto&&\
    \ self,int a,int b,int left,int len)->void{\n        if(a>=leaves)return;\n  \
    \      bool flip=x[2*a]!=y[2*b]||x[2*a+1]!=y[2*b+1];\n        self(self,2*a,2*b+int(flip),left,len/2);self(self,2*a+1,2*b+int(!flip),left+len/2,len/2);\n\
    \        if(flip)plan.emplace_back(left,left+len);};\n    go(go,1,1,0,n);return\
    \ plan;\n}\n\nstruct DihedralWalk{int moves;bool reverse_first;int shift_left;};\
    \ // negative means shift right\ntemplate<class T> std::optional<DihedralWalk>\
    \ unit_rotations_and_reversal(const std::vector<T>& p,const std::vector<T>& q){\n\
    \    if(p.size()!=q.size())return {};\n    const int n=detail::size(p.size());if(n==0)return\
    \ DihedralWalk{0,false,0};\n    std::vector<int> fail(n);for(int i=1,j=0;i<n;++i){while(j&&!(q[j]==q[i]))j=fail[j-1];if(q[i]==q[j])++j;fail[i]=j;}\n\
    \    std::optional<DihedralWalk> best;\n    for(int rev=0;rev<2;++rev){for(int\
    \ i=0,j=0;i<2*n-1;++i){const auto& a=p[rev?n-1-i%n:i%n];\n        while(j&&!(a==q[j]))j=fail[j-1];\n\
    \        if(a==q[j])++j;\n        if(j==n){int k=i+1-n,s=k<=n-k?k:k-n,steps=rev+(s<0?-s:s);\n\
    \            if(!best||steps<best->moves)best=DihedralWalk{steps,rev!=0,s};\n\
    \            j=fail[j-1];}}}\n    return best;\n}\n\n// Construct a permutation\
    \ with a prescribed Reversort cost in O(N).\ninline std::optional<std::vector<int>>\
    \ reversort_engineer(int n,std::uint64_t cost){\n    if(n<=0)throw std::invalid_argument(\"\
    Reversort requires N>0\");\n    detail::size(static_cast<std::size_t>(n));\n \
    \   const auto min=static_cast<std::uint64_t>(n-1),max=static_cast<std::uint64_t>(n)*(n+1)/2-1;\n\
    \    if(cost<min||cost>max)return {};\n    std::uint64_t extra=cost-min;std::deque<int>\
    \ d{n-1};bool reverse=false;\n    for(int i=n-2;i>=0;--i){if(reverse)d.push_back(i);else\
    \ d.push_front(i);\n        auto span=std::min<std::uint64_t>(n-1-i,extra);extra-=span;\n\
    \        if(span==d.size()-1){reverse=!reverse;}\n        else if(span){if(reverse){std::reverse(d.begin(),d.end());reverse=false;}\n\
    \            std::reverse(d.begin(),d.begin()+static_cast<std::ptrdiff_t>(span)+1);}}\n\
    \    if(reverse)return std::vector<int>(d.rbegin(),d.rend());\n    return std::vector<int>(d.begin(),d.end());\n\
    }\n\n// Each partition puts all values <= its threshold before the rest, stably.\n\
    template<class T> std::vector<T> minimum_stable_thresholds(const std::vector<T>&\
    \ a){\n    const int n=detail::size(a.size());std::map<T,Swap> occ;\n    for(int\
    \ i=0;i<n;++i){auto [it,fresh]=occ.try_emplace(a[i],i,i);if(!fresh)it->second.second=i;}\n\
    \    std::vector<T> cuts;if(occ.empty())return cuts;\n    auto prev=occ.begin(),cur=prev;\n\
    \    while(++cur!=occ.end()){if(prev->second.second>cur->second.first)cuts.push_back(prev->first);prev=cur;}\n\
    \    return cuts;\n}\ntemplate<class T> std::optional<std::vector<int>> minimum_column_flips_to_increase(const\
    \ std::vector<T>& a,\n                                                       \
    \                              const std::vector<T>& b){\n    if(a.size()!=b.size())return\
    \ {};\n    const int n=detail::size(a.size()),inf=n+1;if(!n)return std::vector<int>{};\n\
    \    std::vector<std::array<int,2>> from(n);std::array<int,2> dp{0,1};\n    for(int\
    \ i=1;i<n;++i){std::array<int,2> next{inf,inf};\n        for(int prev=0;prev<2;++prev)for(int\
    \ f=0;f<2;++f){\n            const auto& x0=prev?b[i-1]:a[i-1];const auto& y0=prev?a[i-1]:b[i-1];\n\
    \            const auto& x1=f?b[i]:a[i];const auto& y1=f?a[i]:b[i];\n        \
    \    if(dp[prev]<inf&&x0<x1&&y0<y1&&dp[prev]+f<next[f]){next[f]=dp[prev]+f;from[i][f]=prev;}}\n\
    \        dp=next;}\n    int f=dp[1]<dp[0];if(dp[f]==inf)return {};\n    std::vector<int>\
    \ picks;for(int i=n-1;i>=0;--i){if(f)picks.push_back(i);if(i)f=from[i][f];}\n\
    \    std::reverse(picks.begin(),picks.end());return picks;\n}\ntemplate<class\
    \ T> std::optional<std::vector<int>> increasing_spare_sort(std::vector<T> p,T\
    \ spare){\n    const int n=detail::size(p.size());int bad=0;\n    auto inv=[&](int\
    \ i){return i>=0&&i<n-1&&p[i+1]<p[i];};\n    for(int i=0;i<n-1;++i)bad+=inv(i);\n\
    \    std::vector<int> pos;\n    for(int i=0;i<n&&bad;++i)if(spare<p[i]){bad-=inv(i-1)+inv(i);std::swap(spare,p[i]);pos.push_back(i);bad+=inv(i-1)+inv(i);}\n\
    \    if(bad)return {};\n    return pos;\n}\n\n// Full deterministic maximal-descending-run\
    \ passes only; optional target need not be sorted.\ninline std::optional<int>\
    \ forced_pop_stack_time(std::vector<int> p,const std::vector<int>& target){\n\
    \    detail::permutation(p);detail::permutation(target);if(p.size()!=target.size())return\
    \ {};\n    int n=static_cast<int>(p.size());\n    for(int pass=0;;++pass){if(p==target)return\
    \ pass;bool changed=false;\n        for(int l=0;l<n;){int r=l+1;while(r<n&&p[r]<p[r-1])++r;\n\
    \            if(r>l+1){std::reverse(p.begin()+l,p.begin()+r);changed=true;}l=r;}\n\
    \        if(!changed)return {};\n    }\n}\n\n// Fixed cost w[x]*w[y] each time\
    \ adjacent labels x,y cross.\ninline std::uint64_t adjacent_crossing_product_cost(const\
    \ std::vector<int>& p,const std::vector<std::uint32_t>& w){\n    detail::permutation(p);if(w.size()!=p.size())throw\
    \ std::invalid_argument(\"weight count\");\n    const int n=static_cast<int>(p.size());std::vector<std::uint64_t>\
    \ bit(n+1);std::uint64_t ans=0;\n    for(int i=n-1;i>=0;--i){auto x=p[i];std::uint64_t\
    \ s=0;for(int j=x;j>0;j-=j&-j)s+=bit[j];\n        if(w[x]&&s>(std::numeric_limits<std::uint64_t>::max()-ans)/w[x])throw\
    \ std::overflow_error(\"minimum crossing cost\");\n        ans+=s*w[x];for(int\
    \ j=x+1;j<=n;j+=j&-j)bit[j]+=w[x];\n    }\n    return ans;\n}\nstruct DoubleSort{std::vector<int>\
    \ source_order;std::uint64_t swaps;};\n// Adjacent columns move as a single pair.\
    \ Both rows must end nondecreasing.\ntemplate<class T> std::optional<DoubleSort>\
    \ double_sort_adjacent_columns(const std::vector<T>& a,const std::vector<T>& b){\n\
    \    if(a.size()!=b.size())return {};\n    const int n=detail::size(a.size());std::vector<int>\
    \ order(n);std::iota(order.begin(),order.end(),0);\n    std::sort(order.begin(),order.end(),[&](int\
    \ i,int j){if(a[i]<a[j])return true;if(a[j]<a[i])return false;\n        if(b[i]<b[j])return\
    \ true;\n        if(b[j]<b[i])return false;\n        return i<j;});\n    for(int\
    \ i=1;i<n;++i)if(b[order[i]]<b[order[i-1]])return {};\n    std::uint64_t inv=0;std::vector<int>\
    \ bit(n+1);\n    for(int i=n-1;i>=0;--i){for(int j=order[i];j>0;j-=j&-j)inv+=bit[j];for(int\
    \ j=order[i]+1;j<=n;j+=j&-j)++bit[j];}\n    return DoubleSort{std::move(order),inv};\n\
    }\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/SequenceOrderProcesses.hpp
  requiredBy:
  - tests/sequence_transforms/sequence_order_processes.cpp
  timestamp: '2026-12-25 02:12:37+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SequenceOrderProcesses.hpp
layout: document
title: "\u6307\u5B9A\u4EA4\u63DB\u5217\u30FB\u63A5\u982D\u8F9E\u53CD\u8EE2\u30FB\u5024\
  \u6761\u4EF6\u4ED8\u304D\u306E\u9806\u5217\u64CD\u4F5C"
---

名前空間 `eez::daily::arrangement`。位置・交換時刻は0始まり。添字付き置換は $[0,N)$ の相異なる整数。入力長上限は $10^8$。

~~~cpp
#include "daily/algorithm/SequenceOrderProcesses.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto x = reversort_engineer(4, 6); assert(x);
    auto moves = minimum_stable_thresholds(std::vector<int>{2,0,1});
    assert(moves == std::vector<int>{1});
}
~~~

<a id="skip-one-prescribed-swap"></a>

## 指定交換列から1操作を省いて二列が一致する全省略位置

交換時刻の列が与えられる。ちょうど1時刻の交換を省くと元列から目標列が得られる省略位置をすべて返す。

`single_omission_swaps(p,q,swaps)`：すべての時刻番号。等値交換・同位置の交換も扱う。

全交換を一度実行し、各時刻が交換した2要素を元のラベルで記録する。その交換だけ省いた最終配置ではその2ラベルの位置だけが入れ替わる。全交換後の不一致数を2位置について補正すれば全時刻を独立に判断できる。時間・空間 $O(N+M)$。

<a id="recursively-swap-equal-halves"></a>

## 再帰的な二等分区間の左右交換による二列の一致

偶数長の部分を半分に分けた分割木の節だけで左右の子を丸ごと交換して、2列を一致させる。

`recursive_half_swaps(p,q)`：可否と線形本数の半開区間手順。最短保証なし。

奇数長の葉は変更不能で、各内部節の型は2個の子の型の順序なし組。葉の列と組に辞書で正確な整数 ID を与える。根の ID の一致が必要十分。復元では対応する子を先に作ってから親を交換するので、返す元位置の区間がその時点でも正しい。長さ $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。要素の比較は定数時間とする。

<a id="unit-rotations-and-global-reversal"></a>

## 単位回転と全体反転の最短手順

左右どちらかの1位置回転と全体反転を許し、重複を含む元列から固定した目標列へ変換する。

`unit_rotations_and_reversal(p,q)`：最短手数と、最初の反転有無・符号付き左回転数。

反転を回転の左へ移すとその回転方向が反対になる。反転2回は相殺できるので最短列は「先頭で高々1反転、あとは最短方向へ回転」の形を持つ。元列と逆順列それぞれを2周未満読み、KMPで目標列と合うすべての開始位置を検査する。周期や重複があっても時間・空間 $O(N)$。

<a id="reversort-prescribed-cost"></a>

## 接尾辞最小値までの反転長総和を指定する Reversort の元順列

各 i で未確定接尾辞の最小要素までを反転する Reversort に対し、反転長の和が C となる入力置換を作る。

`reversort_engineer(n,cost)`：存在すれば 0 始まりの具体的な置換。

$N\ge1$。$C$ は $N-1$ 以上 $N(N+1)/2-1$ 以下であることが必要十分。各段階の最小長1を除く余裕を、後ろの段階から割り当てる。最終の整列列から逆順に指定反転を適用すれば復元できる。現在全体の反転は deque の向きフラグだけで済み、途中までの反転が必要なのは高々1段階。時間・空間 $O(N)$。

<a id="sort-by-stable-value-thresholds"></a>

## 値の閾値を使う安定分割で整列

1手で閾値以下を先、残りを後へ、両側の相対順を保って並べる。与えた列を整列する最小の閾値集合を求める。

`minimum_stable_thresholds(p)`：必要な閾値と最小回数。重複可。

異なる値の隣り合う順位 $u<v$ に対し、$u$ の最終出現が $v$ の初出現の後なら、その間に閾値が必須。条件を満たす各境界で $u$ を1度選べばよい。閾値の作る各値帯の内部はすでに順序通りであり、入れ子の二分割はどの順で適用しても値帯の昇順になる。時間 $O(N\log(D+2))$、空間 $O(D)$（$D$ は異なる値数）。

<a id="flip-columns-both-rows-increasing"></a>

## 列内交換で2行をともに狭義増加にする

等長の2列で同じ添字どうしだけを交換し、両方を狭義増加にする。

`minimum_column_flips_to_increase(a,b)`：可能なら交換する最少個数の添字。

各添字の2要素の向きを変えるかどうかの2状態 DP。隣の2列で上下とも狭義増加である遷移だけを許せば、全隣接条件と一致する。各交換の費用1を足し、遷移元で手順を復元する。列の順序そのものは変更しない。時間・空間 $O(N)$。

<a id="sort-with-increasing-spare"></a>

## 変数 x と x より大きい要素との交換による整列

整数列と整数 x に対し、x と x より真に大きい列要素を交換する操作だけで列を非減少に整列する。

`increasing_spare_sort(p,spare)`：可能なら最短の交換位置列。

手持ちは毎交換で増え、交換済み位置の値は今後の手持ちより小さく、二度と交換できない。未整列なら、左端の交換可能位置を飛ばして右で初交換すると、その右位置に現在の手持ちが固定される。飛ばした大きい値を後で交換しても置かれる値はさらに大きく、逆転が消せない。したがって各選択は強制。隣の逆転数を局所更新し、整列した時点で終了する。時間・空間 $O(N)$。

<a id="forced-pop-stack-hitting-time"></a>

## 極大下降連続区間の一斉反転による目標置換への初到達回数

各パスで極大な連続下降部分をすべて同時に逆順にする固定規則に対し、置換が目標に初めて一致する回数を求める。

`forced_pop_stack_time(p,target)`：到達しなければ nullopt。任意境界のスタック分割とは異なる。

操作は一意なので各パス後を直接照合する。非自明な下降 run を反転すると転倒数は必ず減るため循環はない。また [Albert–Vatter](https://arxiv.org/abs/2012.05275) により長さ $N$ の置換は高々 $N-1$ パスで整列する。実行パス数 $T$ に対し時間 $O(N(T+1))$、最悪 $O(N^2)$、空間 $O(N)$。

<a id="weighted-adjacent-crossing-products"></a>

## 交差する2要素の重みの積を払う隣接整列

隣り合うラベル x,y を交換する費用が w[x]×w[y] のとき、置換を整列する最小費用を求める。

`adjacent_crossing_product_cost(p,w)`：最小費用。真値が uint64 に入らなければ overflow_error。

逆転した各ラベル対は少なくとも1回交差する。逆転だけを解消する整列はこの下界をすべて同時に達成する。各位置から見た右側の小さいラベルの重み和を Fenwick 木で得る。重みは非負の32ビット整数、0も可。時間 $O(N\log N)$、空間 $O(N)$。

<a id="double-sort-by-adjacent-columns"></a>

## 同じ隣接列交換で2行を非減少にする

2行をまたいだ列をひとかたまりとして隣接交換し、両行がともに非減少になる順番を作る。

`double_sort_adjacent_columns(a,b)`：可否、最少交換数、元列番号の順序。

上段の昇順は必須で、上段が等しい区間では下段の昇順が必須。よって列の組の辞書順以外の選択は同一組の入れ替えだけ。整列後も下段に逆転が残れば不可能。同一組を安定に対応させると余分な交差がないので、元列番号の転倒数が最小。時間 $O(N\log N)$、空間 $O(N)$。

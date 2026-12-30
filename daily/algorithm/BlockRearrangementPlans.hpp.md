---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/block_rearrangement_plans.cpp
    title: tests/sequence_transforms/block_rearrangement_plans.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BlockRearrangementPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockRearrangementPlans.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BlockRearrangementPlans.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockRearrangementPlans.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockRearrangementPlans.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstdint>\n#include <deque>\n#include <limits>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include <string_view>\n\
    \nnamespace eez::daily::arrangement {\nnamespace detail {\n// For each possible\
    \ start j, LCP(pattern[l..], text[j..]); the separator is not a value of T.\n\
    template<class T> std::vector<int> literal_lcp(const std::vector<T>& pattern,int\
    \ l,const std::vector<T>& text) {\n    const int m=static_cast<int>(pattern.size())-l,n=static_cast<int>(text.size()),sz=m+1+n;\n\
    \    auto equal=[&](int a,int b){\n        if(a==m||b==m)return a==b;\n      \
    \  if(a<m){if(b<m)return pattern[l+a]==pattern[l+b];return pattern[l+a]==text[b-m-1];}\n\
    \        if(b<m)return text[a-m-1]==pattern[l+b];\n        return text[a-m-1]==text[b-m-1];\n\
    \    };\n    std::vector<int> z(sz);\n    for(int i=1,x=0,y=0;i<sz;++i){if(i<y)z[i]=std::min(y-i,z[i-x]);\n\
    \        while(i+z[i]<sz&&equal(z[i],i+z[i]))++z[i];\n        if(y<i+z[i]){x=i;y=i+z[i];}}\n\
    \    return std::vector<int>(z.begin()+m+1,z.end());\n}\n} // namespace detail\n\
    \nenum class BlockDecision {no,yes,unknown};\nstruct BlockCut {BlockDecision status;int\
    \ left,mid,right;}; // AB -> BA; (0,0,0) = no operation\ntemplate<class T> BlockCut\
    \ one_adjacent_block_interchange(const std::vector<T>& p,const std::vector<T>&\
    \ q,\n                                                           std::size_t max_left_candidates=std::numeric_limits<std::size_t>::max()){\n\
    \    if(p.size()!=q.size())return {BlockDecision::no,0,0,0};\n    const int n=detail::size(p.size());int\
    \ f=0;while(f<n&&p[f]==q[f])++f;\n    if(f==n)return {BlockDecision::yes,0,0,0};\n\
    \    int g=n;while(g>f&&p[g-1]==q[g-1])--g;\n    for(int l=f;l>=0;--l){\n    \
    \    if(!max_left_candidates)return {BlockDecision::unknown,0,0,0};\n        --max_left_candidates;\n\
    \        auto a=detail::literal_lcp(p,l,q),b=detail::literal_lcp(q,l,p);\n   \
    \     std::vector<int> head(n+1,-1),next(n,-1),succ(n+1);std::iota(succ.begin(),succ.end(),0);\n\
    \        for(int i=0;i<n;++i){next[i]=head[a[i]];head[a[i]]=i;}\n        auto\
    \ find=[&](int i){while(i!=succ[i]){succ[i]=succ[succ[i]];i=succ[i];}return i;};\n\
    \        for(int len=1;l+len<n;++len){\n            for(int j=head[len-1];j!=-1;j=next[j])succ[j]=find(j+1);\n\
    \            int mid=l+len,low=std::max(1,g-mid),high=std::min(n-mid,b[mid]);\n\
    \            if(low>high)continue;\n            int x=find(l+low);\n         \
    \   if(x<=l+high)return {BlockDecision::yes,l,mid,mid+x-l};\n        }\n    }\n\
    \    return {BlockDecision::no,0,0,0};\n}\nstruct ExchangedBlocks{int left,right,length;};\
    \ // two nonoverlapping blocks; zero length means identity\ntemplate<class T>\
    \ std::optional<ExchangedBlocks> equal_length_block_exchange(const std::vector<T>&\
    \ p,const std::vector<T>& q){\n    if(p.size()!=q.size())return {};\n    int n=detail::size(p.size()),f=0;while(f<n&&p[f]==q[f])++f;\n\
    \    if(f==n)return ExchangedBlocks{0,0,0};\n    int g=n;while(g>f&&p[g-1]==q[g-1])--g;\n\
    \    auto a=detail::literal_lcp(p,f,q),b=detail::literal_lcp(q,f,p);\n    std::vector<int>\
    \ bad(n+1);\n    for(int i=0;i<n;++i)bad[i+1]=bad[i]+int(!(p[i]==q[i]));\n   \
    \ for(int k=1;k<=(g-f)/2;++k){int j=g-k;\n        if(a[j]>=k&&b[j]>=k&&bad[j]==bad[f+k])return\
    \ ExchangedBlocks{f,j,k};}\n    return {};\n}\ntemplate<class T> std::optional<std::vector<int>>\
    \ one_subsequence_reversal(const std::vector<T>& p,const std::vector<T>& q){\n\
    \    if(p.size()!=q.size())return {};\n    int n=detail::size(p.size());std::vector<int>\
    \ ids;\n    for(int i=0;i<n;++i)if(!(p[i]==q[i]))ids.push_back(i);\n    for(std::size_t\
    \ i=0;i<ids.size();++i)if(!(p[ids[i]]==q[ids[ids.size()-1-i]]))return {};\n  \
    \  return ids;\n}\n\n// Swapping arbitrary positions i,j costs |i-j|; minimum\
    \ price and a doubly optimal optional witness.\ninline std::uint64_t distance_priced_swap_cost(const\
    \ std::vector<int>& p) {\n    detail::permutation(p);std::uint64_t ret=0;for(int\
    \ i=0;i<static_cast<int>(p.size());++i)if(p[i]>i)ret+=p[i]-i;\n    return ret;\n\
    }\ninline std::vector<Swap> distance_priced_swap_plan(std::vector<int> p){\n \
    \   detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<unsigned\
    \ char> seen(n);\n    std::vector<int> roots;for(int i=0;i<n;++i)if(!seen[i]){\n\
    \        roots.push_back(i);for(int v=i;!seen[v];v=p[v])seen[v]=1;}\n    std::vector<Swap>\
    \ out;\n    while(!roots.empty()){int v=roots.back();roots.pop_back();if(p[v]==v)continue;\n\
    \        int j=n;\n        for(int i=v;;){if(p[i]<i)j=std::min(j,i);i=p[i];if(i==v)break;}\n\
    \        int i=v;\n        while(!(p[j]<=i&&i<j&&p[i]>=j))i=p[i];\n        std::swap(p[i],p[j]);out.emplace_back(i,j);roots.push_back(i);roots.push_back(j);\n\
    \    }\n    return out;\n}\n\n// source labels are free to permute, and at each\
    \ position the single forbidden label is given by banned.\ntemplate<class T> std::optional<std::vector<int>>\
    \ avoid_forbidden_positions(const std::vector<T>& source,\n                  \
    \                                                          const std::vector<T>&\
    \ banned){\n    if(source.size()!=banned.size())return {};\n    const int n=detail::size(source.size());if(!n)return\
    \ std::vector<int>{};\n    std::vector<int> a(n),b(n),out(n);std::iota(a.begin(),a.end(),0);std::iota(b.begin(),b.end(),0);\n\
    \    std::stable_sort(a.begin(),a.end(),[&](int i,int j){return banned[i]<banned[j];});\n\
    \    std::stable_sort(b.begin(),b.end(),[&](int i,int j){return source[i]<source[j];});\n\
    \    int shift=0,i=0,j=0;\n    while(i<n&&j<n){\n        if(banned[a[i]]<source[b[j]]){++i;continue;}if(source[b[j]]<banned[a[i]]){++j;continue;}\n\
    \        int r=i+1,s=j+1;while(r<n&&!(banned[a[i]]<banned[a[r]]))++r;\n      \
    \  while(s<n&&!(source[b[j]]<source[b[s]]))++s;\n        if(r-i+s-j>n)return {};\n\
    \        shift=std::max(shift,r-j);i=r;j=s;\n    }\n    for(int k=0;k<n;++k)out[a[(k+shift)%n]]=b[k];\n\
    \    return out;\n}\ntemplate<class T> std::optional<std::vector<T>> space_equal_labels(const\
    \ std::vector<T>& a,int gap){\n    if(gap<0)throw std::invalid_argument(\"negative\
    \ separation\");\n    const int n=detail::size(a.size());if(gap<=1||!n)return\
    \ a;\n    std::map<T,int> count;for(const auto& x:a)++count[x];\n    std::vector<T>\
    \ keys;std::priority_queue<Swap> ready;int max=0,ties=0;\n    for(const auto&\
    \ [x,k]:count){ready.emplace(k,static_cast<int>(keys.size()));keys.push_back(x);\n\
    \        if(k>max){max=k;ties=1;}else if(k==max)++ties;}\n    if(static_cast<std::int64_t>(max-1)*gap+ties>n)return\
    \ {};\n    struct Wait{std::int64_t time;int rem,id;};std::deque<Wait> wait;std::vector<T>\
    \ out;out.reserve(n);\n    for(int i=0;i<n;++i){while(!wait.empty()&&wait.front().time<=i){auto\
    \ w=wait.front();wait.pop_front();ready.emplace(w.rem,w.id);}\n        if(ready.empty())throw\
    \ std::logic_error(\"cooldown schedule invariant\");\n        auto [rem,id]=ready.top();ready.pop();out.push_back(keys[id]);if(rem>1)wait.push_back({static_cast<std::int64_t>(i)+gap,rem-1,id});}\n\
    \    return out;\n}\nstruct AdvantageOrder{std::vector<int> source_order;int wins;};\n\
    template<class T> AdvantageOrder advantage_permutation(const std::vector<T>& a,const\
    \ std::vector<T>& targets){\n    if(a.size()!=targets.size())throw std::invalid_argument(\"\
    length mismatch\");\n    const int n=detail::size(a.size());std::vector<int> x(n),y(n),assign(n);\n\
    \    std::iota(x.begin(),x.end(),0);std::iota(y.begin(),y.end(),0);\n    std::stable_sort(x.begin(),x.end(),[&](int\
    \ i,int j){return a[i]<a[j];});\n    std::stable_sort(y.begin(),y.end(),[&](int\
    \ i,int j){return targets[i]<targets[j];});\n    int l=0,r=n-1;for(int i:x){if(targets[y[l]]<a[i])assign[y[l++]]=i;else\
    \ assign[y[r--]]=i;}\n    return {std::move(assign),l};\n}\ninline std::vector<int>\
    \ least_descent_pattern(std::string_view pattern){\n    const int n=detail::size(pattern.size())+1;std::vector<int>\
    \ p(n);std::iota(p.begin(),p.end(),0);\n    for(int i=0;i<n-1;){if(pattern[i]=='<'||pattern[i]=='?'){++i;continue;}\n\
    \        if(pattern[i]!='>')throw std::invalid_argument(\"pattern must be <, >,\
    \ or ?\");\n        int j=i;while(j<n-1&&pattern[j]=='>')++j;std::reverse(p.begin()+i,p.begin()+j+1);i=j;}\n\
    \    return p;\n}\ninline std::vector<Swap> bound_permutation_cycle_lengths(const\
    \ std::vector<int>& p,int cap){\n    detail::permutation(p);if(cap<=0)throw std::invalid_argument(\"\
    positive cap required\");\n    std::vector<unsigned char> seen(p.size());std::vector<Swap>\
    \ out;\n    for(int i=0;i<static_cast<int>(p.size());++i)if(!seen[i]){\n     \
    \   std::vector<int> cycle;for(int v=i;!seen[v];v=p[v]){seen[v]=1;cycle.push_back(v);}\n\
    \        for(std::size_t k=static_cast<std::size_t>(cap);k<cycle.size();k+=static_cast<std::size_t>(cap))\n\
    \            out.emplace_back(cycle[k-1],cycle.back());}\n    return out;\n}\n\
    template<class T> int longest_equal_run_one_swap(const std::vector<T>& a){\n \
    \   const int n=detail::size(a.size());std::map<T,std::vector<int>> occ;\n   \
    \ for(int i=0;i<n;++i)occ[a[i]].push_back(i);\n    int best=0;\n    for(const\
    \ auto& entry:occ){const auto& p=entry.second;const int m=static_cast<int>(p.size());\n\
    \        for(int r=0,l=0;r<m;++r){while(p[r]-p[l]-(r-l)>1)++l;best=std::max(best,std::min(m,r-l+2));}}\n\
    \    return best;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/BlockRearrangementPlans.hpp
  requiredBy:
  - tests/sequence_transforms/block_rearrangement_plans.cpp
  timestamp: '2026-12-25 02:12:37+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BlockRearrangementPlans.hpp
layout: document
title: "\u30D6\u30ED\u30C3\u30AF\u79FB\u52D5\u30FB\u914D\u7F6E\u5236\u7D04\u30FB\u8DDD\
  \u96E2\u8AB2\u91D1\u306E\u4E26\u3079\u66FF\u304810\u7A2E"
---

名前空間 `eez::daily::arrangement`。位置は0始まり、区間は半開。添字の置換は $[0,N)$ 上で、入力長上限は $10^8$。

~~~cpp
#include "daily/algorithm/BlockRearrangementPlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto plan=one_adjacent_block_interchange(std::vector<int>{1,2,3},std::vector<int>{2,3,1});
    assert(plan.status==BlockDecision::yes);
    assert(distance_priced_swap_cost({2,0,1})==2);
}
~~~

<a id="interchange-unknown-adjacent-blocks"></a>

## 境界の分からない2連続ブロックを入れ替える

2列について、どこかの連続した AB を BA に高々1回入れ替えて一致させる。A と B の長さ・境界は未知で、重複値を許す。

`one_adjacent_block_interchange(p,q,max_left_candidates)`：実際の3境界、不可、または指定上限で未確定。

初めて異なる位置 $f$ と最後の不一致の直後 $g$ を求める。左端 $l\le f$ を固定し、中点 $m=l+a$、後半長 $b$ と置く。外側一致から $m+b\ge g$、前半の一致から $b\le\mathop{\rm lcp}(Q_l,P_m)$、後半の一致から $\mathop{\rm lcp}(P_l,Q_{l+b})\ge a$。2列の LCP を各 $l$ で Z 法により一括計算する。$a$ の増加順に長さ不足の開始位置を successor DSU で削除し、許される $b$ の区間の左端から最初の候補だけを検査すればよい。`max_left_candidates` は調べる左端の数で、省略時は制限なし。$C$ 個調べると時間 $O(N+C N\log N)$、空間 $O(N)$（successor の片親圧縮だけによる保守的償却上界）。$P=Q$ は空操作。上限切れは `unknown` で `no` ではない。

<a id="exchange-two-equal-length-blocks"></a>

## 離れていてもよい等長2区間を交換する

2列に対し、間の部分を動かさず、重ならない等長2区間の中身だけを一度交換して一致させる。

`equal_length_block_exchange(p,q)`：可能なら最短のブロック長と2つの開始位置。

交換された2ブロックの先頭が変化しないなら、対応する両先頭が等しいので両ブロックから同時に1個削れる。末尾も同様。最短解では第1ブロックの左端は最初の不一致、第2ブロックの右端は最後の不一致の直後。長さを小さい順に試し、Z法の LCP 2本と不一致数累積和で交差一致と中間の一致を検査。時間・空間 $O(N)$。

<a id="reverse-one-chosen-subsequence"></a>

## 選んだ部分列だけを1回逆順にする

どの添字を選んでもよいが、選んだ部分列全体を一度だけ逆順にして目標と一致させる。

`one_subsequence_reversal(p,q)`：最小個数の変更対象位置。連続区間には限らない。

選択位置の両端から組を作ると、同じ値の交換は両位置を一緒に除いても結果は同じ。それ以外の2位置はともに不一致。したがって不一致位置だけを選んで逆にした結果が目標と等しいことが必要十分。時間 $O(N)$、空間 $O(D)$（不一致数 $D$）。

<a id="sort-priced-by-index-distance"></a>

## 交換位置の距離を払う最安整列

相異なるラベルの置換を任意交換で整列する。位置 i,j を交換するたびに添字差を支払う。

`distance_priced_swap_cost(p) / distance_priced_swap_plan(p)`：最小価格は線形時間。必要なら最小価格かつ最小手数の手順も復元。

距離の総和の半分、すなわち $\sum_i\max(0,p_i-i)$ が下界。非自明な1サイクルで、$p_j<j$ なる最小位置 $j$ を取る。このサイクルの $[p_j,j)$ 内の位置 $i$ はすべて $p_i\ge i$。$p_j$ は $j$ に使用済みなので、鳩の巣原理からそのうち1つは $p_i\ge j$（値も同じサイクル内）。この $i,j$ の交換は両要素を目標へ進め、下界をちょうど $j-i$ 減らす。同一サイクル内の交換なのでサイクル数もちょうど1増える。価格は $O(N)$ 時間、手順はこの構成で最悪 $O(N^2)$ 時間、空間はいずれも $O(N)$。

<a id="arrange-avoiding-forbidden-label"></a>

## 各位置の禁止値を避けて並べ替える

元列の重複を保って自由に並べ替え、どの位置の値も指定された禁止列の同位置の値と異なる並びを作る。

`avoid_forbidden_positions(source,banned)`：可否と元要素の添字列。

ある値の元列と禁止列での総出現数が $N$ を超えれば不可能。そうでなければ両列を安定ソートし、各共通値の禁止側区間 $[L_a,R_a)$ と供給側の区間 $[L_b,R_b)$ に対し、シフト $s=\max(0,\max(R_a-L_b))$ を使って供給側を右へ動かす。各供給区間は対応する禁止区間の右で始まり、1周後の同じ禁止区間の左で終わる。後者はすべての値対 $u,v$ に対する $R_a(u)-L_b(u)\le N+L_a(v)-R_b(v)$ による。等値なら出現数条件、異値なら両側の整列順から一方の範囲差は非正、他方は高々 $N$。時間 $O(N\log N)$、空間 $O(N)$。

<a id="space-repeated-labels"></a>

## 同じ値どうしを指定距離以上離して並べる

元列の多重集合を保つ並べ替えで、同じ値の位置差がすべて K 以上となるものを作る。

`space_equal_labels(p,gap)`：可否と構成列。空き枠の追加はできない。

最大頻度 $f$、それに並ぶ値の種類数 $t$ に対し、$K>1$ なら $(f-1)K+t\le N$ が必要十分。最大頻度の記号が作る $f-1$ 個の長さ $K$ の区画と最後の $t$ 個が下界を与える。構成は一定クールダウンの単位ジョブ順序：使える中で残数最大を取り、次に使用可能になる時刻に戻す。区画ごとに残数の大きい異なる種類から埋める貪欲と同じ順序になり、最後以外が埋まらないのは上記下界に空きが必要な場合だけ。$K\le1$ は無制約。時間 $O(N\log(D+2))$、出力込み空間 $O(N)$。

<a id="maximize-strict-pairwise-wins"></a>

## 対応する値より真に大きい位置の個数を最大化する並べ替え

元列を並べ替え、対応する相手列の値より真に大きい位置をできるだけ多く作る。

`advantage_permutation(p,targets)`：最大勝数と元要素の割り当て。

双方を昇順に見る。最小の未割当の味方で最小の相手に勝てるなら組み、勝てないなら最大の相手に当てる。前者ではその勝ちを使わない最適割当から味方を交換しても勝数を減らさず、後者ではどう割り当ててもその味方は勝てない。時間 $O(N\log N)$、空間 $O(N)$。

<a id="least-permutation-with-comparison-pattern"></a>

## 指定の大小パターンを持つ辞書順最小置換

隣接する要素どうしの条件列 <, >, ? に対し、条件を満たす辞書順最小の置換を作る。

`least_descent_pattern(pattern)`：実際の置換。? は大小を問わない。

連続した $k$ 個の `>` が始まる位置では、右に $k$ 個のより小さい値を残す必要がある。最小の未使用値から $k+1$ 個を降順に使えばその位置を最小化でき、次の境界をまたぐ昇順も自動で満たす。恒等置換の下降区間だけを反転すればよい。時間・出力込み空間 $O(N)$。

<a id="cap-cycle-lengths-by-swaps"></a>

## 置換の全サイクル長を K 以下にする最小交換回数

置換の2位置の行き先を交換して、全サイクル長を K 以下にする最小交換列を求める。

`bound_permutation_cycle_lengths(p,cap)`：任意交換の最短手順。目標置換は固定しない。

$K>0$。各サイクル長 $s$ に対し $\lceil s/K\rceil-1$ を足したポテンシャルを考える。2サイクルの結合ではこの値は減らず、1サイクルの分割でも高々1しか減らない。サイクルの先頭から長さ $K$ の部分を順に1交換で切り離せば下界に一致する。時間・空間 $O(N)$。

<a id="longest-equal-run-one-swap"></a>

## 任意交換高々1回後の最長同値連続区間

元列内の2位置を高々1回交換し、全要素が等しい連続区間の最大長を求める。

`longest_equal_run_one_swap(p)`：最大長。値は重複可。

値ごとに元の出現位置を見る。1回の交換で埋められる内部の穴は高々1つなので、出現位置の両端間で別値が高々1個の窓を取る。窓内の当該値が $k$ 個なら、外の同じ値があれば穴埋めまたは端伸長で $k+1$、なければ最大 $k$（穴があれば端を1個使う）。全出現頻度で上限を切り、二本のポインタで最大化。時間 $O(N\log(D+2))$、空間 $O(N)$。

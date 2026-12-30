---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_03.cpp
    title: tests/sequence_perm2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_03_samples.cpp
    title: tests/sequence_perm2_03_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderQueries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationOrderQueries.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderQueries.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderQueries.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"../data-structure/WaveletMatrix.hpp\"\
    \n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cstdint>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #include <vector>\n\nnamespace eez::daily::arrangement {\nstruct FixedPermutationOrbitMinimum\
    \ {\n    std::vector<int> values;\n    std::vector<std::pair<int,int>> shift_by_cycle_minimum;\
    \ // (minimum index, exponent modulo cycle length)\n};\n\n// Repeatedly replace\
    \ values[i] by values[p[i]], with a single exponent for all cycles.\ninline FixedPermutationOrbitMinimum\
    \ minimum_fixed_permutation_orbit(const std::vector<int>& p,\n        const std::vector<int>&\
    \ values) {\n    detail::permutation(p);detail::permutation(values);\n    int\
    \ n=int(p.size());if(int(values.size())!=n)throw std::invalid_argument(\"orbit\
    \ size mismatch\");\n    std::vector<int> spf(n+1),power(n+1,1),residue(n+1);\n\
    \    for(int i=2;i<=n;++i)if(!spf[i])\n        for(int j=i;j<=n;j+=i)if(!spf[j])spf[j]=i;\n\
    \    FixedPermutationOrbitMinimum result{values,{}};std::vector<unsigned char>\
    \ visited(n);\n    for(int start=0;start<n;++start)if(!visited[start]) {\n   \
    \     std::vector<int> cycle;\n        for(int i=start;!visited[i];i=p[i]){visited[i]=1;cycle.push_back(i);}\n\
    \        int len=int(cycle.size()),left=len;std::vector<std::pair<int,int>> primes;\n\
    \        while(left>1){int prime=spf[left],q=1;do{q*=prime;left/=prime;}while(left%prime==0);primes.emplace_back(prime,q);}\n\
    \        int chosen=-1;\n        for(int s=0;s<len;++s) {\n            if(chosen>=0&&values[cycle[s]]>=values[cycle[chosen]])continue;\n\
    \            bool ok=true;\n            for(auto [prime,q]:primes) {\n       \
    \         int common=std::min(q,power[prime]);\n                if(s%common!=residue[prime]%common){ok=false;break;}\n\
    \            }\n            if(ok)chosen=s;\n        }\n        if(chosen<0)throw\
    \ std::logic_error(\"inconsistent cycle residues\");\n        for(auto [prime,q]:primes)if(q>power[prime]){power[prime]=q;residue[prime]=chosen%q;}\n\
    \        for(int i=0;i<len;++i)result.values[cycle[i]]=values[cycle[(i+chosen)%len]];\n\
    \        result.shift_by_cycle_minimum.emplace_back(start,chosen);\n    }\n  \
    \  return result;\n}\n\n// Among all supplied Q, maximize the prefix with Q[P[i]]=i\
    \ for each P.\ninline std::vector<int> maximum_identity_composition_prefixes(const\
    \ std::vector<std::vector<int>>& perms) {\n    int m=detail::size(perms.size());if(!m)return\
    \ {};\n    int n=detail::size(perms.front().size());\n    if(std::uint64_t(m)*n>100000000)throw\
    \ std::length_error(\"composition trie entry limit\");\n    std::vector<std::map<int,int>>\
    \ trie(1);\n    for(const auto& p:perms) {\n        detail::permutation(p);if(int(p.size())!=n)throw\
    \ std::invalid_argument(\"different permutation sizes\");\n        std::vector<int>\
    \ q(n);for(int i=0;i<n;++i)q[p[i]]=i;\n        int v=0;\n        // A query P\
    \ must match the inverse of some input Q.\n        for(int x:q) {\n          \
    \  auto [it,fresh]=trie[v].try_emplace(x,int(trie.size()));\n            int next=it->second;\n\
    \            if(fresh)trie.emplace_back();\n            v=next;\n        }\n \
    \   }\n    std::vector<int> ans(m);\n    for(int i=0;i<m;++i){\n        int v=0;\n\
    \        for(int x:perms[i]) {auto it=trie[v].find(x);if(it==trie[v].end())break;v=it->second;++ans[i];}\n\
    \    }\n    return ans;\n}\n\nstruct ReverseBlockReorderResult {std::vector<int>\
    \ values;Interval reversed;}; // [l,r)\n// Choose nonempty [l,r), concatenate\
    \ suffix, reversed selected block, prefix.\ninline ReverseBlockReorderResult largest_single_reversed_block_reorder(const\
    \ std::vector<int>& p) {\n    detail::permutation(p);int n=int(p.size());if(!n)throw\
    \ std::invalid_argument(\"nonempty block required\");\n    if(n==1)return {p,{0,1}};\n\
    \    int at=int(std::max_element(p.begin()+1,p.end())-p.begin());\n    auto candidate=[&](int\
    \ r) {\n        int l=r-1;\n        while(l>0&&p[l-1]>p.front())--l;\n       \
    \ ReverseBlockReorderResult out;out.reversed={l,r};out.values.reserve(n);\n  \
    \      out.values.insert(out.values.end(),p.begin()+r,p.end());\n        for(int\
    \ i=r;i>l;--i)out.values.push_back(p[i-1]);\n        out.values.insert(out.values.end(),p.begin(),p.begin()+l);\n\
    \        return out;\n    };\n    auto ans=candidate(at);\n    if(at==n-1) {auto\
    \ alt=candidate(n);if(ans.values<alt.values)ans=std::move(alt);}\n    return ans;\n\
    }\n\n// Input length N, values in [0,N). Return answer for all K=1,...,N:\n//\
    \ the length-(N-K+1) sliding window minima form a permutation of [0,N-K+1).\n\
    inline std::vector<bool> permutation_sliding_minimum_profile(const std::vector<int>&\
    \ a) {\n    int n=detail::size(a.size());std::vector<int> count(n);\n    for(int\
    \ x:a){if(x<0||x>=n)throw std::invalid_argument(\"sliding minima label range\"\
    );++count[x];}\n    std::vector<bool> ans(n);if(!n)return ans;\n    ans[0]=std::all_of(count.begin(),count.end(),[](int\
    \ x){return x==1;});\n    int l=0,r=n,minimum=0;\n    for(int m=1;m<n;++m) {\n\
    \        while(minimum<n&&count[minimum]==0)++minimum;\n        if(minimum!=m-1)break;\n\
    \        ans[n-m]=true;\n        if(count[minimum]!=1)break;\n        if(a[l]==minimum)++l;\n\
    \        else if(a[r-1]==minimum)--r;\n        else break;\n        --count[minimum];\n\
    \    }\n    return ans;\n}\n\nstruct MoveToFrontRanks {std::vector<int> previous_ranks,final_order;};\n\
    inline MoveToFrontRanks move_to_front_query_ranks(int n,const std::vector<int>&\
    \ queries) {\n    int q=detail::size(queries.size());if(n<0||n>100000000)throw\
    \ std::invalid_argument(\"initial length\");\n    FenwickTree<int> bit(std::size_t(n)+q);std::vector<int>\
    \ pos(n);\n    for(int i=0;i<n;++i){pos[i]=q+i;bit.add(pos[i],1);}\n    MoveToFrontRanks\
    \ out;out.previous_ranks.reserve(q);\n    for(int x:queries) {\n        if(x<0||x>=n)throw\
    \ std::invalid_argument(\"front query label\");\n        out.previous_ranks.push_back(bit.prefix_sum(pos[x]));bit.add(pos[x],-1);pos[x]=--q;bit.add(pos[x],1);\n\
    \    }\n    out.final_order.resize(n);for(int i=0;i<n;++i)out.final_order[bit.prefix_sum(pos[i])]=i;\n\
    \    return out;\n}\n\n// Every operation swaps a pair i<j exactly once. Multiplicity\
    \ of equal results\n// is retained in the lexicographic rank; kth returns any\
    \ pair realizing it.\nclass RankedSingleSwapIndex {\n    using U=std::uint64_t;\n\
    \    std::vector<int> a_;\n    WaveletMatrix<int> wm_;\n    std::vector<U> improving_,worsening_;\n\
    \    std::map<int,std::vector<int>> where_;\n    std::optional<Swap> equal_pair_;\n\
    \    U equal_=0;\npublic:\n    explicit RankedSingleSwapIndex(std::vector<int>\
    \ a):a_(std::move(a)),wm_(a_) {\n        int n=detail::size(a_.size());improving_.assign(n+1,0);worsening_.assign(n+1,0);\n\
    \        for(int i=0;i<n;++i) {\n            where_[a_[i]].push_back(i);\n   \
    \         if(!equal_pair_&&where_[a_[i]].size()>1)equal_pair_=Swap{where_[a_[i]].front(),i};\n\
    \            U low=wm_.count_less(i+1,n,a_[i]),eq=wm_.count(i+1,n,a_[i]);\n  \
    \          improving_[i+1]=improving_[i]+low;equal_+=eq;\n            worsening_[i+1]=worsening_[i]+U(n-i-1)-low-eq;\n\
    \        }\n    }\n    U size() const{return improving_.back()+equal_+worsening_.back();}\n\
    \    std::optional<Swap> kth(U k) const {\n        if(k>=size())return std::nullopt;\n\
    \        int n=int(a_.size()),i;bool down=k<improving_.back();\n        if(down)i=int(std::upper_bound(improving_.begin(),improving_.end(),k)-improving_.begin())-1;\n\
    \        else {\n            k-=improving_.back();if(k<equal_)return equal_pair_;\n\
    \            k-=equal_; U from_end=worsening_.back()-1-k;\n            i=int(std::upper_bound(worsening_.begin(),worsening_.end(),from_end)-worsening_.begin())-1;\n\
    \            k-=worsening_.back()-worsening_[i+1];\n        }\n        if(down)k-=improving_[i];\n\
    \        else k+=wm_.count_less(i+1,n,a_[i])+wm_.count(i+1,n,a_[i]);\n       \
    \ int v=wm_.kth(i+1,n,std::size_t(k));auto const& occ=where_.at(v);\n        U\
    \ offset=k-wm_.count_less(i+1,n,v);\n        auto first=std::upper_bound(occ.begin(),occ.end(),i);\n\
    \        int j=down?*(occ.end()-1-std::ptrdiff_t(offset)):*(first+std::ptrdiff_t(offset));\n\
    \        return Swap{i,j};\n    }\n};\n\nstruct RangeSortStep {int l,r;bool descending;};\n\
    inline int track_value_after_range_sorts(const std::vector<int>& p,int x,const\
    \ std::vector<RangeSortStep>& steps) {\n    detail::permutation(p);int n=int(p.size());if(x<0||x>=n)throw\
    \ std::invalid_argument(\"target label\");\n    std::map<int,int> runs;\n    for(int\
    \ i=0;i<n;++i) {\n        int kind=(p[i]>x)?2:(p[i]==x?1:0);\n        if(!i||runs.rbegin()->second!=kind)runs[i]=kind;\n\
    \    }\n    runs[n]=-1;\n    auto split=[&](int i){auto it=runs.lower_bound(i);if(it!=runs.end()&&it->first==i)return\
    \ it;\n        return runs.emplace_hint(it,i,std::prev(it)->second);};\n    for(auto\
    \ [l,r,descending]:steps) {\n        if(l<0||l>r||r>n)throw std::out_of_range(\"\
    range sort\");\n        if(l==r)continue;\n        auto right=split(r),left=split(l);std::array<int,3>\
    \ count{};\n        for(auto it=left;it!=right;++it)count[it->second]+=std::next(it)->first-it->first;\n\
    \        runs.erase(left,right);int at=l;\n        for(int j=0;j<3;++j){int kind=descending?2-j:j;if(count[kind]){runs[at]=kind;at+=count[kind];}}\n\
    \    }\n    for(auto [i,kind]:runs)if(kind==1)return i;\n    throw std::logic_error(\"\
    range sort lost target\");\n}\n\n// Choose a permutation of [0,2*n-1) whose repeated\
    \ simultaneous overlapping\n// median-of-three reduction has the requested final\
    \ singleton.\ninline std::optional<std::vector<int>> construct_median_pyramid(int\
    \ n,int target) {\n    if(n<1||n>50000000)throw std::invalid_argument(\"median\
    \ pyramid half-size\");\n    int len=2*n-1;if(target<0||target>=len)throw std::invalid_argument(\"\
    median top\");\n    if(n==1)return std::vector<int>{0};\n    if(target==0||target==len-1)return\
    \ std::nullopt;\n    if(n==2)return std::vector<int>{0,1,2};\n    std::vector<int>\
    \ p(len,-1);std::array<int,4> core;\n    if(target>=2)core={target-1,target,target+1,target-2};\n\
    \    else core={target+1,target,target-1,target+2};\n    std::vector<unsigned\
    \ char> used(len);\n    for(int i=0;i<4;++i){p[n-3+i]=core[i];used[core[i]]=1;}\n\
    \    int v=0;for(int& x:p)if(x<0){while(used[v])++v;x=v;used[v++]=1;}\n    return\
    \ p;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/data-structure/WaveletMatrix.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationOrderQueries.hpp
  requiredBy:
  - tests/sequence_perm2_03_samples.cpp
  - tests/sequence_perm2_03.cpp
  timestamp: '2026-12-27 03:04:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationOrderQueries.hpp
layout: document
title: "\u7F6E\u63DB\u306E\u53CD\u5FA9\u30FB\u9806\u4F4D\u30FB\u533A\u9593\u6574\u5217\
  \u306E\u7167\u4F1A"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrderQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = minimum_fixed_permutation_orbit({1,2,0},{2,0,1});
    assert(p.values==std::vector<int>({0,1,2}));
    RankedSingleSwapIndex idx({1,0,2});
    assert(idx.kth(0)==Swap(0,1));
}
~~~

<a id="least-fixed-permutation-repetition"></a>

## 指定位置置換の反復で辞書順最小

位置の置換 P と値の置換 A が与えられる。全位置を同時に A[i]←A[P[i]] とする同じ操作の反復により得られる辞書順最小の列を求める。

`minimum_fixed_permutation_orbit(p,values)`：辞書順最小列 values と各サイクルの最小添字・共通反復数のその長さでの剰余 shift_by_cycle_minimum。

最初に未確定の位置を含むサイクルを小さい添字順に処理する。長さ $L$ のサイクル内の移動量は全体の反復数 $T$ の $L$ における剰余。既に確定した合同条件と矛盾しない候補からその最初の位置が最小になる移動量を選ぶ。素数ごとに最大素数冪と剰余を保存すれば整合判定でき、中国剰余定理で延長可能。値が全て異なるのでその位置が決まればサイクル内の移動量も一意。時間 $O(N\log N)$、空間 $O(N)$。 [ABC371 G](https://atcoder.jp/contests/abc371/tasks/abc371_g)。

<a id="maximum-identity-prefix-composition"></a>

## 二置換積が恒等になる接頭辞の最長長

M 本の長さ N の置換が与えられる。各置換 P について、与えられたどれかの Q との積 Q[P[i]] が i に一致する最長接頭辞長を最大化する。

`maximum_identity_composition_prefixes(perms)`：各 P の最大の接頭辞長。入力総要素数の上限100000000。

条件 $Q[P_i]=i$ は $P_i=Q^{-1}_i$ と同値。全置換の逆写像を整数Trieへ入れ、各元置換を根から辿り続けられる長さを求める。時間 $O(MN\log N)$、空間 $O(MN)$。[CF1792 D](https://codeforces.com/problemset/problem/1792/D)。

<a id="largest-reverse-and-block-reorder-once"></a>

## 区間反転と外側ブロック交換で辞書順最大

置換 P に1回限り、非空区間 [l,r) を反転した後、外側の接頭辞と接尾辞を入れ替える。得られる辞書順最大の結果を求める。

`largest_single_reversed_block_reorder(p)`：最大列 values と選択半開区間 reversed。

先頭にできる最大値は元の先頭以外の最大値。従って反転区間の右端はその直前か（最大値が元の末尾なら）末尾自身に限られる。右端固定で、反転部の次項 $P_{l-1}$ と元の先頭 $P_0$ を比較し、継続した方が大きい間だけ左端を伸ばす。値が相異なるためその比較で最善が確定する。時間・空間 $O(N)$。[CF1833 D](https://codeforces.com/problemset/problem/1833/D)。

<a id="sliding-minimum-permutation-window-profile"></a>

## 全区間最小値列が順列になる区間長を列挙

値が0から N−1 の範囲の整数列が与えられる。それぞれの窓長 K で全長 K 区間の最小値を列にし、それが0から N−K の置換になるかを判定する。

`permutation_sliding_minimum_profile(a)`：ans[K−1] が各窓長の判定（K=1,…,N）。

窓長1は元列が置換か直接検査。窓長と出力長には $K+M=N+1$ の関係がある。$K,M\ge2$ で最小値がちょうど1つの窓の最小となるには、その値は唯一で列のどちらかの端に現れる必要がある。それを消して残りの値の下限を1上げ、出力長を1増やす候補を検査する。出現数と両端を管理し、次の残存最小値が必要値と一致するか調べる。時間・空間 $O(N)$。[CF1450 D](https://codeforces.com/problemset/problem/1450/D)。

<a id="move-to-front-permutation-query-ranks"></a>

## 値を先頭へ送る逐次クエリの直前順位

初期置換 0,…,N−1 と値クエリ列が与えられる。各回、指定値の現在位置を出力し、その値を取り出して先頭へ移動する。

`move_to_front_query_ranks(n,queries)`：各直前の0始まり順位 previous_ranks と最終順列 final_order。

初期列の左に Q 個の空き位置を確保し、各移動では旧位置を空に、新しい未使用位置を右から埋める。Fenwick木の現在の占有数の接頭辞和が、その値の0始まり順位。時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$。[LC1409](https://leetcode.com/problems/queries-on-a-permutation-with-key/)。

<a id="ranked-arbitrary-single-swap-index"></a>

## 任意の2添字を1回交換した結果の辞書順 K 番目

重複可能な整数列のすべての2位置 i<j を1度だけ交換した結果を多重集合として辞書順に並べる。K 番目の結果に対応する交換位置を複数回照会する。

`RankedSingleSwapIndex(a); kth(k)`：RankedSingleSwapIndex(a) の size() と kth(k)。0始まり多重順位、範囲外 nullopt。

元列を小さくする交換では、最初に変わる位置 $i$ の昇順、挿入値の昇順、同じ挿入値なら $j$ の降順。大きくする交換では $i$ の降順、挿入値の昇順、同値なら $j$ の昇順。同値交換はすべて元列になる。各 $i$ の小/大交換数をWavelet Matrixで求め累積順序を持ち、質問はグループ二分探索とsuffixのkth、同値位置表の選択で解決する。構築時間・空間 $O(N\log N)$、質問 $O(\log N)$。[ABC431 G](https://atcoder.jp/contests/abc431/tasks/abc431_g)。

<a id="track-label-under-range-sorts"></a>

## 任意区間の昇順降順ソート後の対象位置

置換 P、対象値 X、任意半開区間の昇順または降順ソートの時系列が与えられる。全ソート後の X の位置を求める。

`track_value_after_range_sorts(p,x,steps)`：X の0始まり最終位置。RangeSortStep は l,r,descending。

各値を X 未満・等しい・超過の3種類に置き換えても対象位置を失わない。連続同値の区間を順序付きmapで持ち、区間ソートは境界を分割して内部の長さを集計し、最大3区間に置換する。各ソートが新たに作る区間は高々定数個で、消される区間は合計 $O(N+Q)$。時間 $O((N+Q)\log(N+Q))$、空間 $O(N+Q)$、1質問の最悪時間は償却境界に従わない場合がある。[ABC237 G](https://atcoder.jp/contests/abc237/tasks/abc237_g)。

<a id="median-pyramid-permutation-construction"></a>

## 隣接3項の中央値による反復縮約の最終値を指定した順列

2N−1 個の異なる値を並べ、各段で重なる連続3項の中央値列に同時縮約する。長さ1の最終値が X になる置換を構成する。

`construct_median_pyramid(n,target)`：construct_median_pyramid(half_size,target) の0始まり置換または nullopt。

N=1 以外で最小・最大値は一意なので最初の中央値縮約で消える。内部値 X の近くの4値を中央に特定の順（X−1,X,X+1,X−2 など）で置くと、次の段の中央に X が2個隣接する。以降はその2値を含む連続3項の中央値が X となり、最終行まで中央に残る。残りは任意順、時間・空間 $O(N)$。[AGC006 B](https://atcoder.jp/contests/agc006/tasks/agc006_b)。

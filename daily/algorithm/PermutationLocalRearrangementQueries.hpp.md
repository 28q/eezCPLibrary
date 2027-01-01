---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_05.cpp
    title: tests/sequence_perm2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_05_samples.cpp
    title: tests/sequence_perm2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationLocalRearrangementQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationLocalRearrangementQueries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationLocalRearrangementQueries.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationLocalRearrangementQueries.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationLocalRearrangementQueries.hpp\n\
    #pragma once\n#include \"PermutationRestrictedMovePlans.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <set>\n#include <vector>\n\nnamespace eez::daily::arrangement {\n// Destroy\
    \ the condition that each consecutive requested label occurs in\n// increasing\
    \ position order and at distance <=d. Return shortest adjacent swaps.\ninline\
    \ std::optional<std::vector<int>> minimum_adjacent_swaps_to_break_bounded_subsequence(\n\
    \        const std::vector<int>& p,const std::vector<int>& subsequence,int d)\
    \ {\n    detail::permutation(p);int n=int(p.size());if(d<1)throw std::invalid_argument(\"\
    positive gap bound\");\n    std::vector<unsigned char> seen(n);\n    for(int x:subsequence){if(x<0||x>=n||seen[x])throw\
    \ std::invalid_argument(\"distinct subsequence labels\");seen[x]=1;}\n    if(subsequence.size()<2)return\
    \ std::nullopt;\n    auto pos=move_detail::inverse(p);int best=n+1,left=0,right=0;bool\
    \ widen=false;\n    for(int i=1;i<int(subsequence.size());++i){\n        int l=pos[subsequence[i-1]],r=pos[subsequence[i]],gap=r-l;\n\
    \        if(gap<=0||gap>d)return std::vector<int>{};\n        if(gap<best){best=gap;left=l;right=r;widen=false;}\n\
    \        if(d<n-1&&d+1-gap<best){best=d+1-gap;left=l;right=r;widen=true;}\n  \
    \  }\n    std::vector<int> out;\n    if(!widen){for(int i=right-1;i>=left;--i)out.push_back(i);}\n\
    \    else{int a=std::min(left,best);for(int i=left-1;i>=left-a;--i)out.push_back(i);\n\
    \        for(int i=right;i<right+best-a;++i)out.push_back(i);}\n    return out;\n\
    }\n\n// Circular listening starts at index 0. Delete the second of two consecutively\n\
    // heard items iff coprime, then forget all old listening history.\ninline std::vector<int>\
    \ circular_coprime_erasure_order(const std::vector<int>& a) {\n    int n=detail::size(a.size());for(int\
    \ x:a)if(x<=0)throw std::invalid_argument(\"positive playlist genre\");\n    std::vector<int>\
    \ next(n);std::set<int> bad;std::vector<int> out;if(!n)return out;\n    for(int\
    \ i=0;i<n;++i){next[i]=(i+1)%n;if(std::gcd(a[i],a[next[i]])==1)bad.insert(i);}\n\
    \    int current=0;\n    while(!bad.empty()){\n        auto it=bad.lower_bound(current);if(it==bad.end())it=bad.begin();\n\
    \        int u=*it,v=next[u];bad.erase(it);out.push_back(v);if(u==v)break;\n \
    \       bad.erase(v);next[u]=next[v];current=next[u];if(std::gcd(a[u],a[next[u]])==1)bad.insert(u);\n\
    \    }\n    return out;\n}\n\n// s[i] is the sum of position i over the N arrays\
    \ obtained by independently\n// sorting each prefix 1,2,...,N of the same unknown\
    \ binary array.\ninline std::optional<std::vector<int>> binary_array_from_prefix_sort_sums(const\
    \ std::vector<int>& s) {\n    int n=detail::size(s.size());if(!n)return std::vector<int>{};\n\
    \    std::int64_t sum=0;for(int x:s){if(x<0||x>n)return std::nullopt;sum+=x;}\n\
    \    if(sum%n)return std::nullopt;\n    int ones=int(sum/n),active=0;std::vector<int>\
    \ expires(n),a(n);\n    for(int i=n-1;i>=0;--i){\n        if(ones<0||ones>i+1)return\
    \ std::nullopt;\n        int value=s[i]-active;\n        if(i==0){if(value!=ones)return\
    \ std::nullopt;a[i]=ones;}\n        else if(value==i+(ones>0)&&ones>0)a[i]=1;\n\
    \        else if(value==(ones>0))a[i]=0;\n        else return std::nullopt;\n\
    \        if(ones){++active;++expires[i+1-ones];}\n        active-=expires[i];ones-=a[i];\n\
    \    }\n    return ones==0?std::optional<std::vector<int>>(std::move(a)):std::nullopt;\n\
    }\n\n// Two involutions: A exchanges all adjacent pairs (2i,2i+1);\n// B exchanges\
    \ the two equal halves. Return shortest words in these letters.\ninline std::optional<std::vector<int>>\
    \ minimum_global_pair_half_swap_sort(const std::vector<int>& p) {\n    detail::permutation(p);int\
    \ len=int(p.size());if(len%2)throw std::invalid_argument(\"even permutation required\"\
    );\n    if(!len)return std::vector<int>{};\n    int n=len/2;std::vector<int> product(len),cycle_id(len,-1),where(len);std::vector<std::vector<int>>\
    \ cycles;\n    auto A=[](int i){return i^1;};auto B=[&](int i){return i<n?i+n:i-n;};\n\
    \    for(int i=0;i<len;++i)product[i]=B(A(i));\n    for(int i=0;i<len;++i)if(cycle_id[i]<0){\n\
    \        int group=int(cycles.size());cycles.emplace_back();\n        for(int\
    \ j=i;cycle_id[j]<0;j=product[j]){cycle_id[j]=group;where[j]=int(cycles.back().size());cycles.back().push_back(j);}\n\
    \    }\n    int order=int(cycles.front().size());for(auto& c:cycles)if(int(c.size())!=order)throw\
    \ std::logic_error(\"global swap order\");\n    int best=2*len+1,begin=0;\n  \
    \  for(int odd=0;odd<=1;++odd){\n        int x=odd?A(p[0]):p[0];if(cycle_id[x]!=cycle_id[0])continue;\n\
    \        int k=(where[x]-where[0]+order)%order;bool ok=true;\n        for(int\
    \ i=0;i<len;++i){auto const& c=cycles[cycle_id[i]];int want=c[(where[i]+k)%order];if(odd)want=A(want);if(want!=p[i]){ok=false;break;}}\n\
    \        if(!ok)continue;\n        int forward=2*k+odd,backward=2*(order-k)-odd;\n\
    \        if(forward<best){best=forward;begin=0;}\n        if(backward<best){best=backward;begin=1;}\n\
    \    }\n    if(best>2*len)return std::nullopt;\n    std::vector<int> plan(best);for(int\
    \ i=0;i<best;++i)plan[i]=(begin+i)%2;return plan;\n}\n\nstruct PrefixSpanReorderResult\
    \ {std::uint64_t cost;std::vector<int> values;};\n// Choose order minimizing sum\
    \ over prefixes of (maximum-minimum).\ninline PrefixSpanReorderResult minimum_prefix_span_sum_reorder(std::vector<int>\
    \ a,int limit=5000) {\n    int n=detail::size(a.size());if(n>limit||n>10000)throw\
    \ std::length_error(\"prefix span quadratic limit\");\n    if(!n)return {0,{}};\n\
    \    std::sort(a.begin(),a.end());std::vector<std::uint64_t> dp(n);std::vector<unsigned\
    \ char> parent(std::size_t(n)*n);\n    auto id=[&](int l,int r){return std::size_t(l)*n+r;};\n\
    \    for(int len=2;len<=n;++len)for(int l=0,r=l+len-1;r<n;++l,++r){\n        if(dp[l+1]<dp[l]){parent[id(l,r)]=1;dp[l]=dp[l+1];}\n\
    \        dp[l]+=std::uint64_t(std::int64_t(a[r])-a[l]);\n    }\n    PrefixSpanReorderResult\
    \ out{dp[0],{}};\n    for(int l=0,r=n-1;l<=r;){if(l==r){out.values.push_back(a[l]);break;}if(parent[id(l,r)])out.values.push_back(a[l++]);else\
    \ out.values.push_back(a[r--]);}\n    std::reverse(out.values.begin(),out.values.end());return\
    \ out;\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationLocalRearrangementQueries.hpp
  requiredBy:
  - tests/sequence_perm2_05.cpp
  - tests/sequence_perm2_05_samples.cpp
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationLocalRearrangementQueries.hpp
layout: document
title: "\u5C40\u6240\u4EA4\u63DB\u30FB\u5FAA\u74B0\u6D88\u53BB\u30FB\u9806\u5E8F\u306E\
  \u5FA9\u5143\u3068\u6700\u9069\u5316"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationLocalRearrangementQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p=minimum_adjacent_swaps_to_break_bounded_subsequence({0,1,2},{0,2},2);
    assert(p && p->size()==2);
    assert(circular_coprime_erasure_order({2,3,4}).front()==1);
    assert(minimum_prefix_span_sum_reorder({1,3,4}).cost==4);
}
~~~

<a id="minimum-adjacent-swaps-to-break-bounded-subsequence"></a>

## 指定部分列の順序・隣接間隔制約を破る最少交換

置換 P と異なる指定ラベル列 X が与えられる。現在位置が X の順で増加し、連続する2ラベルの距離が D 以下という条件を、隣接交換で破る最小手数を求める。

`minimum_adjacent_swaps_to_break_bounded_subsequence(p,subsequence,d)`：隣接交換の左添字列、または条件を破れない nullopt。既に違反なら空。

連続ラベルの現距離を $g$ とすると両者の順序を逆にするには $g$ 手。距離を $D+1$ にするには $D+1-g$ 手で、余白が十分なのは $D<N-1$ の場合だけ。どれか1組を違反にすればよいのでこれらの最小を取り、必要なラベルを隣接交換で動かす。時間・空間 $O(N)$。[CF1778 B](https://codeforces.com/problemset/problem/1778/B)。

<a id="circular-coprime-successor-erasure-order"></a>

## 互いに素の連続2項を検出して後項を循環消去

正整数列 A を円環に置き、添字0から順に読み続ける。連続して読んだ2項の GCD が1なら後者を削除し、履歴を空にしてその次から読む。削除の順序を求める。

`circular_coprime_erasure_order(a)`：削除された元添字の列。未削除項が残る場合もある。

生存項の次添字リンクと、次項と互いに素な生存項の順序集合を持つ。現在の読取位置以降で最初の候補を取得し、なければ円環先頭へ戻る。削除後は高々一箇所のリンクと互いに素判定を更新して履歴をリセットする。値の最大を $V$ として時間 $O(N(\log N+\log V))$、空間 $O(N)$。[CF1483 B](https://codeforces.com/problemset/problem/1483/B)。

<a id="restore-binary-array-from-prefix-sort-sums"></a>

## 累積した接頭辞ソート列の和から二値列を復元

長さ N の二値列 A に対し、各 k=1,…,N で元列の長さ k の接頭辞だけを昇順ソートした列 B[k] を作る。各位置の N 列の総和 S を与え、元の二値列を復元する。

`binary_array_from_prefix_sort_sums(s)`：A または条件不一致の nullopt。

各 B[k] の1の数は不変なので $\sum_i S_i/N$ が全1個数。右から位置を処理し、既処理の接頭辞ソートによる1の寄与を区間加算の失効時刻として管理する。現在の位置では寄与を除くと、短い接頭辞を選んだ場合の元値と、この位置まで全部ソートした場合の末尾値だけが残る。この式で元値が一意に決まり、1個数を減らして次へ進む。時間・空間 $O(N)$。[CF1659 D](https://codeforces.com/problemset/problem/1659/D)。

<a id="minimum-alternating-global-pair-half-swaps"></a>

## 偶奇隣接対の同時交換と前半・後半交換による最小整列回数

偶数長の置換に対し、全ペア (0,1),(2,3),… を同時交換する操作 A と、前半・後半を同時交換する操作 B を許す。この2種の操作で整列する最小手数を求める。

`minimum_global_pair_half_swap_sort(p)`：最短操作列（0=A、1=B）または nullopt。

同じ操作2回は恒等なので最短列は交互。合成 $T=B\circ A$ は全サイクル長が同じ位置置換である。偶数長の操作列は $T^k$、奇数長は $A\circ T^k$ に帰着。位置0から必要な指数 $k$ を各形について一意に決め、全添字で整合性を確認して順方向・逆方向の長さの小さいものを復元する。時間・空間 $O(N)$。[CF1510 K](https://codeforces.com/problemset/problem/1510/K)。

<a id="minimum-sum-of-prefix-spans-over-reorders"></a>

## 接頭辞の最大最小差の総和を最小化する並べ替え

整数列 A を任意に並べ替え、非空接頭辞それぞれの最大値−最小値を足した総和を最小化する。

`minimum_prefix_span_sum_reorder(a,limit=5000)`：最小総和と最適列。既定 N≤5000、明示上限は10000まで。

並べ替え後の接頭辞で、現在の最大最小の間に未使用値があれば先にその値を使っても悪化しない。従ってソート済み列の連続区間だけを接頭辞として考えればよい。区間DP $f(l,r)=A_r-A_l+\min(f(l+1,r),f(l,r-1))$ の選択方向から復元する。時間・空間 $O(N^2)$。[CF1509 C](https://codeforces.com/problemset/problem/1509/C)。

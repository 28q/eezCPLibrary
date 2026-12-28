---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_11.cpp
    title: tests/sequence_perm2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_11_samples.cpp
    title: tests/sequence_perm2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationSwapCostProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationSwapCostProfiles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationSwapCostProfiles.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationSwapCostProfiles.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationSwapCostProfiles.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include \"InversionCount.hpp\"\
    \n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\nnamespace\
    \ eez::daily::arrangement {\n// Nonnegative, nondecreasing price per physical\
    \ adjacent edge.\ninline std::uint64_t minimum_increasing_edge_price_adjacent_sort(\n\
    \        const std::vector<int>& a,const std::vector<std::uint32_t>& prices){\n\
    \    int n=detail::size(a.size());if(prices.size()!=std::size_t(std::max(0,n-1))||!std::is_sorted(prices.begin(),prices.end()))throw\
    \ std::invalid_argument(\"edge prices\");\n    auto profile=eez::daily::inversion_profile(a);std::vector<std::uint64_t>\
    \ s(n+1);for(int i=0;i+1<n;++i)s[i+1]=s[i]+prices[i];\n    std::uint64_t total=0;for(int\
    \ i=0;i<n;++i){auto cost=s[i]-s[i-profile.greater_before[i]];\n        if(cost>std::numeric_limits<std::uint64_t>::max()-total)throw\
    \ std::overflow_error(\"adjacent sorting price\");\n        total+=cost;}\n  \
    \  return total;\n}\ninline std::uint64_t infinite_identity_swap_inversions(const\
    \ std::vector<std::pair<std::uint64_t,std::uint64_t>>& swaps){\n    using U=std::uint64_t;std::vector<U>\
    \ v;for(auto[a,b]:swaps){if(!a||!b)throw std::invalid_argument(\"infinite indices\
    \ 1-based\");v.push_back(a);v.push_back(b);}\n    std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());int\
    \ n=detail::size(v.size());std::vector<int> p(n);std::iota(p.begin(),p.end(),0);\n\
    \    for(auto[a,b]:swaps){int i=int(std::lower_bound(v.begin(),v.end(),a)-v.begin()),j=int(std::lower_bound(v.begin(),v.end(),b)-v.begin());std::swap(p[i],p[j]);}\n\
    \    U ans=eez::daily::inversion_count(p);for(int i=0;i<n;++i){int l=std::min(i,p[i]),r=std::max(i,p[i]);U\
    \ add=v[r]-v[l]-U(r-l);\n        if(add>std::numeric_limits<U>::max()-ans)throw\
    \ std::overflow_error(\"infinite inversion count overflow\");\n        ans+=add;}\n\
    \    return ans;\n}\ninline std::int64_t maximum_subarray_sum_after_bounded_arbitrary_swaps(const\
    \ std::vector<int>& a,int k){\n    int n=detail::size(a.size());if(!n||n>600||k<0)throw\
    \ std::invalid_argument(\"swap max-subarray input\");\n    std::vector<int> pos(n);std::iota(pos.begin(),pos.end(),0);std::sort(pos.begin(),pos.end(),[&](int\
    \ i,int j){return a[i]<a[j];});\n    std::int64_t best=std::numeric_limits<std::int64_t>::min();\n\
    \    for(int l=0;l<n;++l){std::int64_t sum=0;for(int r=l+1;r<=n;++r){sum+=a[r-1];auto\
    \ s=sum;int x=0,y=n-1;\n        for(int z=0;z<std::min({k,r-l,n-r+l});++z){while(x<n&&(pos[x]<l||pos[x]>=r))++x;while(y>=0&&pos[y]>=l&&pos[y]<r)--y;\n\
    \            if(x==n||y<0||a[pos[y]]<=a[pos[x]])break;\n            s+=std::int64_t(a[pos[y--]])-a[pos[x++]];}\n\
    \        best=std::max(best,s);\n    }}\n    return best;\n}\nstruct SignedInversionPlan\
    \ {std::uint64_t inversions{};std::vector<std::int64_t> signed_values;};\ninline\
    \ SignedInversionPlan minimum_signed_inversions_with_equal_magnitudes(const std::vector<int>&\
    \ a){\n    int n=detail::size(a.size());if(n>5000)throw std::invalid_argument(\"\
    signed inversion quadratic limit\");\n    std::vector<std::int64_t> mag(n);std::vector<int>\
    \ before(n),after(n);std::map<std::int64_t,std::vector<int>> groups;\n    for(int\
    \ i=0;i<n;++i){mag[i]=a[i];if(mag[i]<0)mag[i]=-mag[i];groups[mag[i]].push_back(i);}\n\
    \    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){if(mag[i]>mag[j])++after[i];if(mag[i]<mag[j])++before[j];}\n\
    \    SignedInversionPlan out;out.signed_values=mag;\n    for(auto&[v,g]:groups){\n\
    \        if(!v)continue;\n        int m=int(g.size());constexpr int inf=1000000000;std::vector<int>\
    \ dp(m+1,inf),next(m+1,inf);dp[0]=0;std::vector<std::vector<char>> take(m+1,std::vector<char>(m+1));\n\
    \        for(int i=0;i<m;++i){std::fill(next.begin(),next.end(),inf);for(int pos=0;pos<=i;++pos){\n\
    \            int neg=dp[pos]+before[g[i]]+pos;if(neg<next[pos]){next[pos]=neg;take[i+1][pos]=0;}\n\
    \            int plus=dp[pos]+after[g[i]];if(plus<next[pos+1]){next[pos+1]=plus;take[i+1][pos+1]=1;}\n\
    \        }dp.swap(next);}\n        int pos=int(std::min_element(dp.begin(),dp.end())-dp.begin());out.inversions+=dp[pos];\n\
    \        for(int i=m;i>0;--i){if(take[i][pos])--pos;else out.signed_values[g[i-1]]=-v;}\n\
    \    }\n    return out;\n}\n// Retain nonempty prefix [0,l+1) and suffix [r,N),\
    \ l<r; count pairs whose\n// resulting list has <=budget inversions. r=l+1 (empty\
    \ excision) is allowed.\ninline std::uint64_t count_middle_excisions_under_inversion_budget(const\
    \ std::vector<int>& a,std::uint64_t budget){\n    using U=std::uint64_t;int n=detail::size(a.size());if(n<2)return\
    \ 0;\n    std::vector<int> v=a;std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());std::vector<int>\
    \ p(n);for(int i=0;i<n;++i)p[i]=int(std::lower_bound(v.begin(),v.end(),a[i])-v.begin());\n\
    \    eez::daily::FenwickTree<int> pre(v.size()),suf(v.size());for(int x:p)suf.add(x,1);\n\
    \    U inv=eez::daily::inversion_count(p),ans=0;int r=0;\n    auto remove_suffix=[&](int\
    \ l){int x=p[r++];U delta=U(l-pre.prefix_sum(x+1))+U(suf.prefix_sum(x));inv-=delta;suf.add(x,-1);};\n\
    \    for(int l=0;l+1<n;++l){\n        if(r==l){remove_suffix(l);}\n        int\
    \ x=p[l];inv+=U(l-pre.prefix_sum(x+1))+U(suf.prefix_sum(x));pre.add(x,1);\n  \
    \      while(r<n&&inv>budget)remove_suffix(l+1);\n        if(r==n)break;\n   \
    \     ans+=n-r;\n    }\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationSwapCostProfiles.hpp
  requiredBy:
  - tests/sequence_perm2_11_samples.cpp
  - tests/sequence_perm2_11.cpp
  timestamp: '2026-12-28 17:19:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationSwapCostProfiles.hpp
layout: document
title: "\u5883\u754C\u8CBB\u7528\u30FB\u7B26\u53F7\u5909\u66F4\u30FB\u9023\u7D9A\u533A\
  \u9593\u8EE2\u5012\u96C6\u8A08"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationSwapCostProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimum_increasing_edge_price_adjacent_sort({2,1,0},{1,2})==4);
    assert(infinite_identity_swap_inversions({ {4,2},{1,4} })==4);
    assert(minimum_signed_inversions_with_equal_magnitudes({2,1}).inversions==0);
    assert(count_middle_excisions_under_inversion_budget({1,3,2},1)==3);
}
~~~

<a id="minimum-sort-cost-by-nondecreasing-adjacent-edge-prices"></a>

## 非減少の境界価格付き隣接交換で整列最少費用

整数列Aと、各隣接位置間の非負・非減少価格Cが与えられる。隣接交換のたびその位置間価格を払い、Aを非減少整列する最少費用を求める。

`minimum_increasing_edge_price_adjacent_sort(a,prices)`：最少費用（uint64、溢れは例外）。

元位置iの要素より左にある大値の個数b_iだけ、その要素は最低左へ動かなければならない。境界価格が非減少なので、元位置からb_i回連続して左へ動く価格和が下界（途中の右移動は下げられない）。値の降順（同値は右から）に正位置へ右移動させる整列手順なら、各値の右移動以前に左へ動く回数はちょうどb_i、しかもその間に右移動しない。よって下界を全要素で同時達成する。転倒プロファイルと価格接頭辞和で計算。時間 $O(N\log N)$、空間 $O(N)$。[ARC194 B](https://atcoder.jp/contests/arc194/tasks/arc194_b)、[公式解説](https://atcoder.jp/contests/arc194/editorial/12408)。

<a id="infinite-identity-finite-swap-inversion-count"></a>

## 無限恒等列の有限位置交換後の転倒数

1,2,…という無限恒等列上で有限個の位置交換を実行した後の転倒数を求める。

`infinite_identity_swap_inversions(swaps)`：64bit転倒数、溢れは例外。交換位置1始まりuint64。

一度でも交換される位置だけを座標圧縮し、そこでの置換転倒数を求める。他位置tは値tのままなので、交換位置iの最終値vとの転倒はtがiとvの厳密な間にある場合のみ。個数は元座標差から圧縮順位差を引いたもの。未交換同士の転倒はない。時間 $O(Q\log Q)$、空間 $O(Q)$。[CF540 E](https://codeforces.com/problemset/problem/540/E)。

<a id="maximum-subarray-sum-after-bounded-arbitrary-swaps"></a>

## 高々K任意位置交換で最大区間和を最大化

整数列Aの任意二位置交換を高々K回行った後、非空連続区間の最大和として到達可能な最大値を求める。

`maximum_subarray_sum_after_bounded_arbitrary_swaps(a,k)`：最大区間和（64bit）。N≤600。

目標区間を固定すると、区間内外同士で交換する以外の手は和に影響しない。内側の最小値と外側の最大値を順に高々Kペア交換し、改善する場合だけ行うのが最適（交換法）。全区間を列挙し、全位置の値順ソートから内外の候補を両端走査で選ぶ。時間 $O(N^3)$、空間 $O(N)$。[CF425 A](https://codeforces.com/problemset/problem/425/A)。

<a id="minimum-signed-array-inversions-with-equal-magnitudes"></a>

## 絶対値重複を許す符号反転で転倒数最少

任意整数列Aに対し、任意の項を−1倍できる。符号変更後の転倒数最小と達成列を求める（同じ絶対値、0も可）。

`minimum_signed_inversions_with_equal_magnitudes(a)`：最小転倒数と符号を決めた64bit列。N≤5000。

絶対値が異なる2値では大きい絶対値側の符号だけで転倒が決まる。各値の正符号費用は後ろの厳密小絶対値数、負符号費用は前の厳密小絶対値数。同絶対値の正非零群では先行正・後続負のみが転倒となるため、各群を元位置順に走査し正符号採用済み個数を状態としたDPで最適な符号を復元する。0群は内部転倒なし。時間 $O(N^2)$、空間 $O(N^2)$。[CF351 E](https://codeforces.com/problemset/problem/351/E)。

<a id="count-middle-excisions-under-inversion-budget"></a>

## 中間除去後転倒予算内となる両端組数

整数列Aについて、非空接頭辞[0,l+1)と非空接尾辞[r,N)（l<r）だけを残す。残り列の転倒数がK以下となる(l,r)の個数を求める。中間除去が空でもよい。

`count_middle_excisions_under_inversion_budget(a,budget)`：個数（64bit）。

lを増やすと同じrでの転倒数は非減少、rを増やすと非増加。各lで条件を満たす最小rは単調なので尺取り法。残した接頭辞と接尾辞に別々のFenwick木を持ち、要素追加・削除時の転倒数差は前の大値個数+後ろの小値個数。一度条件を満たせば右側の全rが可。時間 $O(N\log N)$、空間 $O(N)$。[CF220 E](https://codeforces.com/problemset/problem/220/E)。

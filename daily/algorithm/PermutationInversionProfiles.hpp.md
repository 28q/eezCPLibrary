---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/InversionCount.hpp
    title: "\u8EE2\u5012\u6570\u3068\u5404\u4F4D\u7F6E\u306E\u5BC4\u4E0E"
  - icon: ':warning:'
    path: daily/algorithm/PermutationAdvancedProcessQueries.hpp
    title: "\u9806\u5217\u306E\u64CD\u4F5C\u9006\u50CF\u6570\u30FB\u533A\u9593\u4E26\
      \u3079\u66FF\u3048\u30FB\u6BD4\u8F03\u4EA4\u63DB\u6570\u3048\u4E0A\u3052"
  - icon: ':warning:'
    path: daily/algorithm/PermutationArrangementCounting.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u96A3\u63A5\u4EA4\u63DB\u30FB\u4F4D\u7F6E\
      \u5909\u4F4D\u5236\u7D04\u306E\u9806\u5217\u6570"
  - icon: ':warning:'
    path: daily/algorithm/PermutationRestrictedMovePlans.hpp
    title: "\u5236\u7D04\u4ED8\u304D\u4EA4\u63DB\u30FB\u533A\u9593\u30BD\u30FC\u30C8\
      \u30FB\u56DE\u8EE2\u306B\u3088\u308B\u9806\u5217\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/PermutationWeightedCounting.hpp
    title: "\u90E8\u5206\u7F6E\u63DB\u306E\u88DC\u5B8C\u30FB\u5B89\u5B9A\u30BD\u30FC\
      \u30C8\u64CD\u4F5C\u5217\u30FB\u8EE2\u5012\u6570\u96C6\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_06.cpp
    title: tests/sequence_perm2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_06_samples.cpp
    title: tests/sequence_perm2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInversionProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInversionProfiles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationInversionProfiles.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInversionProfiles.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInversionProfiles.hpp\n\
    #pragma once\n#include \"PermutationAdvancedProcessQueries.hpp\"\n#include <deque>\n\
    #include <queue>\n\nnamespace eez::daily::arrangement {\n// For every k=0..modulus-1,\
    \ inversions after A[i]=(A[i]+k)%modulus.\ninline std::vector<std::uint64_t> inversion_profile_by_value_shifts(const\
    \ std::vector<int>& a,int modulus){\n    using I=std::int64_t;using U=std::uint64_t;\n\
    \    int n=detail::size(a.size());if(modulus<=0||modulus>100000000)throw std::invalid_argument(\"\
    value shift modulus\");\n    std::vector<I> count(modulus),positions(modulus);\n\
    \    FenwickTree<int> bit(modulus);I current=0;\n    for(int i=0;i<n;++i){int\
    \ x=a[i];if(x<0||x>=modulus)throw std::invalid_argument(\"value shift residue\"\
    );current+=i-bit.prefix_sum(x+1);bit.add(x,1);++count[x];positions[x]+=i;}\n \
    \   std::vector<U> out(modulus);for(int k=0;k<modulus;++k){out[k]=U(current);int\
    \ v=modulus-1-k;current+=2*positions[v]-count[v]*(n-1);}\n    return out;\n}\n\
    \n// Sort exactly one window of prescribed length, count distinct resulting permutations.\n\
    inline int count_distinct_fixed_window_sorts(const std::vector<int>& p,int k){\n\
    \    detail::permutation(p);int n=int(p.size());if(k<=0||k>n)throw std::invalid_argument(\"\
    sort window width\");\n    std::deque<int> low,high;int answer=0;bool seen_sorted=false;int\
    \ desc=0;\n    for(int r=0;r<n;++r){\n        int l=r-k+1;\n        while(!low.empty()&&p[low.back()]>p[r])low.pop_back();\n\
    \        while(!high.empty()&&p[high.back()]<p[r])high.pop_back();\n        low.push_back(r);high.push_back(r);\n\
    \        if(r&&p[r-1]>p[r])++desc;\n        if(l>0&&p[l-1]>p[l])--desc;\n    \
    \    while(!low.empty()&&low.front()<l-1)low.pop_front();\n        while(!high.empty()&&high.front()<l)high.pop_front();\n\
    \        if(l<0)continue;\n        if(!desc){if(!seen_sorted){seen_sorted=true;++answer;}}\n\
    \        else if(l==0||low.front()!=l-1||high.front()!=r)++answer;\n    }\n  \
    \  return answer;\n}\n\n// Independently choose to use or skip each prescribed\
    \ exchange. Sum inversions\n// over all 2^Q operation schedules. Mod 1e9+7; works\
    \ with duplicate values.\ninline std::uint32_t summed_inversions_after_optional_swaps(const\
    \ std::vector<int>& a,\n        const std::vector<Swap>& swaps,int limit=3000){\n\
    \    using namespace counting_detail;\n    constexpr M mod=1000000007,half=(mod+1)/2;\n\
    \    int n=detail::size(a.size());if(n>limit||n>10000)throw std::length_error(\"\
    optional swap probability matrix limit\");\n    std::vector<M> f(std::size_t(n)*n);\n\
    \    auto at=[&](int i,int j)->M&{return f[std::size_t(i)*n+j];};\n    for(int\
    \ i=0;i<n;++i)for(int j=0;j<n;++j)at(i,j)=a[i]>a[j];\n    for(auto [x,y]:swaps){\n\
    \        if(x<0||x>=n||y<0||y>=n)throw std::out_of_range(\"optional swap endpoints\"\
    );\n        if(x==y)continue;\n        for(int i=0;i<n;++i)if(i!=x&&i!=y){\n \
    \           M z=mul(add(at(x,i),at(y,i),mod),half,mod);at(x,i)=at(y,i)=z;\n  \
    \          z=mul(add(at(i,x),at(i,y),mod),half,mod);at(i,x)=at(i,y)=z;\n     \
    \   }\n        at(x,y)=at(y,x)=mul(add(at(x,y),at(y,x),mod),half,mod);\n    }\n\
    \    M sum=0;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)sum=add(sum,at(i,j),mod);\n\
    \    return mul(sum,wide_pow(2,static_cast<unsigned>(detail::size(swaps.size())),mod),mod);\n\
    }\n\n// Sum inversions over permutations of 1..N satisfying P[i]<=upper[i].\n\
    inline std::uint32_t summed_inversions_under_upper_bounds(const std::vector<int>&\
    \ upper){\n    using namespace counting_detail;\n    constexpr M mod=1000000007,half=(mod+1)/2;\n\
    \    int n=detail::size(upper.size());if(n>=int(mod))throw std::length_error(\"\
    upper bound inversion modulus\");\n    std::vector<int> counts(n+2);\n    for(int\
    \ x:upper){if(x<0||x>n)throw std::invalid_argument(\"permutation upper bound\"\
    );++counts[x];}\n    if(counts[0])return 0;\n    M ways=1;std::vector<int> available(n+1);\n\
    \    for(int i=n;i>=1;--i){counts[i]+=counts[i+1];int c=counts[i]-(n-i);if(c<=0)return\
    \ 0;available[i]=c;ways=mul(ways,c,mod);}\n    std::vector<M> inverse(n+1,1),p(n+1,1),ip(n+1,1);\n\
    \    for(int i=2;i<=n;++i)inverse[i]=sub(0,mul(mod/i,inverse[mod%i],mod),mod);\n\
    \    std::vector<int> start(n+1),end(n+1);int s=1;\n    for(int x=1;x<=n;++x){\n\
    \        int c=available[x];if(c==1){for(int j=s;j<x;++j)end[j]=x;s=x;}\n    \
    \    else {p[x]=mul(p[x-1],mul(c-1,inverse[c],mod),mod);ip[x]=mul(ip[x-1],mul(c,inverse[c-1],mod),mod);}\n\
    \        start[x]=s;\n    }\n    for(int j=s;j<=n;++j)end[j]=n+1;\n    FenwickTree<U>\
    \ count(n+1),prod(n+1),inverse_prod(n+1);M twice=0;\n    for(int b:upper){\n \
    \       // For prior bound a>b: probability 1-survival/2. For a<=b:\n        //\
    \ probability survival/2 (equal bounds imply probability 1/2).\n        U higher=count.prefix_sum(n+1)-count.prefix_sum(b+1);\n\
    \        M subtract_part=mul(ip[b],prod.prefix_sum(end[b])-prod.prefix_sum(b+1),mod);\n\
    \        M add_part=mul(p[b],inverse_prod.prefix_sum(b+1)-inverse_prod.prefix_sum(start[b]),mod);\n\
    \        twice=add(twice,sub(add(mul(2,higher,mod),add_part,mod),subtract_part,mod),mod);\n\
    \        count.add(b,1);prod.add(b,p[b]);inverse_prod.add(b,ip[b]);\n    }\n \
    \   return mul(ways,mul(twice,half,mod),mod);\n}\n\n// Maximize the number of\
    \ distinct eligible index pairs used for inversion-only swaps.\ninline std::vector<Swap>\
    \ maximum_single_use_distant_inversion_swaps(const std::vector<int>& p,int gap,int\
    \ limit=5000){\n    detail::permutation(p);int n=int(p.size());if(gap<=0)throw\
    \ std::invalid_argument(\"positive distant gap\");\n    if(n>limit)throw std::length_error(\"\
    single-use swap quadratic limit\");\n    auto q=move_detail::inverse(p);std::vector<Swap>\
    \ out;std::vector<int> chosen;\n    for(int x=0;x<n;++x){\n        chosen.clear();for(int\
    \ i=0;i<x;++i)if(q[i]-q[x]>=gap)chosen.push_back(i);\n        int j=x;for(auto\
    \ it=chosen.rbegin();it!=chosen.rend();++it){int i=*it;out.emplace_back(q[j],q[i]);std::swap(q[i],q[j]);j=i;}\n\
    \    }\n    return out;\n}\n\n// Count first exchanges that can belong to a minimum\
    \ arbitrary-swap sort plan.\ninline std::uint64_t count_optimal_first_arbitrary_swaps(const\
    \ std::vector<int>& p){\n    detail::permutation(p);int n=int(p.size());std::vector<unsigned\
    \ char> seen(n);std::uint64_t count=0;\n    for(int i=0;i<n;++i)if(!seen[i]){std::uint64_t\
    \ len=0;for(int j=i;!seen[j];j=p[j]){seen[j]=1;++len;}count+=len*(len-1)/2;}\n\
    \    return count;\n}\n\n// For nondecreasing positive bounds, count arrays with\
    \ odd inversion count.\ninline std::uint32_t count_odd_inversion_arrays(std::vector<int>\
    \ upper){\n    using namespace weighted_count_detail;\n    if(!std::is_sorted(upper.begin(),upper.end())||(!upper.empty()&&upper.front()<=0))\n\
    \        throw std::invalid_argument(\"nondecreasing positive bounds\");\n   \
    \ if(upper.empty())return 0;\n    M old=1,last=M(std::uint64_t(upper[0])%prime),total=last;\n\
    \    for(int i=1;i<int(upper.size());++i){\n        M x=add(mul(upper[i]-upper[i-1],last),mul(upper[i-1],old));\n\
    \        old=last;last=x;total=mul(total,upper[i]);\n    }\n    return mul(sub(total,last),(prime+1)/2);\n\
    }\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/PermutationAdvancedProcessQueries.hpp
  - daily/algorithm/PermutationArrangementCounting.hpp
  - daily/algorithm/detail/PermutationInput.hpp
  - daily/algorithm/InversionCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/PermutationRestrictedMovePlans.hpp
  - daily/algorithm/PermutationWeightedCounting.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationInversionProfiles.hpp
  requiredBy:
  - tests/sequence_perm2_06.cpp
  - tests/sequence_perm2_06_samples.cpp
  timestamp: '2026-12-27 17:07:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationInversionProfiles.hpp
layout: document
title: "\u8EE2\u5012\u6570\u5206\u5E03\u30FB\u5236\u7D04\u4ED8\u304D\u6BD4\u8F03\u4EA4\
  \u63DB\u306E\u6570\u3048\u4E0A\u3052"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationInversionProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto v=inversion_profile_by_value_shifts({2,0,1},3);
    assert(v==std::vector<std::uint64_t>({2,0,2}));
    assert(count_distinct_fixed_window_sorts({2,1,0},2)==2);
    assert(count_optimal_first_arbitrary_swaps({1,2,0})==3);
}
~~~

<a id="inversions-after-all-value-modular-shifts"></a>

## 値の剰余平行移動ごとの転倒数

長さ N の剰余列 A と法 M が与えられる。各 k=0,…,M−1 に対し値を一括で (A[i]+k) mod M に置き換えた列の転倒数を求める。

`inversion_profile_by_value_shifts(a,modulus)`：各シフトの転倒数（64ビット）。

1シフトごとに現在最大の値が全て最小へ移る。同じ値同士の転倒数は変化しないため、その値の元位置集合を $I$ とすると変化量は $2\sum_{i\in I}i-(N-1)\lvert I\rvert$。初期転倒数をBITで求め、値の頻度と位置和を使って更新する。時間 $O(N\log M+M)$、空間 $O(M)$。[ABC396 F](https://atcoder.jp/contests/abc396/tasks/abc396_f)。

<a id="count-distinct-single-window-sort-results"></a>

## 一度の固定幅窓ソート後の相異結果数

置換 P に対し、長さ K の連続区間を1つ選んでちょうど1回昇順ソートする。結果としてあり得る相異なる置換の個数を求める。

`count_distinct_fixed_window_sorts(p,k)`：相異結果数。

隣接する窓をソートした結果が一致するのは、2窓の和集合内で取り除く左端が最小、追加される右端が最大の場合。変更が起きる窓の等価類は左端の連続区間になり、元列がそのまま得られる窓だけは離れていてもまとめて1種類に数える。単調キューで極値、下降隣接境界数で整列済み判定を維持する。時間 $O(N)$、空間 $O(K)$。[AGC038 B](https://atcoder.jp/contests/agc038/tasks/agc038_b)。

<a id="sum-inversions-after-optional-swap-schedule"></a>

## 選択交換列全体で転倒数総和

整数列 A と Q 個の指定位置対が与えられる。順に各指定交換を実行するかスキップする全 2^Q 通りについて最終列の転倒数総和を求める。

`summed_inversions_after_optional_swaps(a,swaps,limit=3000)`：総和 mod 1000000007。重複値を扱う。既定 N≤3000。

全選択を一様確率とし、$p_{ij}=\Pr(A_i>A_j)$ を行列に保持する。交換 $(x,y)$ を確率1/2で選ぶと $x,y$ に関係する行・列を平均するだけで各比較の周辺確率が更新される。独立性を仮定せず期待値の線形性で転倒数期待値を足し、$2^Q$ を掛ける。時間 $O(N^2+NQ)$、空間 $O(N^2)$。[AGC030 D](https://atcoder.jp/contests/agc030/tasks/agc030_d)。

<a id="sum-inversions-with-position-upper-bounds"></a>

## 各位置上限を満たす置換の転倒数総和

各位置の上限 A[i] が与えられる。1,…,N の置換 P のうち全位置で P[i]≤A[i] を満たすものについて転倒数の総和を求める。

`summed_inversions_under_upper_bounds(upper)`：総和 mod 1000000007。A[i] の許容範囲は0,…,N。

値 $v$ を大きい順に未使用の許可位置へ割り当てると毎段階の選択肢数 $c_v$ は固定され、全候補数はその積。上限 $a>b$ の2位置に関し、上限が大きい位置が $b$ を超えた段階を生き残る確率は $s=\prod_{b<v\le a}(c_v-1)/c_v$ である。生存しなければ大上限の値が必ず大きく、生存後の大小は半々。積が0になる境界で区切り、各区間内の接頭辞積と逆積をBITに載せて先行位置の寄与を加算する。時間 $O(N\log N)$、空間 $O(N)$。[AGC023 E](https://atcoder.jp/contests/agc023/tasks/agc023_e)。

<a id="maximum-single-use-distant-inversion-swaps"></a>

## 距離制約と交換一度限りの最大逆転交換

置換 P の逆転対 i<j で j−i≥K を満たす場合にだけ交換できる。各位置対は高々1回しか選べない。この条件で操作数を最大にする手順を求める。

`maximum_single_use_distant_inversion_swaps(p,gap,limit=5000)`：最大操作数を達成する交換列。既定 N≤5000。

逆置換 $Q$ の $i<j,\ Q_i-Q_j\ge K$ を満たす組数は、どの許可交換でも少なくとも1減る。左から $x$ を処理し、前方で $Q_i-Q_x\ge K$ の位置を列挙する。これらを後ろから連続して $Q$ 内で交換すると毎回その組数がちょうど1減り、元の交換位置対を再使用しない。この手順で下界を全て消せるので組数が最大操作数。時間 $O(N^2)$、空間 $O(N+T)$（出力数 $T$）。[ARC180 B](https://atcoder.jp/contests/arc180/tasks/arc180_b)。

<a id="count-optimal-first-arbitrary-swaps"></a>

## 最小任意交換整列の初手にできる交換個数

置換 P を任意2位置の交換で最小手数で昇順にする。その最短手順の初手となり得る相異なる位置対を数える。

`count_optimal_first_arbitrary_swaps(p)`：候補数（64ビット）。整列済みなら0。

最短整列操作数は $N-C$（$C$ はサイクル数）。1回でこれを1減らすのは同じサイクル内の2位置を交換してサイクルを分割するときに限る。各サイクル長 $L$ から $\binom L2$ を加算する。全手順の数え上げではなく最初の選択肢の個数。時間・空間 $O(N)$。[ABC436 E](https://atcoder.jp/contests/abc436/tasks/abc436_e)。

<a id="count-odd-inversions-under-monotone-bounds"></a>

## 非減少上限の各項範囲内で奇数転倒数になる列数

非減少正整数列 A に対して、1≤B[i]≤A[i] を満たす整数列 B のうち転倒数が奇数のものを数える。

`count_odd_inversion_arrays(upper)`：個数 mod 998244353。各項上限は同じでなくてよい。

偶数個数−奇数個数を $X_i$（長さ $i$ の接頭辞制約）とする。末尾2値が相異なり双方とも小さい上限以下なら交換で符号が打ち消し合う。同値なら両者の削除は偶奇を変えず、大きい上限だけで許される最終値なら接頭辞の最大値。よって $X_i=(A_i-A_{i-1})X_{i-1}+A_{i-1}X_{i-2}$。全列数との差を2で割る。時間 $O(N)$、追加空間 $O(1)$（入力コピーを除く）。[ARC231 E](https://atcoder.jp/contests/arc231/tasks/arc231_e)。

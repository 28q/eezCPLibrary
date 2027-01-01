---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/PermutationInput.hpp
    title: daily/algorithm/detail/PermutationInput.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_perm2_01.cpp
    title: tests/sequence_perm2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_perm2_01_samples.cpp
    title: tests/sequence_perm2_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationClueRecovery.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationClueRecovery.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PermutationClueRecovery.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationClueRecovery.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationClueRecovery.hpp\n\
    #pragma once\n#include \"detail/PermutationInput.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <set>\n#include\
    \ <vector>\n\nnamespace eez::daily::arrangement {\n\n// Return p in [0,N), p[i+1]-p[i]==differences[i].\n\
    inline std::optional<std::vector<int>> permutation_from_adjacent_differences(const\
    \ std::vector<int>& differences) {\n    int n=detail::size(differences.size()+1);\n\
    \    std::vector<std::int64_t> x(n);\n    for(int i=1;i<n;++i) x[i]=x[i-1]+differences[i-1];\n\
    \    auto lo=*std::min_element(x.begin(),x.end());\n    std::vector<unsigned char>\
    \ used(n);\n    std::vector<int> p(n);\n    for(int i=0;i<n;++i) {\n        auto\
    \ v=x[i]-lo;\n        if(v>=n||used[std::size_t(v)]) return std::nullopt;\n  \
    \      used[std::size_t(v)]=1;\n        p[i]=int(v);\n    }\n    return p;\n}\n\
    \nstruct MissingPrefixPermutation {\n    std::vector<int> permutation; // weights\
    \ p[i]+1\n    int missing_index; // zero-based in the full prefix-sum array\n\
    \    std::int64_t missing_sum;\n};\ninline std::optional<MissingPrefixPermutation>\
    \ permutation_from_missing_prefix_sum(const std::vector<std::int64_t>& sums) {\n\
    \    int n=detail::size(sums.size()+1);\n    std::int64_t total=std::int64_t(n)*(n+1)/2,\
    \ prev=0;\n    std::vector<std::int64_t> d;\n    d.reserve(n);\n    for(auto s:sums)\
    \ {\n        if(s<=prev||s>total) return std::nullopt;\n        d.push_back(s-prev);\
    \ prev=s;\n    }\n    if(prev<total) {\n        d.push_back(total-prev);\n   \
    \     std::vector<int> p; std::vector<unsigned char> seen(n+1);\n        for(auto\
    \ v:d) {\n            if(v>n||seen[std::size_t(v)]) return std::nullopt;\n   \
    \         seen[std::size_t(v)]=1; p.push_back(int(v)-1);\n        }\n        return\
    \ MissingPrefixPermutation{std::move(p),n-1,total};\n    }\n    std::vector<unsigned\
    \ char> seen(n+1); int bad=-1;\n    for(int i=0;i<n-1;++i) {\n        auto v=d[i];\n\
    \        if(v>n||seen[std::size_t(v)]) {\n            if(bad!=-1) return std::nullopt;\n\
    \            bad=i;\n        } else seen[std::size_t(v)]=1;\n    }\n    if(bad<0)\
    \ return std::nullopt;\n    std::vector<int> missing;\n    for(int x=1;x<=n;++x)\
    \ if(!seen[x]) missing.push_back(x);\n    if(missing.size()!=2||std::int64_t(missing[0])+missing[1]!=d[bad])\
    \ return std::nullopt;\n    std::vector<int> p; prev=0; std::int64_t lost=0;\n\
    \    for(int i=0;i<n-1;++i) {\n        if(i==bad) {\n            p.push_back(missing[0]-1);p.push_back(missing[1]-1);\n\
    \            lost=prev+missing[0];\n        } else p.push_back(int(d[i])-1);\n\
    \        prev+=d[i];\n    }\n    return MissingPrefixPermutation{std::move(p),bad,lost};\n\
    }\n\n// floor((i+1)/(p[i]+1)) == b[i].\ninline std::optional<std::vector<int>>\
    \ permutation_from_floor_quotients(const std::vector<int>& b) {\n    int n=detail::size(b.size());\n\
    \    std::vector<std::pair<int,int>> intervals(n), by_l(n);\n    for(int i=0;i<n;++i)\
    \ {\n        if(b[i]<0||b[i]>i+1) return std::nullopt;\n        int l=(i+1)/(b[i]+1)+1,\
    \ r=b[i]?(i+1)/b[i]:n;\n        if(l>r||l>n) return std::nullopt;\n        intervals[i]={l,r};\
    \ by_l[i]={l,i};\n    }\n    std::sort(by_l.begin(),by_l.end());\n    std::priority_queue<std::pair<int,int>,\
    \ std::vector<std::pair<int,int>>, std::greater<>> pending;\n    std::vector<int>\
    \ p(n); int j=0;\n    for(int v=1;v<=n;++v) {\n        while(j<n&&by_l[j].first<=v)\
    \ {\n            int i=by_l[j++].second;\n            pending.emplace(intervals[i].second,i);\n\
    \        }\n        if(pending.empty()||pending.top().first<v) return std::nullopt;\n\
    \        p[pending.top().second]=v-1; pending.pop();\n    }\n    return p;\n}\n\
    \nstruct PrefixExtremaPermutation {\n    std::vector<int> permutation;\n    std::uint32_t\
    \ count; // modulo the supplied positive modulus\n};\ninline std::optional<PrefixExtremaPermutation>\
    \ permutation_from_prefix_extrema(\n        const std::vector<int>& low,const\
    \ std::vector<int>& high,std::uint32_t mod=1000000007) {\n    if(low.size()!=high.size()||mod==0)\
    \ throw std::invalid_argument(\"prefix extrema shape/modulus\");\n    int n=detail::size(low.size());\n\
    \    std::set<int> unused;\n    for(int i=0;i<n;++i) unused.insert(i);\n    std::vector<int>\
    \ p; p.reserve(n); std::uint32_t count=1%mod;\n    for(int i=0;i<n;++i) {\n  \
    \      int lo=low[i], hi=high[i], v=-1;\n        if(lo<0||hi>=n||lo>hi) return\
    \ std::nullopt;\n        if(!i) {if(lo!=hi) return std::nullopt; v=lo;}\n    \
    \    else {\n            if(lo>low[i-1]||hi<high[i-1]||(lo<low[i-1]&&hi>high[i-1]))\
    \ return std::nullopt;\n            if(lo<low[i-1]) v=lo;\n            else if(hi>high[i-1])\
    \ v=hi;\n        }\n        if(v<0) {\n            int ways=hi-lo+1-i;\n     \
    \       if(ways<=0) return std::nullopt;\n            auto it=unused.lower_bound(lo);\n\
    \            if(it==unused.end()||*it>hi) return std::nullopt;\n            v=*it;\n\
    \            count=std::uint32_t(std::uint64_t(count)*std::uint32_t(ways)%mod);\n\
    \        }\n        if(!unused.erase(v)) return std::nullopt;\n        p.push_back(v);\n\
    \    }\n    return PrefixExtremaPermutation{std::move(p),count};\n}\n\n// b[i]\
    \ = max(p[i],p[i+1]) for p a permutation of [0,N).\ninline std::optional<std::vector<int>>\
    \ permutation_from_adjacent_maxima(const std::vector<int>& b) {\n    int n=detail::size(b.size()+1);\n\
    \    std::vector<int> cap(n,n-1), first(n,-1), last(n,-1), count(n), p(n,-1);\n\
    \    for(int i=0;i<n-1;++i) {\n        int x=b[i]; if(x<0||x>=n) return std::nullopt;\n\
    \        cap[i]=std::min(cap[i],x); cap[i+1]=std::min(cap[i+1],x);\n        if(first[x]<0)\
    \ first[x]=i;\n        last[x]=i; if(++count[x]>2) return std::nullopt;\n    }\n\
    \    for(int x=0;x<n;++x) if(count[x]) {\n        int at=-1;\n        for(int\
    \ i:{first[x],first[x]+1}) if(i>=last[x]&&i<=first[x]+1&&cap[i]==x) {at=i;break;}\n\
    \        if(at<0||p[at]!=-1) return std::nullopt;\n        p[at]=x;\n    }\n \
    \   std::vector<std::pair<int,int>> free;\n    for(int i=0;i<n;++i) if(p[i]<0)\
    \ free.emplace_back(cap[i],i);\n    std::sort(free.begin(),free.end()); int j=0;\n\
    \    for(int x=0;x<n;++x) if(!count[x]) {\n        if(j==int(free.size())||free[j].first<x)\
    \ return std::nullopt;\n        p[free[j++].second]=x;\n    }\n    return p;\n\
    }\n\n// Fixed absolute differences between adjacent positions, exact for N<=18.\n\
    inline std::optional<std::vector<int>> permutation_from_absolute_adjacent_gaps(const\
    \ std::vector<int>& gaps) {\n    const int n=detail::size(gaps.size()+1);\n  \
    \  if(n>18) throw std::length_error(\"absolute gaps N>18\");\n    for(int d:gaps)\
    \ if(d<=0||d>=n) return std::nullopt;\n    const unsigned end=1U<<n;\n    std::vector<signed\
    \ char> parent(std::size_t(end)*n,-2);\n    for(int v=0;v<n;++v) parent[std::size_t(1U<<v)*n+v]=-1;\n\
    \    for(unsigned mask=1;mask+1<end;++mask) {\n        int d=gaps[std::popcount(mask)-1];\n\
    \        for(int v=0;v<n;++v) if(parent[std::size_t(mask)*n+v]!=-2) {\n      \
    \      for(int x:{v-d,v+d}) if(x>=0&&x<n&&!(mask>>x&1U))\n                parent[std::size_t(mask|(1U<<x))*n+x]=static_cast<signed\
    \ char>(v);\n        }\n    }\n    for(int v=0;v<n;++v) if(parent[std::size_t(end-1)*n+v]!=-2)\
    \ {\n        unsigned mask=end-1; std::vector<int> p(n);\n        for(int i=n-1;i>=0;--i)\
    \ {\n            p[i]=v; int prev=parent[std::size_t(mask)*n+v];\n           \
    \ mask^=1U<<v; v=prev;\n        }\n        return p;\n    }\n    return std::nullopt;\n\
    }\n\n// N even, min(first half)=a and max(second half)=b.\ninline std::optional<std::vector<int>>\
    \ permutation_from_half_extrema(int n,int a,int b) {\n    if(n<0||n>100000000)\
    \ throw std::length_error(\"half extrema N\");\n    if(n%2||n<2||a<0||a>=n||b<0||b>=n||a==b)\
    \ return std::nullopt;\n    std::vector<int> l{a},r{b},flex; int m=n/2;\n    for(int\
    \ x=0;x<n;++x) if(x!=a&&x!=b) {\n        bool L=x>a,R=x<b;\n        if(!L&&!R)\
    \ return std::nullopt;\n        if(L&&R) flex.push_back(x);\n        else if(L)\
    \ l.push_back(x);\n        else r.push_back(x);\n    }\n    if(int(l.size())>m||int(r.size())>m)\
    \ return std::nullopt;\n    for(int x:flex) if(int(l.size())<m) l.push_back(x);\
    \ else r.push_back(x);\n    l.insert(l.end(),r.begin(),r.end());\n    return l;\n\
    }\n\n// p[i]+p[N-1-i] == sums[i], p in [0,N), N=2*sums.size()<=18.\ninline std::optional<std::vector<int>>\
    \ permutation_from_mirror_pair_sums(const std::vector<int>& sums) {\n    if(sums.size()>9)\
    \ throw std::length_error(\"mirror sums N>18\");\n    int n=int(sums.size())*2,m=n/2;\n\
    \    unsigned end=1U<<n;\n    std::vector<std::pair<signed char,signed char>>\
    \ parent(end,{-1,-1});\n    parent[0]={-2,-2};\n    for(unsigned mask=0;mask+1<end;++mask)\
    \ if(parent[mask].first!=-1) {\n        int i=std::popcount(mask)/2;\n       \
    \ if(i>=m) continue;\n        for(int a=0;a<n;++a) if(!(mask>>a&1U)) {\n     \
    \       std::int64_t b=std::int64_t(sums[i])-a;\n            if(b>a&&b<n&&!(mask>>unsigned(b)&1U))\
    \ {\n                unsigned next=mask|(1U<<a)|(1U<<unsigned(b));\n         \
    \       parent[next]={static_cast<signed char>(a),static_cast<signed char>(b)};\n\
    \            }\n        }\n    }\n    if(parent[end-1].first==-1) return std::nullopt;\n\
    \    std::vector<int> p(n); unsigned mask=end-1;\n    for(int i=m-1;i>=0;--i)\
    \ {\n        auto [a,b]=parent[mask]; p[i]=a;p[n-1-i]=b;\n        mask^=(1U<<a)|(1U<<b);\n\
    \    }\n    return p;\n}\n\n// signs[i]=+1 for p[i]<p[i+1], -1 for p[i]>p[i+1];\
    \ repeated ranks allowed.\nstruct MinimumAlphabetOrder { std::vector<int> ranks;\
    \ int alphabet_size; };\ninline MinimumAlphabetOrder minimum_alphabet_comparison_order(const\
    \ std::vector<int>& signs) {\n    int n=detail::size(signs.size()+1);\n    std::vector<int>\
    \ p(n),back(n);\n    for(int i=0;i<n-1;++i) {\n        if(signs[i]!=1&&signs[i]!=-1)\
    \ throw std::invalid_argument(\"comparison sign\");\n        if(signs[i]==1) p[i+1]=p[i]+1;\n\
    \    }\n    int mx=0;\n    for(int i=n-1;i>=0;--i) {\n        if(i+1<n&&signs[i]==-1)\
    \ back[i]=back[i+1]+1;\n        p[i]=std::max(p[i],back[i]);mx=std::max(mx,p[i]);\n\
    \    }\n    return {std::move(p),mx+1};\n}\n} // namespace eez::daily::arrangement\n"
  dependsOn:
  - daily/algorithm/detail/PermutationInput.hpp
  isVerificationFile: false
  path: daily/algorithm/PermutationClueRecovery.hpp
  requiredBy:
  - tests/sequence_perm2_01.cpp
  - tests/sequence_perm2_01_samples.cpp
  timestamp: '2026-12-27 02:17:20+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PermutationClueRecovery.hpp
layout: document
title: "\u96A3\u63A5\u5DEE\u30FB\u63A5\u982D\u8F9E\u6975\u5024\u30FB\u7D2F\u7A4D\u548C\
  \u306A\u3069\u304B\u3089\u306E\u9806\u5217\u5FA9\u5143"
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationClueRecovery.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = permutation_from_adjacent_differences({-2,1});
    assert(p && *p == std::vector<int>({2,0,1}));
    auto m = permutation_from_missing_prefix_sum({1,6,8,15});
    assert(m && m->permutation.size()==5);
    assert(minimum_alphabet_comparison_order({1,1,-1,-1}).alphabet_size==3);
}
~~~

<a id="restore-permutation-from-adjacent-differences"></a>

## 隣接差から順列を復元

長さ N−1 の差列 D に対し、各位置で P[i+1]−P[i]=D[i] となる置換 P を求める。

`permutation_from_adjacent_differences(differences)`：一意のゼロ始まり置換、または nullopt。

差を累積した相対位置 $X_i$ を作る。置換の最小値が0なので、全項から最小 $X_i$ を引く以外に候補はない。範囲と重複を検査する。[CF1141 C](https://codeforces.com/problemset/problem/1141/C)。時間・空間 $O(N)$。

<a id="restore-permutation-missing-prefix-sum"></a>

## 1個欠けた累積和から順列を復元

値 P[i]+1 の累積和 N 個から1個だけ消された昇順列 S に対し、符合する置換 P を求める。

`permutation_from_missing_prefix_sum(sums)`：元置換の1例、欠損した累積和と元位置、または nullopt。

総和は $T=N(N+1)/2$。末尾が $T$ 未満なら最後の和が抜けたので追加し、差が置換か判定する。末尾が $T$ なら差のうちちょうど1項が連続する2値の合計になっている。範囲外または2回目の出現をその1項とし、未使用2値の合計と一致するか検査する。[CF1851 D](https://codeforces.com/problemset/problem/1851/D)。時間・空間 $O(N)$、和は64ビット。

<a id="restore-permutation-floor-quotients"></a>

## 位置と値の商の整数部分から順列を復元

整数列 B に対し、各位置 i で floor((i+1)/(P[i]+1))=B[i] となる置換 P を求める。

`permutation_from_floor_quotients(b)`：条件を満たす置換の1例、または nullopt。

未知数 $x=P_i+1$ には $\lfloor(i+1)/(B_i+1)\rfloor+1\le x$ と $x\le\lfloor(i+1)/B_i\rfloor$ が必要十分（$B_i=0$ の上端は $N$）。値を小さい順に割り当て、現在選べる位置のうち右端が最小のものを選ぶ交換法で取りこぼさない。[CF1701 D](https://codeforces.com/problemset/problem/1701/D)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="restore-permutation-prefix-extrema-pair"></a>

## 接頭辞の最小値・最大値を指定する順列の個数と構成

各接頭辞の最小値 L[i] と最大値 R[i] が与えられる。両方を満たす置換を求め、その通り数を数える。

`permutation_from_prefix_extrema(low,high,mod=1000000007)`：置換1例と正の法 mod での個数、または nullopt。

極値が変化する位置は新しい極値そのものが強制される。同時に両極値を変えるのは不可能。変化しない位置 $i$ では、既使用の $i$ 項が全て区間 $[L_i,R_i]$ にあるため未使用候補は $R_i-L_i+1-i$ 個。以後に強制される新極値は外側にしか現れないのでどの候補も安全である。候補集合を順序付き集合で管理し、個数は各段階の候補数の積。時間 $O(N\log N)$、空間 $O(N)$。

<a id="restore-permutation-adjacent-maxima"></a>

## 隣接2項の最大列から順列を復元

各位置で隣接2値の最大 M[i] が与えられる。M[i]=max(P[i],P[i+1]) となる置換を求める。

`permutation_from_adjacent_maxima(b)`：可否と置換1例。

各位置の値の上限は接続する辺の指定最大値の最小。最大値 $x$ とされた全辺はただ1つの値 $x$ の位置に接続する必要がある。その候補位置の上限は必ず $x$ であり、別の強制値の候補とは交わらない。強制値を置いた後、残る上限と未使用値を小さい順に対応させれば必要十分。時間 $O(N\log N)$、空間 $O(N)$。

<a id="restore-permutation-absolute-adjacent-gaps"></a>

## 隣接絶対差を指定した順列の構成

N−1 個の非負整数 D に対し、隣接する値の差の絶対値が各 D[i] となる置換を求める。

`permutation_from_absolute_adjacent_gaps(gaps)`：N≤18 の厳密可否と1例。上限超過は length_error。

使用済み集合 $S$ と最後の値 $v$ だけで次に参照する差 $D_{\lvert S\rvert-1}$ が決まる。次の値は $v+D$ または $v-D$ の範囲内未使用候補のみ。部分集合DPには到達した親を保存し、全集合から復元する。時間・空間 $O(N2^N)$。

<a id="construct-half-extrema-permutation"></a>

## 前半の最小値と後半の最大値を指定した順列の構成

偶数長 N の置換に対し、左半分の最小値 a、右半分の最大値 b を指定する。

`permutation_from_half_extrema(n,a,b)`：条件を満たす置換1例、または nullopt。

$a$ は左、$b$ は右に置く。残り各値が左右どちらに所属できるかは $x>a$ と $x<b$ によって決まる。どちらも不可、または一方の強制値が半分を超えれば不可能。それ以外なら両側許可の値を不足側に置ける。[CF1612 B](https://codeforces.com/problemset/problem/1612/B)。時間・空間 $O(N)$。

<a id="permute-to-prescribed-mirror-pair-sums"></a>

## 対称位置の値の和を指定した順列の構成

N=2M の置換で各 i<M に対し P[i]+P[N−1−i]=S[i] となる配置を求める。

`permutation_from_mirror_pair_sums(sums)`：N≤18 の厳密可否と1例。上限超過は length_error。

使用済み集合 $S$ の大きさの半分が次の鏡ペア番号。未使用値 $a$ を選べば相方 $b$ は指定和から一意。$a<b$ の向きだけを調べても左右対称なので可否は変わらない。集合DPに最後のペアを記録して配置を戻す。時間 $O(N2^N)$、空間 $O(2^N)$。

<a id="minimum-alphabet-comparison-pattern"></a>

## 隣接不等号を満たす整数列の最小異値数

各隣接値間に < または > を指定する。重複を許した整数列で全条件を満たし、使用する異なる値の種類数を最小化する。

`minimum_alphabet_comparison_order(signs)`：最少種類数と0から始まる順位列。signs は +1 が昇順、−1 が降順。

同じ向きの不等号が $L$ 個連続すると少なくとも $L+1$ 種類が必要。値から大きい値に有向辺を張った道グラフで、各頂点に入る最長経路長を順位にすると全条件を満たす。左方向と右方向からの連続長の最大を取ればよい。[CF1837 B](https://codeforces.com/problemset/problem/1837/B)。時間・空間 $O(N)$。

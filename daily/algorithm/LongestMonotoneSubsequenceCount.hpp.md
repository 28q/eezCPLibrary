---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/LongestIncreasingSubsequence.hpp
    title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
      \u3068\u5FA9\u5143"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_temporal_and_subarray_order.cpp
    title: tests/daily_temporal_and_subarray_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestMonotoneSubsequenceCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestMonotoneSubsequenceCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestMonotoneSubsequenceCount.hpp.html\n\
    #line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LisOrder { strict, nondecreasing };\nstruct\
    \ LisResult {\n    std::vector<std::size_t> indices, ending_length;\n};\nnamespace\
    \ lis_detail {\ntemplate<class Seq, class Less, class Visit>\nstd::vector<std::size_t>\
    \ tails(const Seq& a, LisOrder order, Less less, Visit visit) {\n    std::vector<std::size_t>\
    \ t;\n    for (std::size_t i=0; i<a.size(); ++i) {\n        auto before = [&](auto\
    \ x, auto y) { return less(a[x],a[y]); };\n        auto it = order == LisOrder::strict\
    \ ? std::lower_bound(t.begin(),t.end(),i,before)\n                           \
    \                 : std::upper_bound(t.begin(),t.end(),i,before);\n        auto\
    \ k = static_cast<std::size_t>(it-t.begin());\n        visit(i,k,k ? t[k-1] :\
    \ a.size());\n        if (it == t.end()) t.push_back(i); else *it = i;\n    }\n\
    \    return t;\n}\n} // namespace lis_detail\n\ntemplate<class Seq, class Less\
    \ = std::less<>>\nstd::size_t lis_length(const Seq& a, LisOrder order = LisOrder::strict,\
    \ Less less = {}) {\n    return lis_detail::tails(a,order,less,[](auto,auto,auto){}).size();\n\
    }\ntemplate<class Seq, class Less = std::less<>>\nLisResult longest_increasing_subsequence(const\
    \ Seq& a, LisOrder order = LisOrder::strict, Less less = {}) {\n    LisResult\
    \ out;\n    out.ending_length.resize(a.size());\n    std::vector<std::size_t>\
    \ prev(a.size());\n    auto t = lis_detail::tails(a,order,less,[&](auto i, auto\
    \ k, auto p){\n        out.ending_length[i] = k+1;\n        prev[i] = p;\n   \
    \ });\n    if (!t.empty()) {\n        for (auto i=t.back(); i!=a.size(); i=prev[i])\
    \ out.indices.push_back(i);\n        std::reverse(out.indices.begin(),out.indices.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\
    \n#include <numeric>\n#line 10 \"daily/algorithm/LongestMonotoneSubsequenceCount.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class Count>\nstruct MonotoneLengthCount\
    \ {\n    std::size_t length=0;\n    Count count{};\n    bool operator==(const\
    \ MonotoneLengthCount&) const=default;\n};\ntemplate<class Count>\nstruct MonotoneSubsequenceCounts\
    \ {\n    MonotoneLengthCount<Count> best;\n    std::vector<MonotoneLengthCount<Count>>\
    \ ending;\n};\n\n// Counts position-distinct longest subsequences, including one\
    \ empty\n// subsequence only when the input is empty.\ntemplate<class Count=std::uint64_t,class\
    \ Seq,class Less=std::less<>>\nMonotoneSubsequenceCounts<Count> count_longest_monotone_subsequences(\n\
    \    const Seq& a,LisOrder order=LisOrder::strict,Less less=Less{},Count one=Count{1})\
    \ {\n    using Entry=MonotoneLengthCount<Count>;\n    auto merge=[](const Entry&\
    \ x,const Entry& y) -> Entry {\n        if (x.length!=y.length) return x.length>y.length?x:y;\n\
    \        return {x.length,Count(x.count+y.count)};\n    };\n    const auto n=static_cast<std::size_t>(a.size());\n\
    \    MonotoneSubsequenceCounts<Count> result;\n    if (!n) { result.best.count=one;\
    \ return result; }\n    std::vector<std::size_t> indices(n),rank(n);\n    std::iota(indices.begin(),indices.end(),std::size_t{});\n\
    \    std::sort(indices.begin(),indices.end(),[&](auto i,auto j) { return less(a[i],a[j]);\
    \ });\n    std::size_t classes=1;\n    for (std::size_t i=0;i<n;++i) {\n     \
    \   if (i && less(a[indices[i-1]],a[indices[i]])) ++classes;\n        rank[indices[i]]=classes;\n\
    \    }\n    std::vector<Entry> bit(classes+1);\n    result.ending.reserve(n);\n\
    \    for (std::size_t i=0;i<n;++i) {\n        auto p=rank[i];\n        auto q=p-static_cast<unsigned>(order==LisOrder::strict);\n\
    \        Entry best;\n        for (;q;q-=q&(0-q)) best=merge(best,bit[q]);\n \
    \       Entry add{best.length+1,best.length?best.count:one};\n        result.ending.push_back(add);\n\
    \        result.best=merge(result.best,add);\n        for (;p<=classes;p+=p&(0-p))\
    \ bit[p]=merge(bit[p],add);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestMonotoneSubsequenceCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestMonotoneSubsequenceCount.hpp.html\n\
    #include \"LongestIncreasingSubsequence.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <functional>\n#include <numeric>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\ntemplate<class Count>\nstruct MonotoneLengthCount\
    \ {\n    std::size_t length=0;\n    Count count{};\n    bool operator==(const\
    \ MonotoneLengthCount&) const=default;\n};\ntemplate<class Count>\nstruct MonotoneSubsequenceCounts\
    \ {\n    MonotoneLengthCount<Count> best;\n    std::vector<MonotoneLengthCount<Count>>\
    \ ending;\n};\n\n// Counts position-distinct longest subsequences, including one\
    \ empty\n// subsequence only when the input is empty.\ntemplate<class Count=std::uint64_t,class\
    \ Seq,class Less=std::less<>>\nMonotoneSubsequenceCounts<Count> count_longest_monotone_subsequences(\n\
    \    const Seq& a,LisOrder order=LisOrder::strict,Less less=Less{},Count one=Count{1})\
    \ {\n    using Entry=MonotoneLengthCount<Count>;\n    auto merge=[](const Entry&\
    \ x,const Entry& y) -> Entry {\n        if (x.length!=y.length) return x.length>y.length?x:y;\n\
    \        return {x.length,Count(x.count+y.count)};\n    };\n    const auto n=static_cast<std::size_t>(a.size());\n\
    \    MonotoneSubsequenceCounts<Count> result;\n    if (!n) { result.best.count=one;\
    \ return result; }\n    std::vector<std::size_t> indices(n),rank(n);\n    std::iota(indices.begin(),indices.end(),std::size_t{});\n\
    \    std::sort(indices.begin(),indices.end(),[&](auto i,auto j) { return less(a[i],a[j]);\
    \ });\n    std::size_t classes=1;\n    for (std::size_t i=0;i<n;++i) {\n     \
    \   if (i && less(a[indices[i-1]],a[indices[i]])) ++classes;\n        rank[indices[i]]=classes;\n\
    \    }\n    std::vector<Entry> bit(classes+1);\n    result.ending.reserve(n);\n\
    \    for (std::size_t i=0;i<n;++i) {\n        auto p=rank[i];\n        auto q=p-static_cast<unsigned>(order==LisOrder::strict);\n\
    \        Entry best;\n        for (;q;q-=q&(0-q)) best=merge(best,bit[q]);\n \
    \       Entry add{best.length+1,best.length?best.count:one};\n        result.ending.push_back(add);\n\
    \        result.best=merge(result.best,add);\n        for (;p<=classes;p+=p&(0-p))\
    \ bit[p]=merge(bit[p],add);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/LongestIncreasingSubsequence.hpp
  isVerificationFile: false
  path: daily/algorithm/LongestMonotoneSubsequenceCount.hpp
  requiredBy:
  - tests/daily_temporal_and_subarray_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestMonotoneSubsequenceCount.hpp
layout: document
title: "\u6700\u9577\u5358\u8ABF\u90E8\u5206\u5217\u306E\u9577\u3055\u3068\u500B\u6570"
---

列と、単調性の比較規則が与えられる。
選ぶ位置を昇順に並べたとき、値が狭義増加または広義増加になる部分列に対し、
最大長と、その長さを達成する位置の選び方の個数を求める。

## API

- `count_longest_monotone_subsequences<Count>(a,order,less,one)`：全体の結果 `best` と各位置で終わる結果 `ending[i]` を返す。各結果は `{length,count}`。ending[i] は第 i 要素を必ず最後に選ぶ場合に限り、その条件での最長長と件数を返す。
- `order` は `LisOrder::strict`（既定）または `LisOrder::nondecreasing`。比較器は狭義弱順序。降順なら減少列を扱い、比較上同値な値を続けられるのは広義の場合だけ。
- `Count{}` を加法の零、`one`（既定値は `Count{1}`）を一通りに与える重みとし、同じ長さの件数だけを加える。通常の個数では `one` を 1 とする。`Count` の加算は結合的・可換で、差や積は不要。法を持つ型ならその法で数えられる。

同じ値の並びでも添字の組が違えば別に数える。
空入力は best={0,one}、ending は空。既定の uint64_t は $2^{64}$ を法とする。
剰余やラップアラウンドにより count が 0 でも、length が正なら達成する部分列は存在する。正確な個数が必要なら、足し合わせる途中の件数も収まる型を指定する。符号付き整数のあふれは検査しない。

## 計算量

$N$ 要素に対して時間 $O(N\log N)$、領域 $O(N)$。$N\le1$ の場合は定数時間。
値の比較と個数の加算は定数時間とする。

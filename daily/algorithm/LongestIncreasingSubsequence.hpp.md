---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/small_alphabet_range_lis.cpp
    title: benchmarks/small_alphabet_range_lis.cpp
  - icon: ':warning:'
    path: daily/algorithm/LongestIncreasingParticipation.hpp
    title: "\u5404\u6DFB\u5B57\u304C\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\u306B\
      \u542B\u307E\u308C\u308B\u304B\u3092\u5168\u4EF6\u5206\u985E\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/LongestMonotoneSubsequenceCount.hpp
    title: "\u6700\u9577\u5358\u8ABF\u90E8\u5206\u5217\u306E\u9577\u3055\u3068\u500B\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/SingleElementRelocation.hpp
    title: "1 \u8981\u7D20\u3092\u4EFB\u610F\u306E\u4F4D\u7F6E\u3078\u518D\u633F\u5165\
      \u3059\u308B\u6700\u5C0F\u56DE\u6570"
  - icon: ':warning:'
    path: daily/data-structure/SmallAlphabetRangeLIS.hpp
    title: "\u5024\u57DF\u304C\u5C0F\u3055\u3044\u5217\u306E\u70B9\u66F4\u65B0\u4ED8\
      \u304D\u533A\u9593 LIS"
  - icon: ':warning:'
    path: tests/daily_sequence.cpp
    title: tests/daily_sequence.cpp
  - icon: ':warning:'
    path: tests/daily_sequence_judge_samples.cpp
    title: tests/daily_sequence_judge_samples.cpp
  - icon: ':warning:'
    path: tests/daily_small_alphabet_range_lis.cpp
    title: tests/daily_small_alphabet_range_lis.cpp
  - icon: ':warning:'
    path: tests/daily_temporal_and_subarray_order.cpp
    title: tests/daily_temporal_and_subarray_order.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_35.cpp
    title: tests/sequence_transforms/range2_35.cpp
  - icon: ':warning:'
    path: tests/single_element_relocation.cpp
    title: tests/single_element_relocation.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp
    title: verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestIncreasingSubsequence.hpp
  bundledCode: "#line 2 \"daily/algorithm/LongestIncreasingSubsequence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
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
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestIncreasingSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingSubsequence.hpp.html\n\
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
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LongestIncreasingSubsequence.hpp
  requiredBy:
  - tests/daily_sequence_judge_samples.cpp
  - tests/single_element_relocation.cpp
  - tests/daily_sequence.cpp
  - tests/daily_temporal_and_subarray_order.cpp
  - tests/sequence_transforms/range2_35.cpp
  - tests/daily_small_alphabet_range_lis.cpp
  - benchmarks/small_alphabet_range_lis.cpp
  - daily/data-structure/SmallAlphabetRangeLIS.hpp
  - daily/algorithm/LongestIncreasingParticipation.hpp
  - daily/algorithm/LongestMonotoneSubsequenceCount.hpp
  - daily/algorithm/SingleElementRelocation.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-longest-increasing-subsequence.test.cpp
documentation_of: daily/algorithm/LongestIncreasingSubsequence.hpp
layout: document
title: "\u6700\u9577\u5897\u52A0\u90E8\u5206\u5217\uFF08LIS\uFF09\u306E\u9577\u3055\
  \u3068\u5FA9\u5143"
---

数列に対して、最長増加部分列を一つと、各位置を末尾とする増加部分列の最長長を求める。
選ぶ添字は増加する必要がありますが、連続している必要はありません。

## API

名前空間は `eez::daily`。

- `lis_length(a, order=LisOrder::strict, less={})`：最長部分列の長さ $L$ を返す。
- `longest_increasing_subsequence(a, order, less)`：`indices` は有効な解一つの元の添字（昇順）。`ending_length[i]` は位置 $i$ を**最後に必ず使う**解の最長長。空列なら両方とも空。
- 既定は狭義増加（同値は伸ばさない）。`LisOrder::nondecreasing` は同値を許す。`std::greater<>{}` なら狭義減少・広義非増加。最適解が複数ある場合、辞書順最小などは保証しない。比較関数は狭義弱順序で、比較・長さの取得・添字アクセスは定数時間とします。

~~~cpp
#include "daily/algorithm/LongestIncreasingSubsequence.hpp"
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> a{3,1,1,2};
    auto r=longest_increasing_subsequence(a,LisOrder::nondecreasing);
    assert(lis_length(a)==2);
    assert((r.indices==std::vector<std::size_t>{1,2,3}));
    assert((r.ending_length==std::vector<std::size_t>{1,1,2,3}));
}
~~~

## 計算量

各長さについて、指定された比較順で末尾が最小の候補を持ちます。狭義は lower bound、広義は upper bound で延長位置を探します。時間 $O(N\log L)$（$L=1$ なら線形、空列は定数時間）。長さのみは作業領域 $O(L)$、復元は直前の候補を記録するため $O(N)$。

## 検証

[Library Checker: Longest Increasing Subsequence](https://judge.yosupo.jp/problem/longest_increasing_subsequence) の公式生成 19 ケースをローカルの公式 checker で照合した（狭義・昇順の復元）。広義・降順や各位置で終わる長さは、全列挙と二次時間 DP による独立テストで検証した。

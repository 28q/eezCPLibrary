---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_01.cpp
    title: tests/sequence_operations_multiset_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualFrequencyPruning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualFrequencyPruning.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualFrequencyPruning.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualFrequencyPruning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace equal_frequency_pruning_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace equal_frequency_pruning_detail\n\nstruct EqualFrequencyPruningResult\
    \ { std::uint64_t removed; std::uint32_t frequency; };\ninline EqualFrequencyPruningResult\
    \ equal_frequency_pruning(std::span<const std::uint32_t> c) {\n    using namespace\
    \ equal_frequency_pruning_detail;\n    check(c.size()); std::vector<std::uint32_t>\
    \ a(c.begin(),c.end()); std::sort(a.begin(),a.end());\n    U sum=0, keep=0; std::uint32_t\
    \ f=0;\n    for (std::size_t i=0;i<a.size();++i) {\n        sum+=a[i]; U cur=U(a[i])*(a.size()-i);\n\
    \        if (cur>keep) { keep=cur; f=a[i]; }\n    }\n    return {sum-keep,f};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualFrequencyPruning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualFrequencyPruning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace equal_frequency_pruning_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace equal_frequency_pruning_detail\n\nstruct EqualFrequencyPruningResult\
    \ { std::uint64_t removed; std::uint32_t frequency; };\ninline EqualFrequencyPruningResult\
    \ equal_frequency_pruning(std::span<const std::uint32_t> c) {\n    using namespace\
    \ equal_frequency_pruning_detail;\n    check(c.size()); std::vector<std::uint32_t>\
    \ a(c.begin(),c.end()); std::sort(a.begin(),a.end());\n    U sum=0, keep=0; std::uint32_t\
    \ f=0;\n    for (std::size_t i=0;i<a.size();++i) {\n        sum+=a[i]; U cur=U(a[i])*(a.size()-i);\n\
    \        if (cur>keep) { keep=cur; f=a[i]; }\n    }\n    return {sum-keep,f};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualFrequencyPruning.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualFrequencyPruning.hpp
layout: document
title: "\u524A\u9664\u5F8C\u306E\u6B63\u983B\u5EA6\u3092\u3059\u3079\u3066\u305D\u308D\
  \u3048\u308B"
---

ラベル別の個数が与えられる。1 個ずつ削除し、残るすべてのラベルの個数を等しくする。 最小削除数と選んだ共通頻度を返す。

## API

名前空間は `eez::daily`。`equal_frequency_pruning(counts)` の戻り値の `removed` は最小削除数、`frequency` は同率なら最小の正頻度。空なら両方 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EqualFrequencyPruning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=equal_frequency_pruning(A{2,3,5}); assert(r.removed==4 && r.frequency==2);
}
~~~

## 正当性と計算量

目標頻度 $f$ を固定すると、$f$ 個以上あるラベルはすべてちょうど $f$ 個残すのが最適。それ以外は全消去する。残せる総数は、ラベル数が変わらない区間では $f$ に比例するため、元の正頻度のみを候補にすればよい。

色数 $D$ に対して時間 $O(D\log D)$、追加空間 $O(D)$。

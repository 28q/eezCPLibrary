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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFrequencyPruning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueFrequencyPruning.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniqueFrequencyPruning.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFrequencyPruning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace distinct_frequency_deletions_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace distinct_frequency_deletions_detail\n\ninline std::uint64_t distinct_frequency_deletions(std::span<const\
    \ std::uint32_t> c) {\n    using namespace distinct_frequency_deletions_detail;\n\
    \    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.rbegin(),a.rend());\n\
    \    U removed=0,cap=std::numeric_limits<std::uint32_t>::max();\n    for (U x:a)\
    \ { U y=std::min(x,cap); removed+=x-y; cap=y? y-1:0; }\n    return removed;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueFrequencyPruning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueFrequencyPruning.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace distinct_frequency_deletions_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) { if (n > std::numeric_limits<std::uint32_t>::max())\
    \ throw std::length_error(\"label or item count exceeds UINT32_MAX\"); }\n} //\
    \ namespace distinct_frequency_deletions_detail\n\ninline std::uint64_t distinct_frequency_deletions(std::span<const\
    \ std::uint32_t> c) {\n    using namespace distinct_frequency_deletions_detail;\n\
    \    check(c.size()); std::vector<std::uint32_t> a(c.begin(),c.end()); std::sort(a.rbegin(),a.rend());\n\
    \    U removed=0,cap=std::numeric_limits<std::uint32_t>::max();\n    for (U x:a)\
    \ { U y=std::min(x,cap); removed+=x-y; cap=y? y-1:0; }\n    return removed;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniqueFrequencyPruning.hpp
  requiredBy:
  - tests/sequence_operations_multiset_01.cpp
  timestamp: '2026-12-25 01:44:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniqueFrequencyPruning.hpp
layout: document
title: "\u524A\u9664\u5F8C\u306E\u6B63\u983B\u5EA6\u3092\u76F8\u7570\u306A\u3089\u305B\
  \u308B"
---

ラベル別の個数が与えられる。1 個ずつ削除し、正の頻度をどの 2 ラベル間でも異なるようにする。 最小削除数を求める。

## API

名前空間は `eez::daily`。`distinct_frequency_deletions(counts)` は最小削除数。何ラベルでも 0 にできる。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniqueFrequencyPruning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(distinct_frequency_deletions(A{3,3,3})==3);
}
~~~

## 正当性と計算量

元頻度の降順に最終頻度を割り当てる。最終正頻度も同じ順にできることは交換から従う。従って、直前の値未満で可能な最大値を残すと、以後の任意の選択肢を失わない。0 まで下がった残りはすべて消す。

色数 $D$ に対して時間 $O(D\log D)$、追加空間 $O(D)$。

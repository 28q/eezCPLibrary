---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumResidueTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumResidueTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairSumResidueTotal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumResidueTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ pair_sum_residue_total(std::span<const std::uint64_t> a, std::uint32_t m) {\n\
    \    if (!m || m > 100000000 || a.size() > 300000)\n        throw std::invalid_argument(\"\
    pair sum limits\");\n    if (a.size() < 2)\n        return 0;\n    std::vector<std::uint32_t>\
    \ r;\n    std::uint64_t sum = 0, wraps = 0;\n    for (auto x : a) {\n        auto\
    \ y = static_cast<std::uint32_t>(x % m);\n        r.push_back(y);\n        sum\
    \ += y;\n    }\n    std::sort(r.begin(), r.end());\n    auto j = r.size();\n \
    \   for (std::size_t i = 0; i < r.size(); ++i) {\n        while (j && r[j - 1]\
    \ + r[i] >= m)\n            --j;\n        wraps += r.size() - std::max(i + 1,\
    \ j);\n    }\n    return (r.size() - 1) * sum - wraps * m;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumResidueTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumResidueTotal.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ pair_sum_residue_total(std::span<const std::uint64_t> a, std::uint32_t m) {\n\
    \    if (!m || m > 100000000 || a.size() > 300000)\n        throw std::invalid_argument(\"\
    pair sum limits\");\n    if (a.size() < 2)\n        return 0;\n    std::vector<std::uint32_t>\
    \ r;\n    std::uint64_t sum = 0, wraps = 0;\n    for (auto x : a) {\n        auto\
    \ y = static_cast<std::uint32_t>(x % m);\n        r.push_back(y);\n        sum\
    \ += y;\n    }\n    std::sort(r.begin(), r.end());\n    auto j = r.size();\n \
    \   for (std::size_t i = 0; i < r.size(); ++i) {\n        while (j && r[j - 1]\
    \ + r[i] >= m)\n            --j;\n        wraps += r.size() - std::max(i + 1,\
    \ j);\n    }\n    return (r.size() - 1) * sum - wraps * m;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PairSumResidueTotal.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairSumResidueTotal.hpp
layout: document
title: "\u7570\u306A\u308B\u4E8C\u4F4D\u7F6E\u306E\u548C\u3092\u305D\u308C\u305E\u308C\
  \u5270\u4F59\u306B\u76F4\u3057\u3066\u304B\u3089\u5168\u5BFE\u3076\u3093\u8DB3\u3059"
---

非負整数列と正整数 $M$ を与える。相異なる二位置の順序なし対を全て一度ずつ選ぶ。 各対の和の $M$ による剰余を合計した正確な整数を返す。

## API

`pair_sum_residue_total(values,m)`。列長30万以下、$1\le M\le10^8$。生の値は符号なし64ビット可。最後だけ法を取る問題ではない。

~~~cpp
#include "daily/algorithm/PairSumResidueTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{4,6,7}; assert(pair_sum_residue_total(a,10)==4);
}
~~~

## 正当性と計算量

入力を剰余に直すと一対の和で引くべき $M$ は高々一つ。剰余を昇順にし、各左端について和が $M$ 以上になる最小の右位置を単調なポインタで数える。法を取る前の総和は各要素が $N-1$ 回現れるため直接得られる。

時間 $O(N\log N)$、空間 $O(N)$。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbableStartingPiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsorbableStartingPiles.hpp
  bundledCode: "#line 2 \"daily/algorithm/AbsorbableStartingPiles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbableStartingPiles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace absorb_all_start_indices_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace absorb_all_start_indices_detail\n\ninline std::vector<std::size_t>\
    \ absorb_all_start_indices(std::span<const std::uint32_t> p) {\n    using namespace\
    \ absorb_all_start_indices_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U sum = 0, barrier\
    \ = 0;\n    for (auto x : a) {\n        if (sum < x)\n            barrier = x;\n\
    \        sum += x;\n    }\n    std::vector<std::size_t> ans;\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i)\n        if (p[i] >= barrier)\n            ans.push_back(i);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsorbableStartingPiles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AbsorbableStartingPiles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace absorb_all_start_indices_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace absorb_all_start_indices_detail\n\ninline std::vector<std::size_t>\
    \ absorb_all_start_indices(std::span<const std::uint32_t> p) {\n    using namespace\
    \ absorb_all_start_indices_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U sum = 0, barrier\
    \ = 0;\n    for (auto x : a) {\n        if (sum < x)\n            barrier = x;\n\
    \        sum += x;\n    }\n    std::vector<std::size_t> ans;\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i)\n        if (p[i] >= barrier)\n            ans.push_back(i);\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AbsorbableStartingPiles.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AbsorbableStartingPiles.hpp
layout: document
title: "\u4ED6\u306E\u5C71\u3092\u3059\u3079\u3066\u5438\u53CE\u3067\u304D\u308B\u521D\
  \u671F\u5C71\u3092\u5217\u6319\u3059\u308B"
---

非負の質量を持つ山の一つを選ぶ。現在の質量以下の未使用の山を 1 個吸収し、その質量を得る。 すべて吸収可能な初期山の元添字を返す。

## API

名前空間は `eez::daily`。`absorb_all_start_indices(values)` の出力は元の添字の昇順。質量 0 も許す。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/AbsorbableStartingPiles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(absorb_all_start_indices(A{5,1,2,6})==std::vector<std::size_t>({0,3}));
}
~~~

## 正当性と計算量

昇順の $j$ 番目から開始すればそれより前のすべてを吸収できる。整列後の累積質量が次の値未満であれば、その境界より手前からの開始は失敗する。一番右のそのような境界の右側からは、そこまでを吸収した後、残りを昇順に取り込めばよい。

山数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。

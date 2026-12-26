---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_03.cpp
    title: tests/sequence_transforms/range2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorBlockPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorBlockPartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualXorBlockPartition.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorBlockPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorBlockPartition.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// At least two nonempty consecutive parts, all with the same XOR.\ninline\
    \ std::optional<std::vector<int>>\nequal_xor_block_partition(const std::vector<std::uint32_t>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (n < 2) {\n    return std::nullopt;\n\
    \  }\n  std::uint32_t all = 0;\n  for (auto x : a) {\n    all ^= x;\n  }\n  if\
    \ (all == 0) {\n    return std::vector<int>{1, n};\n  }\n  std::uint32_t pref\
    \ = 0;\n  int first = -1;\n  for (int i = 0; i + 1 < n; ++i) {\n    pref ^= a[i];\n\
    \    if (first < 0 && pref == all) {\n      first = i + 1;\n    } else if (first\
    \ >= 0 && pref == 0) {\n      return std::vector<int>{first, i + 1, n};\n    }\n\
    \  }\n  return std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualXorBlockPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualXorBlockPartition.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n// At least two nonempty consecutive parts, all with the same XOR.\ninline\
    \ std::optional<std::vector<int>>\nequal_xor_block_partition(const std::vector<std::uint32_t>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cells\");\n  }\n  const int\
    \ n = static_cast<int>(a.size());\n  if (n < 2) {\n    return std::nullopt;\n\
    \  }\n  std::uint32_t all = 0;\n  for (auto x : a) {\n    all ^= x;\n  }\n  if\
    \ (all == 0) {\n    return std::vector<int>{1, n};\n  }\n  std::uint32_t pref\
    \ = 0;\n  int first = -1;\n  for (int i = 0; i + 1 < n; ++i) {\n    pref ^= a[i];\n\
    \    if (first < 0 && pref == all) {\n      first = i + 1;\n    } else if (first\
    \ >= 0 && pref == 0) {\n      return std::vector<int>{first, i + 1, n};\n    }\n\
    \  }\n  return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualXorBlockPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_03.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualXorBlockPartition.hpp
layout: document
title: "\u5168\u30D6\u30ED\u30C3\u30AF\u306EXOR\u304C\u7B49\u3057\u3044\u9023\u7D9A\
  \u5206\u5272\u3092\u69CB\u6210\u3059\u308B"
---

符号なし32ビットの列を2個以上の非空連続区間に切り、区間ごとのXORがすべて同じになる分割を求める。

## API

`eez::daily::equal_xor_block_partition(a)`

各区間の排他的な右端。不能なら `nullopt`。 返す分割は存在証明用であり、最多ブロック数ではない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualXorBlockPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=equal_xor_block_partition({5,5,5});
    assert(x && x->size()==3 && !equal_xor_block_partition({1,2}));
}
~~~

## 成立する理由

総XORが0かつ長さが2以上ならどの2分割でも両側が等しい。総XORが非零のとき、解の区間数は奇数で、各区間のXORは総XORに等しい。初めの2区間を残して以後を束ねれば3分割になるので、累積XORが総値、次に0となる内部境界を順に探せばよい。

**関連問題：** [CF1516B](https://codeforces.com/problemset/problem/1516/B)

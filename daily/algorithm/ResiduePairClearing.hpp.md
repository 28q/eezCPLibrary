---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ResiduePairClearing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResiduePairClearing.hpp
  bundledCode: "#line 2 \"daily/algorithm/ResiduePairClearing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResiduePairClearing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace residue_pair_clearable_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace residue_pair_clearable_detail\ninline bool residue_pair_clearable(std::span<const\
    \ std::uint32_t> a, std::uint32_t m,\n                                   std::uint32_t\
    \ t) {\n    using namespace residue_pair_clearable_detail;\n\n    check(a.size());\n\
    \    if (!m || t >= m || a.size() % 2)\n        return false;\n    std::map<U,\
    \ U> f;\n    for (auto x : a)\n        ++f[x % m];\n    for (auto [r, c] : f)\
    \ {\n        U s = (U(t) + m - r) % m;\n        if (r == s) {\n            if\
    \ (c % 2)\n                return false;\n        } else {\n            auto jt\
    \ = f.find(s);\n            if (jt == f.end() || c != jt->second)\n          \
    \      return false;\n        }\n    }\n    return true;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResiduePairClearing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ResiduePairClearing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace residue_pair_clearable_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace residue_pair_clearable_detail\ninline bool residue_pair_clearable(std::span<const\
    \ std::uint32_t> a, std::uint32_t m,\n                                   std::uint32_t\
    \ t) {\n    using namespace residue_pair_clearable_detail;\n\n    check(a.size());\n\
    \    if (!m || t >= m || a.size() % 2)\n        return false;\n    std::map<U,\
    \ U> f;\n    for (auto x : a)\n        ++f[x % m];\n    for (auto [r, c] : f)\
    \ {\n        U s = (U(t) + m - r) % m;\n        if (r == s) {\n            if\
    \ (c % 2)\n                return false;\n        } else {\n            auto jt\
    \ = f.find(s);\n            if (jt == f.end() || c != jt->second)\n          \
    \      return false;\n        }\n    }\n    return true;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ResiduePairClearing.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ResiduePairClearing.hpp
layout: document
title: "\u5270\u4F59\u306E\u548C\u304C\u6307\u5B9A\u5024\u3068\u306A\u308B\u30DA\u30A2\
  \u3067\u5168\u6D88\u53BB\u3059\u308B"
---

多重集合から 2 個を選び、和を $m$ で割った余りが $t$ のときだけ消去できる。 すべて消せるか判定する。

## API

名前空間は `eez::daily`。`residue_pair_clearable(values,m,t)`。$m=0$ や $t\ge m$ は `false`。負でない 32 bit の値を扱う。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ResiduePairClearing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(residue_pair_clearable(A{1,3,5,7},4,0));
}
~~~

## 正当性と計算量

剰余 $r$ の相手は一意な補剰余 $s=(t-r)\bmod m$ である。相異なる対では両頻度が一致、自己補剰余では頻度が偶数、これが各剰余類で必要十分。個体の商は関係しない。

要素数 $N$、出現剰余数 $D$ に対し時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。

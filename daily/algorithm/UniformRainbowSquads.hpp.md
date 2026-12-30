---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRainbowSquads.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRainbowSquads.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformRainbowSquads.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRainbowSquads.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_uniform_rainbow_squads_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_uniform_rainbow_squads_detail\ninline std::uint64_t\
    \ maximum_uniform_rainbow_squads(std::span<const std::uint32_t> a) {\n    using\
    \ namespace maximum_uniform_rainbow_squads_detail;\n\n    check(a.size());\n \
    \   if (a.empty())\n        return 0;\n    std::map<U, U> f;\n    U top = 0;\n\
    \    for (auto x : a)\n        top = std::max(top, ++f[x]);\n    U d = f.size();\n\
    \    return std::max(std::min(top, d - 1), std::min(top - 1, d));\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRainbowSquads.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRainbowSquads.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_uniform_rainbow_squads_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_uniform_rainbow_squads_detail\ninline std::uint64_t\
    \ maximum_uniform_rainbow_squads(std::span<const std::uint32_t> a) {\n    using\
    \ namespace maximum_uniform_rainbow_squads_detail;\n\n    check(a.size());\n \
    \   if (a.empty())\n        return 0;\n    std::map<U, U> f;\n    U top = 0;\n\
    \    for (auto x : a)\n        top = std::max(top, ++f[x]);\n    U d = f.size();\n\
    \    return std::max(std::min(top, d - 1), std::min(top - 1, d));\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformRainbowSquads.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformRainbowSquads.hpp
layout: document
title: "\u540C\u5024\u306E\u307F\u306E\u7FA4\u3068\u5168\u5024\u76F8\u7570\u306A\u308B\
  \u7FA4\u306E\u6700\u5927\u5171\u901A\u30B5\u30A4\u30BA"
---

一つの多重集合から同じサイズの 2 班を作る。一班の色は全て同一、もう一班は全て相異なる。残りは不採用でよい。 班サイズの最大値を求める。

## API

名前空間は `eez::daily`。`maximum_uniform_rainbow_squads(labels)`。個体は 2 班に重複して入れられない。空班は常に可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniformRainbowSquads.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_uniform_rainbow_squads(A{1,1,1,2,3})==2);
}
~~~

## 正当性と計算量

使う単色が $f$ 個、全種類数が $D$。多色班でその単色を使わないなら上限 $\min(f,D-1)$、両班で使うなら単色 1 個を多色班用に取り置き $\min(f-1,D)$。いずれも達成でき、両方の式は $f$ に関して非減少なので最頻色でよい。

品数 $N$、色数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。

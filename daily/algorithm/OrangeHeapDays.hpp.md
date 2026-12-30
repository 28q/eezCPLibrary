---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrangeHeapDays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrangeHeapDays.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrangeHeapDays.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrangeHeapDays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_orange_heap_days_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_orange_heap_days_detail\ninline std::uint64_t minimum_orange_heap_days(std::span<const\
    \ std::uint32_t> a) {\n    using namespace minimum_orange_heap_days_detail;\n\n\
    \    check(a.size());\n    std::map<U, U> memo{{0, 0}, {1, 1}};\n    auto get\
    \ = [&](auto &&self, U x) -> U {\n        auto it = memo.find(x);\n        if\
    \ (it != memo.end())\n            return it->second;\n        U v = 1 + std::min(x\
    \ % 2 + self(self, x / 2), x % 3 + self(self, x / 3));\n        memo.emplace(x,\
    \ v);\n        return v;\n    };\n    U sum = 0;\n    for (U x : a)\n        sum\
    \ += get(get, x);\n    return sum;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrangeHeapDays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrangeHeapDays.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_orange_heap_days_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_orange_heap_days_detail\ninline std::uint64_t minimum_orange_heap_days(std::span<const\
    \ std::uint32_t> a) {\n    using namespace minimum_orange_heap_days_detail;\n\n\
    \    check(a.size());\n    std::map<U, U> memo{{0, 0}, {1, 1}};\n    auto get\
    \ = [&](auto &&self, U x) -> U {\n        auto it = memo.find(x);\n        if\
    \ (it != memo.end())\n            return it->second;\n        U v = 1 + std::min(x\
    \ % 2 + self(self, x / 2), x % 3 + self(self, x / 3));\n        memo.emplace(x,\
    \ v);\n        return v;\n    };\n    U sum = 0;\n    for (U x : a)\n        sum\
    \ += get(get, x);\n    return sum;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrangeHeapDays.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrangeHeapDays.hpp
layout: document
title: "1 \u6E1B\u7B97\u307E\u305F\u306F\u6574\u9664\u53EF\u80FD\u306A 2\u30FB3 \u3067\
  \u306E\u9664\u7B97\u306B\u3088\u308B\u6700\u5C11\u5168\u96F6\u5316\u56DE\u6570"
---

1 手で 1 山を選び、1 個食べる、偶数個なら半分を食べる、または 3 の倍数なら 3 分の 2 を食べる。 全山を空にする最小手数を求める。

## API

名前空間は `eez::daily`。`minimum_orange_heap_days(piles)`。空・大きさ 0 の山も可能。山間の移動はない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/OrangeHeapDays.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_orange_heap_days(A{10,1})==5);
}
~~~

## 正当性と計算量

次に $k=2,3$ で縮小すると決めたら、直前に 1 個ずつ食べる回数は $n\bmod k$ だけで十分。余分に $k$ 個食べてから割る計画は、先に割ってから 1 個食べる方が安い。従って $1+n\bmod k+f(\lfloor n/k\rfloor)$ の小さい方を使い、$f(0)=0,f(1)=1$。到達する商は $\lfloor n/(2^i3^j)\rfloor$ に限られる。

全入力に対する相異なる商の数 $S$、山数 $N$ として時間 $O((N+S)\log S)$、追加空間 $O(S)$。1 山の状態数は $O(\log^2 n)$。 対数の引数は計算量表記では最低 2 とする。

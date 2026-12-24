---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthStreakPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumLengthStreakPacking.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumLengthStreakPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthStreakPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace long_streak_decomposition_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace long_streak_decomposition_detail\ninline bool long_streak_decomposition(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    using namespace long_streak_decomposition_detail;\n\
    \n    check(a.size());\n    if (!k)\n        return false;\n    std::map<U, U>\
    \ f, end;\n    for (U x : a)\n        ++f[x];\n    while (!f.empty()) {\n    \
    \    U x = f.begin()->first;\n        if (x && end[x - 1]) {\n            --end[x\
    \ - 1];\n            ++end[x];\n            if (!--f.begin()->second)\n      \
    \          f.erase(f.begin());\n            continue;\n        }\n        for\
    \ (U j = 0; j < k; ++j) {\n            auto it = f.find(x + j);\n            if\
    \ (it == f.end())\n                return false;\n            if (!--it->second)\n\
    \                f.erase(it);\n        }\n        ++end[x + k - 1];\n    }\n \
    \   return true;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumLengthStreakPacking.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthStreakPacking.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <span>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nnamespace long_streak_decomposition_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace long_streak_decomposition_detail\ninline bool long_streak_decomposition(std::span<const\
    \ std::uint32_t> a, std::uint32_t k) {\n    using namespace long_streak_decomposition_detail;\n\
    \n    check(a.size());\n    if (!k)\n        return false;\n    std::map<U, U>\
    \ f, end;\n    for (U x : a)\n        ++f[x];\n    while (!f.empty()) {\n    \
    \    U x = f.begin()->first;\n        if (x && end[x - 1]) {\n            --end[x\
    \ - 1];\n            ++end[x];\n            if (!--f.begin()->second)\n      \
    \          f.erase(f.begin());\n            continue;\n        }\n        for\
    \ (U j = 0; j < k; ++j) {\n            auto it = f.find(x + j);\n            if\
    \ (it == f.end())\n                return false;\n            if (!--it->second)\n\
    \                f.erase(it);\n        }\n        ++end[x + k - 1];\n    }\n \
    \   return true;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumLengthStreakPacking.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumLengthStreakPacking.hpp
layout: document
title: "\u9577\u3055\u304C K \u4EE5\u4E0A\u306E\u9023\u7D9A\u5024\u5217\u306B\u3059\
  \u3079\u3066\u5206\u3051\u308B"
---

非負整数の多重集合を、長さが $K$ 以上で隣接項が 1 増える列に分割する。各列の長さは異なってよい。 全個体を使い切れるか判定する。

## API

名前空間は `eez::daily`。`long_streak_decomposition(values,k)`。幅 0 は `false`。ちょうど $K$ 個ずつ取る問題ではない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MinimumLengthStreakPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(long_streak_decomposition(A{1,2,3,3,4,4,5,6},3));
}
~~~

## 正当性と計算量

最小の未割当値 $x$ を扱うとき、直前 $x-1$ で終わる完成済みの列があればそこへ足す。$x$ が別列を開始していた解があっても、その列を $x-1$ の後につなげられる。既存列が無ければ少なくとも $K$ 個の連続値からなる新列の予約が必須。これを繰り返せば必要十分。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。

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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CanOpenerSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CanOpenerSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/CanOpenerSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CanOpenerSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_openable_can_value_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_openable_can_value_detail\ninline std::uint64_t maximum_openable_can_value(std::span<const\
    \ std::uint32_t> ready,\n                                                std::span<const\
    \ std::uint32_t> locked,\n                                                std::span<const\
    \ std::uint32_t> openers,\n                                                std::uint32_t\
    \ k) {\n    using namespace maximum_openable_can_value_detail;\n\n    check(ready.size());\n\
    \    check(locked.size());\n    check(openers.size());\n    auto sorted = [](auto\
    \ s) {\n        std::vector<std::uint32_t> a(s.begin(), s.end());\n        std::sort(a.rbegin(),\
    \ a.rend());\n        return a;\n    };\n    auto r = sorted(ready), l = sorted(locked),\
    \ o = sorted(openers);\n    std::vector<U> pref{0};\n    for (U x : r)\n     \
    \   pref.push_back(pref.back() + x);\n    U best = pref[std::min<std::size_t>(k,\
    \ r.size())], val = 0, cap = 0;\n    std::size_t t = 0;\n    for (std::size_t\
    \ j = 1; j <= l.size() && j <= k; ++j) {\n        val += l[j - 1];\n        while\
    \ (cap < j && t < o.size())\n            cap += o[t++];\n        if (cap < j ||\
    \ U(j) + t > k)\n            break;\n        best = std::max(best, val + pref[std::min<std::size_t>(k\
    \ - j - t, r.size())]);\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CanOpenerSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CanOpenerSelection.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_openable_can_value_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_openable_can_value_detail\ninline std::uint64_t maximum_openable_can_value(std::span<const\
    \ std::uint32_t> ready,\n                                                std::span<const\
    \ std::uint32_t> locked,\n                                                std::span<const\
    \ std::uint32_t> openers,\n                                                std::uint32_t\
    \ k) {\n    using namespace maximum_openable_can_value_detail;\n\n    check(ready.size());\n\
    \    check(locked.size());\n    check(openers.size());\n    auto sorted = [](auto\
    \ s) {\n        std::vector<std::uint32_t> a(s.begin(), s.end());\n        std::sort(a.rbegin(),\
    \ a.rend());\n        return a;\n    };\n    auto r = sorted(ready), l = sorted(locked),\
    \ o = sorted(openers);\n    std::vector<U> pref{0};\n    for (U x : r)\n     \
    \   pref.push_back(pref.back() + x);\n    U best = pref[std::min<std::size_t>(k,\
    \ r.size())], val = 0, cap = 0;\n    std::size_t t = 0;\n    for (std::size_t\
    \ j = 1; j <= l.size() && j <= k; ++j) {\n        val += l[j - 1];\n        while\
    \ (cap < j && t < o.size())\n            cap += o[t++];\n        if (cap < j ||\
    \ U(j) + t > k)\n            break;\n        best = std::max(best, val + pref[std::min<std::size_t>(k\
    \ - j - t, r.size())]);\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CanOpenerSelection.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CanOpenerSelection.hpp
layout: document
title: "\u7F36\u5207\u308A\u3082\u6301\u8FBC\u67A0\u3092\u4F7F\u3046\u3068\u304D\u7F36\
  \u306E\u4FA1\u5024\u3092\u6700\u5927\u306B\u3059\u308B"
---

そのまま食べる缶、缶切りが必要な缶、最大 $c_i$ 缶を開ける缶切りがある。持込枠 $K$ は缶切りにも 1 枠かかる。 食べられる缶の価値の最大和を求める。

## API

名前空間は `eez::daily`。`maximum_openable_can_value(ready,locked,openers,k)`。缶や缶切りを使わなくてもよく、枠は上限。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CanOpenerSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_openable_can_value(A{4},A{10,9},A{2},3)==19);
}
~~~

## 正当性と計算量

開ける缶数 $j$ を固定すると、価値の上位 $j$ 缶と、容量和が $j$ に達するまでの上位缶切りを持つのが最適。余った枠にはそのまま食べる缶の高い順を詰める。$j$ を増やすと必要缶切り数は単調で、走査と累積和で全集合を試す必要はない。

品数 $N$ に対し時間 $O(N\log N)$、追加空間 $O(N)$。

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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EnergyTokenTrading.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnergyTokenTrading.hpp
  bundledCode: "#line 2 \"daily/algorithm/EnergyTokenTrading.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EnergyTokenTrading.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_token_score_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_token_score_detail\ninline std::uint64_t maximum_token_score(std::span<const\
    \ std::uint32_t> p, std::uint64_t energy) {\n    using namespace maximum_token_score_detail;\n\
    \n    check(p.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t l = 0, r = a.size();\n  \
    \  U score = 0, best = 0;\n    while (l < r) {\n        if (energy >= a[l]) {\n\
    \            energy -= a[l++];\n            ++score;\n            best = std::max(best,\
    \ score);\n        } else if (score) {\n            --score;\n            energy\
    \ += a[--r];\n        } else\n            break;\n    }\n    return best;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EnergyTokenTrading.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EnergyTokenTrading.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_token_score_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_token_score_detail\ninline std::uint64_t maximum_token_score(std::span<const\
    \ std::uint32_t> p, std::uint64_t energy) {\n    using namespace maximum_token_score_detail;\n\
    \n    check(p.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end());\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t l = 0, r = a.size();\n  \
    \  U score = 0, best = 0;\n    while (l < r) {\n        if (energy >= a[l]) {\n\
    \            energy -= a[l++];\n            ++score;\n            best = std::max(best,\
    \ score);\n        } else if (score) {\n            --score;\n            energy\
    \ += a[--r];\n        } else\n            break;\n    }\n    return best;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EnergyTokenTrading.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EnergyTokenTrading.hpp
layout: document
title: "\u672A\u4F7F\u7528\u8981\u7D20\u306E\u8CBB\u7528\u6D88\u8CBB\u30FB\u4FA1\u5024\
  \u56DE\u53CE\u3068\u3057\u3066\u306E\u9078\u629E\u3067\u5F97\u70B9\u3092\u6700\u5927\
  \u5316"
---

トークンを表で使うとその値だけ体力を払い 1 点、裏で使うと 1 点を払いその値の体力を得る。体力・得点は負にできない。 初期得点 0 から到達できる最大得点を求める。

## API

名前空間は `eez::daily`。`maximum_token_score(tokens,energy)`。体力は 64 bit。使わないトークンがあってよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EnergyTokenTrading.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_token_score(A{100,200,300,400},200)==2);
}
~~~

## 正当性と計算量

表で使うなら最小値、裏で使うなら最大値に交換して常に有利。最小値を買えるなら先に買ってよい（後で売る予定の 1 枚に到達するための得点も確保できる）。買えないときに継続したいなら売却が必須で、過程中の最大点を保存すればよい。

枚数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。

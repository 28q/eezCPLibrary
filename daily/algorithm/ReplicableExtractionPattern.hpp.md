---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReplicableExtractionPattern.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplicableExtractionPattern.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReplicableExtractionPattern.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReplicableExtractionPattern.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ExtractionPattern {\n    std::size_t copies;\n\
    \    std::vector<std::int32_t> items;\n};\ninline std::optional<ExtractionPattern>\
    \ replicable_extraction_pattern(std::span<const std::int32_t> a,\n           \
    \                                                           std::size_t k) {\n\
    \    if (!k)\n        throw std::invalid_argument(\"positive pattern size\");\n\
    \    if (k > a.size())\n        return std::nullopt;\n    std::map<std::int32_t,\
    \ std::size_t> f;\n    for (auto x : a)\n        ++f[x];\n    std::size_t l =\
    \ 1, h = a.size() / k;\n    while (l < h) {\n        auto t = l + (h - l) / 2\
    \ + (h - l) % 2;\n        std::size_t slots = 0;\n        for (auto [x, c] : f)\
    \ {\n            (void)x;\n            slots += c / t;\n        }\n        if\
    \ (slots >= k)\n            l = t;\n        else\n            h = t - 1;\n   \
    \ }\n    ExtractionPattern z{l, {}};\n    for (auto [x, c] : f) {\n        z.items.insert(z.items.end(),\
    \ std::min(k - z.items.size(), c / l), x);\n        if (z.items.size() == k)\n\
    \            break;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplicableExtractionPattern.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReplicableExtractionPattern.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <map>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ExtractionPattern {\n    std::size_t copies;\n\
    \    std::vector<std::int32_t> items;\n};\ninline std::optional<ExtractionPattern>\
    \ replicable_extraction_pattern(std::span<const std::int32_t> a,\n           \
    \                                                           std::size_t k) {\n\
    \    if (!k)\n        throw std::invalid_argument(\"positive pattern size\");\n\
    \    if (k > a.size())\n        return std::nullopt;\n    std::map<std::int32_t,\
    \ std::size_t> f;\n    for (auto x : a)\n        ++f[x];\n    std::size_t l =\
    \ 1, h = a.size() / k;\n    while (l < h) {\n        auto t = l + (h - l) / 2\
    \ + (h - l) % 2;\n        std::size_t slots = 0;\n        for (auto [x, c] : f)\
    \ {\n            (void)x;\n            slots += c / t;\n        }\n        if\
    \ (slots >= k)\n            l = t;\n        else\n            h = t - 1;\n   \
    \ }\n    ExtractionPattern z{l, {}};\n    for (auto [x, c] : f) {\n        z.items.insert(z.items.end(),\
    \ std::min(k - z.items.size(), c / l), x);\n        if (z.items.size() == k)\n\
    \            break;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReplicableExtractionPattern.hpp
  requiredBy:
  - tests/multiset_expansion_25_samples.cpp
  - tests/multiset_expansion_25.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReplicableExtractionPattern.hpp
layout: document
title: "\u888B\u304B\u3089\u540C\u3058\u54C1\u63C3\u3048\u3092\u4F55\u7D44\u3082\u53D6\
  \u308A\u51FA\u305B\u308B\u3088\u3046\u306B\u3001\u6240\u5B9A\u9577\u306E\u54C1\u63C3\
  \u3048\u3092\u9078\u3076"
---

個々の品に種類が付く。長さ $K$ の品揃えを一度選び、元の袋からその品揃えのコピーを互いに重ならないよう取り出す。 コピー数の最大値と、その回数だけ取り出せる長さ $K$ の品揃えを返す。1組も作れなければ解なし。

## API

`replicable_extraction_pattern(values,k)`。数値は符号付き32ビットの種類ラベル、$K$ は正。

~~~cpp
#include "daily/algorithm/ReplicableExtractionPattern.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,1,1,2,2,2}; auto z=replicable_extraction_pattern(a,2); assert(z && z->copies==3);
}
~~~

## 正当性と計算量

$T$ 組作るとき、出現数 $f$ の種類を品揃えに入れられる個数は $\lfloor f/T\rfloor$。この合計が $K$ 以上なら各種類から上限以内で選んでちょうど $K$ 個にできる。この単調条件を二分探索し最終上限から証人を作る。

種類数 $D$、全件数 $N$ に対して時間 $O(N\log(D+1)+D\log(N/K+1)+K)$、空間 $O(D+K)$。

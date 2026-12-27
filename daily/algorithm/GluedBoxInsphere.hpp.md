---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GluedBoxInsphere.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GluedBoxInsphere.hpp
  bundledCode: "#line 2 \"daily/algorithm/GluedBoxInsphere.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GluedBoxInsphere.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct GluedBoxSphere\
    \ {\n    std::uint64_t diameter;\n    std::vector<std::size_t> boxes;\n};\ninline\
    \ std::optional<GluedBoxSphere> glued_box_insphere(std::span<const std::array<std::uint32_t,\
    \ 3>> v) {\n    if (v.empty())\n        return std::nullopt;\n    GluedBoxSphere\
    \ best{0, {}};\n    for (std::size_t i = 0; i < v.size(); ++i) {\n        auto\
    \ d = *std::min_element(v[i].begin(), v[i].end());\n        if (!d)\n        \
    \    throw std::invalid_argument(\"positive sides\");\n        if (d > best.diameter)\n\
    \            best = {d, {i}};\n    }\n    using P = std::pair<std::uint32_t, std::uint32_t>;\n\
    \    std::map<P, std::pair<std::uint32_t, std::size_t>> h;\n    for (std::size_t\
    \ i = 0; i < v.size(); ++i) {\n        std::array<P, 3> face;\n        for (unsigned\
    \ t = 0; t < 3; ++t) {\n            auto p = std::minmax(v[i][(t + 1) % 3], v[i][(t\
    \ + 2) % 3]);\n            face[t] = p;\n            auto it = h.find(face[t]);\n\
    \            if (it != h.end()) {\n                auto d = std::min<std::uint64_t>(p.first,\
    \ std::uint64_t(it->second.first) + v[i][t]);\n                if (d > best.diameter)\n\
    \                    best = {d, {it->second.second, i}};\n            }\n    \
    \    }\n        for (unsigned t = 0; t < 3; ++t) {\n            auto &p = h[face[t]];\n\
    \            if (v[i][t] > p.first)\n                p = {v[i][t], i};\n     \
    \   }\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GluedBoxInsphere.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GluedBoxInsphere.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct GluedBoxSphere\
    \ {\n    std::uint64_t diameter;\n    std::vector<std::size_t> boxes;\n};\ninline\
    \ std::optional<GluedBoxSphere> glued_box_insphere(std::span<const std::array<std::uint32_t,\
    \ 3>> v) {\n    if (v.empty())\n        return std::nullopt;\n    GluedBoxSphere\
    \ best{0, {}};\n    for (std::size_t i = 0; i < v.size(); ++i) {\n        auto\
    \ d = *std::min_element(v[i].begin(), v[i].end());\n        if (!d)\n        \
    \    throw std::invalid_argument(\"positive sides\");\n        if (d > best.diameter)\n\
    \            best = {d, {i}};\n    }\n    using P = std::pair<std::uint32_t, std::uint32_t>;\n\
    \    std::map<P, std::pair<std::uint32_t, std::size_t>> h;\n    for (std::size_t\
    \ i = 0; i < v.size(); ++i) {\n        std::array<P, 3> face;\n        for (unsigned\
    \ t = 0; t < 3; ++t) {\n            auto p = std::minmax(v[i][(t + 1) % 3], v[i][(t\
    \ + 2) % 3]);\n            face[t] = p;\n            auto it = h.find(face[t]);\n\
    \            if (it != h.end()) {\n                auto d = std::min<std::uint64_t>(p.first,\
    \ std::uint64_t(it->second.first) + v[i][t]);\n                if (d > best.diameter)\n\
    \                    best = {d, {it->second.second, i}};\n            }\n    \
    \    }\n        for (unsigned t = 0; t < 3; ++t) {\n            auto &p = h[face[t]];\n\
    \            if (v[i][t] > p.first)\n                p = {v[i][t], i};\n     \
    \   }\n    }\n    return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GluedBoxInsphere.hpp
  requiredBy:
  - tests/multiset_expansion_22.cpp
  - tests/multiset_expansion_22_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GluedBoxInsphere.hpp
layout: document
title: "\u540C\u3058\u9762\u3067\u76F4\u65B9\u4F53\u3092\u4E8C\u500B\u307E\u3067\u8CBC\
  \u308A\u5408\u308F\u305B\u3066\u5185\u63A5\u53EF\u80FD\u306A\u7403\u306E\u76F4\u5F84\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

正整数三辺の直方体から一個、または合同な面どうしをぴったり貼れる二個を選ぶ。貼ったあとは一個の直方体にする。 内接可能な球の最大直径と、用いる元添字を返す。

## API

`glued_box_insphere(boxes)`。各辺は正32ビット整数。空列は解なし。同径なら一個での実現を優先。

~~~cpp
#include "daily/algorithm/GluedBoxInsphere.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<std::uint32_t,3>> a{ {4,4,2},{2,4,4} }; auto z=glued_box_insphere(a); assert(z && z->diameter==4 && z->boxes.size()==2);
}
~~~

## 正当性と計算量

一個の場合の球の直径は最短辺。各箱の三方向について接着面を辺長の昇順対で表し、既処理の同じ面を持つ箱のうち高さ最大のものを相手にする。二箱での短辺は面の短い辺と高さ和の最小のため、それ以外の相手を調べる必要はない。

時間 $O(N\log N)$、空間 $O(N)$。

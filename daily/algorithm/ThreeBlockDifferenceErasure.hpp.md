---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_09.cpp
    title: tests/sequence_transforms/range_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBlockDifferenceErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeBlockDifferenceErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeBlockDifferenceErasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBlockDifferenceErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct ThreeBlockErasurePlan {\n    std::int64_t difference;\n    std::vector<std::size_t>\
    \ kept;\n};\n// Delete n of 3n ordered entries. Minimize first retained n sum\
    \ minus last retained n sum.\ninline std::optional<ThreeBlockErasurePlan> three_block_difference_erasure(std::span<const\
    \ int> p) {\n    if (p.size() % 3)\n        return std::nullopt;\n    if (p.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    three block length\");\n    const int n = int(p.size() / 3);\n    if (!n)\n  \
    \      return ThreeBlockErasurePlan{0, {}};\n    using Item = std::pair<int, int>;\n\
    \    std::priority_queue<Item> left;\n    std::priority_queue<Item, std::vector<Item>,\
    \ std::greater<Item>> right;\n    std::vector<std::int64_t> small(n + 1), large(n\
    \ + 1);\n    std::int64_t a = 0, b = 0;\n    for (int i = 0; i < 2 * n; ++i) {\n\
    \        left.emplace(p[i], i);\n        a += p[i];\n        if (int(left.size())\
    \ > n) {\n            a -= left.top().first;\n            left.pop();\n      \
    \  }\n        if (i + 1 >= n)\n            small[i + 1 - n] = a;\n    }\n    for\
    \ (int i = 3 * n - 1; i >= n; --i) {\n        right.emplace(p[i], i);\n      \
    \  b += p[i];\n        if (int(right.size()) > n) {\n            b -= right.top().first;\n\
    \            right.pop();\n        }\n        if (i <= 2 * n)\n            large[i\
    \ - n] = b;\n    }\n    int cut = n;\n    std::int64_t opt = small[0] - large[0];\n\
    \    for (int j = 1; j <= n; ++j)\n        if (small[j] - large[j] < opt) {\n\
    \            cut = n + j;\n            opt = small[j] - large[j];\n        }\n\
    \    std::vector<int> u, v;\n    for (int i = 0; i < cut; ++i)\n        u.push_back(i);\n\
    \    for (int i = cut; i < 3 * n; ++i)\n        v.push_back(i);\n    std::sort(u.begin(),\
    \ u.end(), [&](int x, int y) { return Item{p[x], x} < Item{p[y], y}; });\n   \
    \ std::sort(v.begin(), v.end(), [&](int x, int y) { return Item{p[x], x} > Item{p[y],\
    \ y}; });\n    u.resize(n);\n    v.resize(n);\n    u.insert(u.end(), v.begin(),\
    \ v.end());\n    std::sort(u.begin(), u.end());\n    return ThreeBlockErasurePlan{opt,\
    \ {u.begin(), u.end()}};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeBlockDifferenceErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBlockDifferenceErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct ThreeBlockErasurePlan {\n    std::int64_t difference;\n    std::vector<std::size_t>\
    \ kept;\n};\n// Delete n of 3n ordered entries. Minimize first retained n sum\
    \ minus last retained n sum.\ninline std::optional<ThreeBlockErasurePlan> three_block_difference_erasure(std::span<const\
    \ int> p) {\n    if (p.size() % 3)\n        return std::nullopt;\n    if (p.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    three block length\");\n    const int n = int(p.size() / 3);\n    if (!n)\n  \
    \      return ThreeBlockErasurePlan{0, {}};\n    using Item = std::pair<int, int>;\n\
    \    std::priority_queue<Item> left;\n    std::priority_queue<Item, std::vector<Item>,\
    \ std::greater<Item>> right;\n    std::vector<std::int64_t> small(n + 1), large(n\
    \ + 1);\n    std::int64_t a = 0, b = 0;\n    for (int i = 0; i < 2 * n; ++i) {\n\
    \        left.emplace(p[i], i);\n        a += p[i];\n        if (int(left.size())\
    \ > n) {\n            a -= left.top().first;\n            left.pop();\n      \
    \  }\n        if (i + 1 >= n)\n            small[i + 1 - n] = a;\n    }\n    for\
    \ (int i = 3 * n - 1; i >= n; --i) {\n        right.emplace(p[i], i);\n      \
    \  b += p[i];\n        if (int(right.size()) > n) {\n            b -= right.top().first;\n\
    \            right.pop();\n        }\n        if (i <= 2 * n)\n            large[i\
    \ - n] = b;\n    }\n    int cut = n;\n    std::int64_t opt = small[0] - large[0];\n\
    \    for (int j = 1; j <= n; ++j)\n        if (small[j] - large[j] < opt) {\n\
    \            cut = n + j;\n            opt = small[j] - large[j];\n        }\n\
    \    std::vector<int> u, v;\n    for (int i = 0; i < cut; ++i)\n        u.push_back(i);\n\
    \    for (int i = cut; i < 3 * n; ++i)\n        v.push_back(i);\n    std::sort(u.begin(),\
    \ u.end(), [&](int x, int y) { return Item{p[x], x} < Item{p[y], y}; });\n   \
    \ std::sort(v.begin(), v.end(), [&](int x, int y) { return Item{p[x], x} > Item{p[y],\
    \ y}; });\n    u.resize(n);\n    v.resize(n);\n    u.insert(u.end(), v.begin(),\
    \ v.end());\n    std::sort(u.begin(), u.end());\n    return ThreeBlockErasurePlan{opt,\
    \ {u.begin(), u.end()}};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeBlockDifferenceErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range_09.cpp
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeBlockDifferenceErasure.hpp
layout: document
title: "3N \u500B\u304B\u3089 N \u500B\u6D88\u3057\u3066\u6B8B\u308B\u524D\u534A\u3068\
  \u5F8C\u534A\u306E\u548C\u306E\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

長さ 3N の列から N 点を削除し、残る列の先頭 N 点の和から末尾 N 点の和を引いた値を最小にする。 最小差と残す 2N 個の元添字。

## API

`eez::daily::three_block_difference_erasure(p)`

差の絶対値ではなく符号付き値を最小化。長さが 3 の倍数でなければ std::nullopt。長さ≤INT_MAX。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThreeBlockDifferenceErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2};
    auto a=three_block_difference_erasure(p);
    assert(a && a->difference==-1);
}
~~~

## 成立する理由

前後の境界を固定すると、左側から最小の N 個、右側から最大の N 個を残せばよい。二つの向きからヒープを走らせて各切れ目の和を求め、最適境界で保持要素を再構成する。

## 最大化する問題への対応

[AtCoder ARC074 D「3N Numbers」](https://atcoder.jp/contests/arc074/tasks/arc074_b) は差の**最大化**を求める。P を逆順にしてこの API を呼び、返った `difference` の符号を反転すればよい。逆順では前半と後半が入れ替わるためで、要素自体の符号を変える必要はない。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HeapNeighborSequenceFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeapNeighborSequenceFill.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/HeapNeighborSequenceFill.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeapNeighborSequenceFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HeapNeighborSequenceFill.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::optional<std::vector<int>> heap_neighbor_sequence_fill(const\
    \ std::vector<int> &a,\n                                                     \
    \              int cap) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (cap\
    \ < 1) {\n    throw std::invalid_argument(\"invalid cap\");\n  }\n  for (int v\
    \ : a) {\n    if (v < 0 || v > cap) {\n      throw std::invalid_argument(\"invalid\
    \ fixed value\");\n    }\n  }\n  if (a.empty()) {\n    return a;\n  }\n  if (cap\
    \ == 1) {\n    if (a.size() > 1) {\n      return std::nullopt;\n    }\n    return\
    \ std::vector<int>{1};\n  }\n  auto near = [](int x) { return x == 1 ? 2 : x /\
    \ 2; };\n  std::vector<int> out = a;\n  int n = (int)a.size(), first = 0;\n  while\
    \ (first < n && !a[first]) {\n    ++first;\n  }\n  if (first == n) {\n    out[0]\
    \ = 1;\n    first = 0;\n  }\n  for (int i = first - 1; i >= 0; --i) {\n    out[i]\
    \ = near(out[i + 1]);\n  }\n  int prev = first;\n  for (int i = first + 1; i <\
    \ n; ++i) {\n    if (a[i]) {\n      std::vector<int> up, down;\n      int x =\
    \ out[prev], y = a[i];\n      while (x != y) {\n        if (x > y) {\n       \
    \   up.push_back(x);\n          x /= 2;\n        } else {\n          down.push_back(y);\n\
    \          y /= 2;\n        }\n      }\n      up.push_back(x);\n      up.insert(up.end(),\
    \ down.rbegin(), down.rend());\n      int dist = (int)up.size() - 1, extra = i\
    \ - prev - dist;\n      if (extra < 0 || extra % 2) {\n        return std::nullopt;\n\
    \      }\n      for (int t = 1; t <= extra; ++t) {\n        out[prev + t] = (t\
    \ & 1) ? near(out[prev]) : out[prev];\n      }\n      for (int t = 1; t <= dist;\
    \ ++t) {\n        out[prev + extra + t] = up[t];\n      }\n      prev = i;\n \
    \   }\n  }\n  for (int i = prev + 1; i < n; ++i) {\n    out[i] = near(out[i -\
    \ 1]);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HeapNeighborSequenceFill.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HeapNeighborSequenceFill.hpp
layout: document
title: "\u96A3\u304C\u4E8C\u5206\u30D2\u30FC\u30D7\u306E\u89AA\u5B50\u306B\u306A\u308B\
  \u3088\u3046\u306B\u6574\u6570\u5217\u306E\u7A74\u3092\u57CB\u3081\u308B"
---

上限付き正整数列の一部が指定される。隣接値の一方が他方の二進ヒープ番号の親（2で割った商）になるように未指定値を埋める。

## API

`eez::daily::heap_neighbor_sequence_fill(a,cap)`

0を未指定として受け取り、可能なら完成列、不能なら nullopt。 上限は正の int。指定値は $1\ldots\mathrm{cap}$。上限が一の場合も判定する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+A\log C)$ 時間、結果込み $O(N+\log C)$ 空間。$A$ は指定位置数、$C$ は値上限。

## 使用例

~~~cpp
#include "daily/algorithm/HeapNeighborSequenceFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=heap_neighbor_sequence_fill({4,0,1,0,3},10); assert(!p);
}
~~~

## 成立する理由

隣接条件で許される辺は上限までの二分木。固定した二点の間の歩数が木距離以上かつ同じ偶奇であれば、最短路に二歩の往復を足せる。左右端が指定されない部分は任意の隣へ行って戻るだけで埋まる。

**関連問題：** [CF1981C](https://codeforces.com/contest/1981/problem/C)

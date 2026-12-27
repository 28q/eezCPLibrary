---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RecursiveBurgerLayers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecursiveBurgerLayers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RecursiveBurgerLayers.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecursiveBurgerLayers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RecursiveBurgerLayers.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass RecursiveBurgerLayers {\n  using I\
    \ = std::int64_t;\n  std::vector<I> h, p;\n\npublic:\n  explicit RecursiveBurgerLayers(int\
    \ level) {\n    if (level < 0 || level > 61) {\n      throw std::invalid_argument(\"\
    invalid level\");\n    }\n    h = {1};\n    p = {1};\n    for (int i = 1; i <=\
    \ level; ++i) {\n      h.push_back(2 * h.back() + 3);\n      p.push_back(2 * p.back()\
    \ + 1);\n    }\n  }\n  I prefix(I x) const {\n    if (x < 0 || x > h.back()) {\n\
    \      throw std::out_of_range(\"layer prefix\");\n    }\n    I ans = 0;\n   \
    \ for (int i = int(h.size()) - 1; i > 0; --i) {\n      if (!x) {\n        break;\n\
    \      }\n      if (x >= h[i]) {\n        return ans + p[i];\n      }\n      --x;\n\
    \      if (x <= h[i - 1]) {\n        continue;\n      }\n      ans += p[i - 1]\
    \ + 1;\n      x -= h[i - 1] + 1;\n    }\n    return ans + (x > 0);\n  }\n  I select(I\
    \ k) const {\n    if (k < 1 || k > p.back()) {\n      throw std::out_of_range(\"\
    patty rank\");\n    }\n    I off = 0;\n    for (int i = int(p.size()) - 1; i >\
    \ 0; --i) {\n      ++off;\n      if (k <= p[i - 1]) {\n        continue;\n   \
    \   }\n      off += h[i - 1];\n      if (k == p[i - 1] + 1) {\n        return\
    \ off;\n      }\n      ++off;\n      k -= p[i - 1] + 1;\n    }\n    return off;\n\
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RecursiveBurgerLayers.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RecursiveBurgerLayers.hpp
layout: document
title: "\u518D\u5E30\u7684\u306B\u91CD\u306D\u305F\u5C64\u306E\u63A5\u982D\u8F9E\u500B\
  \u6570\u3068\u6307\u5B9A\u5C64\u306E\u4F4D\u7F6E\u3092\u6C42\u3081\u308B"
---

レベル 0 は P、次のレベルは B・前レベル・P・前レベル・B の連結とする。先頭 $x$ 層の P の枚数と、第 $k$ 個の P の位置を求める。

## API

`eez::daily::RecursiveBurgerLayers(level)`

列を展開せず rank と select に答える。 レベル $0\ldots61$。prefix(x) は先頭 x 個、select(k) は 1 始まりの P 番号から 0 始まり位置。範囲外は例外。

**計算量：** 構築 $O(L)$、両照会 $O(L)$ 時間。保存領域 $O(L)$。

## 使用例

~~~cpp
#include "daily/algorithm/RecursiveBurgerLayers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RecursiveBurgerLayers a(1); assert(a.prefix(3)==2 && a.select(2)==2);
}
~~~

## 成立する理由

大きい層を二つの同形ブロックと三つの単層に分割する。丸ごと通過するブロックでは長さ・P 数を一度に処理し、境界を含む片側だけで続ける。

**関連問題：** [ABC115D](https://atcoder.jp/contests/abc115/tasks/abc115_d)

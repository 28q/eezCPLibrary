---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_61.cpp
    title: tests/sequence_transforms/range2_61.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSumCappedProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSumCappedProduct.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingSumCappedProduct.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSumCappedProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSumCappedProduct.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <optional>\nnamespace\
    \ eez::daily {\ninline std::optional<int> alternating_sum_capped_product(const\
    \ std::vector<int> &a, std::int64_t k,\n                                     \
    \                    int limit) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (limit\
    \ < 0) {\n    throw std::invalid_argument(\"negative limit\");\n  }\n  if (limit\
    \ > std::numeric_limits<int>::max() - 2) {\n    throw std::length_error(\"limit\
    \ too large\");\n  }\n  std::int64_t S = 0;\n  for (int v : a) {\n    if (v <\
    \ 0) {\n      throw std::invalid_argument(\"negative entry\");\n    }\n    S +=\
    \ v;\n  }\n  if (a.empty() || k < -S || k > S) {\n    return std::nullopt;\n \
    \ }\n  if (2 * S + 1 > std::numeric_limits<int>::max()) {\n    throw std::length_error(\"\
    sum too large\");\n  }\n  int P = limit + 2;\n  std::size_t w = (2 * S + 64) /\
    \ 64;\n  using W = std::uint64_t;\n  std::vector<W> dp;\n  if (std::size_t(P)\
    \ > dp.max_size() / 2 / w) {\n    throw std::length_error(\"table too large\"\
    );\n  }\n  dp.resize(2 * std::size_t(P) * w);\n  auto off = [&](int p, int par)\
    \ { return (std::size_t(2) * p + par) * w; };\n  for (int v : a) {\n    auto nx\
    \ = dp;\n    std::size_t x = std::size_t(S + v);\n    nx[off(std::min(v, P - 1),\
    \ 1) + x / 64] |= W(1) << (x % 64);\n    std::size_t whole = v / 64;\n    int\
    \ b = v % 64;\n    for (int p = 0; p < P; ++p) {\n      for (int par = 0; par\
    \ < 2; ++par) {\n        int q = int(std::min<std::int64_t>(P - 1, std::int64_t(p)\
    \ * v));\n        auto src = off(p, par), dst = off(q, 1 - par);\n        for\
    \ (std::size_t i = 0; i < w; ++i) {\n          W z = dp[src + i];\n          if\
    \ (!z) {\n            continue;\n          }\n          if (!par && i + whole\
    \ < w) {\n            auto j = i + whole;\n            nx[dst + j] |= z << b;\n\
    \            if (b && j + 1 < w) {\n              nx[dst + j + 1] |= z >> (64\
    \ - b);\n            }\n          } else if (par && i >= whole) {\n          \
    \  auto j = i - whole;\n            nx[dst + j] |= z >> b;\n            if (b\
    \ && j) {\n              nx[dst + j - 1] |= z << (64 - b);\n            }\n  \
    \        }\n        }\n      }\n    }\n    dp.swap(nx);\n  }\n  std::size_t x\
    \ = std::size_t(S + k);\n  for (int p = limit; p >= 0; --p) {\n    if (((dp[off(p,\
    \ 0) + x / 64] | dp[off(p, 1) + x / 64]) >> (x % 64)) & 1u) {\n      return p;\n\
    \    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingSumCappedProduct.hpp
  requiredBy:
  - tests/sequence_transforms/range2_61.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingSumCappedProduct.hpp
layout: document
title: "\u6307\u5B9A\u4EA4\u4E92\u548C\u306E\u975E\u7A7A\u90E8\u5206\u5217\u306E\u7A4D\
  \u3092\u4E0A\u9650\u5185\u3067\u6700\u5927\u5316\u3059\u308B"
---

非負整数列から非空部分列を選び、先頭からの交互和が指定値となり、かつ各項の積が上限以下となる最大積を求める。

## API

`eez::daily::alternating_sum_capped_product(a,k,limit)`

達成不能は nullopt。値と上限は非負、総和の2倍と上限+2は int 内。

**計算量：** $S=\sum A$, $W=\lceil(2S+1)/64\rceil$ として $O(N(L+2)W)$ 時間、$O((L+2)W)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingSumCappedProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_sum_capped_product({1,2,3},2,10)==6);
}
~~~

## 成立する理由

積と選択長の偶奇別に、交互和をビット集合にする。上限超過の積も一状態にまとめて残す。これにより後ろの0で積が上限内に戻る経路を失わない。

**関連問題：** [LC3509](https://leetcode.com/problems/maximum-product-of-subsequences-with-an-alternating-sum-equal-to-k/)

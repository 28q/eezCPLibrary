---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_33.cpp
    title: tests/sequence_transforms/range2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptySubsequenceDotProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptySubsequenceDotProduct.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NonemptySubsequenceDotProduct.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonemptySubsequenceDotProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonemptySubsequenceDotProduct.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::optional<std::int64_t> nonempty_subsequence_dot_product(const\
    \ std::vector<int> &a,\n                                                     \
    \               const std::vector<int> &b) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (b.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"sequence too long\");\n  }\n  if (a.empty() || b.empty())\
    \ {\n    return std::nullopt;\n  }\n  if (a.size() < b.size()) {\n    return nonempty_subsequence_dot_product(b,\
    \ a);\n  }\n  using I = std::int64_t;\n  constexpr I neg = std::numeric_limits<I>::min();\n\
    \  std::vector<I> dp(b.size() + 1, neg);\n  for (int x : a) {\n    I diag = neg;\n\
    \    for (std::size_t j = 1; j <= b.size(); ++j) {\n      I prev = dp[j], p =\
    \ I(x) * b[j - 1], v = std::max<I>(0, diag);\n      if (p > 0 && v > std::numeric_limits<I>::max()\
    \ - p) {\n        throw std::overflow_error(\"dot product\");\n      }\n     \
    \ dp[j] = std::max({dp[j], dp[j - 1], v + p});\n      diag = prev;\n    }\n  }\n\
    \  return dp.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonemptySubsequenceDotProduct.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonemptySubsequenceDotProduct.hpp
layout: document
title: "\u4E8C\u5217\u306E\u540C\u3058\u9577\u3055\u306E\u975E\u7A7A\u90E8\u5206\u5217\
  \u3069\u3046\u3057\u306E\u5185\u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
---

二つの整数列から、それぞれ同じ正の長さの部分列を選ぶ。対応位置の積の総和の最大値を求める。

## API

`eez::daily::nonempty_subsequence_dot_product(a,b)`

最大内積を int64_t で返す。どちらかの列が空なら nullopt、真の最大値が表現不能なら overflow_error。 0 を便宜的な空の答えとはしないので、最適値が負の入力にも対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NM)$ 時間、短い方の列長を $S$ として $O(S)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NonemptySubsequenceDotProduct.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(nonempty_subsequence_dot_product({2,1,-2,5},{3,0,-6})==18);
}
~~~

## 成立する理由

末尾同士を組にする場合はその積に、両端を除く接頭辞の最適値の正の部分を足す。組にしない場合はどちらかの末尾を捨てる。新しい組から開始できるが、最終答案に空列は混ぜない。

**関連問題：** [LC1458](https://leetcode.com/problems/max-dot-product-of-two-subsequences/)

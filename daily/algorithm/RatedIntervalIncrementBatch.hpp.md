---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_28.cpp
    title: tests/sequence_transforms/range2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RatedIntervalIncrementBatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatedIntervalIncrementBatch.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RatedIntervalIncrementBatch.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RatedIntervalIncrementBatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RatedIntervalIncrementBatch.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::int64_t>\nrated_interval_increment_batch(const std::vector<int>\
    \ &a,\n                               const std::vector<std::pair<int, int>> &rounds)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (rounds.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n    throw\
    \ std::length_error(\"too many rounds\");\n  }\n  for (auto [l, r] : rounds) {\n\
    \    if (l > r) {\n      throw std::invalid_argument(\"reversed interval\");\n\
    \    }\n  }\n  if (a.empty()) {\n    return {};\n  }\n  using I = std::int64_t;\n\
    \  int n = (int)a.size();\n  std::vector<int> order(n);\n  std::iota(order.begin(),\
    \ order.end(), 0);\n  std::sort(order.begin(), order.end(), [&](int i, int j)\
    \ { return a[i] < a[j]; });\n  I base = a[order[0]];\n  std::vector<I> d(n);\n\
    \  for (int i = 1; i < n; ++i) {\n    d[i] = I(a[order[i]]) - a[order[i - 1]];\n\
    \  }\n  FenwickTree<I> f(std::move(d));\n  for (auto [l, r] : rounds) {\n    auto\
    \ lo = f.lower_bound(I(l) - base), hi = f.lower_bound(I(r) + 1 - base);\n    if\
    \ (lo < hi) {\n      f.add(lo, 1);\n      if (hi < a.size()) {\n        f.add(hi,\
    \ -1);\n      }\n    }\n  }\n  std::vector<I> out(n);\n  for (int i = 0; i < n;\
    \ ++i) {\n    out[order[i]] = base + f.prefix_sum(i + 1);\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RatedIntervalIncrementBatch.hpp
  requiredBy:
  - tests/sequence_transforms/range2_28.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RatedIntervalIncrementBatch.hpp
layout: document
title: "\u73FE\u5728\u5024\u304C\u6307\u5B9A\u5E2F\u57DF\u306B\u5165\u308B\u3068\u6607\
  \u683C\u3059\u308B\u66F4\u65B0\u306E\u4E00\u62EC\u9069\u7528"
---

複数人の初期値と閉区間列が与えられる。各区間を順に処理し、現在値が区間内にある全員を 1 増やした後の最終値を元の人順で求める。

## API

`eez::daily::rated_interval_increment_batch(initial,rounds)`

最終値の列を int64_t で返す。等しい初期値の人も元の順番に戻る。 初期値・閉区間端点は int。空の人数・空の更新列も許す。左端が右端より大きい更新は無効。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(Q\log Q+N\log Q)$ 時間、$O(Q)$ 空間（$Q$ 人、$N$ 更新、空入力を除く）。

## 使用例

~~~cpp
#include "daily/algorithm/RatedIntervalIncrementBatch.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=rated_interval_increment_batch({2,1,3},{ {1,2},{2,2} }); assert((a==std::vector<std::int64_t>{3,3,3}));
}
~~~

## 成立する理由

整数値への条件付き 1 加算は順序を逆転させない。初期値の昇順に並べると、対象は毎回一つの連続区間になる。隣接差を Fenwick 木に載せ、累積和探索で両境界を得てから差分二点を更新する。

**関連問題：** [ABC389F](https://atcoder.jp/contests/abc389/tasks/abc389_f)

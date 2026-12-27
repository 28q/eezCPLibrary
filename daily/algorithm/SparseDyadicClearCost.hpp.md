---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_25.cpp
    title: tests/sequence_transforms/range2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseDyadicClearCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseDyadicClearCost.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseDyadicClearCost.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseDyadicClearCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SparseDyadicClearCost.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::int64_t sparse_dyadic_clear_cost(int height, const std::vector<std::uint64_t>\
    \ &a,\n                                             std::int64_t empty_cost, std::int64_t\
    \ unit_cost) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using U\
    \ = std::uint64_t;\n  using I = std::int64_t;\n  if (height < 0 || height > 32\
    \ || empty_cost < 0 || unit_cost < 0) {\n    throw std::invalid_argument(\"invalid\
    \ height or costs\");\n  }\n  U length = U(1) << height;\n  auto p = a;\n  for\
    \ (U x : p) {\n    if (x >= length) {\n      throw std::invalid_argument(\"position\
    \ outside domain\");\n    }\n  }\n  std::sort(p.begin(), p.end());\n  const U\
    \ cap = static_cast<U>(std::numeric_limits<I>::max()) + 1;\n  auto mul = [&](U\
    \ x, U y) {\n    if (!x || !y) {\n      return U(0);\n    }\n    return x > cap\
    \ / y ? cap : x * y;\n  };\n  auto rec = [&](auto &&self, U start, U len, int\
    \ l, int r) -> U {\n    if (l == r) {\n      return static_cast<U>(empty_cost);\n\
    \    }\n    U whole = mul(mul((U)unit_cost, len), static_cast<U>(r - l));\n  \
    \  if (len == 1 || !whole) {\n      return whole;\n    }\n    U half = len / 2,\
    \ middle = start + half;\n    int m = static_cast<int>(std::lower_bound(p.begin()\
    \ + l, p.begin() + r, middle) - p.begin());\n    U x = self(self, start, half,\
    \ l, m), y = self(self, middle, half, m, r);\n    return std::min(whole, x >=\
    \ cap - y ? cap : x + y);\n  };\n  U ans = rec(rec, 0, length, 0, (int)p.size());\n\
    \  if (ans == cap) {\n    throw std::overflow_error(\"minimum clearing cost\"\
    );\n  }\n  return static_cast<I>(ans);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseDyadicClearCost.hpp
  requiredBy:
  - tests/sequence_transforms/range2_25.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseDyadicClearCost.hpp
layout: document
title: "\u758E\u306A\u4E8C\u51AA\u533A\u9593\u3092\u4E00\u62EC\u6D88\u53BB\u307E\u305F\
  \u306F\u4E8C\u5206\u3057\u3066\u6700\u5C0F\u8CBB\u7528\u3067\u7A7A\u306B\u3059\u308B"
---

長さ $2^H$ の整数区間に点が複数置かれる。空区間の一括処理は $A$、非空は $B$×長さ×点数。二等分して両側を個別処理する選択も許し、最少費用を求める。

## API

`eez::daily::sparse_dyadic_clear_cost(height,positions,empty_cost,unit_cost)`

初期区間全体を空にする最小費用。 $0\le H\le32$。位置は0始まり、同一位置の重複可。費用は非負 int64_t。最適値が int64_t を超えると overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+NH)$ 時間、$O(N+H)$ 空間（空入力は定数時間）。

## 使用例

~~~cpp
#include "daily/algorithm/SparseDyadicClearCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(sparse_dyadic_clear_cost(2,{0,3},1,1)==4);
}
~~~

## 成立する理由

点を整列して持てば、区間の点数と両側の範囲は二分探索で取り出せる。非空区間だけ深く展開し、一括費用と両子の最適値の和を比較する。値が大きい候補だけを飽和させ、安い分割を失わない。

**関連問題：** [CF1111C](https://codeforces.com/contest/1111/problem/C)

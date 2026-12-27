---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_35.cpp
    title: tests/sequence_transforms/range2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestAffinePickOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAffinePickOrder.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BestAffinePickOrder.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAffinePickOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestAffinePickOrder.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t> best_affine_pick_order(std::vector<std::pair<int,\
    \ int>> a,\n                                                          int k) {\n\
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k < 0) {\n\
    \    throw std::invalid_argument(\"negative count\");\n  }\n  for (auto [u, v]\
    \ : a) {\n    if (u < 1 || v < 0) {\n      throw std::invalid_argument(\"invalid\
    \ affine function\");\n    }\n  }\n  if (k > (int)a.size()) {\n    return std::nullopt;\n\
    \  }\n  using I = std::int64_t;\n  using U = std::uint64_t;\n  std::sort(a.begin(),\
    \ a.end(), [](auto f, auto g) {\n    bool id1 = f.first == 1 && !f.second, id2\
    \ = g.first == 1 && !g.second;\n    if (id1 != id2) {\n      return id1;\n   \
    \ }\n    return I(f.second) * (g.first - 1) > I(g.second) * (f.first - 1);\n \
    \ });\n  const U cap = U(std::numeric_limits<I>::max()) + 1;\n  std::vector<U>\
    \ dp(k + 1);\n  dp[0] = 1;\n  int used = 0;\n  for (auto [m, b] : a) {\n    ++used;\n\
    \    for (int j = std::min(k, used); j > 0; --j) {\n      U v = dp[j - 1];\n \
    \     if (!v) {\n        continue;\n      }\n      U z = v > (cap - U(b)) / U(m)\
    \ ? cap : v * U(m) + U(b);\n      dp[j] = std::max(dp[j], z);\n    }\n  }\n  if\
    \ (dp[k] >= cap) {\n    throw std::overflow_error(\"composition result\");\n \
    \ }\n  return I(dp[k]);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BestAffinePickOrder.hpp
  requiredBy:
  - tests/sequence_transforms/range2_35.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestAffinePickOrder.hpp
layout: document
title: "\u6307\u5B9A\u500B\u6570\u306E\u4E00\u6B21\u95A2\u6570\u3092\u4E26\u3079\u3066\
  \u5408\u6210\u5024\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数係数の関数 $f_i(x)=a_i x+b_i$ から異なる $K$ 個を選び、好きな順に初期値 1 に適用する。得られる最大値を求める。

## API

`eez::daily::best_affine_pick_order(functions,k)`

最大値。選ぶ個数が候補数を超える場合は nullopt、真の答えが int64_t に収まらなければ overflow_error。 各関数は $a_i\ge1,b_i\ge0$ を満たす int の組。恒等写像・平行移動も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+NK)$ 時間、入力の並べ替え込み $O(N+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BestAffinePickOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(best_affine_pick_order({ {2,0},{1,5},{3,0} },2)==18);
}
~~~

## 成立する理由

隣接二関数のどちらを先に適用すると得かは、初期値によらず $(a_j-1)b_i$ と $(a_i-1)b_j$ の比較で決まる。恒等写像を別扱いしてこの順に整列し、個数ごとの最大値を DP する。

**関連問題：** [ABC366F](https://atcoder.jp/contests/abc366/tasks/abc366_f)

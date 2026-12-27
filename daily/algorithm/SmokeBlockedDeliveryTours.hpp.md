---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_25.cpp
    title: tests/sequence_grid2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_25_samples.cpp
    title: tests/sequence_grid2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SmokeBlockedDeliveryTours.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmokeBlockedDeliveryTours.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SmokeBlockedDeliveryTours.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SmokeBlockedDeliveryTours.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmokeBlockedDeliveryTours.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_map>\n\
    namespace eez::daily::board {\ninline std::uint64_t smoke_blocked_delivery_tours(const\
    \ Bits &a, std::size_t max_states = 3000000) {\n  auto [h, w] = detail::shape(a);\n\
    \  std::vector<Cell> p;\n  Cell home{-1, -1};\n  for (int r = 0; r < h; ++r) {\n\
    \    for (int c = 0; c < w; ++c) {\n      char x = a[r][c];\n      if (x == 'H')\
    \ {\n        p.push_back({r, c});\n      } else if (x == 'C' && home.r < 0) {\n\
    \        home = {r, c};\n      } else if (x != '.') {\n        throw std::invalid_argument(\"\
    house or church\");\n      }\n    }\n  }\n  if (home.r < 0 || p.size() > 23) {\n\
    \    throw std::invalid_argument(\"church or house count\");\n  }\n  int n = p.size();\n\
    \  p.push_back(home);\n  using U = std::uint64_t;\n  unsigned all = (1U << n)\
    \ - 1;\n  std::vector<std::vector<unsigned>> mid(n + 1, std::vector<unsigned>(n\
    \ + 1, ~0U));\n  for (int i = 0; i <= n; ++i) {\n    for (int j = 0; j <= n; ++j)\
    \ {\n      auto [r, c] = p[i];\n      auto [y, x] = p[j];\n      if (r != y &&\
    \ c != x) {\n        continue;\n      }\n      unsigned m = 0;\n      for (int\
    \ k = 0; k < n; ++k) {\n        auto [v, u] = p[k];\n        if ((r == y && v\
    \ == r && std::min(c, x) < u && u < std::max(c, x)) ||\n            (c == x &&\
    \ u == c && std::min(r, y) < v && v < std::max(r, y))) {\n          m |= 1U <<\
    \ k;\n        }\n      }\n      mid[i][j] = m;\n    }\n  }\n  std::unordered_map<U,\
    \ U> memo;\n  auto solve = [&](auto &&self, int i, unsigned m) -> U {\n    if\
    \ (m == all) {\n      return mid[i][n] != ~0U && !(m & mid[i][n]);\n    }\n  \
    \  U key = (U(m) << 5) | unsigned(i);\n    auto it = memo.find(key);\n    if (it\
    \ != memo.end()) {\n      return it->second;\n    }\n    if (memo.size() >= max_states)\
    \ {\n      throw std::length_error(\"memo budget\");\n    }\n    memo.emplace(key,\
    \ 0);\n    U v = 0;\n    for (int j = 0; j < n; ++j) {\n      if (!(m >> j & 1)\
    \ && mid[i][j] != ~0U && !(m & mid[i][j])) {\n        U d = self(self, j, m |\
    \ 1U << j);\n        if (std::numeric_limits<U>::max() - v < d) {\n          throw\
    \ std::overflow_error(\"tour count\");\n        }\n        v += d;\n      }\n\
    \    }\n    memo[key] = v;\n    return v;\n  };\n  return solve(solve, n, 0);\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SmokeBlockedDeliveryTours.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SmokeBlockedDeliveryTours.hpp
layout: document
title: "\u914D\u9054\u6E08\u307F\u306E\u5BB6\u304C\u901A\u884C\u3092\u585E\u3050\u76F4\
  \u9032\u5DE1\u56DE\u306E\u9806\u5E8F\u6570\u3092\u6C42\u3081\u308B"
---

教会から同じ行か列へ直進して未配達の家に降りる。未配達の家や教会は飛び越せるが、配達済みの家は飛び越せない。全ての家を一度ずつ訪問して教会に戻る順序を数える。

## API

`smoke_blocked_delivery_tours(board,max_states=3000000)`。.は空き、Hは家、Cは教会、家は23以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SmokeBlockedDeliveryTours.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(smoke_blocked_delivery_tours({"CH"})==1);
}
~~~
{% endraw %}

## 正当性

各建物の組について共通の行・列で間にある家をマスクにする。現在地と訪問集合が同じなら合法な残りの訪問順序は同じ。未訪問の行き先を選び、教会への最後の直進も同条件で確認する。

## 計算量・制約

家数 $P$、到達メモ状態数 $T$ として期待時間 $O(HW+P^3+TP)$、空間 $O(P^2+T)$。最悪は指数的。uint64の加算超過は例外。

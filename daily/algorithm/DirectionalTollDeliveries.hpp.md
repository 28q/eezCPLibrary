---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_47.cpp
    title: tests/sequence_grid2_47.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_47_samples.cpp
    title: tests/sequence_grid2_47_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DirectionalTollDeliveries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectionalTollDeliveries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DirectionalTollDeliveries.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectionalTollDeliveries.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectionalTollDeliveries.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\nstruct DeliveryToll {\n  char op;\n  int v;\n};\n\
    struct GridOrder {\n  Cell at;\n  int pay;\n};\ninline std::optional<std::int64_t>\
    \ directional_toll_deliveries(int h, int w, Cell s, int T,\n                 \
    \                                              const std::array<DeliveryToll,\
    \ 4> &f,\n                                                               const\
    \ std::vector<GridOrder> &o) {\n  if (h <= 0 || w <= 0 || h > 10 || w > 10 ||\
    \ T < 0 || T > 20 || o.size() > 10) {\n    throw std::invalid_argument(\"bounds\"\
    );\n  }\n  auto at = [&](Cell p) {\n    if (p.r < 0 || p.r >= h || p.c < 0 ||\
    \ p.c >= w) {\n      throw std::out_of_range(\"cell\");\n    }\n    return p.r\
    \ * w + p.c;\n  };\n  int src = at(s), M = 1 << o.size(), n = h * w;\n  std::vector<int>\
    \ id(n, -1);\n  for (int i = 0; i < int(o.size()); ++i) {\n    int p = at(o[i].at);\n\
    \    if (p == src || id[p] >= 0 || o[i].pay < 1 || o[i].pay > 4) {\n      throw\
    \ std::invalid_argument(\"customer\");\n    }\n    id[p] = i;\n  }\n  for (auto\
    \ t : f) {\n    if (t.v < 1 || t.v > 4 || (t.op != '+' && t.op != '-' && t.op\
    \ != '*' && t.op != '/')) {\n      throw std::invalid_argument(\"toll\");\n  \
    \  }\n  }\n  using I = std::int64_t;\n  constexpr I bad = std::numeric_limits<I>::min();\n\
    \  std::vector<I> a(M * n, bad), b(a);\n  a[src] = 0;\n  for (int t = 0; t < T;\
    \ ++t) {\n    std::fill(b.begin(), b.end(), bad);\n    for (int m = 0; m < M;\
    \ ++m) {\n      for (int p = 0; p < n; ++p) {\n        if (a[m * n + p] != bad)\
    \ {\n          for (int d = 0; d <= 4; ++d) {\n            int r = p / w, c =\
    \ p % w;\n            I val = a[m * n + p];\n            if (d != 4) {\n     \
    \         r += detail::dr[d];\n              c += detail::dc[d];\n           \
    \   if (r < 0 || r >= h || c < 0 || c >= w) {\n                continue;\n   \
    \           }\n              auto [op, k] = f[d];\n              if (op == '+')\
    \ {\n                val += k;\n              } else if (op == '-') {\n      \
    \          val -= k;\n              } else if (op == '*') {\n                val\
    \ *= k;\n              } else {\n                val = val / k - (val % k < 0);\n\
    \              }\n            }\n            int q = r * w + c, j = id[q];\n \
    \           auto &u = b[m * n + q];\n            u = std::max(u, val);\n     \
    \       if (j >= 0 && !(m >> j & 1)) {\n              auto &v = b[(m | (1 << j))\
    \ * n + q];\n              v = std::max(v, val + o[j].pay);\n            }\n \
    \         }\n        }\n      }\n    }\n    a.swap(b);\n  }\n  I ans = *std::max_element(a.end()\
    \ - n, a.end());\n  if (ans == bad) {\n    return {};\n  }\n  return ans;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DirectionalTollDeliveries.hpp
  requiredBy:
  - tests/sequence_grid2_47_samples.cpp
  - tests/sequence_grid2_47.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DirectionalTollDeliveries.hpp
layout: document
title: "\u65B9\u5411\u5225\u306E\u6599\u91D1\u6F14\u7B97\u304C\u3042\u308B\u8857\u3067\
  \u5168\u914D\u9054\u5F8C\u306E\u6700\u5927\u6240\u6301\u91D1\u3092\u6C42\u3081\u308B"
---

各方向の移動によって所持金に正定数の加減乗除が適用される。格子で待機もでき、顧客を訪問したとき一回限りの配達収入を任意で得る。制限手数で全配達する最大の最終所持金を求める。

## API

`directional_toll_deliveries(h,w,s,minutes,tolls,orders)`。方向は北東南西。20手・顧客10・演算定数と報酬1..4まで。負数の除算は床。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DirectionalTollDeliveries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<DeliveryToll,4>f;f.fill({'+',1});assert(directional_toll_deliveries(1,2,{0,0},1,f,{{{0,1},2}})==3);
}
~~~
{% endraw %}

## 正当性

同じ時刻・位置・完了集合なら所持金の大きい状態が小さいものを常に支配する。全料金関数が単調非減少で同じ移動・受取を再現できるからである。移動後の顧客では受取と見送りを分ける。

## 計算量・制約

顧客 $P$、手数 $T$ として時間 $O(THW2^P)$、空間 $O(HW2^P)$。

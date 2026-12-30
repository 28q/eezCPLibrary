---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_04.cpp
    title: tests/sequence_grid_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MatrixRingRotationPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatrixRingRotationPlan.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatrixRingRotationPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MatrixRingRotationPlan.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ RingRotationPlan {\n    std::int64_t moves;\n    std::vector<int> offsets;\n\
    };\n// Relative to clockwise perimeter enumeration: q[k] = p[(k+offset) mod L].\n\
    inline std::optional<RingRotationPlan> matrix_ring_rotation_plan(const Matrix\
    \ &p, const Matrix &q) {\n    auto [h, w] = detail::shape(p);\n    if (detail::shape(q)\
    \ != detail::Shape{h, w})\n        return {};\n    RingRotationPlan out{0, {}};\n\
    \    int t = 0, b = h - 1, l = 0, r = w - 1;\n    for (; t < b && l < r; ++t,\
    \ --b, ++l, --r) {\n        std::vector<std::int32_t> a, v;\n        auto put\
    \ = [&](int i, int j) {\n            a.push_back(p[i][j]);\n            v.push_back(q[i][j]);\n\
    \        };\n        for (int j = l; j <= r; ++j)\n            put(t, j);\n  \
    \      for (int i = t + 1; i <= b; ++i)\n            put(i, r);\n        for (int\
    \ j = r - 1; j >= l; --j)\n            put(b, j);\n        for (int i = b - 1;\
    \ i > t; --i)\n            put(i, l);\n        int n = static_cast<int>(a.size());\n\
    \        std::vector<int> f(n);\n        for (int i = 1, k = 0; i < n; ++i) {\n\
    \            while (k && v[k] != v[i])\n                k = f[k - 1];\n      \
    \      if (v[k] == v[i])\n                ++k;\n            f[i] = k;\n      \
    \  }\n        int best = n;\n        for (std::int64_t i = 0, k = 0; i < 2LL *\
    \ n - 1; ++i) {\n            auto x = a[i % n];\n            while (k && v[k]\
    \ != x)\n                k = f[k - 1];\n            if (v[k] == x)\n         \
    \       ++k;\n            if (k == n) {\n                int s = static_cast<int>(i\
    \ + 1 - n);\n                if (n - s < s)\n                    s -= n;\n   \
    \             if (std::abs(s) < std::abs(best))\n                    best = s;\n\
    \                k = f[k - 1];\n            }\n        }\n        if (best ==\
    \ n)\n            return {};\n        out.moves += std::abs(best);\n        out.offsets.push_back(best);\n\
    \    }\n    for (int i = t; i <= b; ++i)\n        for (int j = l; j <= r; ++j)\n\
    \            if (p[i][j] != q[i][j])\n                return {};\n    return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MatrixRingRotationPlan.hpp
  requiredBy:
  - tests/sequence_grid_04.cpp
  timestamp: '2026-12-25 02:24:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MatrixRingRotationPlan.hpp
layout: document
title: "\u540C\u5FC3\u9577\u65B9\u5F62\u5916\u5468\u306E\u72EC\u7ACB\u5FAA\u74B0\u79FB\
  \u52D5\u306B\u3088\u308B\u884C\u5217\u4E00\u81F4\u306E\u6700\u5C11\u7DCF\u624B\u6570"
---

二つの整数盤面に対し、同心長方形の各外周を独立に一セルずつ両方向へ循環移動して一致させる最小総手数を求める。中央に残る一直線のセルは動かない。

## API

`matrix_ring_rotation_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<RingRotationPlan>` の `moves` と外側からの `offsets`。時計回り列挙を基準に、正のずれ $s$ は目標の位置 $i$ が元の位置 $(i+s)\bmod L$ を読む意味。周期的な値の重複もよい。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatrixRingRotationPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=matrix_ring_rotation_plan({{1,2},{4,3}},{{2,3},{1,4}});
    assert(v && v->moves==1 && v->offsets[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

各外周は互いに素なので独立。目標値の列をパターンにし、元の外周の二重列に対して KMP を走らせると全回転量が得られる。それぞれ時計回りと反時計回りの短い方を比較し、外周ごとの最小手数を加える。中央の非外周領域はそのまま照合する。

## 計算量と契約

時間 $O(HW)$、出力を除く追加空間 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。

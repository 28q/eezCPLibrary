---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_10.cpp
    title: tests/sequence_grid_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CascadeTriangleToggle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CascadeTriangleToggle.hpp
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
  code: "#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CascadeTriangleToggle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CascadeTriangleToggle.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\ninline\
    \ std::vector<Cell> cascade_triangle_toggle(const Bits &from, const Bits &to)\
    \ {\n    auto s = detail::bits(from);\n    if (detail::bits(to) != s)\n      \
    \  throw std::invalid_argument(\"unequal boards\");\n    int h = s.h, w = s.w;\n\
    \    std::vector<char> l(w + 1), r(w + 1), a(w + 1), b(w + 1);\n    std::vector<Cell>\
    \ press;\n    for (int i = 0; i < h; ++i) {\n        std::fill(a.begin(), a.end(),\
    \ 0);\n        std::fill(b.begin(), b.end(), 0);\n        for (int x = 0; x <=\
    \ w; ++x) {\n            a[std::max(0, x - 1)] ^= l[x];\n            b[std::min(w,\
    \ x + 1)] ^= r[x];\n        }\n        int active = 0;\n        for (int j = 0;\
    \ j < w; ++j) {\n            active ^= l[j] ^ r[j];\n            if ((from[i][j]\
    \ != to[i][j]) != bool(active)) {\n                press.push_back({i, j});\n\
    \                a[std::max(0, j - 1)] ^= 1;\n                b[std::min(w, j\
    \ + 2)] ^= 1;\n            }\n        }\n        l.swap(a);\n        r.swap(b);\n\
    \    }\n    return press;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CascadeTriangleToggle.hpp
  requiredBy:
  - tests/sequence_grid_10.cpp
  timestamp: '2026-12-25 02:34:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CascadeTriangleToggle.hpp
layout: document
title: "\u4E0B\u65B9\u3078\u4E00\u6BB5\u305A\u3064\u5E83\u304C\u308B\u4E09\u89D2\u5F62\
  \u53CD\u8EE2\u306E\u6700\u5C0F\u64CD\u4F5C\u5217"
---

あるセルを押すと、そのセルおよび $d$ 行下で横方向に左右 $d$ 以内の全セルが反転する。この操作で二値盤 $P$ を $Q$ に変える最少操作列を求める。

## API

`cascade_triangle_toggle(P,Q)`（名前空間 `eez::daily::board`）

二つの盤は同形で `'0','1'` のみ。三角形は盤外では切り取る。返値は押す座標で、各セル高々一回。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CascadeTriangleToggle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=cascade_triangle_toggle({"000","000"},{"010","111"}); assert(p.size()==1 && (p[0]==Cell{0,1}));
}
~~~
{% endraw %}

## 判定の根拠

上から走査すると、過去の押下による当該行の反転が決まる。この行の不一致セルを押すことが必要十分で下行の操作では代用できない。各三角形の左右の境界を次行へ一つずつ広げ、区間の反転を差分で集計する。

## 計算量と契約

時間 $O(HW+H)$、返値を除く追加領域 $O(W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。

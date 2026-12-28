---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FleetDamageRegister.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FleetDamageRegister.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FleetDamageRegister.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FleetDamageRegister.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FleetDamageRegister.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass FleetDamageRegister {\n  Bits a;\n  int h, w, alive = 0;\n  std::vector<int>\
    \ id, left;\n\npublic:\n  explicit FleetDamageRegister(Bits b) : a(std::move(b))\
    \ {\n    auto s = detail::shape(a);\n    h = s.h;\n    w = s.w;\n    id.assign(h\
    \ * w, -1);\n    for (auto &r : a) {\n      for (auto x : r) {\n        if (x\
    \ != '.' && x != 'x' && x != '@') {\n          throw std::invalid_argument(\"\
    ship\");\n        }\n      }\n    }\n    for (int p = 0; p < h * w; ++p) {\n \
    \     if (id[p] < 0 && a[p / w][p % w] != '.') {\n        int k = left.size();\n\
    \        left.push_back(0);\n        std::vector<int> q{p};\n        id[p] = k;\n\
    \        for (std::size_t i = 0; i < q.size(); ++i) {\n          int u = q[i];\n\
    \          left[k] += a[u / w][u % w] == 'x';\n          for (int d = 0; d < 4;\
    \ ++d) {\n            int r = u / w + detail::dr[d], c = u % w + detail::dc[d];\n\
    \            if (r >= 0 && r < h && c >= 0 && c < w && id[r * w + c] < 0 && a[r][c]\
    \ != '.') {\n              id[r * w + c] = k;\n              q.push_back(r * w\
    \ + c);\n            }\n          }\n        }\n        alive += left[k] > 0;\n\
    \      }\n    }\n  }\n  int afloat() const { return alive; }\n  bool hit(Cell\
    \ p) {\n    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {\n      throw std::out_of_range(\"\
    cell\");\n    }\n    if (a[p.r][p.c] != 'x') {\n      return false;\n    }\n \
    \   a[p.r][p.c] = '@';\n    if (--left[id[p.r * w + p.c]] == 0) {\n      --alive;\n\
    \      return true;\n    }\n    return false;\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FleetDamageRegister.hpp
  requiredBy:
  - tests/sequence_grid2_44.cpp
  - tests/sequence_grid2_44_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FleetDamageRegister.hpp
layout: document
title: "\u65E2\u77E5\u306E\u8239\u4F53\u3078\u306E\u640D\u50B7\u66F4\u65B0\u5F8C\u306B\
  \u751F\u5B58\u3059\u308B\u8239\u306E\u6570\u3092\u8FD4\u3059"
---

水・無傷船体・損傷船体の盤について船体の四連結成分を一隻とする。無傷セル一個以上の船の総数を求め、その後の点攻撃でも更新する。

## API

`FleetDamageRegister(board)` の `afloat(),hit(cell)`。水はドット、無傷x、損傷@。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FleetDamageRegister.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("x@");FleetDamageRegister z(b);assert(z.afloat()==1&&z.hit({0,0})&&z.afloat()==0);
}
~~~
{% endraw %}

## 正当性

船体位置は変わらないので先に各成分に番号を付ける。無傷セル数が1から0になったときだけ生存数を1減らし、同じ点への再指定は無視する。

## 計算量・制約

構築 $O(HW)$、更新・照会 $O(1)$、空間 $O(HW)$。

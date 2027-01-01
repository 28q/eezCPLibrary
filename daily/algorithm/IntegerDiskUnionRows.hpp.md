---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IntegerDiskUnionRows.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntegerDiskUnionRows.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IntegerDiskUnionRows.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/IntegerDiskUnionRows.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntegerDiskUnionRows.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct IntegerRowDisk {\n  int x, y, r;\n};\nstruct IntegerDiskRowUnion {\n\
    \  std::map<std::int64_t, std::vector<std::pair<std::int64_t, std::int64_t>>>\
    \ rows;\n  std::uint64_t count = 0;\n};\ninline IntegerDiskRowUnion integer_disk_union_rows(const\
    \ std::vector<IntegerRowDisk> &a) {\n  using I = std::int64_t;\n  IntegerDiskRowUnion\
    \ z;\n  for (auto p : a) {\n    if (p.r < 0) {\n      throw std::invalid_argument(\"\
    radius\");\n    }\n    I dx = p.r, r2 = I(p.r) * p.r;\n    for (I y = 0; y <=\
    \ p.r; ++y) {\n      while (dx * dx > r2 - y * y) {\n        --dx;\n      }\n\
    \      auto span = std::pair{I(p.x) - dx, I(p.x) + dx};\n      z.rows[I(p.y) +\
    \ y].push_back(span);\n      if (y) {\n        z.rows[I(p.y) - y].push_back(span);\n\
    \      }\n    }\n  }\n  for (auto &kv : z.rows) {\n    auto &v = kv.second;\n\
    \    std::sort(v.begin(), v.end());\n    std::size_t n = 0;\n    for (auto x :\
    \ v) {\n      if (n && x.first <= v[n - 1].second + 1) {\n        v[n - 1].second\
    \ = std::max(v[n - 1].second, x.second);\n      } else {\n        v[n++] = x;\n\
    \      }\n    }\n    v.resize(n);\n    for (auto [l, r] : v) {\n      auto len\
    \ = std::uint64_t(r - l + 1);\n      if (len > std::numeric_limits<std::uint64_t>::max()\
    \ - z.count) {\n        throw std::overflow_error(\"lattice count\");\n      }\n\
    \      z.count += len;\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IntegerDiskUnionRows.hpp
  requiredBy:
  - tests/sequence_grid2_43_samples.cpp
  - tests/sequence_grid2_43.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IntegerDiskUnionRows.hpp
layout: document
title: "\u6574\u6570\u5186\u76E4\u306E\u548C\u96C6\u5408\u306B\u5165\u308B\u683C\u5B50\
  \u70B9\u3092\u91CD\u8907\u306A\u3057\u3067\u884C\u3054\u3068\u306B\u5217\u6319\u3059\
  \u308B"
---

整数中心・整数半径の閉円盤列を与える。一つ以上に含まれる全格子点を、行ごとの互いに素な閉区間に圧縮し、総個数を数える。

## API

`integer_disk_union_rows(disks)`。半径0や重なる円を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IntegerDiskUnionRows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<IntegerRowDisk> a{{0,0,1},{1,0,0}};auto z=integer_disk_union_rows(a);assert(z.count==5);
}
~~~
{% endraw %}

## 正当性

円中心からの行差が増えると横半幅は単調非増加であり、二乗距離で境界を整数のまま調整できる。各行の全区間をソートして重複・隣接を併合すれば二重計数しない。

## 計算量・制約

$S=\sum_i(2r_i+1)$ として時間 $O(S\log(S+1))$、空間 $O(S)$。出力個数が64bitを超えれば例外。

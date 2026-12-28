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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KSmallestRowSelections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KSmallestRowSelections.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KSmallestRowSelections.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/KSmallestRowSelections.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KSmallestRowSelections.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <tuple>\n\
    namespace eez::daily::board {\ninline std::vector<std::int64_t> k_smallest_row_selections(const\
    \ Matrix &rows, int k) {\n  if (k < 0 || rows.size() > std::size_t(std::numeric_limits<int>::max()))\
    \ {\n    throw std::invalid_argument(\"budget\");\n  }\n  if (!k) {\n    return\
    \ {};\n  }\n  using I = std::int64_t;\n  using E = std::tuple<I, int, std::size_t>;\n\
    \  std::vector<I> d{0};\n  for (auto &r : rows) {\n    if (!std::is_sorted(r.begin(),\
    \ r.end())) {\n      throw std::invalid_argument(\"unsorted row\");\n    }\n \
    \   if (r.empty()) {\n      d.clear();\n      continue;\n    }\n    std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> q;\n    for (int i = 0; i < int(d.size());\
    \ ++i) {\n      q.emplace(d[i] + r[0], i, 0);\n    }\n    std::vector<I> v;\n\
    \    while (!q.empty() && int(v.size()) < k) {\n      auto [x, i, j] = q.top();\n\
    \      q.pop();\n      v.push_back(x);\n      if (j + 1 < r.size()) {\n      \
    \  q.emplace(d[i] + r[j + 1], i, j + 1);\n      }\n    }\n    d.swap(v);\n  }\n\
    \  return d;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KSmallestRowSelections.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KSmallestRowSelections.hpp
layout: document
title: "\u6574\u5217\u3057\u305F\u5404\u884C\u304B\u3089\u4E00\u3064\u305A\u3064\u53D6\
  \u308B\u7DCF\u548C\u306E\u5C0F\u3055\u3044K\u500B\u3092\u91CD\u8907\u8FBC\u307F\u3067\
  \u6C42\u3081\u308B"
---

各行が非減少の整数列を与える。各行から一要素ずつ選んだ総和を選択位置が異なるものは別として数え、小さい順にK個まで返す。負数・異なる行長を許す。

## API

`k_smallest_row_selections(rows,k)`。0行の唯一の総和は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KSmallestRowSelections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{1,2});a.emplace_back(std::initializer_list<int>{0,1}); auto z=k_smallest_row_selections(a,3); assert((z==std::vector<std::int64_t>{1,2,2}));
}
~~~
{% endraw %}

## 正当性

途中でK番目より後ろにある部分和は、次の行の最小値を足してもそれ以下の候補が既にK個ある。各部分和と次の行からなる昇順列をヒープで併合し、先頭K個だけ保持する。

## 計算量・制約

入力長 $V$、行数 $H$。時間 $O(V+HK\log(K+1))$、追加空間 $O(K)$。部分和は64bit以内を要する。

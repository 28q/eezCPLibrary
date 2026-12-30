---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillSinkLabels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownhillSinkLabels.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DownhillSinkLabels.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DownhillSinkLabels.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DownhillSinkLabels.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <numeric>\n\
    namespace eez::daily::board {\ninline Matrix downhill_sink_labels(const Matrix\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  int n = h * w;\n  std::vector<int>\
    \ ord(n);\n  std::iota(ord.begin(), ord.end(), 0);\n  std::sort(ord.begin(), ord.end(),\n\
    \            [&](int i, int j) { return a[i / w][i % w] < a[j / w][j % w]; });\n\
    \  Matrix ans(h, std::vector<std::int32_t>(w));\n  for (int i : ord) {\n    int\
    \ r = i / w, c = i % w, lab = -2;\n    for (int d = 0; d < 4; ++d) {\n      int\
    \ y = r + detail::dr[d], x = c + detail::dc[d];\n      if (y >= 0 && y < h &&\
    \ x >= 0 && x < w && a[y][x] < a[r][c]) {\n        int v = ans[y][x];\n      \
    \  lab = lab == -2 ? v : lab == v ? v : -1;\n      }\n    }\n    ans[r][c] = lab\
    \ == -2 ? i : lab;\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DownhillSinkLabels.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DownhillSinkLabels.hpp
layout: document
title: "\u53B3\u5BC6\u306A\u6A19\u9AD8\u964D\u4E0B\u306E\u6709\u5411\u30B0\u30E9\u30D5\
  \u3067\u5230\u9054\u3059\u308B\u7D42\u70B9\u306E\u4E00\u610F\u6027\u5206\u985E"
---

標高の各マスから四近傍の厳密に低い全マスに流れる。各出発点について、水がたどり着く窪地が一つならその番号、複数なら分水嶺を返す。

## API

`downhill_sink_labels(heights)`。同じ標高の隣同士には流れない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DownhillSinkLabels.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=downhill_sink_labels({{1,3,2}}); assert((v[0]==std::vector<std::int32_t>{0,-1,2}));
}
~~~
{% endraw %}

## 正当性

標高の昇順で処理する。低い隣がなければ自身が窪地。すべての低い隣が同じ窪地だけに流れるときに限り、その窪地が唯一の終点になる。

## 計算量・制約

$S=HW$ に対して時間 $O(S\log S)$、空間 $O(S)$。

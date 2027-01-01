---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRowsAfterColumnFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRowsAfterColumnFlips.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UniformRowsAfterColumnFlips.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRowsAfterColumnFlips.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRowsAfterColumnFlips.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct UniformRowClass {\n  std::string flip;\n  std::vector<int> rows;\n\
    };\ninline UniformRowClass uniform_rows_after_column_flips(const Bits &a) {\n\
    \  auto [h, w] = detail::bits(a);\n  std::map<std::string, std::vector<int>> groups;\n\
    \  for (int r = 0; r < h; ++r) {\n    auto s = a[r];\n    if (w && s[0] == '1')\
    \ {\n      for (char &v : s) {\n        v = v == '1' ? '0' : '1';\n      }\n \
    \   }\n    groups[s].push_back(r);\n  }\n  UniformRowClass ans;\n  for (auto &[s,\
    \ v] : groups) {\n    if (v.size() > ans.rows.size()) {\n      ans.flip = s;\n\
    \      ans.rows = std::move(v);\n    }\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UniformRowsAfterColumnFlips.hpp
  requiredBy:
  - tests/sequence_grid2_32_samples.cpp
  - tests/sequence_grid2_32.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformRowsAfterColumnFlips.hpp
layout: document
title: "\u5217\u53CD\u8EE2\u3067\u5168\u30BB\u30EB\u304C\u540C\u3058\u5024\u306B\u306A\
  \u308B\u884C\u306E\u672C\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

二値行列の任意の列を一斉反転できる。結果の各行が全0または全1であるような行の本数を最大化する。異なる成功行の値は一致しなくてよい。

## API

`uniform_rows_after_column_flips(bits)`。幅0では全行が条件を満たす。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UniformRowsAfterColumnFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=uniform_rows_after_column_flips({"010","101","111"}); assert(v.rows.size()==2 && v.flip=="010");
}
~~~
{% endraw %}

## 正当性

同じ列反転で2行をそれぞれ定数にできるのは、元の2行が一致または互いに補集合である場合に限る。先頭を0に揃えて正規化した文字列で分類し、最大クラスの文字列をそのまま反転マスクにする。

## 計算量・制約

比較木による時間 $O(HW\log H)$、空間 $O(HW)$。

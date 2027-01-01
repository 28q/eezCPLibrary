---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_30.cpp
    title: tests/sequence_grid2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_30_samples.cpp
    title: tests/sequence_grid2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneClickMineLayout.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneClickMineLayout.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OneClickMineLayout.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OneClickMineLayout.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneClickMineLayout.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Bits> one_click_mine_layout(int h, int w, int mines)\
    \ {\n  if (h < 1 || w < 1 || std::int64_t(h) * w > 10000000 || mines < 0 || mines\
    \ >= h * w) {\n    throw std::invalid_argument(\"mine dimensions\");\n  }\n  bool\
    \ flip = h > w;\n  int H = std::min(h, w), W = std::max(h, w), k = H * W - mines;\n\
    \  Bits out(h, std::string(w, '*'));\n  auto put = [&](int r, int c) { out[flip\
    \ ? c : r][flip ? r : c] = '.'; };\n  if (k == 1) {\n    put(0, 0);\n  } else\
    \ if (H == 1) {\n    for (int c = 0; c < k; ++c) {\n      put(0, c);\n    }\n\
    \  } else {\n    bool ok = false;\n    for (int a = 2; a <= W && !ok; ++a) {\n\
    \      int rest = k - 2 * a;\n      if (rest < 0) {\n        break;\n      }\n\
    \      int rows = (rest + a - 1) / a;\n      if (rows > H - 2 || 2 * rows > rest)\
    \ {\n        continue;\n      }\n      ok = true;\n      for (int c = 0; c < a;\
    \ ++c) {\n        put(0, c);\n        put(1, c);\n      }\n      for (int r =\
    \ 0; r < rows; ++r) {\n        int length = std::min(a, rest - 2 * (rows - r -\
    \ 1));\n        rest -= length;\n        for (int c = 0; c < length; ++c) {\n\
    \          put(2 + r, c);\n        }\n      }\n    }\n    if (!ok) {\n      return\
    \ {};\n    }\n  }\n  out[0][0] = 'c';\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneClickMineLayout.hpp
  requiredBy:
  - tests/sequence_grid2_30.cpp
  - tests/sequence_grid2_30_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneClickMineLayout.hpp
layout: document
title: "\u516B\u8FD1\u508D\u969C\u5BB3\u7269\u6570\u304C0\u306E\u70B9\u304B\u3089\u306E\
  \u518D\u5E30\u958B\u793A\u3067\u5168\u5B89\u5168\u30BB\u30EB\u3092\u958B\u793A\u3059\
  \u308B\u4E8C\u5024\u76E4\u69CB\u6210"
---

縦横の寸法と地雷数を指定し、8近傍に地雷がないマスの自動展開を使って、1クリックですべての安全マスを表示できる地雷配置を一つ構成する。

## API

`one_click_mine_layout(h,w,mines)`。クリックは左上に固定できる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OneClickMineLayout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=one_click_mine_layout(3,3,1); assert(b && (*b)[0][0]=='c'); assert(!one_click_mine_layout(3,3,2));
}
~~~
{% endraw %}

## 正当性

安全マスが1個か一列盤なら直接配置する。二行盤の複数の開示セルは幅2の帯になる。両辺3以上では、隣接するゼロマスの8近傍の合併は、7セル以下なら2×2か2×3の帯に限る（内部のゼロは9、直交する二辺への広がりは最低8）。よって2,3,5,7は不可。構成は先頭2行を同じ幅 a で開き、追加行を長さ2以上 a 以下で幅非増加にする。a≥3、追加行数1以上なら 2a+2 から Ha が全て可能で、a を増やした範囲は連続する。

## 計算量・制約

時間・空間ともに $O(HW)$。

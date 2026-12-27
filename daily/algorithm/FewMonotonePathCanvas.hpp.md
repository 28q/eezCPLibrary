---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FewMonotonePathCanvas.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewMonotonePathCanvas.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FewMonotonePathCanvas.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FewMonotonePathCanvas.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewMonotonePathCanvas.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<std::string>> few_monotone_path_canvas(int\
    \ h, int w, int k) {\n  if (h < 1 || w < 1 || k < 0 || k > 4) {\n    throw std::invalid_argument(\"\
    path canvas\");\n  }\n  if (std::int64_t(h) * w > INT32_MAX - 1) {\n    throw\
    \ std::length_error(\"canvas size\");\n  }\n  std::vector<std::string> a(h, std::string(w,\
    \ '#'));\n  if (!k) {\n    return a;\n  }\n  int g = 1, b = 1;\n  if (k >= 2)\
    \ {\n    if (h >= 2 && w >= k) {\n      g = 2;\n      b = k;\n    } else if (w\
    \ >= 2 && h >= k) {\n      g = k;\n      b = 2;\n    } else if (k == 4 && h ==\
    \ 3 && w == 3) {\n      a = {\"..#\", \"...\", \"#..\"};\n      return a;\n  \
    \  } else {\n      return {};\n    }\n  }\n  for (int r = 0; r < g; ++r) {\n \
    \   for (int c = 0; c < b; ++c) {\n      a[r][c] = '.';\n    }\n  }\n  for (int\
    \ c = b; c < w; ++c) {\n    a[g - 1][c] = '.';\n  }\n  for (int r = g; r < h;\
    \ ++r) {\n    a[r][w - 1] = '.';\n  }\n  return a;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FewMonotonePathCanvas.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FewMonotonePathCanvas.hpp
layout: document
title: "\u5358\u8ABF\u8DEF\u304C\u3061\u3087\u3046\u3069\u6307\u5B9A\u672C\u6570\u306B\
  \u306A\u308B\u969C\u5BB3\u7269\u76E4\u3092\u69CB\u6210\u3059\u308B"
---

H×W盤の左上から右下へ右または下に進む経路がちょうどK本になるように障害物を配置する。ここで0≤K≤4。

## API

`few_monotone_path_canvas(h,w,k)`。出口への必須通路を延長するため盤面サイズは任意。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FewMonotonePathCanvas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=few_monotone_path_canvas(3,3,4); assert(b && (*b)[0][2]=='#' && (*b)[2][0]=='#');
}
~~~
{% endraw %}

## 正当性

K=1は1本の通路。K≥2では2×Kの全開矩形がちょうどK本を生み、転置も可能。K=4で長辺も3の場合に残る3×3では右上と左下だけを塞ぐと4本になる。それ以外の不足寸法は一行か2×B(B<K)で、全開でも本数が不足する。余白にはゴールに至る一本道だけを開ける。

## 計算量・制約

時間・空間ともに $O(HW)$。

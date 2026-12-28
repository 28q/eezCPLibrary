---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_42.cpp
    title: tests/sequence_grid2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_42_samples.cpp
    title: tests/sequence_grid2_42_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChebyshevSensorTiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChebyshevSensorTiling.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ChebyshevSensorTiling.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ChebyshevSensorTiling.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChebyshevSensorTiling.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass ChebyshevSensorTiling {\n  int h, w, k;\n  std::int64_t span;\n\npublic:\n\
    \  ChebyshevSensorTiling(int height, int width, int radius)\n      : h(height),\
    \ w(width), k(radius), span(2LL * radius + 1) {\n    if (h < 0 || w < 0 || k <\
    \ 0) {\n      throw std::invalid_argument(\"dimensions\");\n    }\n  }\n  int\
    \ rows() const { return int((h + span - 1) / span); }\n  int cols() const { return\
    \ int((w + span - 1) / span); }\n  std::int64_t count() const { return std::int64_t(rows())\
    \ * cols(); }\n  Cell center(int i, int j) const {\n    if (i < 0 || i >= rows()\
    \ || j < 0 || j >= cols()) {\n      throw std::out_of_range(\"sensor\");\n   \
    \ }\n    return {int(std::min<std::int64_t>(h - 1, i * span + k)),\n         \
    \   int(std::min<std::int64_t>(w - 1, j * span + k))};\n  }\n};\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChebyshevSensorTiling.hpp
  requiredBy:
  - tests/sequence_grid2_42_samples.cpp
  - tests/sequence_grid2_42.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChebyshevSensorTiling.hpp
layout: document
title: "\u30C1\u30A7\u30D3\u30B7\u30A7\u30D5\u8DDD\u96E2K\u306E\u30BB\u30F3\u30B5\u30FC\
  \u3067\u683C\u5B50\u3092\u8986\u3046\u6700\u5C11\u914D\u7F6E\u3092\u6C42\u3081\u308B"
---

長方形格子の任意のセルにセンサーを置き、行差・列差がともにK以下のセルを全て覆う。盤全体を覆う最少台数と配置を、盤面を展開せずに求める。

## API

`ChebyshevSensorTiling(h,w,k)`。`count(),rows(),cols(),center(i,j)` で台数・分割行列数・位置を調べる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChebyshevSensorTiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    ChebyshevSensorTiling p(7,5,1); assert(p.count()==6 && p.center(2,1)==(Cell{6,4}));
}
~~~
{% endraw %}

## 正当性

各軸を長さ2K+1以下の部分に分け、その直積の中央に一台ずつ置く。各部分の左上点同士はチェビシェフ距離2K+1以上なので、一つのセンサーが二つの左上点を覆うことはなく、台数の下界とも一致する。

## 計算量・制約

構築・台数取得・1台の座標取得はすべて時間・空間 $O(1)$。

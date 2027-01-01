---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_47.cpp
    title: tests/sequence_grid2_47.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_47_samples.cpp
    title: tests/sequence_grid2_47_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialOminoRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialOminoRectangle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdversarialOminoRectangle.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialOminoRectangle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialOminoRectangle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline bool adversarial_omino_rectangle(int x, int h, int w) {\n  if (x <=\
    \ 0 || h <= 0 || w <= 0) {\n    throw std::invalid_argument(\"positive dimensions\"\
    );\n  }\n  int a = std::min(h, w), b = std::max(h, w);\n  if (x >= 7 || std::int64_t(a)\
    \ * b % x || x > b || (x + 1) / 2 > a) {\n    return false;\n  }\n  if (x == 3)\
    \ {\n    return a >= 2;\n  }\n  if (x == 4) {\n    return a >= 3;\n  }\n  if (x\
    \ == 5) {\n    return a >= 3 && !(a == 3 && b == 5);\n  }\n  if (x == 6) {\n \
    \   return a >= 4;\n  }\n  return true;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdversarialOminoRectangle.hpp
  requiredBy:
  - tests/sequence_grid2_47.cpp
  - tests/sequence_grid2_47_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdversarialOminoRectangle.hpp
layout: document
title: "\u4EFB\u610F\u306E1\u679A\u3092\u6307\u5B9A\u3055\u308C\u3066\u3082\u9577\u65B9\
  \u5F62\u3092\u540C\u9762\u7A4D\u30DD\u30EA\u30AA\u30DF\u30CE\u3067\u57CB\u3081\u3089\
  \u308C\u308B\u304B\u5224\u5B9A\u3059\u308B"
---

相手が面積Xの自由ポリオミノを一つ選ぶ。その形を少なくとも一枚使い、残りには任意形のXオミノを使ってH×Wを完全に覆えるかを求める。

## API

`adversarial_omino_rectangle(x,h,w)`。回転・反転可。全てが同じ形という問題ではない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialOminoRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(adversarial_omino_rectangle(5,3,10)&&!adversarial_omino_rectangle(5,3,5));
}
~~~
{% endraw %}

## 正当性

面積・長い棒・短辺の張出しに加え、7以上では穴を作る形がある。6以下の自由オミノを場合分けすると残る禁止はX=3の幅1、X=4の幅2以下、X=5の幅2以下と3×5、X=6の幅3以下。[公式の形別分類](https://github.com/google/coding-competitions-archive/blob/main/codejam/2015/qualification_round/ominous_omino/problem_statement/analysis.html)。

## 計算量・制約

時間・空間 $O(1)$。辺長は正の32bit。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_01.cpp
    title: tests/sequence_grid2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeastMonotoneBoardWord.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastMonotoneBoardWord.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LeastMonotoneBoardWord.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LeastMonotoneBoardWord.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastMonotoneBoardWord.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::string least_monotone_board_word(const Bits& g){\n    auto [h,w]=detail::shape(g);if(!h||!w)throw\
    \ std::invalid_argument(\"empty\");\n    std::vector<int> rows{0},next;std::string\
    \ out(1,g[0][0]);\n    for(int d=1;d<=h-1+(w-1);++d){\n        next.clear();unsigned\
    \ best=256;\n        auto see=[&](int r){int c=d-r;\n            if(r>=h||c<0||c>=w)return;\n\
    \            unsigned ch=static_cast<unsigned char>(g[r][c]);if(ch>best)return;\n\
    \            if(ch<best){best=ch;next.clear();}\n            if(next.empty()||next.back()!=r)next.push_back(r);\n\
    \        };\n        for(int r:rows){see(r);see(r+1);}\n        rows.swap(next);out.push_back(g[rows[0]][d-rows[0]]);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeastMonotoneBoardWord.hpp
  requiredBy:
  - tests/sequence_grid2_01.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeastMonotoneBoardWord.hpp
layout: document
title: "\u53F3\u30FB\u4E0B\u79FB\u52D5\u3067\u8AAD\u3080\u6700\u5C0F\u306E\u76E4\u9762\
  \u6587\u5B57\u5217"
---

同じ行幅の文字盤に対し、左上から右か下に一歩ずつ進み右下まで読む。始終点を含む文字列の辞書順最小値を求める。

## API

`least_monotone_board_word(g)`。各セルは1バイト、比較は unsigned char の大小順。非空長方形に限る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LeastMonotoneBoardWord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(least_monotone_board_word({"ba","ca"})=="baa");
}
~~~
{% endraw %}

## 正当性

同じ長さの経路を比較するとき、より小さい接頭辞がある限り大きい接頭辞の先は最適解にならない。各対角線で最小接頭辞の末尾になれるセルだけを残して次の文字を決める。

## 計算量・制約

時間 $O(HW)$、追加領域 $O(\min(H,W))$（返り値を除く）。

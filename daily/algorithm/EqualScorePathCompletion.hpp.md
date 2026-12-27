---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualScorePathCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualScorePathCompletion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualScorePathCompletion.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualScorePathCompletion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualScorePathCompletion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct EqualScoreCompletion {\n  std::vector<std::string> board;\n  std::int64_t\
    \ score;\n  int free_layers;\n};\ninline std::optional<EqualScoreCompletion> equal_score_path_completion(std::vector<std::string>\
    \ a) {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty digit board\");\n  }\n  std::string diag(h + w - 1, '?');\n  for (int r\
    \ = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      auto ch = a[r][c];\n\
    \      if (ch == '?') {\n        continue;\n      }\n      if (ch < '0' || ch\
    \ > '9') {\n        throw std::invalid_argument(\"digit\");\n      }\n      if\
    \ (diag[r + c] != '?' && diag[r + c] != ch) {\n        return {};\n      }\n \
    \     diag[r + c] = ch;\n    }\n  }\n  int free = 0;\n  std::int64_t sum = 0;\n\
    \  for (char &ch : diag) {\n    if (ch == '?') {\n      ++free;\n      ch = '0';\n\
    \    }\n    sum += ch - '0';\n  }\n  for (int r = 0; r < h; ++r) {\n    for (int\
    \ c = 0; c < w; ++c) {\n      a[r][c] = diag[r + c];\n    }\n  }\n  return EqualScoreCompletion{std::move(a),\
    \ sum, free};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualScorePathCompletion.hpp
  requiredBy:
  - tests/sequence_grid2_38_samples.cpp
  - tests/sequence_grid2_38.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualScorePathCompletion.hpp
layout: document
title: "\u3069\u306E\u53F3\u4E0B\u5358\u8ABF\u7D4C\u8DEF\u3067\u3082\u5408\u8A08\u304C\
  \u7B49\u3057\u304F\u306A\u308B\u6570\u5B57\u76E4\u3092\u88DC\u5B8C\u3059\u308B"
---

0〜9または未定?の長方形盤で、左上から右下へ進む全単調経路の数字の和を同じにできるかを判定し、可能なら具体的に補完する。

## API

`equal_score_path_completion(board)`。すべて未定の層には最小の0を選ぶ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualScorePathCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::string> b; b.emplace_back("1?"); b.emplace_back("23");
    auto v=equal_score_path_completion(b); assert(v && v->board[0]=="12" && v->score==6);
}
~~~
{% endraw %}

## 正当性

2×2の対角を通る任意の経路で右下と下右を交換すると、経路和の差はその2個の中間セルの差だけ。全経路が等しいには各反対角線の隣接セルが等しく、連鎖して同じ層全体で同値になることが必要。各経路が各層から1セルずつ通るため十分でもある。

## 計算量・制約

時間 $O(HW)$、出力外の空間 $O(H+W)$。

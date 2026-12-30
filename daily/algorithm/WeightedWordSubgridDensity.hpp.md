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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedWordSubgridDensity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedWordSubgridDensity.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WeightedWordSubgridDensity.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedWordSubgridDensity.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedWordSubgridDensity.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <numeric>\n#include <set>\nnamespace eez::daily::board {\nstruct WordSubgridRatio\
    \ {\n  std::int64_t numerator, denominator, count;\n};\ninline WordSubgridRatio\
    \ weighted_word_subgrid_density(const Bits &a,\n                             \
    \                         const std::vector<std::string> &words) {\n  auto [h,\
    \ w] = detail::shape(a);\n  if (h <= 0 || w <= 0 || h > 100 || w > 100) {\n  \
    \  throw std::invalid_argument(\"word board\");\n  }\n  auto letter = [](char\
    \ c) {\n    if (c < 'A' || c > 'Z') {\n      throw std::invalid_argument(\"alphabet\"\
    );\n    }\n    return c - 'A';\n  };\n  for (auto &row : a) {\n    for (char c\
    \ : row) {\n      letter(c);\n    }\n  }\n  struct Node {\n    std::array<int,\
    \ 26> ch{};\n    int score = 0;\n    bool word = false;\n  };\n  std::vector<Node>\
    \ tr(1);\n  int total = 0;\n  for (auto s : words) {\n    if (s.empty() || s.size()\
    \ > 5000 || total + int(s.size()) > 5000) {\n      throw std::invalid_argument(\"\
    dictionary\");\n    }\n    total += s.size();\n    for (int d = 0; d < 2; ++d)\
    \ {\n      int u = 0;\n      for (char c : s) {\n        int t = letter(c), v\
    \ = tr[u].ch[t];\n        if (!v) {\n          v = int(tr.size());\n         \
    \ tr[u].ch[t] = v;\n          tr.emplace_back();\n        }\n        u = v;\n\
    \      }\n      if (d == 0) {\n        if (tr[u].word) {\n          throw std::invalid_argument(\"\
    duplicate word\");\n        }\n        tr[u].word = true;\n      }\n      tr[u].score\
    \ += int(s.size());\n      std::reverse(s.begin(), s.end());\n    }\n  }\n  auto\
    \ table = [&](bool col) {\n    int lines = col ? w : h, len = col ? h : w;\n \
    \   std::vector<int> res(lines * len * len);\n    for (int i = 0; i < lines; ++i)\
    \ {\n      for (int l = len - 1; l >= 0; --l) {\n        int sum = 0, u = 0;\n\
    \        for (int v = l; v < len; ++v) {\n          if (u >= 0) {\n          \
    \  u = tr[u].ch[letter(col ? a[v][i] : a[i][v])];\n            if (u) {\n    \
    \          sum += tr[u].score;\n            } else {\n              u = -1;\n\
    \            }\n          }\n          res[(i * len + l) * len + v] = sum + (l\
    \ + 1 <= v ? res[(i * len + l + 1) * len + v] : 0);\n        }\n      }\n    }\n\
    \    return res;\n  };\n  auto hor = table(false), ver = table(true);\n  for (int\
    \ r = 1; r < h; ++r) {\n    for (int k = 0; k < w * w; ++k) {\n      hor[r * w\
    \ * w + k] += hor[(r - 1) * w * w + k];\n    }\n  }\n  WordSubgridRatio out{-1,\
    \ 1, 0};\n  for (int r = 0; r < h; ++r) {\n    for (int y = r; y < h; ++y) {\n\
    \      for (int l = 0; l < w; ++l) {\n        std::int64_t down = 0;\n       \
    \ for (int v = l; v < w; ++v) {\n          down += ver[(v * h + r) * h + y];\n\
    \          int z = l * w + v;\n          std::int64_t score = down + hor[y * w\
    \ * w + z] - (r ? hor[(r - 1) * w * w + z] : 0),\n                       den =\
    \ y - r + v - l + 2;\n          auto lhs = score * out.denominator, rhs = out.numerator\
    \ * den;\n          if (lhs > rhs) {\n            out = {score, den, 1};\n   \
    \       } else if (lhs == rhs) {\n            ++out.count;\n          }\n    \
    \    }\n      }\n    }\n  }\n  auto gcd = std::gcd(out.numerator, out.denominator);\n\
    \  out.numerator /= gcd;\n  out.denominator /= gcd;\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeightedWordSubgridDensity.hpp
  requiredBy:
  - tests/sequence_grid2_30_samples.cpp
  - tests/sequence_grid2_30.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedWordSubgridDensity.hpp
layout: document
title: "\u90E8\u5206\u77E9\u5F62\u5185\u306E\u6307\u5B9A\u6587\u5B57\u5217\u51FA\u73FE\
  \u9577\u5408\u8A08\u3068\u534A\u5468\u9577\u306E\u6BD4\u306E\u6700\u5927\u5316"
---

英大文字盤と重複のない辞書に対し、部分矩形内で東西南北に現れる語の長さの総和を、矩形の縦横長の和で割る。最大値とそれを達成する部分矩形数を求める。

## API

`weighted_word_subgrid_density(grid,words)`。空辞書ならすべての非空矩形が得点0で最適。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedWordSubgridDensity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=weighted_word_subgrid_density({"AA"},{"A"}); assert(v.numerator==8 && v.denominator==3 && v.count==1);
}
~~~
{% endraw %}

## 正当性

単語と逆順語をトライに登録し、各行・列の区間に完全に含まれる全出現の長さを前計算する。矩形の水平得点は行方向の累積和、垂直得点は右端を延ばすごとに追加する1列の値で求まる。全矩形を一度ずつ評価し、比は交差積で正確に比較する。

## 計算量・制約

辞書総長を $D$ とし、時間 $O(D+H^2W^2)$、空間 $O(D+HW(H+W))$。両辺100以下、$D\le5000$。

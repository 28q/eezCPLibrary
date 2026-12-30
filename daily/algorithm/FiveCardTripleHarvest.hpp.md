---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_56.cpp
    title: tests/sequence_transforms/range2_56.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FiveCardTripleHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveCardTripleHarvest.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FiveCardTripleHarvest.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveCardTripleHarvest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FiveCardTripleHarvest.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline int five_card_triple_harvest(const std::vector<int> &cards)\
    \ {\n  if (cards.size() < 3 || cards.size() % 3) {\n    throw std::invalid_argument(\"\
    positive multiple of 3 cards required\");\n  }\n  if (cards.size() > 60000) {\n\
    \    throw std::length_error(\"too many cards\");\n  }\n  auto labels = cards;\n\
    \  std::sort(labels.begin(), labels.end());\n  labels.erase(std::unique(labels.begin(),\
    \ labels.end()), labels.end());\n  int d = int(labels.size());\n  if (d > 3000)\
    \ {\n    throw std::length_error(\"too many labels for pair table\");\n  }\n \
    \ std::vector<int> a;\n  for (int v : cards) {\n    a.push_back(int(std::lower_bound(labels.begin(),\
    \ labels.end(), v) - labels.begin()));\n  }\n  constexpr int bad = -1000000000;\n\
    \  std::vector<std::vector<int>> dp(d, std::vector<int>(d, bad));\n  std::vector<int>\
    \ row(d, bad);\n  int offset = 0, global = 0;\n  auto put = [&](int x, int y,\
    \ int value) {\n    dp[x][y] = dp[y][x] = std::max(dp[x][y], value);\n    row[x]\
    \ = std::max(row[x], value);\n    row[y] = std::max(row[y], value);\n    global\
    \ = std::max(global, value);\n  };\n  put(a[0], a[1], 0);\n  for (int j = 2; j\
    \ + 3 <= int(a.size()) - 1; j += 3) {\n    std::array<int, 3> t{a[j], a[j + 1],\
    \ a[j + 2]};\n    int extra = (t[0] == t[1] && t[1] == t[2]);\n    std::vector<std::tuple<int,\
    \ int, int>> moves;\n    for (int p = 0; p < 3; ++p) {\n      int b = t[(p + 1)\
    \ % 3], c = t[(p + 2) % 3];\n      moves.emplace_back(b, c, std::max(global, dp[t[p]][t[p]]\
    \ + 1) - extra);\n      for (int x = 0; x < d; ++x) {\n        moves.emplace_back(x,\
    \ t[p], std::max(row[x], b == c ? dp[x][b] + 1 : bad) - extra);\n      }\n   \
    \ }\n    offset += extra;\n    for (auto [x, y, v] : moves) {\n      put(x, y,\
    \ v);\n    }\n  }\n  int w = a.back();\n  return offset + std::max(global, dp[w][w]\
    \ + 1);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FiveCardTripleHarvest.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FiveCardTripleHarvest.hpp
layout: document
title: "\u5148\u982D5\u9805\u304B\u30893\u9805\u3092\u524A\u9664\u3057\u3066\u540C\
  \u50243\u9805\u7D44\u306E\u500B\u6570\u3092\u6700\u5927\u5316"
---

長さ3Nの整数列に対して、先頭5項から任意の3項を削除する。削除3項がすべて同じ値なら1点を得る。最後の3項の得点も含め、得点を最大化する。

## API

`eez::daily::five_card_triple_harvest(cards)`

各段の先頭5枚に残す2枚の順は問わない。 $1\le N\le20000$、異なる値数 $D\le3000$。値は任意 int。

**計算量：** $O(ND+D^2+N\log N)$ 時間、$O(D^2+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/FiveCardTripleHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(five_card_triple_harvest({1,2,1,1,2,2})==2);
}
~~~

## 成立する理由

二枚の持越しの値を状態にする。旧二枚を残す場合は全状態に共通の加点。旧一枚と新一枚を残す遷移は旧一枚固定の最大値と、捨てる二枚・旧一枚が同値の場合だけを調べる。新二枚を残す遷移も全体の最大と同値対だけで足りる。

**関連問題：** [ABC176F](https://atcoder.jp/contests/abc176/tasks/abc176_f)

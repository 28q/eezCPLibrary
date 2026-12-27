---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_46.cpp
    title: tests/sequence_transforms/range2_46.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveTripleSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveTripleSubsequence.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdditiveTripleSubsequence.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveTripleSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveTripleSubsequence.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> additive_triple_subsequence(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<std::map<I, std::pair<int, int>>> best(n);\n \
    \ std::vector<std::vector<int>> par(n);\n  for (int i = 0; i < n; ++i) {\n   \
    \ par[i].assign(i, -1);\n  }\n  int mx = 2, last = -1, before = -1;\n  for (int\
    \ i = 0; i < n; ++i) {\n    for (int j = 0; j < i; ++j) {\n      int len = 2;\n\
    \      auto it = best[j].find(I(a[i]) - a[j]);\n      if (it != best[j].end())\
    \ {\n        len = it->second.first + 1;\n        par[i][j] = it->second.second;\n\
    \      }\n      auto [p, fresh] = best[i].emplace(a[j], std::pair{len, j});\n\
    \      if (!fresh && len > p->second.first) {\n        p->second = {len, j};\n\
    \      }\n      if (len > mx) {\n        mx = len;\n        last = i;\n      \
    \  before = j;\n      }\n    }\n  }\n  if (last < 0) {\n    return {};\n  }\n\
    \  std::vector<int> out{last, before};\n  while (par[last][before] >= 0) {\n \
    \   int p = par[last][before];\n    out.push_back(p);\n    last = before;\n  \
    \  before = p;\n  }\n  std::reverse(out.begin(), out.end());\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdditiveTripleSubsequence.hpp
  requiredBy:
  - tests/sequence_transforms/range2_46.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdditiveTripleSubsequence.hpp
layout: document
title: "\u76F4\u524D\u4E8C\u9805\u306E\u548C\u3092\u6B21\u9805\u3068\u3059\u308B\u6700\
  \u9577\u90E8\u5206\u5217\u3092\u5FA9\u5143\u3059\u308B"
---

整数列の添字を順に選ぶ。三項目以降が直前二項の和である長さ 3 以上の列のうち、最長のものを求める。

## API

`eez::daily::additive_triple_subsequence(a)`

選んだ 0 始まり添字を順に返す。有効な三項がなければ空。 入力の整列・正値・相異性は不要。同じ値が複数あっても添字を使い分ける。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2\log N)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AdditiveTripleSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=additive_triple_subsequence({0,0,0,0}); assert(q.size()==4);
}
~~~

## 成立する理由

後ろ二添字 $(j,i)$ を固定し、一つ前の値が $a_i-a_j$ となる長さ最大の状態を $j$ の辞書から取得する。同値の候補は長い方を保持しても、その後の拡張可能性は変わらない。親添字を逆に辿って復元する。

**関連問題：** [LC873](https://leetcode.com/problems/length-of-longest-fibonacci-subsequence/)

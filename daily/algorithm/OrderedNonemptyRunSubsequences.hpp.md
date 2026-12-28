---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_53.cpp
    title: tests/sequence_transforms/range2_53.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedNonemptyRunSubsequences.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedNonemptyRunSubsequences.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedNonemptyRunSubsequences.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedNonemptyRunSubsequences.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedNonemptyRunSubsequences.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <map>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline int ordered_nonempty_run_subsequences(const\
    \ std::vector<int> &a,\n                                             const std::vector<int>\
    \ &order, int mod = 1000000007) {\n  if (mod < 1) {\n    throw std::invalid_argument(\"\
    positive modulus required\");\n  }\n  std::map<int, std::size_t> ix;\n  for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n    if (!ix.emplace(order[i], i).second) {\n\
    \      throw std::invalid_argument(\"order labels not distinct\");\n    }\n  }\n\
    \  std::vector<int> ways(order.size());\n  for (int x : a) {\n    auto it = ix.find(x);\n\
    \    if (it == ix.end()) {\n      continue;\n    }\n    auto j = it->second;\n\
    \    ways[j] = int((std::int64_t(ways[j]) * 2 + (j ? ways[j - 1] : 1)) % mod);\n\
    \  }\n  return ways.empty() ? 1 % mod : ways.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedNonemptyRunSubsequences.hpp
  requiredBy:
  - tests/sequence_transforms/range2_53.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedNonemptyRunSubsequences.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u5404\u5024\u306E\u975E\u7A7A\u9023\u3092\u9806\u306B\
  \u3064\u306A\u3044\u3060\u90E8\u5206\u5217\u3092\u6570\u3048\u308B"
---

整数列と相異なる値の順序が与えられる。順序中の各値を正の回数ずつ並べた形になる添字部分列の個数を求める。

## API

`eez::daily::ordered_nonempty_run_subsequences(a,order,mod=1000000007)`

指定法での個数。同じ値列でも添字集合が異なれば別。空順序は空部分列の1通り。 順序外の値は無視。法は正。

**計算量：** 順序の長さ $K$ に対し $O((N+K)\log(K+2))$ 時間、$O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedNonemptyRunSubsequences.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(ordered_nonempty_run_subsequences({0,1,2,2},{0,1,2})==3);
}
~~~

## 成立する理由

j 番目の連で終わる既存部分列は新しい同じ値を使うか捨てるかの2択。さらに前の連で終わる各部分列に新しい値を付けられる。初めの連だけは空部分列からも始まる。

**関連問題：** [LC1955](https://leetcode.com/problems/count-number-of-special-subsequences/)

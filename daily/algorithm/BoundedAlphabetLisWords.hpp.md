---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_40.cpp
    title: tests/sequence_transforms/range2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedAlphabetLisWords.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedAlphabetLisWords.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BoundedAlphabetLisWords.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundedAlphabetLisWords.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BoundedAlphabetLisWords.hpp.html\n\
    #pragma once\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ bounded_alphabet_lis_words(int n, int m, int k) {\n  constexpr int M = 998244353;\n\
    \  if (n < 0 || m < 0 || m > 16 || k < 0 || k > m) {\n    throw std::invalid_argument(\"\
    invalid alphabet or cap\");\n  }\n  int U = 1 << m;\n  std::vector<int> id(U,\
    \ -1), keys;\n  for (int s = 0; s < U; ++s) {\n    if (std::popcount(unsigned(s))\
    \ <= k) {\n      id[s] = int(keys.size());\n      keys.push_back(s);\n    }\n\
    \  }\n  std::vector<std::vector<int>> next(keys.size());\n  for (int i = 0; i\
    \ < int(keys.size()); ++i) {\n    for (int j = 0; j < m; ++j) {\n      unsigned\
    \ s = unsigned(keys[i]), atleast = s & (~0u << j);\n      if (atleast) {\n   \
    \     s ^= atleast & -atleast;\n      }\n      s |= 1u << j;\n      if (id[s]\
    \ >= 0) {\n        next[i].push_back(id[s]);\n      }\n    }\n  }\n  std::vector<int>\
    \ v(keys.size());\n  v[0] = 1;\n  for (int t = 0; t < n; ++t) {\n    std::vector<int>\
    \ w(keys.size());\n    for (int i = 0; i < int(keys.size()); ++i) {\n      if\
    \ (v[i]) {\n        for (int dst : next[i]) {\n          w[dst] += v[i];\n   \
    \       if (w[dst] >= M) {\n            w[dst] -= M;\n          }\n        }\n\
    \      }\n    }\n    v.swap(w);\n  }\n  std::vector<int> a(k + 1);\n  for (int\
    \ i = 0; i < int(keys.size()); ++i) {\n    int p = std::popcount(unsigned(keys[i]));\n\
    \    a[p] += v[i];\n    if (a[p] >= M) {\n      a[p] -= M;\n    }\n  }\n  return\
    \ a;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoundedAlphabetLisWords.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoundedAlphabetLisWords.hpp
layout: document
title: "\u6709\u9650\u30A2\u30EB\u30D5\u30A1\u30D9\u30C3\u30C8\u306E\u5217\u3092\u6700\
  \u9577\u5897\u52A0\u90E8\u5206\u5217\u306E\u9577\u3055\u5225\u306B\u6570\u3048\u308B"
---

長さ $N$ の列に $M$ 種の整数を自由に置く。最長の狭義増加部分列長が $0$ から $K$ までの各値になる列の数を求める。

## API

`eez::daily::bounded_alphabet_lis_words(n,m,k)`

指定の上限を超えた列は含めず、法 998244353 で長さ別の個数を返す。 $N\ge0,0\le K\le M\le16$。空の語の LIS は 0。

**計算量：** 状態数 $S=\sum_{j=0}^K\binom{M}{j}$ として $O(2^M+(N+1)MS)$ 時間、$O(2^M+MS)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BoundedAlphabetLisWords.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=bounded_alphabet_lis_words(2,2,2); assert((q==std::vector<int>{0,3,1}));
}
~~~

## 成立する理由

patience sorting の各山頂は狭義に増えるので値のビット集合で表せる。追加した字以上で最小の山頂だけを入れ替え、無ければ山を一つ増やす。山数は減らないため上限超過を捨ててもよい。

**関連問題：** [ABC237F](https://atcoder.jp/contests/abc237/tasks/abc237_f)

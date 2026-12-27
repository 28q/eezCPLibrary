---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/algorithm/MoOrder.hpp
    title: "Mo \u306E\u30A2\u30EB\u30B4\u30EA\u30BA\u30E0\uFF08\u5DE6\u53F3\u306E\u8FFD\
      \u52A0\u30FB\u524A\u9664\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDisjointPairTripleStats.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDisjointPairTripleStats.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RangeDisjointPairTripleStats.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDisjointPairTripleStats.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDisjointPairTripleStats.hpp.html\n\
    #pragma once\n#include \"MoOrder.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct PairTripleRangeCount {\n \
    \ int disjoint_pairs;\n  std::uint64_t equal_triples;\n};\ninline std::vector<PairTripleRangeCount>\n\
    range_disjoint_pair_triple_stats(const std::vector<int> &a,\n                \
    \                 const std::vector<std::pair<int, int>> &ranges) {\n  using U\
    \ = std::uint64_t;\n  if (a.size() > 4000000 || ranges.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"range dimension too large\");\n  }\n\
    \  int n = int(a.size());\n  for (auto [l, r] : ranges) {\n    if (l < 0 || r\
    \ < l || r > n) {\n      throw std::out_of_range(\"invalid half-open range\");\n\
    \    }\n  }\n  auto keys = a;\n  std::sort(keys.begin(), keys.end());\n  keys.erase(std::unique(keys.begin(),\
    \ keys.end()), keys.end());\n  std::vector<int> v;\n  for (int x : a) {\n    v.push_back(int(std::lower_bound(keys.begin(),\
    \ keys.end(), x) - keys.begin()));\n  }\n  std::vector<int> freq(keys.size());\n\
    \  std::vector<PairTripleRangeCount> out(ranges.size());\n  int pairs = 0, l =\
    \ 0, r = 0;\n  U triples = 0;\n  auto insert = [&](int i) {\n    int c = freq[v[i]]++;\n\
    \    pairs += c & 1;\n    triples += U(c) * U(std::max(0, c - 1)) / 2;\n  };\n\
    \  auto erase = [&](int i) {\n    int c = --freq[v[i]];\n    pairs -= c & 1;\n\
    \    triples -= U(c) * U(std::max(0, c - 1)) / 2;\n  };\n  for (std::size_t i\
    \ : mo_order(n, ranges)) {\n    auto [al, ar] = ranges[i];\n    while (l > al)\
    \ {\n      insert(--l);\n    }\n    while (r < ar) {\n      insert(r++);\n   \
    \ }\n    while (l < al) {\n      erase(l++);\n    }\n    while (r > ar) {\n  \
    \    erase(--r);\n    }\n    out[i] = {pairs, triples};\n  }\n  return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/MoOrder.hpp
  isVerificationFile: false
  path: daily/algorithm/RangeDisjointPairTripleStats.hpp
  requiredBy:
  - tests/sequence_transforms/range2_50.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeDisjointPairTripleStats.hpp
layout: document
title: "\u533A\u9593\u5185\u3067\u4F5C\u308C\u308B\u540C\u5024\u30DA\u30A2\u306E\u6700\
  \u5927\u6570\u3068\u540C\u5024\u4E09\u70B9\u7D44\u306E\u6570"
---

整数列の複数区間について、同じ値の二点を重ならずに組む最大組数、および同じ値を持つ相異なる三添字の選び方を求める。

## API

`eez::daily::range_disjoint_pair_triple_stats(a,ranges)`

disjoint_pairs は使い回し不可のペア数、equal_triples はすべての同値三つ組の個数。 区間は 0 始まり半開。三つ組が uint64_t に収まるよう $N\le4\times10^6$。

**計算量：** $Q$ 件として $O(N\log N+Q\log Q+N\sqrt Q+Q)$ 時間、$O(N+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RangeDisjointPairTripleStats.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=range_disjoint_pair_triple_stats({1,1,1,1,2},{ {0,5} }); assert(v[0].disjoint_pairs==2 && v[0].equal_triples==4);
}
~~~

## 成立する理由

Mo 順で区間端を動かす。一色の頻度が $c$ から一つ増える時、新規ペアは $c$ が奇数のときだけ 1、新規三つ組は既存 $c$ 個から二点選ぶ個数。除去は逆向きで同じ増分を引く。

**関連問題：** [ABC242G](https://atcoder.jp/contests/abc242/tasks/abc242_g)

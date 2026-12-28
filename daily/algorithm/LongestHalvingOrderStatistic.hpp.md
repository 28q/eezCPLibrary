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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LongestHalvingOrderStatistic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestHalvingOrderStatistic.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LongestHalvingOrderStatistic.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestHalvingOrderStatistic.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LongestHalvingOrderStatistic.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct HalvedLength {\n  std::uint32_t odd;\n\
    \  int exponent;\n};\ninline HalvedLength longest_halving_order_statistic(const\
    \ std::vector<int> &lengths,\n                                               \
    \     std::uint64_t steps, std::uint64_t rank) {\n  using U = std::uint64_t;\n\
    \  struct More {\n    bool operator()(HalvedLength a, HalvedLength b) const {\n\
    \      int x = int(std::bit_width(a.odd)), y = int(std::bit_width(b.odd));\n \
    \     if (a.exponent + x != b.exponent + y) {\n        return a.exponent + x >\
    \ b.exponent + y;\n      }\n      return (U(a.odd) << y) > (U(b.odd) << x);\n\
    \    }\n  };\n  if (lengths.empty() || steps > std::numeric_limits<U>::max() -\
    \ lengths.size() || !rank ||\n      rank > U(lengths.size()) + steps) {\n    throw\
    \ std::invalid_argument(\"invalid cardinality or rank\");\n  }\n  std::map<HalvedLength,\
    \ U, More> bag;\n  for (int v : lengths) {\n    if (v <= 0) {\n      throw std::invalid_argument(\"\
    length must be positive\");\n    }\n    auto u = std::uint32_t(v);\n    int z\
    \ = std::countr_zero(u);\n    ++bag[{u >> z, z}];\n  }\n  while (steps) {\n  \
    \  auto it = bag.begin();\n    auto key = it->first;\n    auto n = std::min(it->second,\
    \ steps);\n    steps -= n;\n    it->second -= n;\n    if (!it->second) {\n   \
    \   bag.erase(it);\n    }\n    --key.exponent;\n    bag[key] += 2 * n;\n  }\n\
    \  for (auto [x, n] : bag) {\n    if (rank <= n) {\n      return x;\n    }\n \
    \   rank -= n;\n  }\n  throw std::logic_error(\"rank not found\");\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LongestHalvingOrderStatistic.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LongestHalvingOrderStatistic.hpp
layout: document
title: "\u6700\u9577\u306E\u68D2\u3092\u4E8C\u5206\u3059\u308B\u64CD\u4F5C\u306E\u5F8C\
  \u306E\u9806\u4F4D\u9577\u3092\u6C42\u3081\u308B"
---

正の整数長の棒がある。最長の1本を同じ長さの2本に置き換える操作を $K$ 回行った後、長い順で第 $X$ 位の長さを求める。

## API

`eez::daily::longest_halving_order_statistic(lengths,steps,rank)`

長さを odd × 2^exponent として厳密に返す。odd は正の奇数、指数は負も可。 少なくとも1本。順位は1始まり。最終本数は uint64 に収まること。

**計算量：** 初期本数 $N$、処理した相異なる長さの組数 $G$、マップの最大サイズ $D$ として $O((N+G)\log(D+1)+D)$ 時間、$O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LongestHalvingOrderStatistic.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=longest_halving_order_statistic({5},1,2); assert(x.odd==5 && x.exponent==-1);
}
~~~

## 成立する理由

同じ長さをまとめ、最大キーの集団をまとめて半分へ移す。2の冪を分離すれば、比較は最高位の指数と正規化した仮数だけで正確に行える。K 回でなく異なる処理レベル数だけをたどる。

**関連問題：** [ABC424E](https://atcoder.jp/contests/abc424/tasks/abc424_e)

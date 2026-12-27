---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_48.cpp
    title: tests/sequence_transforms/range2_48.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankedThreeArrayPairProducts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedThreeArrayPairProducts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RankedThreeArrayPairProducts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedThreeArrayPairProducts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedThreeArrayPairProducts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <queue>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct RankedPairProductsTriple {\n  std::uint64_t\
    \ value;\n  std::array<int, 3> index;\n};\ninline std::optional<RankedPairProductsTriple>\n\
    ranked_three_array_pair_products(const std::vector<int> &a, const std::vector<int>\
    \ &b,\n                                 const std::vector<int> &c, std::uint64_t\
    \ k) {\n  using U = std::uint64_t;\n  using P = std::pair<int, int>;\n  std::array<std::vector<P>,\
    \ 3> v;\n  std::array<const std::vector<int> *, 3> src{&a, &b, &c};\n  U count\
    \ = 1;\n  for (int t = 0; t < 3; ++t) {\n    if (src[t]->size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    for\
    \ (int i = 0; i < int(src[t]->size()); ++i) {\n      int x = (*src[t])[i];\n \
    \     if (x < 0) {\n        throw std::invalid_argument(\"negative value\");\n\
    \      }\n      v[t].emplace_back(x, i);\n    }\n    std::sort(v[t].rbegin(),\
    \ v[t].rend());\n    U n = v[t].size();\n    count = (n && count > std::numeric_limits<U>::max()\
    \ / n) ? std::numeric_limits<U>::max()\n                                     \
    \                        : count * n;\n  }\n  if (!k || k > count) {\n    return\
    \ std::nullopt;\n  }\n  using T = std::tuple<U, int, int, int>;\n  std::priority_queue<T>\
    \ heap;\n  auto add = [&](int i, int j, int l) {\n    U x = v[0][i].first, y =\
    \ v[1][j].first, z = v[2][l].first;\n    heap.emplace(x * y + y * z + z * x, i,\
    \ j, l);\n  };\n  add(0, 0, 0);\n  while (true) {\n    auto [s, i, j, l] = heap.top();\n\
    \    heap.pop();\n    if (--k == 0) {\n      return RankedPairProductsTriple{s,\
    \ {v[0][i].second, v[1][j].second, v[2][l].second}};\n    }\n    if (j == 0 &&\
    \ l == 0 && i + 1 < int(v[0].size())) {\n      add(i + 1, 0, 0);\n    }\n    if\
    \ (l == 0 && j + 1 < int(v[1].size())) {\n      add(i, j + 1, 0);\n    }\n   \
    \ if (l + 1 < int(v[2].size())) {\n      add(i, j, l + 1);\n    }\n  }\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankedThreeArrayPairProducts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_48.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankedThreeArrayPairProducts.hpp
layout: document
title: "\u4E09\u5217\u304B\u3089\u9078\u3076\u4E09\u5024\u306E\u5BFE\u7A4D\u548C\u3092\
  \u5927\u304D\u3044\u9806\u306B\u9078\u3076"
---

非負整数列 $A,B,C$ から一要素ずつ選んだ三値を $x,y,z$ とする。得点 $xy+yz+zx$ が大きい順の $K$ 番目と、対応する三添字を求める。

## API

`eez::daily::ranked_three_array_pair_products(a,b,c,k)`

K は 1 始まり。同点は添字の組ごとに数え、同点内の順序は規定しない。 列の長さは異なってよい。0 または範囲外の順位は nullopt。得点は uint64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 全入力長 $S$ として $O(S\log S+K\log(K+1))$ 時間、$O(S+K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedThreeArrayPairProducts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ranked_three_array_pair_products({2,1},{3},{4},2); assert(q && q->value==19 && q->index[0]==1);
}
~~~

## 成立する理由

各列を降順にすると座標を増やした先の得点は増えない。優先度付きキューで最大候補を取り出す。二番目以降の軸を動かした後は前の軸を動かさない規則により、どの三添字も一度だけ生成される。

**関連問題：** [ABC391F](https://atcoder.jp/contests/abc391/tasks/abc391_f)

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_51.cpp
    title: tests/sequence_transforms/range2_51.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveReservationPricing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveReservationPricing.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AdditiveReservationPricing.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdditiveReservationPricing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdditiveReservationPricing.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass AdditiveReservationPricing {\n  using I = std::int64_t;\n\
    \  struct Line {\n    I slope, intercept, start;\n    int cutoff;\n  };\n  std::vector<Line>\
    \ hull;\n  std::vector<int> values;\n  static I first_better(const Line &p, const\
    \ Line &q) {\n    I num = p.intercept - q.intercept, den = q.slope - p.slope;\n\
    \    I f = num / den;\n    if (num % den < 0) {\n      --f;\n    }\n    return\
    \ f + 1;\n  }\n\npublic:\n  struct Offer {\n    I revenue, price;\n    int buyers;\n\
    \  };\n  explicit AdditiveReservationPricing(std::vector<int> motivation) : values(std::move(motivation))\
    \ {\n    if (values.size() > std::size_t(std::numeric_limits<int>::max() / 2))\
    \ {\n      throw std::length_error(\"too many buyers\");\n    }\n    std::sort(values.rbegin(),\
    \ values.rend());\n    if (!values.empty() && values.back() < 0) {\n      throw\
    \ std::invalid_argument(\"negative motivation\");\n    }\n    for (int i = 0;\
    \ i < int(values.size());) {\n      int j = i + 1;\n      while (j < int(values.size())\
    \ && values[j] == values[i]) {\n        ++j;\n      }\n      Line q{j, I(j) *\
    \ values[i], std::numeric_limits<I>::min(), values[i]};\n      while (!hull.empty())\
    \ {\n        q.start = first_better(hull.back(), q);\n        if (q.start > hull.back().start)\
    \ {\n          break;\n        }\n        hull.pop_back();\n      }\n      if\
    \ (hull.empty()) {\n        q.start = std::numeric_limits<I>::min();\n      }\n\
    \      hull.push_back(q);\n      i = j;\n    }\n  }\n  Offer offer(int item) const\
    \ {\n    if (item < 0) {\n      throw std::invalid_argument(\"negative item value\"\
    );\n    }\n    if (hull.empty()) {\n      return {0, 0, 0};\n    }\n    auto it\
    \ = std::upper_bound(hull.begin(), hull.end(), I(item),\n                    \
    \           [](I x, const Line &q) { return x < q.start; });\n    --it;\n    return\
    \ {it->slope * item + it->intercept, I(it->cutoff) + item, int(it->slope)};\n\
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdditiveReservationPricing.hpp
  requiredBy:
  - tests/sequence_transforms/range2_51.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdditiveReservationPricing.hpp
layout: document
title: "\u5546\u54C1\u4FA1\u5024\u3092\u4E00\u5F8B\u52A0\u3048\u305F\u8CFC\u5165\u4E0A\
  \u9650\u304B\u3089\u58F2\u4E0A\u6700\u5927\u4FA1\u683C\u3092\u9078\u3076"
---

客ごとの基礎購入意欲 $B_i$ があり、価値 $c$ の商品には各客が $B_i+c$ まで支払う。商品ごとに単一価格を付けたときの最大売上と価格・購入人数を求める。

## API

`eez::daily::AdditiveReservationPricing(motivation)`

offer(item) は revenue, price, buyers を返す。 意欲・商品価値は非負の int。在庫制限はない。買い手が 0 人なら全て 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$ 時間・$O(N)$ 空間、商品ごとに $O(\log N)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/AdditiveReservationPricing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AdditiveReservationPricing q({1,3,8}); auto p=q.offer(3); assert(p.revenue==12 && p.price*p.buyers==12);
}
~~~

## 成立する理由

購入上限のいずれかに価格を合わせれば最大を達成できる。客を降順にして同じ意欲をまとめると、候補売上は人数 $j$ の一次式 $jc+jB_j$。傾き順に包絡線を作り、整数 $c$ での切替点を二分探索する。

**関連問題：** [ABC289G](https://atcoder.jp/contests/abc289/tasks/abc289_g)

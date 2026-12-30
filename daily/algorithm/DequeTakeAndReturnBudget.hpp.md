---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_41.cpp
    title: tests/sequence_transforms/range2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DequeTakeAndReturnBudget.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DequeTakeAndReturnBudget.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DequeTakeAndReturnBudget.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DequeTakeAndReturnBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DequeTakeAndReturnBudget.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct DequeTakeReturnPlan {\n  std::int64_t value;\n  int left,\
    \ right;\n  std::vector<int> returned;\n};\ninline DequeTakeReturnPlan deque_take_and_return_budget(const\
    \ std::vector<int> &a, int k) {\n  using P = std::pair<int, int>;\n  if (k < 0)\
    \ {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    deque too long\");\n  }\n  int n = int(a.size()), B = std::min(k, n);\n  DequeTakeReturnPlan\
    \ best{0, 0, 0, {}};\n  for (int l = 0; l <= B; ++l) {\n    for (int r = 0; r\
    \ <= B - l; ++r) {\n      std::int64_t s = 0;\n      std::vector<P> neg;\n   \
    \   auto add = [&](int j) {\n        s += a[j];\n        if (a[j] < 0) {\n   \
    \       neg.emplace_back(a[j], j);\n        }\n      };\n      for (int j = 0;\
    \ j < l; ++j) {\n        add(j);\n      }\n      for (int j = n - r; j < n; ++j)\
    \ {\n        add(j);\n      }\n      std::sort(neg.begin(), neg.end());\n    \
    \  std::vector<int> removed;\n      int room = k - l - r;\n      for (auto [v,\
    \ j] : neg) {\n        if (!room) {\n          break;\n        }\n        --room;\n\
    \        s -= v;\n        removed.push_back(j);\n      }\n      if (s > best.value)\
    \ {\n        best = {s, l, r, removed};\n      }\n    }\n  }\n  return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DequeTakeAndReturnBudget.hpp
  requiredBy:
  - tests/sequence_transforms/range2_41.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DequeTakeAndReturnBudget.hpp
layout: document
title: "\u4E21\u7AEF\u524A\u9664\u30FB\u518D\u633F\u5165\u3092\u9AD8\u3005 K \u56DE\
  \u884C\u3063\u3066\u53D6\u308A\u51FA\u3057\u305F\u8981\u7D20\u306E\u548C\u3092\u6700\
  \u5927\u5316"
---

整数列の左右端から1項を取り出すか、取り出した項を任意の端に戻す。高々 K 回の操作後に取り出したままの値の総和を最大化する。

## API

`eez::daily::deque_take_and_return_budget(values,k)`

最大価値、左右からの取得数、最後に返す元添字を返す。 空の持ち物から開始し、操作を一度もしなくてよい。$K\ge0$。負値も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $B=\min(N,K)$ として $O(B^3\log(B+2))$ 時間、$O(B)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DequeTakeAndReturnBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=deque_take_and_return_budget({-4,7,3},3); assert(q.value==10);
}
~~~

## 成立する理由

最終的に持つ元要素は、ある左接頭辞と右接尾辞の中にある。一度取り出したものを途中で戻して再度取る必要はなく、必要な要素の取得後に不要な負値から返せば最適である。

**関連問題：** [ABC128D](https://atcoder.jp/contests/abc128/tasks/abc128_d)

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_26.cpp
    title: tests/sequence_transforms/range2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentExamPrefixDrops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentExamPrefixDrops.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IndependentExamPrefixDrops.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentExamPrefixDrops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentExamPrefixDrops.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> independent_exam_prefix_drops(const std::vector<int>\
    \ &a,\n                                                      std::int64_t budget)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  if (budget < 0) {\n    throw std::invalid_argument(\"negative\
    \ budget\");\n  }\n  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    negative duration\");\n    }\n  }\n  auto keys = a;\n  std::sort(keys.begin(),\
    \ keys.end());\n  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());\n\
    \  int n = (int)a.size(), m = (int)keys.size();\n  std::vector<int> counts(m +\
    \ 1), freq(m), out(n);\n  std::vector<I> sums(m + 1);\n  for (int i = 0; i < n;\
    \ ++i) {\n    I cap = budget - a[i];\n    if (cap < 0) {\n      out[i] = -1;\n\
    \    } else {\n      int key = 0, kept = 0;\n      for (int t = (int)std::bit_floor(static_cast<unsigned>(m));\
    \ t; t /= 2) {\n        int j = key + t;\n        if (j <= m && sums[j] <= cap)\
    \ {\n          key = j;\n          cap -= sums[j];\n          kept += counts[j];\n\
    \        }\n      }\n      if (key < m && keys[key] > 0) {\n        kept += static_cast<int>(std::min<I>(freq[key],\
    \ cap / keys[key]));\n      }\n      out[i] = i - kept;\n    }\n    int key =\
    \ (int)(std::lower_bound(keys.begin(), keys.end(), a[i]) - keys.begin());\n  \
    \  ++freq[key];\n    for (int j = key + 1; j <= m; j += j & -j) {\n      sums[j]\
    \ += a[i];\n      ++counts[j];\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndependentExamPrefixDrops.hpp
  requiredBy:
  - tests/sequence_transforms/range2_26.cpp
  timestamp: '2026-12-27 17:19:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentExamPrefixDrops.hpp
layout: document
title: "\u73FE\u5728\u306E\u4ED5\u4E8B\u3092\u5FC5\u305A\u6B8B\u3059\u5404\u63A5\u982D\
  \u8F9E\u3067\u4E88\u7B97\u5185\u306E\u6700\u5C11\u4E00\u6642\u524A\u9664\u3092\u6C42\
  \u3081\u308B"
---

非負の所要時間が順に現れる。各位置を独立に、現在の仕事を必ず残し、これまでの合計が制限を超えないよう過去の仕事を何件取り除けばよいか求める。

## API

`eez::daily::independent_exam_prefix_drops(a,budget)`

各位置の最少削除数。現在の仕事だけで超過した位置は −1。 削除の効果は次の位置へ持ち越さない。予算は非負 int64_t。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IndependentExamPrefixDrops.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((independent_exam_prefix_drops({3,4,2,9},6)==std::vector<int>{0,1,1,-1}));
}
~~~

## 成立する理由

残せる過去件数は所要時間の短い順に取ると最大。時間を座標圧縮し、累積件数と累積時間を二本の Fenwick 木で記録。予算内で丸ごと使える時間帯と次の同値グループの一部を数える。

**関連問題：** [CF1185C2](https://codeforces.com/contest/1185/problem/C2)

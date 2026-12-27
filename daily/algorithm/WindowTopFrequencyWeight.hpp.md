---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_43.cpp
    title: tests/sequence_transforms/range2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WindowTopFrequencyWeight.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowTopFrequencyWeight.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/WindowTopFrequencyWeight.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindowTopFrequencyWeight.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WindowTopFrequencyWeight.hpp.html\n\
    #pragma once\n#include <iterator>\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <map>\n#include <set>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::vector<std::int64_t> window_top_frequency_weight(const std::vector<int>\
    \ &a, int k,\n                                                             int\
    \ x) {\n  using I = std::int64_t;\n  using P = std::pair<int, int>;\n  if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  if (k <= 0 || k > int(a.size()) || x < 0) {\n  \
    \  throw std::invalid_argument(\"invalid window or quota\");\n  }\n  std::map<int,\
    \ int> freq;\n  std::set<P> top, rest;\n  I sum = 0;\n  std::vector<I> out;\n\
    \  auto weight = [](P p) { return I(p.first) * p.second; };\n  auto change = [&](int\
    \ val, int add) {\n    int &c = freq[val];\n    P old{c, val};\n    if (c) {\n\
    \      if (top.erase(old)) {\n        sum -= weight(old);\n      } else {\n  \
    \      rest.erase(old);\n      }\n    }\n    c += add;\n    if (c) {\n      rest.emplace(c,\
    \ val);\n    } else {\n      freq.erase(val);\n    }\n    while (int(top.size())\
    \ < x && !rest.empty()) {\n      auto i = std::prev(rest.end());\n      sum +=\
    \ weight(*i);\n      top.insert(*i);\n      rest.erase(i);\n    }\n    while (!top.empty()\
    \ && !rest.empty() && *top.begin() < *rest.rbegin()) {\n      P low = *top.begin(),\
    \ high = *rest.rbegin();\n      rest.erase(high);\n      top.erase(low);\n   \
    \   sum += weight(high) - weight(low);\n      top.insert(high);\n      rest.insert(low);\n\
    \    }\n  };\n  for (int i = 0; i < int(a.size()); ++i) {\n    if (i >= k) {\n\
    \      change(a[i - k], -1);\n    }\n    change(a[i], 1);\n    if (i + 1 >= k)\
    \ {\n      out.push_back(sum);\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WindowTopFrequencyWeight.hpp
  requiredBy:
  - tests/sequence_transforms/range2_43.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WindowTopFrequencyWeight.hpp
layout: document
title: "\u5404\u7A93\u3067\u51FA\u73FE\u983B\u5EA6\u4E0A\u4F4D X \u7A2E\u306E\u5024\
  \u306E\u7DCF\u548C\u3092\u6C42\u3081\u308B"
---

整数列の幅 $K$ の各窓で、出現頻度が高い順に異なる値を $X$ 種まで選ぶ。同頻度なら大きい値を優先し、選んだ値の全出現の和を求める。

## API

`eez::daily::window_top_frequency_weight(values,k,x)`

各窓の重み付き総和を 64 bit で返す。値の大きさ上位を選ぶ問題ではない。 $1\le K\le N$、$X\ge0$。値は負でもよい。相異値が $X$ に満たなければ全値を選ぶ。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(K+1))$ 時間、出力以外 $O(K)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/WindowTopFrequencyWeight.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=window_top_frequency_weight({1,1,2,2,3,4,2,3},6,2); assert((q==std::vector<std::int64_t>{6,10,12}));
}
~~~

## 成立する理由

相異値を (頻度,値) の大小で上位集合と残りに分ける。窓を一つずらすたびに該当値の古い組を消して新しい組を挿入し、境界を修復しながら上位集合の総和を更新する。

**関連問題：** [LC3321](https://leetcode.com/problems/find-x-sum-of-all-k-long-subarrays-ii/)

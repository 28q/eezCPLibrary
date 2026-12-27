---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_36.cpp
    title: tests/sequence_transforms/range2_36.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedTripleMexDistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedTripleMexDistribution.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MarkedTripleMexDistribution.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarkedTripleMexDistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MarkedTripleMexDistribution.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <string_view>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MarkedTripleMex {\n  std::array<std::int64_t,\
    \ 4> by_mex{};\n  std::int64_t weighted = 0;\n};\ninline MarkedTripleMex marked_triple_mex_distribution(const\
    \ std::vector<int> &a,\n                                                     \
    \ std::string_view labels) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != labels.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  using I = std::int64_t;\n  std::array<I, 3> left{}, right{};\n  for (std::size_t\
    \ i = 0; i < a.size(); ++i) {\n    if (a[i] < 0 || a[i] > 2 || std::string_view(\"\
    MEX\").find(labels[i]) == std::string_view::npos) {\n      throw std::invalid_argument(\"\
    invalid tag or value\");\n    }\n    if (labels[i] == 'X') {\n      ++right[a[i]];\n\
    \    }\n  }\n  MarkedTripleMex out;\n  constexpr I limit = std::numeric_limits<I>::max();\n\
    \  for (std::size_t i = 0; i < a.size(); ++i) {\n    int v = a[i];\n    if (labels[i]\
    \ == 'M') {\n      ++left[v];\n    } else if (labels[i] == 'X') {\n      --right[v];\n\
    \    } else {\n      for (int l = 0; l < 3; ++l) {\n        for (int r = 0; r\
    \ < 3; ++r) {\n          int m = 0;\n          while (m == l || m == r || m ==\
    \ v) {\n            ++m;\n          }\n          I cnt = left[l] * right[r];\n\
    \          if (out.by_mex[m] > limit - cnt || (m && cnt > (limit - out.weighted)\
    \ / m)) {\n            throw std::overflow_error(\"triple count\");\n        \
    \  }\n          out.by_mex[m] += cnt;\n          out.weighted += m * cnt;\n  \
    \      }\n      }\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MarkedTripleMexDistribution.hpp
  requiredBy:
  - tests/sequence_transforms/range2_36.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MarkedTripleMexDistribution.hpp
layout: document
title: "M\u30FBE\u30FBX \u306E\u9806\u306B\u9078\u3093\u3060\u4E09\u3064\u7D44\u306E\
  \ MEX \u5206\u5E03\u3092\u6C42\u3081\u308B"
---

ラベル M,E,X と値 0,1,2 を持つ列から、この順にラベルが並ぶ三つの添字を選ぶ。三つの値に含まれない最小の非負整数ごとの個数と、その総和を求める。

## API

`eez::daily::marked_triple_mex_distribution(values,labels)`

MEX が 0,1,2,3 となる各個数と MEX 総和を int64_t で返す。収まらないときは overflow_error。 文字列と値列は同じ長さ。選ぶ三つは連続していなくてよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/MarkedTripleMexDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=marked_triple_mex_distribution({0,1,2},"MEX"); assert(q.weighted==3 && q.by_mex[3]==1);
}
~~~

## 成立する理由

中央に選ぶ E を固定し、その左の M と右の X を値ごとに数える。両端の値の九通りを掛け合わせ、三値の MEX の箱に加える。各三つ組の中央は一意なので重複はない。

**関連問題：** [ABC308E](https://atcoder.jp/contests/abc308/tasks/abc308_e)

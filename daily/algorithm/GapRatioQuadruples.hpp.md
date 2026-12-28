---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GapRatioQuadruples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GapRatioQuadruples.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GapRatioQuadruples.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GapRatioQuadruples.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GapRatioQuadruples.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <numeric>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ gap_ratio_quadruples(const std::vector<int> &a, int gap = 2) {\n  if (gap <\
    \ 1) {\n    throw std::invalid_argument(\"positive index gap required\");\n  }\n\
    \  if (a.size() > 100000) {\n    throw std::length_error(\"exact count limited\
    \ to 100000 entries\");\n  }\n  for (int x : a) {\n    if (x <= 0) {\n      throw\
    \ std::invalid_argument(\"positive values required\");\n    }\n  }\n  int n =\
    \ int(a.size());\n  if (gap > n / 3) {\n    return 0;\n  }\n  auto key = [](int\
    \ x, int y) {\n    int g = std::gcd(x, y);\n    return std::pair{x / g, y / g};\n\
    \  };\n  std::map<std::pair<int, int>, std::uint64_t> freq;\n  std::uint64_t out\
    \ = 0;\n  for (int r = 2 * gap; r + gap < n; ++r) {\n    int q = r - gap;\n  \
    \  for (int p = 0; p + gap <= q; ++p) {\n      ++freq[key(a[p], a[q])];\n    }\n\
    \    for (int s = r + gap; s < n; ++s) {\n      auto it = freq.find(key(a[s],\
    \ a[r]));\n      if (it != freq.end()) {\n        out += it->second;\n      }\n\
    \    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GapRatioQuadruples.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GapRatioQuadruples.hpp
layout: document
title: "\u6307\u5B9A\u9593\u9694\u3092\u7A7A\u3051\u3066\u53D6\u3063\u305F\u56DB\u9805\
  \u306E\u7A4D\u306E\u7B49\u5F0F\u3092\u6570\u3048\u308B"
---

正整数列から $p<q<r<s$ を選ぶ。各隣接添字の差を $G$ 以上とし、$a_pa_r=a_qa_s$ を満たす組数を求める。

## API

`eez::daily::gap_ratio_quadruples(a,gap=2)`

添字四つ組の個数を uint64 で返す。積自体の乗算は不要。 $N\le10^5,\;G\ge1$。

**計算量：** 最大値 $V$ に対して $O(N^2(\log N+\log(V+1)))$ 時間、異なる既約比数 $D$ に対し $O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/GapRatioQuadruples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(gap_ratio_quadruples({1,2,3,4,3,6,1})==1);
}
~~~

## 成立する理由

r を増やすたび、新たに使える (p,q) を追加する。左比 a[p]/a[q] を既約化して個数を持てば、右比 a[s]/a[r] と等しいものを掛け合わせずに数えられる。

**関連問題：** [LC3404](https://leetcode.com/problems/count-special-subsequences/)

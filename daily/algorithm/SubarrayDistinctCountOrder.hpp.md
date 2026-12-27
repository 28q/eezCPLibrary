---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_45.cpp
    title: tests/sequence_transforms/range2_45.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayDistinctCountOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayDistinctCountOrder.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarrayDistinctCountOrder.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayDistinctCountOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayDistinctCountOrder.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nclass SubarrayDistinctCountOrder {\n  using I = std::int64_t;\n\
    \  std::vector<int> a;\n  int d = 0;\n\npublic:\n  explicit SubarrayDistinctCountOrder(const\
    \ std::vector<int> &input) {\n    if (input.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    auto\
    \ v = input;\n    std::sort(v.begin(), v.end());\n    v.erase(std::unique(v.begin(),\
    \ v.end()), v.end());\n    d = int(v.size());\n    a.reserve(input.size());\n\
    \    for (int x : input) {\n      a.push_back(int(std::lower_bound(v.begin(),\
    \ v.end(), x) - v.begin()));\n    }\n  }\n  I count_at_most(int k) const {\n \
    \   if (k <= 0) {\n      return 0;\n    }\n    I n = I(a.size());\n    if (k >=\
    \ d) {\n      return n * (n + 1) / 2;\n    }\n    std::vector<int> freq(d);\n\
    \    int distinct = 0, l = 0;\n    I cnt = 0;\n    for (int r = 0; r < n; ++r)\
    \ {\n      if (freq[a[r]]++ == 0) {\n        ++distinct;\n      }\n      while\
    \ (distinct > k) {\n        if (--freq[a[l++]] == 0) {\n          --distinct;\n\
    \        }\n      }\n      cnt += r - l + 1;\n    }\n    return cnt;\n  }\n  std::optional<int>\
    \ kth(I rank) const {\n    if (rank < 1 || rank > count_at_most(d)) {\n      return\
    \ std::nullopt;\n    }\n    int l = 1, r = d;\n    while (l < r) {\n      int\
    \ m = l + (r - l) / 2;\n      if (count_at_most(m) >= rank) {\n        r = m;\n\
    \      } else {\n        l = m + 1;\n      }\n    }\n    return l;\n  }\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayDistinctCountOrder.hpp
  requiredBy:
  - tests/sequence_transforms/range2_45.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayDistinctCountOrder.hpp
layout: document
title: "\u5168\u9023\u7D9A\u533A\u9593\u306E\u76F8\u7570\u6570\u3092\u5C0F\u3055\u3044\
  \u9806\u306B\u9078\u3076"
---

整数列の各非空区間に含まれる相異なる値の個数を並べる。しきい値以下の区間数、および小さい順で指定順位の相異数を求める。

## API

`eez::daily::SubarrayDistinctCountOrder(a)`

count_at_most(k) は件数、kth(rank) は 1 始まり順位に対応する相異数。 範囲外の順位は nullopt。中央値（偶数なら小さい方）の順位は $(M+1)/2$ の整数除算で、$M=N(N+1)/2$。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N\log N)$、件数 $O(N)$、順位 $O(N\log(D+1))$、空間 $O(N)$。$D$ は全体の相異数。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayDistinctCountOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    SubarrayDistinctCountOrder q({1,2,1}); assert(q.count_at_most(1)==3 && q.kth(4)==2);
}
~~~

## 成立する理由

相異数が上限以下の左端は、固定右端について連続した接尾部になる。両端を単調に進めて件数を求め、その件数が指定順位に届く最小の上限を探す。

**関連問題：** [LC3134](https://leetcode.com/problems/find-the-median-of-the-uniqueness-array/)

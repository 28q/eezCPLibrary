---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_40.cpp
    title: tests/sequence_transforms/range2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceEndpointOrderCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceEndpointOrderCounts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubsequenceEndpointOrderCounts.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsequenceEndpointOrderCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubsequenceEndpointOrderCounts.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::array<int,\
    \ 3> subsequence_endpoint_order_counts(const std::vector<int> &a) {\n  using I\
    \ = std::int64_t;\n  constexpr int M = 998244353;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<int>\
    \ xs = a;\n  std::sort(xs.begin(), xs.end());\n  xs.erase(std::unique(xs.begin(),\
    \ xs.end()), xs.end());\n  FenwickTree<I> f(xs.size());\n  std::array<int, 3>\
    \ ans{};\n  I inv = 1, pow = 1, total = 0;\n  for (int x : a) {\n    auto r =\
    \ std::lower_bound(xs.begin(), xs.end(), x) - xs.begin();\n    I less = f.prefix_sum(r),\
    \ upto = f.prefix_sum(r + 1);\n    std::array<I, 3> w{less, upto - less, total\
    \ - upto};\n    for (int t = 0; t < 3; ++t) {\n      ans[t] = int((ans[t] + w[t]\
    \ % M * pow) % M);\n    }\n    inv = inv * ((M + 1) / 2) % M;\n    f.add(r, inv);\n\
    \    total += inv;\n    pow = 2 * pow % M;\n  }\n  return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SubsequenceEndpointOrderCounts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubsequenceEndpointOrderCounts.hpp
layout: document
title: "\u90E8\u5206\u5217\u306E\u4E21\u7AEF\u306E\u5927\u5C0F\u95A2\u4FC2\u5225\u306B\
  \u9078\u629E\u6570\u3092\u6570\u3048\u308B"
---

整数列から長さ 2 以上の部分列を選ぶ。最初の値と最後の値の関係が「小さい・等しい・大きい」の各場合の添字選択数を求める。

## API

`eez::daily::subsequence_endpoint_order_counts(values)`

3 種類の個数を {小,等,大} 順に法 998244353 で返す。 同値も添字ごとに別扱い。空列・単一項からは対象となる部分列は作れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsequenceEndpointOrderCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subsequence_endpoint_order_counts({1,2,1}); assert((q==std::array<int,3>{1,2,1}));
}
~~~

## 成立する理由

両端 $i<j$ が決まれば中間の選択数は $2^{j-i-1}$。左端側の逆べき重みを値順の Fenwick 木に蓄積しておき、右端ごとに 3 種類へ配る。

**関連問題：** [ABC221E](https://atcoder.jp/contests/abc221/tasks/abc221_e)

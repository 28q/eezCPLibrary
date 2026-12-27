---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_44.cpp
    title: tests/sequence_transforms/range2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointChargePartitionExtrema.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointChargePartitionExtrema.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EndpointChargePartitionExtrema.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointChargePartitionExtrema.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointChargePartitionExtrema.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<std::pair<std::int64_t, std::int64_t>>\nendpoint_charge_partition_extrema(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<std::pair<I,\
    \ I>> out;\n  if (a.empty()) {\n    return out;\n  }\n  std::vector<I> cut;\n\
    \  for (std::size_t i = 1; i < a.size(); ++i) {\n    cut.push_back(I(a[i - 1])\
    \ + a[i]);\n  }\n  std::sort(cut.begin(), cut.end());\n  I lo = I(a.front()) +\
    \ a.back(), hi = lo;\n  out.emplace_back(lo, hi);\n  for (std::size_t i = 0; i\
    \ < cut.size(); ++i) {\n    lo += cut[i];\n    hi += cut[cut.size() - 1 - i];\n\
    \    out.emplace_back(lo, hi);\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EndpointChargePartitionExtrema.hpp
  requiredBy:
  - tests/sequence_transforms/range2_44.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EndpointChargePartitionExtrema.hpp
layout: document
title: "\u5404\u533A\u9593\u306E\u4E21\u7AEF\u3092\u8DB3\u3059\u5206\u5272\u8CBB\u7528\
  \u306E\u6700\u5C0F\u30FB\u6700\u5927\u3092\u5168\u500B\u6570\u3067\u6C42\u3081\u308B"
---

整数列を空でない連続区間に分け、各区間の最初と最後の値を足して費用とする。区間数 $1,\ldots,N$ ごとの最小・最大費用を求める。

## API

`eez::daily::endpoint_charge_partition_extrema(values)`

区間数 $k$ の結果は k-1 番。長さ 1 の区間はその値の 2 倍を計上する。 値は符号付き int。空列は空の分布。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EndpointChargePartitionExtrema.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=endpoint_charge_partition_extrema({1,3,5,1}); assert(q[1].second-q[1].first==4);
}
~~~

## 成立する理由

列全体の両端は常に費用に入り、隣接位置の間を切るとその両側の値が一度ずつ追加される。切れ目は独立に選べるため、隣接和の大きい順・小さい順の累積だけでよい。

**関連問題：** [LC2551](https://leetcode.com/problems/put-marbles-in-bags/)

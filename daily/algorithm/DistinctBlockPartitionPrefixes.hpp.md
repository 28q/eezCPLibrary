---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_29.cpp
    title: tests/sequence_transforms/range2_29.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctBlockPartitionPrefixes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctBlockPartitionPrefixes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctBlockPartitionPrefixes.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctBlockPartitionPrefixes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctBlockPartitionPrefixes.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::vector<int> distinct_block_partition_prefixes(const\
    \ std::vector<int> &a,\n                                                     \
    \     int mod = 1000000007) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (mod\
    \ <= 0) {\n    throw std::invalid_argument(\"nonpositive modulus\");\n  }\n  int\
    \ n = int(a.size());\n  std::vector<int> dp(n + 1), pref(n + 2);\n  dp[0] = 1\
    \ % mod;\n  pref[1] = dp[0];\n  std::map<int, int> after;\n  int l = 0;\n  for\
    \ (int i = 0; i < n; ++i) {\n    auto &next = after[a[i]];\n    l = std::max(l,\
    \ next);\n    next = i + 1;\n    dp[i + 1] = int((std::int64_t(pref[i + 1]) -\
    \ pref[l] + mod) % mod);\n    pref[i + 2] = int((std::int64_t(pref[i + 1]) + dp[i\
    \ + 1]) % mod);\n  }\n  return dp;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctBlockPartitionPrefixes.hpp
  requiredBy:
  - tests/sequence_transforms/range2_29.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctBlockPartitionPrefixes.hpp
layout: document
title: "\u5404\u533A\u9593\u306E\u5024\u304C\u4E92\u3044\u306B\u7570\u306A\u308B\u9023\
  \u7D9A\u5206\u5272\u306E\u500B\u6570"
---

整数列を空でない連続区間に分割する。各区間内で同じ値を二度使わない分割方法数を、すべての接頭辞について求める。

## API

`eez::daily::distinct_block_partition_prefixes(a,mod)`

添字 $i$ は長さ $i$ の接頭辞の分割数。指定した正の法を用いる。 ラベルは任意の int。空の接頭辞の分割は一通り。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DistinctBlockPartitionPrefixes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((distinct_block_partition_prefixes({1,2,1},100)==std::vector<int>{1,1,2,3}));
}
~~~

## 成立する理由

各右端に対し、値の最終出現位置を用いると重複のない開始位置全体が区間で得られる。最後の区間より前の方法数をこの区間上で足し、累積和で一括計算する。

**関連問題：** [ABC017D](https://atcoder.jp/contests/abc017/tasks/abc017_4)

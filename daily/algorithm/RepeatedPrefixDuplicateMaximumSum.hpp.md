---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_31.cpp
    title: tests/sequence_transforms/range2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <set>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\ninline std::int64_t repeated_prefix_duplicate_maximum_sum(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  int n = (int)a.size(), largest = 0, twice = 0, last = -1;\n\
    \  std::set<int> seen;\n  I total = 0;\n  auto add = [&](I v) {\n    if (v > std::numeric_limits<I>::max()\
    \ - total) {\n      throw std::overflow_error(\"total\");\n    }\n    total +=\
    \ v;\n  };\n  for (int i = 0; i < n; ++i) {\n    int x = a[i];\n    if (x < 0)\
    \ {\n      throw std::invalid_argument(\"negative value\");\n    }\n    if (!seen.insert(x).second)\
    \ {\n      largest = std::max(largest, x);\n    }\n    if (last == largest) {\n\
    \      twice = largest;\n    }\n    last = largest;\n    add(x);\n    add(largest);\n\
    \    add(I(n - i) * twice);\n  }\n  return total;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_31.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u306E\u91CD\u8907\u6700\u5927\u5024\u3067\u7F6E\u63DB\u3057\
  \u7D9A\u3051\u305F\u5168\u72B6\u614B\u306E\u7DCF\u548C"
---

非負整数列の各位置を、その接頭辞に二回以上出現する最大値（無ければ 0）で同時に置換する。全要素が 0 になるまで、初期状態を含む全状態の要素総和を求める。

## API

`eez::daily::repeated_prefix_duplicate_maximum_sum(a)`

総和を int64_t で返す。表現できないときは overflow_error。 値 0 と空列も可。出現回数は毎回の変換で数え直す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RepeatedPrefixDuplicateMaximumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(repeated_prefix_duplicate_maximum_sum({2,2,2})==12);
}
~~~

## 成立する理由

一回の変換で列は非減少になる。二回目の列では末尾以外の正の定数区間が二要素以上続くため、次回からは 0 を先頭に加える一つの右シフトになる。後続の総和は残り長さを重みにして一括で足せる。

**関連問題：** [CF1990C](https://codeforces.com/contest/1990/problem/C)

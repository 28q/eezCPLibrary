---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_47.cpp
    title: tests/sequence_transforms/range2_47.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualValueIndexDistances.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualValueIndexDistances.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EqualValueIndexDistances.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualValueIndexDistances.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualValueIndexDistances.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t> equal_value_index_distances(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<I> d(n);\n  std::map<int, std::pair<I, I>> counts;\n\
    \  for (int i = 0; i < n; ++i) {\n    auto &[c, s] = counts[a[i]];\n    d[i] =\
    \ c * i - s;\n    ++c;\n    s += i;\n  }\n  counts.clear();\n  for (int i = n\
    \ - 1; i >= 0; --i) {\n    auto &[c, s] = counts[a[i]];\n    d[i] += s - c * i;\n\
    \    ++c;\n    s += i;\n  }\n  return d;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualValueIndexDistances.hpp
  requiredBy:
  - tests/sequence_transforms/range2_47.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualValueIndexDistances.hpp
layout: document
title: "\u540C\u3058\u5024\u3092\u6301\u3064\u5168\u4F4D\u7F6E\u307E\u3067\u306E\u8DDD\
  \u96E2\u3092\u5404\u4F4D\u7F6E\u3067\u5408\u8A08\u3059\u308B"
---

整数列に対して、各 $i$ と同じ値を持つ全添字 $j$ への距離 $|i-j|$ の和を求める。

## API

`eez::daily::equal_value_index_distances(a)`

入力順で各位置の距離和を int64_t で返す。 負のラベルや同値が一件しかない場合にも対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、出力以外に $O(D)$ 空間（$D$ は相異数）。

## 使用例

~~~cpp
#include "daily/algorithm/EqualValueIndexDistances.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto d=equal_value_index_distances({8,3,8,8}); assert(d[0]==5 && d[2]==3 && d[3]==4);
}
~~~

## 成立する理由

左の同値位置の個数を $c$、添字和を $s$ とすると左からの寄与は $ci-s$。右から逆向きに同じ集計を行い $s-ci$ を加える。

**関連問題：** [LC2121](https://leetcode.com/problems/intervals-between-identical-elements/)

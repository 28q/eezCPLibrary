---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LengthEqualsSumRemainder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthEqualsSumRemainder.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LengthEqualsSumRemainder.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LengthEqualsSumRemainder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LengthEqualsSumRemainder.hpp.html\n\
    #pragma once\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <map>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct\
    \ LengthRemainderCounts {\n  std::int64_t total;\n  std::vector<int> ending;\n\
    };\ninline LengthRemainderCounts length_equals_sum_remainder(const std::vector<int>\
    \ &a, int k) {\n  using I = std::int64_t;\n  if (k <= 0) {\n    throw std::invalid_argument(\"\
    nonpositive modulus\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<int> pre(n + 1);\n  std::map<int, int> f;\n  LengthRemainderCounts\
    \ q{0, {}};\n  for (int j = 1; j <= n; ++j) {\n    ++f[pre[j - 1]];\n    if (j\
    \ >= k) {\n      auto it = f.find(pre[j - k]);\n      if (!--it->second) {\n \
    \       f.erase(it);\n      }\n    }\n    I r = (I(pre[j - 1]) + a[j - 1] - 1)\
    \ % k;\n    pre[j] = int(r < 0 ? r + k : r);\n    auto it = f.find(pre[j]);\n\
    \    int c = it == f.end() ? 0 : it->second;\n    q.ending.push_back(c);\n   \
    \ q.total += c;\n  }\n  return q;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LengthEqualsSumRemainder.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LengthEqualsSumRemainder.hpp
layout: document
title: "\u533A\u9593\u306E\u8981\u7D20\u6570\u304C\u533A\u9593\u548C\u306E\u5270\u4F59\
  \u306B\u7B49\u3057\u3044\u533A\u9593\u3092\u6570\u3048\u308B"
---

整数列から非空区間を取り、要素和を正の $K$ で割った標準剰余がその長さに等しくなる区間の個数を求める。

## API

`eez::daily::length_equals_sum_remainder(values,k)`

右端位置ごとの個数と全体の合計を返す。 $K>0$。負の要素も許す。剰余は $0\ldots K-1$ なので長さ $K$ の区間は含まない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/LengthEqualsSumRemainder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=length_equals_sum_remainder({1,1,1},3); assert(q.total==5);
}
~~~

## 成立する理由

各値から 1 を引いた列の区間和が $K$ の倍数で、かつ長さが $K$ 未満であることと同値。左端候補の対応する累積剰余頻度を長さ制限付きで維持する。

**関連問題：** [ABC146E](https://atcoder.jp/contests/abc146/tasks/abc146_e)

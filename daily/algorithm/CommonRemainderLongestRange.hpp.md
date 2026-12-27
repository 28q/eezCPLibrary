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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonRemainderLongestRange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonRemainderLongestRange.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CommonRemainderLongestRange.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonRemainderLongestRange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonRemainderLongestRange.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <cstdlib>\n#include <limits>\n#include <numeric>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct CommonRemainderRange\
    \ {\n  int l, r;\n  std::int64_t modulus;\n};\ninline CommonRemainderRange common_remainder_longest_range(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  using P = std::pair<I, int>;\n  int n = int(a.size());\n\
    \  CommonRemainderRange best{0, std::min(1, n), 2};\n  std::vector<P> prev;\n\
    \  for (int i = 1; i < n; ++i) {\n    I d = std::abs(I(a[i]) - a[i - 1]);\n  \
    \  std::vector<P> next{{d, i - 1}};\n    for (auto [g, l] : prev) {\n      I h\
    \ = std::gcd(g, d);\n      if (next.back().first == h) {\n        next.back().second\
    \ = l;\n      } else {\n        next.emplace_back(h, l);\n      }\n    }\n   \
    \ for (auto [g, l] : next) {\n      if (g != 1 && i + 1 - l > best.r - best.l)\
    \ {\n        best = {l, i + 1, g ? g : 2};\n      }\n    }\n    prev.swap(next);\n\
    \  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CommonRemainderLongestRange.hpp
  requiredBy:
  - tests/sequence_transforms/range2_31.cpp
  timestamp: '2026-12-27 17:36:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonRemainderLongestRange.hpp
layout: document
title: "\u5171\u901A\u306E\u6CD5\u3067\u5168\u8981\u7D20\u306E\u4F59\u308A\u304C\u63C3\
  \u3046\u6700\u9577\u533A\u9593"
---

整数列から連続区間と整数 $m\ge2$ を選び、区間の全要素の $m$ による余りを揃える。条件を満たす最長区間を求める。

## API

`eez::daily::common_remainder_longest_range(a)`

最長の半開区間と実際に使える法。空列では空区間と法 2。 負値と同値に対応し、同じ長さなら最左の区間を返す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log(V+2))$ 回の GCD、$O(\log(V+2))$ 空間。$V$ は隣接差の絶対値の最大。

## 使用例

~~~cpp
#include "daily/algorithm/CommonRemainderLongestRange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=common_remainder_longest_range({2,6,10,13}); assert(q.l==0 && q.r==3 && q.modulus==4);
}
~~~

## 成立する理由

ある法で余りが揃うことは、その法が全隣接差を割ることと同値。差の GCD が 1 でない接尾区間を調べる。異なる正の GCD は真の約数に変わるたび半分以下になる。

**関連問題：** [CF1548B](https://codeforces.com/contest/1548/problem/B)

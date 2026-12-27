---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_38.cpp
    title: tests/sequence_transforms/range2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SumLayeredTripleRank.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SumLayeredTripleRank.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SumLayeredTripleRank.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SumLayeredTripleRank.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SumLayeredTripleRank.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\nclass SumLayeredTripleRank\
    \ {\n  using I = std::int64_t;\n  int a, b, c;\n  static I choose(I n, int d)\
    \ {\n    if (n < d) {\n      return 0;\n    }\n    if (d == 2) {\n      return\
    \ n * (n - 1) / 2;\n    }\n    I i = n, j = n - 1, k = n - 2;\n    if (i % 2 ==\
    \ 0) {\n      i /= 2;\n    } else {\n      j /= 2;\n    }\n    if (i % 3 == 0)\
    \ {\n      i /= 3;\n    } else if (j % 3 == 0) {\n      j /= 3;\n    } else {\n\
    \      k /= 3;\n    }\n    return i * j * k;\n  }\n  I count(int s, int aa, bool\
    \ cumulative) const {\n    auto f = [&](int sub) { return choose(s - sub - (cumulative\
    \ ? 0 : 1), cumulative ? 3 : 2); };\n    auto g = [&](int sub) { return (f(sub)\
    \ - f(sub + aa)) - (f(sub + b) - f(sub + b + aa)); };\n    return g(0) - g(c);\n\
    \  }\n\npublic:\n  SumLayeredTripleRank(int x, int y, int z) : a(x), b(y), c(z)\
    \ {\n    if (std::min({x, y, z}) < 1 || std::max({x, y, z}) > 1000000) {\n   \
    \   throw std::invalid_argument(\"caps outside range\");\n    }\n  }\n  std::array<int,\
    \ 3> unrank(I k) const {\n    if (k < 1 || k > I(a) * b * c) {\n      throw std::out_of_range(\"\
    triple rank\");\n    }\n    int l = 3, r = a + b + c;\n    while (l < r) {\n \
    \     int mid = l + (r - l) / 2;\n      if (count(mid, a, true) >= k) {\n    \
    \    r = mid;\n      } else {\n        l = mid + 1;\n      }\n    }\n    int s\
    \ = l;\n    k -= count(s - 1, a, true);\n    l = 1;\n    r = a;\n    while (l\
    \ < r) {\n      int mid = l + (r - l) / 2;\n      if (count(s, mid, false) >=\
    \ k) {\n        r = mid;\n      } else {\n        l = mid + 1;\n      }\n    }\n\
    \    int x = l;\n    k -= count(s, x - 1, false);\n    int y = std::max(1, s -\
    \ x - c) + int(k - 1);\n    return {x, y, s - x - y};\n  }\n  I rank(const std::array<int,\
    \ 3> &v) const {\n    auto [x, y, z] = v;\n    if (x < 1 || y < 1 || z < 1 ||\
    \ x > a || y > b || z > c) {\n      throw std::out_of_range(\"triple outside caps\"\
    );\n    }\n    int s = x + y + z;\n    return count(s - 1, a, true) + count(s,\
    \ x - 1, false) + y - std::max(1, s - x - c) + 1;\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SumLayeredTripleRank.hpp
  requiredBy:
  - tests/sequence_transforms/range2_38.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SumLayeredTripleRank.hpp
layout: document
title: "\u4E09\u3064\u306E\u6709\u754C\u6574\u6570\u3092\u548C\u306E\u9806\u30FB\u8F9E\
  \u66F8\u9806\u306B\u9806\u4F4D\u4ED8\u3051\u3059\u308B"
---

三つの正整数の各上限が与えられる。三つ組を成分和の昇順、同じ和は辞書順で並べ、指定順位の三つ組またはその逆を求める。

## API

`eez::daily::SumLayeredTripleRank(a,b,c)`

1 始まりの rank / unrank を行う。成分は重複してよい。 各上限 $1\ldots10^6$、指定順位は $1\ldots ABC$。不正な上限・順位・三つ組は例外。

**計算量：** 順位取得 $O(1)$、逆順位 $O(\log(A+B+C))$ 時間。追加空間 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/SumLayeredTripleRank.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    SumLayeredTripleRank f(2,2,2); assert((f.unrank(3)==std::array<int,3>{1,2,1})); assert(f.rank({1,2,1})==3);
}
~~~

## 成立する理由

正の三つ組に対して上限違反を包除する。和の上限には三次の二項係数、和が固定なら二次の二項係数が使える。和と第一成分を二分探索すれば残り二成分は等差順で決まる。

**関連問題：** [ABC200E](https://atcoder.jp/contests/abc200/tasks/abc200_e)

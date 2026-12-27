---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_49.cpp
    title: tests/sequence_transforms/range2_49.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingCrossPairMaximumSums.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingCrossPairMaximumSums.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ChangingCrossPairMaximumSums.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChangingCrossPairMaximumSums.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ChangingCrossPairMaximumSums.hpp.html\n\
    #pragma once\n#include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct CrossMaxUpdate\
    \ {\n  int side, index, value;\n};\ninline std::vector<std::int64_t>\nchanging_cross_pair_maximum_sums(int\
    \ n, int m, const std::vector<CrossMaxUpdate> &q) {\n  using I = std::int64_t;\n\
    \  if (n < 0 || m < 0) {\n    throw std::invalid_argument(\"negative size\");\n\
    \  }\n  if (std::max<std::size_t>(std::max(n, m), q.size()) >\n      std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"dimension too large\");\n  }\n  std::vector<int>\
    \ v{0};\n  for (auto [s, j, y] : q) {\n    if (s < 0 || s > 1 || j < 0 || j >=\
    \ (s ? m : n) || y < 0) {\n      throw std::invalid_argument(\"invalid update\"\
    );\n    }\n    v.push_back(y);\n  }\n  std::sort(v.begin(), v.end());\n  v.erase(std::unique(v.begin(),\
    \ v.end()), v.end());\n  std::array<FenwickTree<int>, 2> f{FenwickTree<int>(v.size()),\
    \ FenwickTree<int>(v.size())};\n  std::array<FenwickTree<I>, 2> u{FenwickTree<I>(v.size()),\
    \ FenwickTree<I>(v.size())};\n  f[0].add(0, n);\n  f[1].add(0, m);\n  std::array<std::vector<int>,\
    \ 2> ranks{std::vector<int>(n), std::vector<int>(m)};\n  std::array<I, 2> sums{};\n\
    \  I ans = 0;\n  std::vector<I> out;\n  for (auto [s, j, y] : q) {\n    int z\
    \ = int(std::lower_bound(v.begin(), v.end(), y) - v.begin());\n    int other =\
    \ 1 - s;\n    auto cross = [&](int r) {\n      return sums[other] - u[other].prefix_sum(r)\
    \ + I(v[r]) * f[other].prefix_sum(r);\n    };\n    int old = ranks[s][j];\n  \
    \  I change = cross(z) - cross(old);\n    if (change > std::numeric_limits<I>::max()\
    \ - ans) {\n      throw std::overflow_error(\"pair total too large\");\n    }\n\
    \    ans += change;\n    sums[s] += I(y) - v[old];\n    f[s].add(old, -1);\n \
    \   f[s].add(z, 1);\n    u[s].add(old, -I(v[old]));\n    u[s].add(z, y);\n   \
    \ ranks[s][j] = z;\n    out.push_back(ans);\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ChangingCrossPairMaximumSums.hpp
  requiredBy:
  - tests/sequence_transforms/range2_49.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChangingCrossPairMaximumSums.hpp
layout: document
title: "\u4E8C\u5217\u3092\u70B9\u66F4\u65B0\u3057\u3066\u5168\u4EA4\u5DEE\u30DA\u30A2\
  \u306E\u5927\u304D\u3044\u65B9\u306E\u7DCF\u548C\u3092\u6C42\u3081\u308B"
---

長さ $N,M$ の二列をすべて 0 で初期化し、指定列の一点を更新する。各更新直後の $\sum_{i,j}\max(A_i,B_j)$ を求める。

## API

`eez::daily::changing_cross_pair_maximum_sums(n,m,updates)`

時系列順の 64 ビット符号付き総和を返す。 更新は {side,index,value} で列番号と添字は 0 始まり、値は非負の int。総和が int64_t を超える場合は overflow_error。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+M+Q\log(Q+1))$ 時間、$O(N+M+Q)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ChangingCrossPairMaximumSums.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=changing_cross_pair_maximum_sums(2,1,{ {0,0,5},{1,0,3} }); assert(q[0]==5 && q[1]==8);
}
~~~

## 成立する理由

値 $x$ の交差寄与は、相手列の $x$ 未満の個数の $x$ 倍に、残りの総和を加えたもの。圧縮座標の二本の Fenwick 木で個数と和を管理し、変更点の旧寄与だけを新寄与に入れ替える。

**関連問題：** [JSC2021F](https://atcoder.jp/contests/jsc2021/tasks/jsc2021_f)

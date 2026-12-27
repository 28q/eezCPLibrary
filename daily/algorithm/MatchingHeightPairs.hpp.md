---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AsymmetricSlopeLowering.hpp
    title: "\u5404\u8FBA\u306E\u4E0A\u308A\u5E45\u30FB\u4E0B\u308A\u5E45\u306E\u5236\
      \u9650\u306B\u5408\u308F\u305B\u3066\u9AD8\u3055\u3092\u524A\u308B"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_37.cpp
    title: tests/sequence_transforms/range2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingHeightPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingHeightPairs.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MatchingHeightPairs.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchingHeightPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MatchingHeightPairs.hpp.html\n\
    #pragma once\n#include \"AsymmetricSlopeLowering.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct MatchingHeightPairPlan {\n\
    \  std::int64_t height, removed;\n  std::vector<int> upper, lower;\n};\ninline\
    \ MatchingHeightPairPlan matching_height_pairs(const std::vector<int> &u,\n  \
    \                                                  const std::vector<int> &d,\
    \ int x) {\n  using I = std::int64_t;\n  if (u.size() != d.size() || x < 0) {\n\
    \    throw std::invalid_argument(\"invalid caps or slope\");\n  }\n  if (u.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    too many pairs\");\n  }\n  if (u.empty()) {\n    return {0, 0, {}, {}};\n  }\n\
    \  for (std::size_t i = 0; i < u.size(); ++i) {\n    if (u[i] < 0 || d[i] < 0)\
    \ {\n      throw std::invalid_argument(\"negative height\");\n    }\n  }\n  std::vector<int>\
    \ edges(u.size() - 1, x);\n  auto h = asymmetric_slope_lowering(u, edges, edges)->result;\n\
    \  I H = I(h[0]) + d[0], removed = 0;\n  for (std::size_t i = 1; i < u.size();\
    \ ++i) {\n    H = std::min(H, I(h[i]) + d[i]);\n  }\n  MatchingHeightPairPlan\
    \ answer{H, 0, {}, {}};\n  for (std::size_t i = 0; i < u.size(); ++i) {\n    int\
    \ y = int(std::min<I>(h[i], H));\n    answer.upper.push_back(y);\n    answer.lower.push_back(int(H\
    \ - y));\n    removed += I(u[i]) + d[i] - H;\n  }\n  answer.removed = removed;\n\
    \  return answer;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/AsymmetricSlopeLowering.hpp
  isVerificationFile: false
  path: daily/algorithm/MatchingHeightPairs.hpp
  requiredBy:
  - tests/sequence_transforms/range2_37.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MatchingHeightPairs.hpp
layout: document
title: "\u4E0A\u4E0B\u306E\u9AD8\u3055\u3092\u524A\u3063\u3066\u5408\u8A08\u3092\u305D\
  \u308D\u3048\u3001\u4E0A\u5217\u306E\u50BE\u304D\u3082\u6291\u3048\u308B"
---

上下二列の非負の高さが与えられ、任意の高さを 1 ずつ削れる。各対の和を同じ $H$ にして、上列の隣接差を $X$ 以下にする最少削減量を求める。

## API

`eez::daily::matching_height_pairs(upper,lower,x)`

最少削減量、共通和、実現する上下二列を返す。 同じ長さの非負 int 列と $X\ge0$ を渡す。空列は共通和・削減量とも 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MatchingHeightPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=matching_height_pairs({8,1},{1,8},1); assert(q.height==3 && q.removed==12);
}
~~~

## 成立する理由

上列の座標ごとに取り得る最大の高さ $U'_i$ は、元の高さから傾き制約を左右に伝播して決まる。共通和は全位置で $U'_i+D_i$ 以下。これらの最小値を $H$ とし、上列を $\min(H,U'_i)$ とすると下列も上限内で傾き制約が保たれる。

**関連問題：** [ABC395F](https://atcoder.jp/contests/abc395/tasks/abc395_f)

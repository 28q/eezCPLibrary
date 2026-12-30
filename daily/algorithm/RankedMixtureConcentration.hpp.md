---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankedMixtureConcentration.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedMixtureConcentration.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RankedMixtureConcentration.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedMixtureConcentration.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedMixtureConcentration.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<long double>\nranked_mixture_concentration(const\
    \ std::vector<std::pair<int, int>> &a,\n                             const std::vector<std::pair<int,\
    \ int>> &b, std::uint64_t k) {\n  using U = std::uint64_t;\n  if (std::max(a.size(),\
    \ b.size()) > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    too many bottles\");\n  }\n  for (const auto *v : {&a, &b}) {\n    for (auto [x,\
    \ y] : *v) {\n      if (x < 0 || y < 0 || (!x && !y)) {\n        throw std::invalid_argument(\"\
    invalid mixture mass\");\n      }\n    }\n  }\n  if (!k || k > U(a.size()) * b.size())\
    \ {\n    return std::nullopt;\n  }\n  auto net = [](const auto &p, long double\
    \ c) { return (1 - c) * p.first - c * p.second; };\n  long double l = 0, r = 1;\n\
    \  std::vector<long double> sorted(b.size());\n  for (int rep = 0; rep < 80; ++rep)\
    \ {\n    long double c = (l + r) / 2;\n    if (c == l || c == r) {\n      break;\n\
    \    }\n    for (std::size_t i = 0; i < b.size(); ++i) {\n      sorted[i] = net(b[i],\
    \ c);\n    }\n    std::sort(sorted.begin(), sorted.end());\n    U count = 0;\n\
    \    for (const auto &x : a) {\n      count += U(sorted.end() - std::lower_bound(sorted.begin(),\
    \ sorted.end(), -net(x, c)));\n    }\n    if (count >= k) {\n      l = c;\n  \
    \  } else {\n      r = c;\n    }\n  }\n  return (l + r) / 2;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankedMixtureConcentration.hpp
  requiredBy:
  - tests/sequence_transforms/range2_50.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankedMixtureConcentration.hpp
layout: document
title: "\u4E8C\u7FA4\u304B\u3089\u4E00\u7D44\u305A\u3064\u9078\u3076\u6BD4 (a+c)/(a+b+c+d)\
  \ \u306E K \u756A\u76EE"
---

正の総量 a+b を持つ対 (a,b) の二集合が与えられる。各集合から1対を選び、(a+c)/(a+b+c+d) の大きい順で K 番目を求める。

## API

`eez::daily::ranked_mixture_concentration(a,b,k)`

最大値を 1 番とし、0 から 1 の比率を long double で返す。百分率表示には 100 倍する。 各容器は {溶質,溶媒} の非負整数で総量は正。等しい濃度も各組を別に数える。範囲外は nullopt。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $I\le80$ 回の反復で $O(I(M\log M+N\log(M+1)))$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedMixtureConcentration.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=ranked_mixture_concentration({ {1,0} },{ {0,1} },1); assert(q && *q>0.499999L && *q<0.500001L);
}
~~~

## 成立する理由

基準濃度 $c$ に対して各容器の余剰を $(1-c)\,溶質-c\,溶媒$ と置く。混合後に $c$ 以上かは余剰和の符号で決まる。片側をソートして条件を満たす組数を求め、濃度を二分探索する（有限精度の近似）。

**関連問題：** [ABC294F](https://atcoder.jp/contests/abc294/tasks/abc294_f)

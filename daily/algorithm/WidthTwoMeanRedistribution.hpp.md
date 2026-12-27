---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WidthTwoMeanRedistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidthTwoMeanRedistribution.hpp
  bundledCode: "#line 2 \"daily/algorithm/WidthTwoMeanRedistribution.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WidthTwoMeanRedistribution.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MeanRedistributionPlan {\n    std::size_t shared;\n    std::vector<std::int32_t>\
    \ values;\n};\ninline MeanRedistributionPlan width_two_mean_redistribution(std::span<const\
    \ std::int32_t> v) {\n    if (v.empty())\n        return {0, {}};\n    auto [lo,\
    \ hi] = std::minmax_element(v.begin(), v.end());\n    auto d = std::int64_t(*hi)\
    \ - *lo;\n    if (d > 2)\n        throw std::invalid_argument(\"support width\
    \ <=2\");\n    if (d < 2)\n        return {v.size(), {v.begin(), v.end()}};\n\
    \    std::array<std::size_t, 3> c{};\n    for (auto x : v)\n        ++c[static_cast<unsigned>(std::int64_t(x)\
    \ - *lo)];\n    auto down = std::min(c[0], c[2]), up = c[1] / 2, best = std::max(down,\
    \ up);\n    if (down >= up) {\n        c[0] -= down;\n        c[2] -= down;\n\
    \        c[1] += 2 * down;\n    } else {\n        c[0] += up;\n        c[2] +=\
    \ up;\n        c[1] -= 2 * up;\n    }\n    MeanRedistributionPlan z{v.size() -\
    \ 2 * best, {}};\n    for (unsigned i = 0; i < 3; ++i)\n        z.values.insert(z.values.end(),\
    \ c[i], static_cast<std::int32_t>(std::int64_t(*lo) + i));\n    return z;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidthTwoMeanRedistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WidthTwoMeanRedistribution.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MeanRedistributionPlan {\n    std::size_t shared;\n    std::vector<std::int32_t>\
    \ values;\n};\ninline MeanRedistributionPlan width_two_mean_redistribution(std::span<const\
    \ std::int32_t> v) {\n    if (v.empty())\n        return {0, {}};\n    auto [lo,\
    \ hi] = std::minmax_element(v.begin(), v.end());\n    auto d = std::int64_t(*hi)\
    \ - *lo;\n    if (d > 2)\n        throw std::invalid_argument(\"support width\
    \ <=2\");\n    if (d < 2)\n        return {v.size(), {v.begin(), v.end()}};\n\
    \    std::array<std::size_t, 3> c{};\n    for (auto x : v)\n        ++c[static_cast<unsigned>(std::int64_t(x)\
    \ - *lo)];\n    auto down = std::min(c[0], c[2]), up = c[1] / 2, best = std::max(down,\
    \ up);\n    if (down >= up) {\n        c[0] -= down;\n        c[2] -= down;\n\
    \        c[1] += 2 * down;\n    } else {\n        c[0] += up;\n        c[2] +=\
    \ up;\n        c[1] -= 2 * up;\n    }\n    MeanRedistributionPlan z{v.size() -\
    \ 2 * best, {}};\n    for (unsigned i = 0; i < 3; ++i)\n        z.values.insert(z.values.end(),\
    \ c[i], static_cast<std::int32_t>(std::int64_t(*lo) + i));\n    return z;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WidthTwoMeanRedistribution.hpp
  requiredBy:
  - tests/multiset_expansion_22.cpp
  - tests/multiset_expansion_22_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WidthTwoMeanRedistribution.hpp
layout: document
title: "\u4E09\u9023\u7D9A\u5024\u306E\u4E2D\u3067\u4EF6\u6570\u3068\u7DCF\u548C\u3092\
  \u4FDD\u3061\u3001\u5171\u901A\u591A\u91CD\u96C6\u5408\u3092\u6700\u5C0F\u5316\u3059\
  \u308B"
---

整数多重集合の幅は高々2。元の最小値と最大値の範囲内で、件数と総和を変えず新しい多重集合を選ぶ。 元との共通要素数（重複を数える）の最小値と最適な新しい列を返す。

## API

`width_two_mean_redistribution(values)`。符号付き32ビット整数、空列にも対応。元の幅が2超なら例外。列の位置ごとの一致数ではない。

~~~cpp
#include "daily/algorithm/WidthTwoMeanRedistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{3,5}; auto z=width_two_mean_redistribution(a); assert(z.shared==0 && (z.values==std::vector<std::int32_t>{4,4}));
}
~~~

## 正当性と計算量

値が二種類以下で幅1以下なら頻数は総和と件数で確定。幅2なら下・中・上の頻数の変動は必ず $(t,-2t,t)$。共通数は $N-2|t|$ なので、$t$ の許容範囲の端のうち絶対値が大きい方が最適。

時間 $O(N)$、返す列以外の空間 $O(1)$。

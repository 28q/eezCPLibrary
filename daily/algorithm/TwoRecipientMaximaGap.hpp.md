---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRecipientMaximaGap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRecipientMaximaGap.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoRecipientMaximaGap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRecipientMaximaGap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TwoRecipientGapPlan\
    \ {\n    std::uint64_t gap;\n    std::vector<bool> second;\n};\ninline std::optional<TwoRecipientGapPlan>\n\
    two_recipient_maxima_gap(std::span<const std::pair<std::int32_t, std::int32_t>>\
    \ a) {\n    if (a.size() < 2)\n        return std::nullopt;\n    using S = std::int64_t;\n\
    \    using U = std::uint64_t;\n    std::vector<std::size_t> p(a.size());\n   \
    \ std::iota(p.begin(), p.end(), std::size_t{0});\n    std::sort(p.begin(), p.end(),\n\
    \              [&](auto i, auto j) { return a[i].first != a[j].first ? a[i].first\
    \ < a[j].first : i < j; });\n    auto n = p.size();\n    constexpr S low = std::numeric_limits<S>::min();\n\
    \    std::vector<S> suf(n + 1, low);\n    for (std::size_t i = n; i--;)\n    \
    \    suf[i] = std::max(suf[i + 1], S(a[p[i]].second));\n    std::map<S, std::size_t>\
    \ prev;\n    U best = std::numeric_limits<U>::max();\n    std::size_t cut = n,\
    \ bonus = n;\n    for (std::size_t i = 0; i < n; ++i) {\n        S x = a[p[i]].first;\n\
    \        auto offer = [&](S y, std::size_t b) {\n            if (y == low)\n \
    \               return;\n            U d = x < y ? U(y - x) : U(x - y);\n    \
    \        if (d < best) {\n                best = d;\n                cut = i;\n\
    \                bonus = b;\n            }\n        };\n        offer(suf[i +\
    \ 1], n);\n        auto it = prev.lower_bound(x);\n        if (it != prev.end())\n\
    \            offer(std::max(suf[i + 1], it->first), it->second);\n        if (it\
    \ != prev.begin()) {\n            --it;\n            offer(std::max(suf[i + 1],\
    \ it->first), it->second);\n        }\n        prev[a[p[i]].second] = p[i];\n\
    \    }\n    TwoRecipientGapPlan z{best, std::vector<bool>(n)};\n    for (std::size_t\
    \ i = cut + 1; i < n; ++i)\n        z.second[p[i]] = true;\n    if (bonus < n)\n\
    \        z.second[bonus] = true;\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRecipientMaximaGap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRecipientMaximaGap.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <numeric>\n#include <optional>\n#include <span>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TwoRecipientGapPlan\
    \ {\n    std::uint64_t gap;\n    std::vector<bool> second;\n};\ninline std::optional<TwoRecipientGapPlan>\n\
    two_recipient_maxima_gap(std::span<const std::pair<std::int32_t, std::int32_t>>\
    \ a) {\n    if (a.size() < 2)\n        return std::nullopt;\n    using S = std::int64_t;\n\
    \    using U = std::uint64_t;\n    std::vector<std::size_t> p(a.size());\n   \
    \ std::iota(p.begin(), p.end(), std::size_t{0});\n    std::sort(p.begin(), p.end(),\n\
    \              [&](auto i, auto j) { return a[i].first != a[j].first ? a[i].first\
    \ < a[j].first : i < j; });\n    auto n = p.size();\n    constexpr S low = std::numeric_limits<S>::min();\n\
    \    std::vector<S> suf(n + 1, low);\n    for (std::size_t i = n; i--;)\n    \
    \    suf[i] = std::max(suf[i + 1], S(a[p[i]].second));\n    std::map<S, std::size_t>\
    \ prev;\n    U best = std::numeric_limits<U>::max();\n    std::size_t cut = n,\
    \ bonus = n;\n    for (std::size_t i = 0; i < n; ++i) {\n        S x = a[p[i]].first;\n\
    \        auto offer = [&](S y, std::size_t b) {\n            if (y == low)\n \
    \               return;\n            U d = x < y ? U(y - x) : U(x - y);\n    \
    \        if (d < best) {\n                best = d;\n                cut = i;\n\
    \                bonus = b;\n            }\n        };\n        offer(suf[i +\
    \ 1], n);\n        auto it = prev.lower_bound(x);\n        if (it != prev.end())\n\
    \            offer(std::max(suf[i + 1], it->first), it->second);\n        if (it\
    \ != prev.begin()) {\n            --it;\n            offer(std::max(suf[i + 1],\
    \ it->first), it->second);\n        }\n        prev[a[p[i]].second] = p[i];\n\
    \    }\n    TwoRecipientGapPlan z{best, std::vector<bool>(n)};\n    for (std::size_t\
    \ i = cut + 1; i < n; ++i)\n        z.second[p[i]] = true;\n    if (bonus < n)\n\
    \        z.second[bonus] = true;\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRecipientMaximaGap.hpp
  requiredBy:
  - tests/multiset_expansion_25.cpp
  - tests/multiset_expansion_25_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRecipientMaximaGap.hpp
layout: document
title: "\u5404\u58F2\u5834\u3092\u3069\u3061\u3089\u304B\u306E\u53D7\u53D6\u4EBA\u306B\
  \u5272\u308A\u5F53\u3066\u3001\u4E8C\u4EBA\u306E\u6700\u9AD8\u984D\u306E\u5DEE\u3092\
  \u6700\u5C0F\u5316\u3059\u308B"
---

各売場には第一の人に渡す際の価格と第二の人に渡す際の価格がある。売場ごとにどちらか一方へ渡し、二人とも少なくとも一個受け取る。 二人それぞれの最高額の差の最小値と、各品の受取先を返す。

## API

`two_recipient_maxima_gap(values)`。価格は符号付き32ビットでよい。売場が二未満なら解なし。

~~~cpp
#include "daily/algorithm/TwoRecipientMaximaGap.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,2},{2,1} }; assert(two_recipient_maxima_gap(a)->gap==0);
}
~~~

## 正当性と計算量

第一価格で整列し、第一の人が受け取る最後の売場を固定する。それ以後は全て第二の人に確定し、第二価格の最大が下限になる。前方の任意の一品を第二の人に追加する場合は、第一最高額の直前・直後の第二価格だけで最善を達成できる。後方だけで非空なら追加しない場合も調べる。

時間 $O(N\log N)$、空間 $O(N)$。

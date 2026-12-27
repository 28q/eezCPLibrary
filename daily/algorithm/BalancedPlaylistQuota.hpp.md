---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPlaylistQuota.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedPlaylistQuota.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedPlaylistQuota.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPlaylistQuota.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BalancedPlaylistQuota\
    \ {\n    std::size_t minimum;\n    std::vector<std::pair<std::size_t, unsigned>>\
    \ edits;\n};\ninline BalancedPlaylistQuota balanced_playlist_quota(std::span<const\
    \ std::int32_t> a, unsigned m) {\n    if (!m || m > 1000000)\n        throw std::invalid_argument(\"\
    artist count\");\n    std::size_t target = a.size() / m;\n    std::vector<std::size_t>\
    \ cnt(m + 1);\n    for (auto x : a)\n        if (x > 0 && static_cast<unsigned>(x)\
    \ <= m)\n            ++cnt[x];\n    BalancedPlaylistQuota z{target, {}};\n   \
    \ unsigned want = 1;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n     \
    \   while (want <= m && cnt[want] >= target)\n            ++want;\n        if\
    \ (want > m)\n            break;\n        auto old = a[i];\n        if (old >\
    \ 0 && static_cast<unsigned>(old) <= m) {\n            if (cnt[old] <= target)\n\
    \                continue;\n            --cnt[old];\n        }\n        ++cnt[want];\n\
    \        z.edits.emplace_back(i, want);\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedPlaylistQuota.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPlaylistQuota.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BalancedPlaylistQuota\
    \ {\n    std::size_t minimum;\n    std::vector<std::pair<std::size_t, unsigned>>\
    \ edits;\n};\ninline BalancedPlaylistQuota balanced_playlist_quota(std::span<const\
    \ std::int32_t> a, unsigned m) {\n    if (!m || m > 1000000)\n        throw std::invalid_argument(\"\
    artist count\");\n    std::size_t target = a.size() / m;\n    std::vector<std::size_t>\
    \ cnt(m + 1);\n    for (auto x : a)\n        if (x > 0 && static_cast<unsigned>(x)\
    \ <= m)\n            ++cnt[x];\n    BalancedPlaylistQuota z{target, {}};\n   \
    \ unsigned want = 1;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n     \
    \   while (want <= m && cnt[want] >= target)\n            ++want;\n        if\
    \ (want > m)\n            break;\n        auto old = a[i];\n        if (old >\
    \ 0 && static_cast<unsigned>(old) <= m) {\n            if (cnt[old] <= target)\n\
    \                continue;\n            --cnt[old];\n        }\n        ++cnt[want];\n\
    \        z.edits.emplace_back(i, want);\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedPlaylistQuota.hpp
  requiredBy:
  - tests/multiset_expansion_26.cpp
  - tests/multiset_expansion_26_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedPlaylistQuota.hpp
layout: document
title: "\u5BFE\u8C61\u5168\u54E1\u306E\u767B\u5834\u56DE\u6570\u306E\u6700\u5C0F\u5024\
  \u3092\u6700\u5927\u306B\u3057\u3001\u5909\u66F4\u66F2\u6570\u3092\u6700\u5C11\u306B\
  \u3059\u308B"
---

放送表の各枠に一人の歌手番号がある。対象 $1,\ldots,M$ のどの人の登場回数もできるだけ多くするため、各枠の番号を別の任意の番号へ変更できる。 最小登場回数の最大値と、その回数を達成する最少の変更（位置と新番号）を返す。

## API

`balanced_playlist_quota(artists,m)`。対象外の番号も含めてよい。対象数1〜100万。

~~~cpp
#include "daily/algorithm/BalancedPlaylistQuota.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,3,2}; auto z=balanced_playlist_quota(a,2); assert(z.minimum==2 && z.edits.size()==1);
}
~~~

## 正当性と計算量

枠数 $N$ なら全員の登場回数の最小は $\lfloor N/M\rfloor$ を超えない。この回数に足りない総数は必要な置換数の下界。対象外の枠と各対象の超過枠から一枠ずつ不足を埋めれば、枠数の総計から必ず足りて下界に一致する。

時間・空間 $O(N+M)$。

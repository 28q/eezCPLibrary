---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalExchangePartners.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalExchangePartners.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReciprocalExchangePartners.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalExchangePartners.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::size_t>>\nreciprocal_exchange_partners(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> requests) {\n    using T = std::pair<std::uint32_t,\
    \ std::uint32_t>;\n    std::map<T, std::vector<std::size_t>> pending;\n    std::vector<std::size_t>\
    \ mate(requests.size());\n    for (std::size_t i = 0; i < requests.size(); ++i)\
    \ {\n        auto [a, b] = requests[i];\n        auto it = pending.find({b, a});\n\
    \        if (it == pending.end()) {\n            pending[{a, b}].push_back(i);\n\
    \        } else {\n            auto j = it->second.back();\n            mate[i]\
    \ = j;\n            mate[j] = i;\n            it->second.pop_back();\n       \
    \     if (it->second.empty())\n                pending.erase(it);\n        }\n\
    \    }\n    if (!pending.empty())\n        return std::nullopt;\n    return mate;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReciprocalExchangePartners.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReciprocalExchangePartners.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::size_t>>\nreciprocal_exchange_partners(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> requests) {\n    using T = std::pair<std::uint32_t,\
    \ std::uint32_t>;\n    std::map<T, std::vector<std::size_t>> pending;\n    std::vector<std::size_t>\
    \ mate(requests.size());\n    for (std::size_t i = 0; i < requests.size(); ++i)\
    \ {\n        auto [a, b] = requests[i];\n        auto it = pending.find({b, a});\n\
    \        if (it == pending.end()) {\n            pending[{a, b}].push_back(i);\n\
    \        } else {\n            auto j = it->second.back();\n            mate[i]\
    \ = j;\n            mate[j] = i;\n            it->second.pop_back();\n       \
    \     if (it->second.empty())\n                pending.erase(it);\n        }\n\
    \    }\n    if (!pending.empty())\n        return std::nullopt;\n    return mate;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReciprocalExchangePartners.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReciprocalExchangePartners.hpp
layout: document
title: "\u51FA\u767A\u5730\u3068\u5E0C\u671B\u5148\u304C\u4E92\u3044\u306B\u9006\u306E\
  \u4EA4\u63DB\u76F8\u624B\u3092\u5168\u54E1\u306B\u4E00\u4EBA\u305A\u3064\u5272\u308A\
  \u5F53\u3066\u308B"
---

各人が一つの出発地と一つの希望先を登録する。相手の出発地が自分の希望先であり、逆も同じときだけ二人を組にできる。 全員をペアにした相手番号を返す。不可能なら解なし。

## API

`reciprocal_exchange_partners(requests)`。地域IDは32ビット、結果は0始まりの相手添字。同一地域内の希望も、別人二人で組める。

~~~cpp
#include "daily/algorithm/ReciprocalExchangePartners.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,2},{2,1} };assert(reciprocal_exchange_partners(a)->at(0)==1);
}
~~~

## 正当性と計算量

二地域が異なれば組は互いに逆向きの希望一つずつを消費する。同じ地域を往復する希望は二人一組。逆向きが来るたびに未処理者を一人取り、最後に残りがなければ全希望を満たす。三地域以上の循環による交換は許さない。

時間 $O(N\log N)$、空間 $O(N)$。

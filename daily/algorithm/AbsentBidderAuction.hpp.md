---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AbsentBidderAuction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsentBidderAuction.hpp
  bundledCode: "#line 2 \"daily/algorithm/AbsentBidderAuction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AbsentBidderAuction.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass AbsentBidderAuction {\n    using U\
    \ = std::uint32_t;\n    using B = std::pair<U, std::uint64_t>;\n    std::map<U,\
    \ std::vector<std::uint64_t>> history;\n    std::vector<B> order;\n\n  public:\n\
    \    explicit AbsentBidderAuction(std::span<const B> bids) {\n        std::optional<std::uint64_t>\
    \ last;\n        for (auto [id, amt] : bids) {\n            if (last && amt <=\
    \ *last)\n                throw std::invalid_argument(\"bids not increasing\"\
    );\n            last = amt;\n            history[id].push_back(amt);\n       \
    \ }\n        for (const auto &[id, row] : history)\n            order.emplace_back(id,\
    \ row.back());\n        std::sort(order.begin(), order.end(), [](auto a, auto\
    \ b) { return a.second > b.second; });\n    }\n    std::optional<B> query(std::span<const\
    \ U> absent) const {\n        std::set<U> gone(absent.begin(), absent.end());\n\
    \        std::optional<U> winner;\n        std::optional<std::uint64_t> runner;\n\
    \        for (auto [id, amt] : order)\n            if (!gone.count(id)) {\n  \
    \              if (winner) {\n                    runner = amt;\n            \
    \        break;\n                }\n                winner = id;\n           \
    \ }\n        if (!winner)\n            return std::nullopt;\n        const auto\
    \ &b = history.at(*winner);\n        auto it = runner ? std::upper_bound(b.begin(),\
    \ b.end(), *runner) : b.begin();\n        return B{*winner, *it};\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsentBidderAuction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AbsentBidderAuction.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <map>\n#include <optional>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nclass AbsentBidderAuction {\n    using U\
    \ = std::uint32_t;\n    using B = std::pair<U, std::uint64_t>;\n    std::map<U,\
    \ std::vector<std::uint64_t>> history;\n    std::vector<B> order;\n\n  public:\n\
    \    explicit AbsentBidderAuction(std::span<const B> bids) {\n        std::optional<std::uint64_t>\
    \ last;\n        for (auto [id, amt] : bids) {\n            if (last && amt <=\
    \ *last)\n                throw std::invalid_argument(\"bids not increasing\"\
    );\n            last = amt;\n            history[id].push_back(amt);\n       \
    \ }\n        for (const auto &[id, row] : history)\n            order.emplace_back(id,\
    \ row.back());\n        std::sort(order.begin(), order.end(), [](auto a, auto\
    \ b) { return a.second > b.second; });\n    }\n    std::optional<B> query(std::span<const\
    \ U> absent) const {\n        std::set<U> gone(absent.begin(), absent.end());\n\
    \        std::optional<U> winner;\n        std::optional<std::uint64_t> runner;\n\
    \        for (auto [id, amt] : order)\n            if (!gone.count(id)) {\n  \
    \              if (winner) {\n                    runner = amt;\n            \
    \        break;\n                }\n                winner = id;\n           \
    \ }\n        if (!winner)\n            return std::nullopt;\n        const auto\
    \ &b = history.at(*winner);\n        auto it = runner ? std::upper_bound(b.begin(),\
    \ b.end(), *runner) : b.begin();\n        return B{*winner, *it};\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AbsentBidderAuction.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AbsentBidderAuction.hpp
layout: document
title: "\u4E00\u90E8\u306E\u5165\u672D\u8005\u3092\u4E00\u6642\u7684\u306B\u9664\u3044\
  \u305F\u7AF6\u58F2\u3067\u3001\u843D\u672D\u8005\u3068\u5B9F\u969B\u306E\u843D\u672D\
  \u984D\u3092\u6C42\u3081\u308B"
---

金額が厳密に増加する入札履歴を前処理する。各質問では指定した入札者を除き、同一者が連続する入札はその最初だけを採用する。 各質問で最後に採用される入札者とその金額を返す。参加者がいなければ解なし。

## API

`AbsentBidderAuction(bids)` は(入札者ID,金額)列。各 `query(absent)` は独立で、不参加を恒久削除しない。重複除外IDも可。

~~~cpp
#include "daily/algorithm/AbsentBidderAuction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint64_t>> b{ {1,10},{2,20},{1,30} }; AbsentBidderAuction a(b); std::vector<std::uint32_t> gone{2}; assert(a.query(gone)->second==10);
}
~~~

## 正当性と計算量

勝者は残った各人の最終入札額が最も高い人。他の全員の最終額を上回った最初の自分の入札から末尾まで、残るのはその人だけである。その閾値を上回る最小入札を勝者の履歴で二分探索する。

入札数 $N$ に対し前処理 $O(N\log N)$、空間 $O(N)$。除外リスト長 $K$ の質問は $O((K+1)\log(K+2)+\log(N+1))$。

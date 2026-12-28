---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FixedFeeDeadlineRecruitment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedFeeDeadlineRecruitment.hpp
  bundledCode: "#line 2 \"daily/algorithm/FixedFeeDeadlineRecruitment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedFeeDeadlineRecruitment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct FixedFeeRecruitment {\n    std::size_t days;\n    std::uint64_t fee;\n\
    \    std::vector<std::size_t> assigned;\n};\ninline std::optional<FixedFeeRecruitment>\n\
    fixed_fee_deadline_recruitment(std::span<const std::uint32_t> tasks,\n       \
    \                        std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ workers,\n                               std::uint64_t budget) {\n    using\
    \ T = std::pair<std::uint32_t, std::size_t>;\n    auto n = tasks.size(), m = workers.size();\n\
    \    if (n > 1000000 || m > 1000000)\n        throw std::length_error(\"recruit\
    \ size\");\n    if (!n)\n        return FixedFeeRecruitment{0, 0, {}};\n    std::vector<std::size_t>\
    \ p(n), w(m);\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::iota(w.begin(),\
    \ w.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return tasks[i] > tasks[j]; });\n    std::sort(w.begin(), w.end(), [&](auto\
    \ i, auto j) { return workers[i].first > workers[j].first; });\n    auto plan\
    \ = [&](std::size_t d) -> std::optional<FixedFeeRecruitment> {\n        std::priority_queue<T,\
    \ std::vector<T>, std::greater<>> q;\n        std::size_t j = 0;\n        FixedFeeRecruitment\
    \ z{d, 0, std::vector<std::size_t>(n)};\n        for (std::size_t i = 0; i < n;\
    \ i += d) {\n            while (j < m && workers[w[j]].first >= tasks[p[i]]) {\n\
    \                auto t = w[j++];\n                q.emplace(workers[t].second,\
    \ t);\n            }\n            if (q.empty() || q.top().first > budget - z.fee)\n\
    \                return std::nullopt;\n            auto [fee, t] = q.top();\n\
    \            q.pop();\n            z.fee += fee;\n            for (std::size_t\
    \ y = i; y < std::min(n, i + d); ++y)\n                z.assigned[p[y]] = t;\n\
    \        }\n        return z;\n    };\n    std::size_t l = 1, r = n + 1;\n   \
    \ while (l < r) {\n        auto d = l + (r - l) / 2;\n        if (plan(d))\n \
    \           r = d;\n        else\n            l = d + 1;\n    }\n    if (l ==\
    \ n + 1)\n        return std::nullopt;\n    return plan(l);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedFeeDeadlineRecruitment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FixedFeeDeadlineRecruitment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct FixedFeeRecruitment {\n    std::size_t days;\n    std::uint64_t fee;\n\
    \    std::vector<std::size_t> assigned;\n};\ninline std::optional<FixedFeeRecruitment>\n\
    fixed_fee_deadline_recruitment(std::span<const std::uint32_t> tasks,\n       \
    \                        std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ workers,\n                               std::uint64_t budget) {\n    using\
    \ T = std::pair<std::uint32_t, std::size_t>;\n    auto n = tasks.size(), m = workers.size();\n\
    \    if (n > 1000000 || m > 1000000)\n        throw std::length_error(\"recruit\
    \ size\");\n    if (!n)\n        return FixedFeeRecruitment{0, 0, {}};\n    std::vector<std::size_t>\
    \ p(n), w(m);\n    std::iota(p.begin(), p.end(), std::size_t{});\n    std::iota(w.begin(),\
    \ w.end(), std::size_t{});\n    std::sort(p.begin(), p.end(), [&](auto i, auto\
    \ j) { return tasks[i] > tasks[j]; });\n    std::sort(w.begin(), w.end(), [&](auto\
    \ i, auto j) { return workers[i].first > workers[j].first; });\n    auto plan\
    \ = [&](std::size_t d) -> std::optional<FixedFeeRecruitment> {\n        std::priority_queue<T,\
    \ std::vector<T>, std::greater<>> q;\n        std::size_t j = 0;\n        FixedFeeRecruitment\
    \ z{d, 0, std::vector<std::size_t>(n)};\n        for (std::size_t i = 0; i < n;\
    \ i += d) {\n            while (j < m && workers[w[j]].first >= tasks[p[i]]) {\n\
    \                auto t = w[j++];\n                q.emplace(workers[t].second,\
    \ t);\n            }\n            if (q.empty() || q.top().first > budget - z.fee)\n\
    \                return std::nullopt;\n            auto [fee, t] = q.top();\n\
    \            q.pop();\n            z.fee += fee;\n            for (std::size_t\
    \ y = i; y < std::min(n, i + d); ++y)\n                z.assigned[p[y]] = t;\n\
    \        }\n        return z;\n    };\n    std::size_t l = 1, r = n + 1;\n   \
    \ while (l < r) {\n        auto d = l + (r - l) / 2;\n        if (plan(d))\n \
    \           r = d;\n        else\n            l = d + 1;\n    }\n    if (l ==\
    \ n + 1)\n        return std::nullopt;\n    return plan(l);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FixedFeeDeadlineRecruitment.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FixedFeeDeadlineRecruitment.hpp
layout: document
title: "\u80FD\u529B\u5225\u306E\u4F5C\u696D\u54E1\u3092\u56FA\u5B9A\u8CBB\u3067\u96C7\
  \u3044\u3001\u5168\u4F5C\u696D\u3092\u7D42\u3048\u308B\u6700\u5C11\u65E5\u6570\u3092\
  \u6C42\u3081\u308B"
---

各仕事に必要能力がある。作業員は一度だけ費用を払って雇い、保有能力以下の仕事を一日一件担当できる。日ごとに全員が並行に働く。 予算内で全仕事を終える最少日数と、仕事ごとの担当者を返す。不可能なら解なし。

## API

`fixed_fee_deadline_recruitment(tasks,workers,budget)`。workersは(能力,固定費)、両者の件数各100万以下。

~~~cpp
#include "daily/algorithm/FixedFeeDeadlineRecruitment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{3,1,2};std::vector<std::pair<std::uint32_t,std::uint32_t>>w{ {3,1},{1,1} };assert(fixed_fee_deadline_recruitment(a,w,2)->days==2);
}
~~~

## 正当性と計算量

期限 $D$ を固定して仕事を難しい順に $D$ 件ずつ束ねる。束に必要な能力を持つ未採用者から最安を選ぶ。任意の最適割当で最難仕事の担当者に次の難しい仕事を集めることができ、より低費用の適任者との入れ替えも可能。残る仕事は全て易しいので束ごとの貪欲が成立し、期限を二分探索できる。

仕事数 $N$、作業員数 $M$ に対し時間 $O((N+M)\log(N+M+2)\log(N+2))$、空間 $O(N+M)$。

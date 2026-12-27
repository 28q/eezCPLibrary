---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BulkDeadlineSeedPlanting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BulkDeadlineSeedPlanting.hpp
  bundledCode: "#line 2 \"daily/algorithm/BulkDeadlineSeedPlanting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BulkDeadlineSeedPlanting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SeasonalSeedStock {\n    std::uint32_t\
    \ quantity, growth, value;\n};\nstruct SeedPlantingPlan {\n    std::uint64_t revenue;\n\
    \    std::vector<std::uint32_t> planted;\n};\ninline SeedPlantingPlan bulk_deadline_seed_planting(std::uint32_t\
    \ days, std::uint32_t slots,\n                                               \
    \     std::span<const SeasonalSeedStock> seed) {\n    using U = std::uint64_t;\n\
    \    using P = std::pair<std::uint32_t, std::size_t>;\n    std::vector<P> events;\n\
    \    for (std::size_t i = 0; i < seed.size(); ++i)\n        if (seed[i].growth\
    \ < days && seed[i].quantity && seed[i].value)\n            events.emplace_back(days\
    \ - seed[i].growth, i);\n    std::sort(events.rbegin(), events.rend());\n    std::priority_queue<P>\
    \ h;\n    SeedPlantingPlan z{0, std::vector<std::uint32_t>(seed.size())};\n  \
    \  for (std::size_t i = 0; i < events.size();) {\n        auto end = events[i].first;\n\
    \        do {\n            auto j = events[i++].second;\n            h.emplace(seed[j].value,\
    \ j);\n        } while (i < events.size() && events[i].first == end);\n      \
    \  U room = U(end - (i < events.size() ? events[i].first : 0)) * slots;\n    \
    \    while (room && !h.empty()) {\n            auto [value, j] = h.top();\n  \
    \          U take = std::min<U>(room, seed[j].quantity - z.planted[j]), gain =\
    \ take * value;\n            if (gain > std::numeric_limits<U>::max() - z.revenue)\n\
    \                throw std::overflow_error(\"seed revenue\");\n            z.revenue\
    \ += gain;\n            room -= take;\n            z.planted[j] += static_cast<std::uint32_t>(take);\n\
    \            if (z.planted[j] == seed[j].quantity)\n                h.pop();\n\
    \        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BulkDeadlineSeedPlanting.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BulkDeadlineSeedPlanting.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct SeasonalSeedStock {\n    std::uint32_t\
    \ quantity, growth, value;\n};\nstruct SeedPlantingPlan {\n    std::uint64_t revenue;\n\
    \    std::vector<std::uint32_t> planted;\n};\ninline SeedPlantingPlan bulk_deadline_seed_planting(std::uint32_t\
    \ days, std::uint32_t slots,\n                                               \
    \     std::span<const SeasonalSeedStock> seed) {\n    using U = std::uint64_t;\n\
    \    using P = std::pair<std::uint32_t, std::size_t>;\n    std::vector<P> events;\n\
    \    for (std::size_t i = 0; i < seed.size(); ++i)\n        if (seed[i].growth\
    \ < days && seed[i].quantity && seed[i].value)\n            events.emplace_back(days\
    \ - seed[i].growth, i);\n    std::sort(events.rbegin(), events.rend());\n    std::priority_queue<P>\
    \ h;\n    SeedPlantingPlan z{0, std::vector<std::uint32_t>(seed.size())};\n  \
    \  for (std::size_t i = 0; i < events.size();) {\n        auto end = events[i].first;\n\
    \        do {\n            auto j = events[i++].second;\n            h.emplace(seed[j].value,\
    \ j);\n        } while (i < events.size() && events[i].first == end);\n      \
    \  U room = U(end - (i < events.size() ? events[i].first : 0)) * slots;\n    \
    \    while (room && !h.empty()) {\n            auto [value, j] = h.top();\n  \
    \          U take = std::min<U>(room, seed[j].quantity - z.planted[j]), gain =\
    \ take * value;\n            if (gain > std::numeric_limits<U>::max() - z.revenue)\n\
    \                throw std::overflow_error(\"seed revenue\");\n            z.revenue\
    \ += gain;\n            room -= take;\n            z.planted[j] += static_cast<std::uint32_t>(take);\n\
    \            if (z.planted[j] == seed[j].quantity)\n                h.pop();\n\
    \        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BulkDeadlineSeedPlanting.hpp
  requiredBy:
  - tests/multiset_expansion_18_samples.cpp
  - tests/multiset_expansion_18.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BulkDeadlineSeedPlanting.hpp
layout: document
title: "\u7A2E\u985E\u3054\u3068\u306B\u5728\u5EAB\u3068\u751F\u80B2\u65E5\u6570\u304C\
  \u3042\u308B\u7A2E\u3092\u690D\u3048\u3066\u53CE\u76CA\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

全 $D$ 日に一日あたり最大 $X$ 個を植えられる。各種は数量、生育日数、販売額が指定され、収穫が最終日に間に合う場合だけ収益になる。 最大収益と、種類ごとの植付個数を返す。

## API

`bulk_deadline_seed_planting(days,slots,seeds)`。日数、日当たり枠、数量、成長日数、単価は32ビット非負整数。植付可能日数は $\max(0,D-L_i)$、収益の総和が64ビットに収まらなければ例外。

~~~cpp
#include "daily/algorithm/BulkDeadlineSeedPlanting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<SeasonalSeedStock>a{ {4,2,9},{8,0,3} }; auto z=bulk_deadline_seed_planting(4,1,a); assert(z.revenue==24 && z.planted[0]==2);
}
~~~

## 正当性と計算量

最終植付日を大きい順に見て、同じ期限の品を最大ヒープに加える。次の期限までの空き日に、現時点で植えられるもののうち最も高価な種を割り当てる。選ばなかった高価な品がそれより前の日にあるなら交換でき、前に無ければ追加して改善できる。在庫の同種は一括で扱い、日数や数量に比例する配列を作らない。

種類数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。

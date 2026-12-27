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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestEventSeasonRankings.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestEventSeasonRankings.hpp
  bundledCode: "#line 2 \"daily/algorithm/BestEventSeasonRankings.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestEventSeasonRankings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <vector>\n\nnamespace eez::daily {\nstruct SeasonRankingEvent\
    \ {\n    std::uint32_t weight;\n    std::vector<std::string> finishers;\n};\n\
    struct SeasonRankedAthlete {\n    std::string name;\n    std::uint64_t score;\n\
    \    std::size_t rank;\n};\ninline std::vector<SeasonRankedAthlete> best_event_season_rankings(std::span<const\
    \ std::uint32_t> points,\n                                                   \
    \                std::span<const SeasonRankingEvent> events,\n               \
    \                                                    std::size_t m) {\n    using\
    \ U = std::uint64_t;\n    std::map<std::string, std::vector<U>> records;\n   \
    \ for (auto const &e : events) {\n        if (e.finishers.size() != points.size())\n\
    \            throw std::invalid_argument(\"event result length\");\n        std::set<std::string>\
    \ seen;\n        for (std::size_t j = 0; j < points.size(); ++j) {\n         \
    \   auto const &name = e.finishers[j];\n            if (!seen.insert(name).second)\n\
    \                throw std::invalid_argument(\"duplicate finisher\");\n      \
    \      records[name].push_back(U(e.weight) * points[j]);\n        }\n    }\n \
    \   std::vector<SeasonRankedAthlete> out;\n    for (auto &[name, v] : records)\
    \ {\n        std::sort(v.rbegin(), v.rend());\n        U s = 0;\n        for (std::size_t\
    \ j = 0; j < std::min(m, v.size()); ++j) {\n            if (v[j] > std::numeric_limits<U>::max()\
    \ - s)\n                throw std::overflow_error(\"season score\");\n       \
    \     s += v[j];\n        }\n        out.push_back({name, s, 0});\n    }\n   \
    \ std::sort(out.begin(), out.end(), [](auto const &a, auto const &b) {\n     \
    \   return a.score == b.score ? a.name < b.name : a.score > b.score;\n    });\n\
    \    for (std::size_t j = 0; j < out.size(); ++j)\n        out[j].rank = (j &&\
    \ out[j].score == out[j - 1].score) ? out[j - 1].rank : j + 1;\n    return out;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestEventSeasonRankings.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestEventSeasonRankings.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <map>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <vector>\n\nnamespace eez::daily {\nstruct SeasonRankingEvent\
    \ {\n    std::uint32_t weight;\n    std::vector<std::string> finishers;\n};\n\
    struct SeasonRankedAthlete {\n    std::string name;\n    std::uint64_t score;\n\
    \    std::size_t rank;\n};\ninline std::vector<SeasonRankedAthlete> best_event_season_rankings(std::span<const\
    \ std::uint32_t> points,\n                                                   \
    \                std::span<const SeasonRankingEvent> events,\n               \
    \                                                    std::size_t m) {\n    using\
    \ U = std::uint64_t;\n    std::map<std::string, std::vector<U>> records;\n   \
    \ for (auto const &e : events) {\n        if (e.finishers.size() != points.size())\n\
    \            throw std::invalid_argument(\"event result length\");\n        std::set<std::string>\
    \ seen;\n        for (std::size_t j = 0; j < points.size(); ++j) {\n         \
    \   auto const &name = e.finishers[j];\n            if (!seen.insert(name).second)\n\
    \                throw std::invalid_argument(\"duplicate finisher\");\n      \
    \      records[name].push_back(U(e.weight) * points[j]);\n        }\n    }\n \
    \   std::vector<SeasonRankedAthlete> out;\n    for (auto &[name, v] : records)\
    \ {\n        std::sort(v.rbegin(), v.rend());\n        U s = 0;\n        for (std::size_t\
    \ j = 0; j < std::min(m, v.size()); ++j) {\n            if (v[j] > std::numeric_limits<U>::max()\
    \ - s)\n                throw std::overflow_error(\"season score\");\n       \
    \     s += v[j];\n        }\n        out.push_back({name, s, 0});\n    }\n   \
    \ std::sort(out.begin(), out.end(), [](auto const &a, auto const &b) {\n     \
    \   return a.score == b.score ? a.name < b.name : a.score > b.score;\n    });\n\
    \    for (std::size_t j = 0; j < out.size(); ++j)\n        out[j].rank = (j &&\
    \ out[j].score == out[j - 1].score) ? out[j - 1].rank : j + 1;\n    return out;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BestEventSeasonRankings.hpp
  requiredBy:
  - tests/multiset_expansion_18_samples.cpp
  - tests/multiset_expansion_18.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestEventSeasonRankings.hpp
layout: document
title: "\u5927\u4F1A\u306E\u91CD\u307F\u4ED8\u304D\u9806\u4F4D\u70B9\u306E\u4E0A\u4F4D\
  \u6240\u5B9A\u4EF6\u3060\u3051\u3092\u6570\u3048\u3066\u30B7\u30FC\u30BA\u30F3\u9806\
  \u4F4D\u3092\u4ED8\u3051\u308B"
---

順位ごとの基礎点、各大会の重みと入賞者名が与えられる。各選手が得た重み付き順位点のうち上位 $M$ 件のみを集計する。 全入賞者の合計得点と順位を返す。同点は同順位、同点内は名前順。

## API

`best_event_season_rankings(points,events,m)`。各大会の入賞人数は基礎点の項数と同じで、同一大会での重複名は不可。基礎点と重みは非負32ビット、合計64ビット超過は例外。名前順は通常の `std::string` の順。

~~~cpp
#include "daily/algorithm/BestEventSeasonRankings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{4,1}; std::vector<SeasonRankingEvent> e{ {2,{"B","A"}},{1,{"A","B"}} }; auto z=best_event_season_rankings(p,e,1); assert(z[0].name=="B" && z[0].score==8 && z[1].rank==2);
}
~~~

## 正当性と計算量

各記録の得点は順位点と大会の重みの積。選手ごとに得点を降順に並べた最初の $M$ 件が最適な採用集合である。合計の降順に全員を並べ、同点群の先頭の1始まり位置を全員の順位とする。

記録総数 $S$、選手数 $A$ に対し、名前比較を一回と数えて時間 $O(S\log S+A\log A)$、空間 $O(S+A)$。

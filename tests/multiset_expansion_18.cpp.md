---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BestEventSeasonRankings.hpp
    title: "\u5927\u4F1A\u306E\u91CD\u307F\u4ED8\u304D\u9806\u4F4D\u70B9\u306E\u4E0A\
      \u4F4D\u6240\u5B9A\u4EF6\u3060\u3051\u3092\u6570\u3048\u3066\u30B7\u30FC\u30BA\
      \u30F3\u9806\u4F4D\u3092\u4ED8\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BisectedRectanglePerimeters.hpp
    title: "\u9577\u65B9\u5F62\u3092\u4E00\u679A\u4E00\u56DE\u307E\u3067\u7B49\u9762\
      \u7A4D\u306B\u4E8C\u5206\u3057\u3001\u4E0A\u9650\u4EE5\u4E0B\u306E\u6700\u5927\
      \u5468\u9577\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/BulkDeadlineSeedPlanting.hpp
    title: "\u7A2E\u985E\u3054\u3068\u306B\u5728\u5EAB\u3068\u751F\u80B2\u65E5\u6570\
      \u304C\u3042\u308B\u7A2E\u3092\u690D\u3048\u3066\u53CE\u76CA\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/CyclicDialConsensus.hpp
    title: "\u74B0\u72B6\u76EE\u76DB\u306E\u5168\u30C0\u30A4\u30E4\u30EB\u3092\u4E00\
      \u3064\u306E\u76EE\u76DB\u306B\u305D\u308D\u3048\u308B\u6700\u5C11\u30B9\u30C6\
      \u30C3\u30D7\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IncreasingTwoPileOrders.hpp
    title: "\u5927\u304D\u3044\u5C71\u304B\u3089\u9806\u306B\u6CE8\u6587\u91CF\u3092\
      1\u305A\u3064\u5897\u3084\u3057\u3066\u53D6\u308A\u3001\u505C\u6B62\u6642\u306E\
      \u4E21\u5C71\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/RecurringToyPlaytime.hpp
    title: "\u4F11\u6B62\u6642\u9593\u306E\u5FC5\u8981\u306A\u304A\u3082\u3061\u3083\
      \u3092\u9593\u5F15\u304D\u3001\u4E00\u5468\u9806\u3092\u7E70\u308A\u8FD4\u305B\
      \u308B\u6642\u9593\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/StrictBallotLeadFraction.hpp
    title: "\u4E8C\u5019\u88DC\u3078\u306E\u65E2\u77E5\u306E\u7968\u3092\u7121\u4F5C\
      \u70BA\u9806\u306B\u958B\u304D\u3001\u5168\u63A5\u982D\u8F9E\u3067\u5148\u884C\
      \u3059\u308B\u78BA\u7387\u3092\u5206\u6570\u3067\u8FD4\u3059"
  - icon: ':warning:'
    path: daily/algorithm/TwoClosestRafflePicks.hpp
    title: "\u6574\u6570\u304F\u3058\u306E\u756A\u53F7\u3092\u4E8C\u3064\u9078\u3073\
      \u3001\u65E2\u8CA9\u756A\u53F7\u306B\u53B3\u5BC6\u8DDD\u96E2\u3067\u52DD\u3064\
      \u62BD\u9078\u7D50\u679C\u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/UnderstudyRolePairing.hpp
    title: "\u5404\u5F79\u306E\u4E8C\u4EBA\u304C\u540C\u6642\u306B\u6B20\u3051\u308B\
      \u306E\u3092\u907F\u3051\u3001\u516C\u6F14\u6210\u7ACB\u306E\u78BA\u7387\u3092\
      \u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WarehouseStallSelection.hpp
    title: "\u5EFA\u8A2D\u8CBB\u306E\u7570\u306A\u308B\u5019\u88DC\u5730\u304B\u3089\
      \u5009\u5EAB\u4E00\u304B\u6240\u3068\u5E97\u8217\u3092\u9078\u3073\u3001\u5009\
      \u5EAB\u307E\u3067\u306E\u8DDD\u96E2\u8CBB\u3092\u542B\u3081\u3066\u6700\u5C0F\
      \u5316\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/IncreasingTwoPileOrders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTwoPileOrders.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct IncreasingPileRemainder {\n    std::uint64_t orders, left, right;\n\
    };\ninline IncreasingPileRemainder increasing_two_pile_orders(std::uint64_t l,\
    \ std::uint64_t r) {\n    using U = std::uint64_t;\n    if (l > 1000000000000000000ULL\
    \ || r > 1000000000000000000ULL)\n        throw std::out_of_range(\"pile <= 1e18\"\
    );\n    auto last = [](auto ok) {\n        U a = 0, b = 2000000001;\n        while\
    \ (b - a > 1) {\n            U m = (a + b) / 2;\n            if (ok(m))\n    \
    \            a = m;\n            else\n                b = m;\n        }\n   \
    \     return a;\n    };\n    U d = l >= r ? l - r : r - l, k = last([&](U n) {\
    \ return n * (n + 1) / 2 <= d; });\n    (l >= r ? l : r) -= k * (k + 1) / 2;\n\
    \    bool left_first = l >= r;\n    U a = left_first ? l : r, b = left_first ?\
    \ r : l;\n    auto use = [&](U n) {\n        U h = (n + 1) / 2, j = n / 2;\n \
    \       return std::pair<U, U>{h * (k + h), j * (k + j + 1)};\n    };\n    U n\
    \ = last([&](U n) {\n        auto [x, y] = use(n);\n        return x <= a && y\
    \ <= b;\n    });\n    auto [x, y] = use(n);\n    return {k + n, l - (left_first\
    \ ? x : y), r - (left_first ? y : x)};\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/BisectedRectanglePerimeters.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BisectedRectanglePerimeters.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#line 7 \"daily/algorithm/BisectedRectanglePerimeters.hpp\"\
    \n#include <optional>\n#include <span>\n#line 11 \"daily/algorithm/BisectedRectanglePerimeters.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<long double>\n\
    bisected_rectangle_perimeters(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ rect,\n                              long double cap) {\n    if (!std::isfinite(cap)\
    \ || cap < 0 || rect.size() > 100000)\n        throw std::invalid_argument(\"\
    finite nonnegative cap and <=100000 rectangles\");\n    std::size_t s = 0;\n \
    \   std::uint64_t base = 0;\n    for (auto [w, h] : rect) {\n        auto x =\
    \ std::min(w, h);\n        if (!x || x > 2000000 - s)\n            throw std::invalid_argument(\"\
    positive sides and short-side sum <=2e6\");\n        s += x;\n        base +=\
    \ 2 * (std::uint64_t(w) + h);\n    }\n    if (base > cap)\n        return std::nullopt;\n\
    \    std::vector<long double> dp(s + 1, -1);\n    dp[0] = 0;\n    std::size_t\
    \ used = 0;\n    for (auto [w, h] : rect) {\n        auto x = std::min(w, h);\n\
    \        auto y = std::hypot(static_cast<long double>(w), static_cast<long double>(h));\n\
    \        for (std::size_t j = used + 1; j-- > 0;)\n            if (dp[j] >= 0)\n\
    \                dp[j + x] = std::max(dp[j + x], dp[j] + y);\n        used +=\
    \ x;\n    }\n    long double extra = (cap - base) / 2, ans = 0;\n    for (std::size_t\
    \ j = 0; j <= s && j <= extra; ++j)\n        ans = std::max(ans, std::min(extra,\
    \ dp[j]));\n    return base + 2 * ans;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/BulkDeadlineSeedPlanting.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BulkDeadlineSeedPlanting.hpp.html\n\
    #line 6 \"daily/algorithm/BulkDeadlineSeedPlanting.hpp\"\n#include <limits>\n\
    #include <queue>\n#line 12 \"daily/algorithm/BulkDeadlineSeedPlanting.hpp\"\n\n\
    namespace eez::daily {\nstruct SeasonalSeedStock {\n    std::uint32_t quantity,\
    \ growth, value;\n};\nstruct SeedPlantingPlan {\n    std::uint64_t revenue;\n\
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
    \        }\n    }\n    return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CyclicDialConsensus.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicDialConsensus.hpp.html\n\
    #line 9 \"daily/algorithm/CyclicDialConsensus.hpp\"\n\nnamespace eez::daily {\n\
    struct DialConsensus {\n    std::uint64_t steps;\n    std::uint32_t position;\n\
    };\ninline DialConsensus cyclic_dial_consensus(std::uint32_t m, std::vector<std::uint32_t>\
    \ a) {\n    if (!m || m > 1000000000 || a.size() > 1000000)\n        throw std::out_of_range(\"\
    dial sizes\");\n    for (auto x : a)\n        if (x >= m)\n            throw std::out_of_range(\"\
    dial position\");\n    if (a.empty())\n        return {0, 0};\n    using U = std::uint64_t;\n\
    \    std::sort(a.begin(), a.end());\n    std::size_t n = a.size();\n    a.reserve(2\
    \ * n);\n    for (std::size_t i = 0; i < n; ++i)\n        a.push_back(a[i] + m);\n\
    \    std::vector<U> ps(a.size() + 1);\n    for (std::size_t i = 0; i < a.size();\
    \ ++i)\n        ps[i + 1] = ps[i] + a[i];\n    DialConsensus best{std::numeric_limits<U>::max(),\
    \ 0};\n    std::size_t j = 0;\n    for (std::size_t i = 0; i < n; ++i) {\n   \
    \     while (j < i + n && a[j] - a[i] <= m / 2)\n            ++j;\n        U v\
    \ = ps[j] - ps[i] - U(j - i) * a[i] + U(i + n - j) * (a[i] + m) - (ps[i + n] -\
    \ ps[j]);\n        if (v < best.steps)\n            best = {v, a[i]};\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoClosestRafflePicks.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoClosestRafflePicks.hpp.html\n\
    #line 9 \"daily/algorithm/TwoClosestRafflePicks.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RaffleTwoPickPlan {\n    std::uint32_t covered, first, second;\n};\n\
    inline RaffleTwoPickPlan two_closest_raffle_picks(std::uint32_t k, std::vector<std::uint32_t>\
    \ s) {\n    if (!k || k > 1000000000)\n        throw std::invalid_argument(\"\
    raffle domain\");\n    for (auto x : s)\n        if (!x || x > k)\n          \
    \  throw std::out_of_range(\"sold pick\");\n    if (s.empty())\n        return\
    \ {k, 1, 1};\n    std::sort(s.begin(), s.end());\n    s.erase(std::unique(s.begin(),\
    \ s.end()), s.end());\n    RaffleTwoPickPlan best{0, 1, 1};\n    using P = std::pair<std::uint32_t,\
    \ std::uint32_t>;\n    P a{0, 1}, b{0, 1};\n    auto gap = [&](std::uint32_t g,\
    \ std::uint32_t p, std::uint32_t q, bool inner) {\n        if (!g)\n         \
    \   return;\n        P z{inner ? (g + 1) / 2 : g, p};\n        if (z > a) {\n\
    \            b = a;\n            a = z;\n        } else if (z > b)\n         \
    \   b = z;\n        if (g > best.covered)\n            best = {g, p, q};\n   \
    \ };\n    gap(s[0] - 1, s[0] > 1 ? s[0] - 1 : 1, 1, false);\n    for (std::size_t\
    \ i = 1; i < s.size(); ++i)\n        gap(s[i] - s[i - 1] - 1, s[i - 1] + 1, s[i]\
    \ - 1, true);\n    gap(k - s.back(), s.back() < k ? s.back() + 1 : k, k, false);\n\
    \    if (a.first + b.first > best.covered)\n        best = {a.first + b.first,\
    \ a.second, b.second};\n    return best;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/WarehouseStallSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WarehouseStallSelection.hpp.html\n\
    #line 7 \"daily/algorithm/WarehouseStallSelection.hpp\"\n#include <numeric>\n\
    #line 12 \"daily/algorithm/WarehouseStallSelection.hpp\"\n#include <tuple>\n#line\
    \ 15 \"daily/algorithm/WarehouseStallSelection.hpp\"\n\nnamespace eez::daily {\n\
    struct WarehouseStallPlan {\n    std::int64_t total_cost;\n    std::size_t warehouse;\n\
    };\ninline std::optional<WarehouseStallPlan>\nwarehouse_stall_selection(std::span<const\
    \ std::pair<std::int32_t, std::uint32_t>> sites, std::size_t k) {\n    if (sites.size()\
    \ > 1000000)\n        throw std::length_error(\"site count\");\n    std::size_t\
    \ n = sites.size();\n    if (k >= n)\n        return std::nullopt;\n    using\
    \ L = std::int64_t;\n    std::vector<std::size_t> p(n);\n    std::iota(p.begin(),\
    \ p.end(), std::size_t(0));\n    std::sort(p.begin(), p.end(),\n             \
    \ [&](auto i, auto j) { return std::tie(sites[i].first, i) < std::tie(sites[j].first,\
    \ j); });\n    std::vector<L> left(n), right(n);\n    auto side = [&](bool rev,\
    \ std::size_t need, auto &out) {\n        std::priority_queue<L> h;\n        L\
    \ sum = 0;\n        for (std::size_t z = 0; z < n; ++z) {\n            auto i\
    \ = rev ? n - 1 - z : z;\n            auto [x, c] = sites[p[i]];\n           \
    \ L pos = rev ? L(x) : -L(x);\n            out[i] = sum - pos * static_cast<L>(need);\n\
    \            auto v = L(c) + pos;\n            h.push(v);\n            sum +=\
    \ v;\n            if (h.size() > need) {\n                sum -= h.top();\n  \
    \              h.pop();\n            }\n        }\n    };\n    std::size_t a =\
    \ k / 2, b = k - a;\n    side(false, a, left);\n    side(true, b, right);\n  \
    \  WarehouseStallPlan best{std::numeric_limits<L>::max(), 0};\n    for (std::size_t\
    \ i = a; i < n - b; ++i) {\n        L val = left[i] + right[i] + sites[p[i]].second;\n\
    \        if (val < best.total_cost)\n            best = {val, p[i]};\n    }\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RecurringToyPlaytime.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/RecurringToyPlaytime.hpp.html\n\
    #line 10 \"daily/algorithm/RecurringToyPlaytime.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RecurringToyPlan {\n    std::size_t removed;\n    std::optional<std::uint64_t>\
    \ duration;\n};\ninline RecurringToyPlan\nrecurring_toy_playtime(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> toys) {\n    using U = std::uint64_t;\n\
    \    if (toys.empty() || toys.size() > 1000000)\n        throw std::invalid_argument(\"\
    nonempty bounded toy list\");\n    U sum = 0;\n    for (auto x : toys) {\n   \
    \     if (!x.first)\n            throw std::invalid_argument(\"positive play time\"\
    );\n        sum += x.first;\n    }\n    U repeat = 0;\n    std::size_t removed\
    \ = 0;\n    RecurringToyPlan best{0, sum};\n    std::priority_queue<std::pair<U,\
    \ std::uint32_t>> h;\n    for (auto [e, r] : toys) {\n        h.emplace(U(e) +\
    \ r, e);\n        repeat += e;\n        while (!h.empty() && h.top().first > sum)\
    \ {\n            U t = h.top().second;\n            h.pop();\n            sum\
    \ -= t;\n            repeat -= t;\n            ++removed;\n        }\n       \
    \ U total = sum + repeat;\n        if (total > *best.duration)\n            best\
    \ = {removed, total};\n    }\n    if (!h.empty())\n        return {removed, std::nullopt};\n\
    \    return best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/UnderstudyRolePairing.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnderstudyRolePairing.hpp.html\n\
    #line 11 \"daily/algorithm/UnderstudyRolePairing.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct UnderstudyPairing {\n    long double probability = 1, log_probability\
    \ = 0;\n    std::vector<std::pair<std::size_t, std::size_t>> pairs;\n};\ninline\
    \ UnderstudyPairing understudy_role_pairing(std::span<const long double> p) {\n\
    \    if (p.size() % 2)\n        throw std::invalid_argument(\"even performer count\"\
    );\n    for (auto x : p)\n        if (!(x >= 0 && x <= 1))\n            throw\
    \ std::invalid_argument(\"absence in [0,1]\");\n    std::vector<std::size_t> ix(p.size());\n\
    \    std::iota(ix.begin(), ix.end(), std::size_t(0));\n    std::sort(ix.begin(),\
    \ ix.end(), [&](auto i, auto j) { return p[i] < p[j]; });\n    UnderstudyPairing\
    \ z;\n    for (std::size_t i = 0; i < p.size() / 2; ++i) {\n        auto a = ix[i],\
    \ b = ix[p.size() - 1 - i];\n        z.pairs.emplace_back(a, b);\n        z.log_probability\
    \ += std::log1p(-p[a] * p[b]);\n    }\n    z.probability = std::exp(z.log_probability);\n\
    \    return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BestEventSeasonRankings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestEventSeasonRankings.hpp.html\n\
    #line 7 \"daily/algorithm/BestEventSeasonRankings.hpp\"\n#include <map>\n#include\
    \ <set>\n#line 11 \"daily/algorithm/BestEventSeasonRankings.hpp\"\n#include <string>\n\
    #line 13 \"daily/algorithm/BestEventSeasonRankings.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SeasonRankingEvent {\n    std::uint32_t weight;\n    std::vector<std::string>\
    \ finishers;\n};\nstruct SeasonRankedAthlete {\n    std::string name;\n    std::uint64_t\
    \ score;\n    std::size_t rank;\n};\ninline std::vector<SeasonRankedAthlete> best_event_season_rankings(std::span<const\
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
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/StrictBallotLeadFraction.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBallotLeadFraction.hpp.html\n\
    #line 6 \"daily/algorithm/StrictBallotLeadFraction.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint64_t> strict_ballot_lead_fraction(std::uint32_t\
    \ a, std::uint32_t b) {\n    if (!a && !b)\n        return {1, 1};\n    if (a\
    \ <= b)\n        return {0, 1};\n    std::uint64_t n = a - b, d = std::uint64_t(a)\
    \ + b, g = std::gcd(n, d);\n    return {n / g, d / g};\n}\n} // namespace eez::daily\n\
    #line 11 \"tests/multiset_expansion_18.cpp\"\n#include <bit>\n#include <cassert>\n\
    #include <iostream>\n#include <random>\nusing namespace std;\nusing namespace\
    \ eez::daily;\nusing U = uint64_t;\nint main() {\n    size_t calls = 0;\n    auto\
    \ ck = [&](bool p) {\n        assert(p);\n        ++calls;\n    };\n    mt19937\
    \ g(692813);\n    for (unsigned l = 0; l < 140; ++l) {\n        for (unsigned\
    \ r = 0; r < 140; ++r) {\n            unsigned a = l, b = r, i = 1;\n        \
    \    while (max(a, b) >= i) {\n                (a >= b ? a : b) -= i;\n      \
    \          ++i;\n            }\n            auto z = increasing_two_pile_orders(l,\
    \ r);\n            ck(z.left == a && z.right == b && z.orders == i - 1);\n   \
    \     }\n    }\n    for (auto p : vector<pair<U, U>>{{1000000000000000000ULL,\
    \ 1000000000000000000ULL},\n                                     {0, 1000000000000000000ULL},\n\
    \                                     {1, 1},\n                              \
    \       {201, 201}}) {\n        auto z = increasing_two_pile_orders(p.first, p.second);\n\
    \        ck(z.orders * (z.orders + 1) / 2 + z.left + z.right == p.first + p.second\
    \ &&\n           max(z.left, z.right) <= z.orders);\n    }\n    for (int it =\
    \ 0; it < 420; ++it) {\n        unsigned n = g() % 9;\n        vector<pair<uint32_t,\
    \ uint32_t>> a(n);\n        unsigned base = 0;\n        for (auto &[x, y] : a)\
    \ {\n            x = 1 + g() % 10;\n            y = 1 + g() % 10;\n          \
    \  base += 2 * (x + y);\n        }\n        long double cap = base + int(g() %\
    \ 110) - 4.L;\n        optional<long double> best;\n        for (unsigned m =\
    \ 0; m < (1u << n); ++m) {\n            long double lo = base, hi = base;\n  \
    \          for (unsigned j = 0; j < n; ++j)\n                if (m >> j & 1) {\n\
    \                    auto [x, y] = a[j];\n                    lo += 2 * min(x,\
    \ y);\n                    hi += 2 * sqrt(static_cast<long double>(x * x + y *\
    \ y));\n                }\n            if (lo <= cap)\n                best =\
    \ max(best.value_or(0), min(hi, cap));\n        }\n        if (cap < 0) {\n  \
    \          cap = 0;\n            best = 0;\n        }\n        auto z = bisected_rectangle_perimeters(a,\
    \ cap);\n        ck(bool(z) == bool(best) && (!z || abs(*z - *best) < 1e-12L));\n\
    \    }\n    for (int it = 0; it < 570; ++it) {\n        unsigned n = g() % 5,\
    \ d = 1 + g() % 6, slots = g() % 3;\n        vector<SeasonalSeedStock> a(n);\n\
    \        vector<pair<unsigned, unsigned>> single;\n        for (auto &s : a) {\n\
    \            s = {static_cast<unsigned>(g() % 3), static_cast<unsigned>(g() %\
    \ (d + 3)),\n                 static_cast<unsigned>(g() % 9)};\n            for\
    \ (unsigned j = 0; j < s.quantity; ++j)\n                single.emplace_back(d\
    \ - min(d, s.growth), s.value);\n        }\n        U best = 0;\n        for (unsigned\
    \ m = 0; m < (1u << single.size()); ++m) {\n            vector<unsigned> ddl;\n\
    \            U value = 0;\n            for (unsigned j = 0; j < single.size();\
    \ ++j)\n                if (m >> j & 1) {\n                    ddl.push_back(single[j].first);\n\
    \                    value += single[j].second;\n                }\n         \
    \   sort(ddl.begin(), ddl.end());\n            bool ok = true;\n            for\
    \ (unsigned j = 0; j < ddl.size(); ++j)\n                ok &= (j + 1) <= slots\
    \ * ddl[j];\n            if (ok)\n                best = max(best, value);\n \
    \       }\n        auto z = bulk_deadline_seed_planting(d, slots, a);\n      \
    \  ck(z.revenue == best && z.planted.size() == n);\n        U val = 0;\n     \
    \   for (unsigned i = 0; i < n; ++i) {\n            ck(z.planted[i] <= a[i].quantity);\n\
    \            val += U(z.planted[i]) * a[i].value;\n        }\n        ck(val ==\
    \ best);\n        for (unsigned day = 0; day <= d; ++day) {\n            unsigned\
    \ need = 0;\n            for (unsigned i = 0; i < n; ++i)\n                if\
    \ (d - min(d, a[i].growth) <= day)\n                    need += z.planted[i];\n\
    \            ck(need <= slots * day);\n        }\n    }\n    for (unsigned m =\
    \ 1; m <= 17; ++m) {\n        for (unsigned it = 0; it < 150; ++it) {\n      \
    \      unsigned n = g() % 20;\n            vector<uint32_t> a(n);\n          \
    \  for (auto &x : a)\n                x = g() % m;\n            auto cost = [&](unsigned\
    \ p) {\n                U v = 0;\n                for (auto x : a) {\n       \
    \             unsigned diff = x > p ? x - p : p - x;\n                    v +=\
    \ min(diff, m - diff);\n                }\n                return v;\n       \
    \     };\n            U best = cost(0);\n            for (unsigned p = 1; p <\
    \ m; ++p)\n                best = min(best, cost(p));\n            auto z = cyclic_dial_consensus(m,\
    \ a);\n            ck(z.position < m && cost(z.position) == best && z.steps ==\
    \ best);\n        }\n    }\n    for (unsigned k = 1; k <= 9; ++k) {\n        for\
    \ (unsigned m = 0; m < (1u << k); ++m) {\n            vector<uint32_t> a;\n  \
    \          for (unsigned j = 0; j < k; ++j)\n                if (m >> j & 1)\n\
    \                    a.push_back(j + 1);\n            auto dist = [](unsigned\
    \ x, unsigned y) { return x > y ? x - y : y - x; };\n            auto wins = [&](unsigned\
    \ x, unsigned y) {\n                unsigned cnt = 0;\n                for (unsigned\
    \ j = 1; j <= k; ++j) {\n                    unsigned d = k + 1;\n           \
    \         for (auto s : a)\n                        d = min(d, dist(j, s));\n\
    \                    cnt += min(dist(x, j), dist(y, j)) < d;\n               \
    \ }\n                return cnt;\n            };\n            unsigned best =\
    \ 0;\n            for (unsigned x = 1; x <= k; ++x) {\n                for (unsigned\
    \ y = x; y <= k; ++y)\n                    best = max(best, wins(x, y));\n   \
    \         }\n            auto z = two_closest_raffle_picks(k, a);\n          \
    \  ck(z.covered == best && z.first && z.second && z.first <= k && z.second <=\
    \ k &&\n               wins(z.first, z.second) == best);\n        }\n    }\n \
    \   for (unsigned it = 0; it < 750; ++it) {\n        unsigned n = g() % 10, k\
    \ = g() % (n + 2);\n        vector<pair<int32_t, uint32_t>> a(n);\n        for\
    \ (auto &[x, y] : a) {\n            x = int(g() % 15) - 7;\n            y = g()\
    \ % 16;\n        }\n        vector<int64_t> best(n, INT64_MAX);\n        for (unsigned\
    \ f = 0; f < n; ++f) {\n            for (unsigned m = 0; m < (1u << n); ++m)\n\
    \                if (!(m >> f & 1) && unsigned(popcount(m)) == k) {\n        \
    \            int64_t v = a[f].second;\n                    for (unsigned j = 0;\
    \ j < n; ++j)\n                        if (m >> j & 1)\n                     \
    \       v += a[j].second + abs(a[f].first - a[j].first);\n                   \
    \ best[f] = min(best[f], v);\n                }\n        }\n        auto z = warehouse_stall_selection(a,\
    \ k);\n        ck(bool(z) == (k < n) &&\n           (!z || (z->warehouse < n &&\
    \ z->total_cost == *min_element(best.begin(), best.end()) &&\n               \
    \    best[z->warehouse] == z->total_cost)));\n    }\n    for (unsigned it = 0;\
    \ it < 1100; ++it) {\n        unsigned n = 1 + g() % 9;\n        vector<pair<uint32_t,\
    \ uint32_t>> a(n);\n        for (auto &[x, y] : a) {\n            x = 1 + g()\
    \ % 9;\n            y = g() % 29;\n        }\n        pair<U, int> best{0, -int(n)};\n\
    \        for (unsigned m = 1; m < (1u << n); ++m) {\n            vector<int> next(n);\n\
    \            U t = 0;\n            bool fail = false;\n            for (unsigned\
    \ pass = 0; pass < 2 && !fail; ++pass) {\n                for (unsigned j = 0;\
    \ j < n; ++j)\n                    if (m >> j & 1) {\n                       \
    \ if (t < unsigned(next[j])) {\n                            fail = true;\n   \
    \                         break;\n                        }\n                \
    \        t += a[j].first;\n                        next[j] = int(t + a[j].second);\n\
    \                    }\n            }\n            best = max(best, {fail ? t\
    \ : UINT64_MAX, popcount(m) - int(n)});\n        }\n        auto z = recurring_toy_playtime(a);\n\
    \        ck(z.duration.value_or(UINT64_MAX) == best.first && int(z.removed) ==\
    \ -best.second);\n    }\n    for (unsigned it = 0; it < 350; ++it) {\n       \
    \ unsigned n = 2 * (g() % 6);\n        vector<long double> a(n);\n        for\
    \ (auto &v : a)\n            v = (g() % 11) / 10.L;\n        auto search = [&](auto\
    \ &&self, unsigned m) -> long double {\n            if (!m)\n                return\
    \ 1;\n            unsigned i = countr_zero(m);\n            m ^= 1u << i;\n  \
    \          long double best = 0;\n            for (unsigned j = i + 1; j < n;\
    \ ++j)\n                if (m >> j & 1)\n                    best = max(best,\
    \ (1 - a[i] * a[j]) * self(self, m ^ (1u << j)));\n            return best;\n\
    \        };\n        auto z = understudy_role_pairing(a);\n        unsigned seen\
    \ = 0;\n        long double w = 1;\n        for (auto [i, j] : z.pairs) {\n  \
    \          ck(i < n && j < n && i != j && !(seen >> i & 1) && !(seen >> j & 1));\n\
    \            seen |= (1u << i) | (1u << j);\n            w *= 1 - a[i] * a[j];\n\
    \        }\n        ck(seen + 1 == (1u << n) && abs(z.probability - w) < 1e-14L\
    \ &&\n           abs(w - search(search, seen)) < 1e-14L);\n    }\n    for (unsigned\
    \ it = 0; it < 310; ++it) {\n        unsigned A = 1 + g() % 6, places = 1 + g()\
    \ % A, events = g() % 7, m = g() % 7;\n        vector<uint32_t> p(places);\n \
    \       for (auto &x : p)\n            x = g() % 10;\n        vector<SeasonRankingEvent>\
    \ e(events);\n        map<string, vector<U>> vals;\n        for (auto &q : e)\
    \ {\n            q.weight = g() % 8;\n            vector<unsigned> perm(A);\n\
    \            iota(perm.begin(), perm.end(), 0u);\n            shuffle(perm.begin(),\
    \ perm.end(), g);\n            for (unsigned j = 0; j < places; ++j) {\n     \
    \           auto name = string(1, char('A' + perm[j]));\n                q.finishers.push_back(name);\n\
    \                vals[name].push_back(q.weight * p[j]);\n            }\n     \
    \   }\n        map<string, U> score;\n        for (auto const &[s, v] : vals)\
    \ {\n            U hi = 0;\n            for (unsigned mask = 0; mask < (1u <<\
    \ v.size()); ++mask)\n                if (unsigned(popcount(mask)) <= m) {\n \
    \                   U w = 0;\n                    for (unsigned j = 0; j < v.size();\
    \ ++j)\n                        if (mask >> j & 1)\n                         \
    \   w += v[j];\n                    hi = max(hi, w);\n                }\n    \
    \        score[s] = hi;\n        }\n        auto out = best_event_season_rankings(p,\
    \ e, m);\n        ck(out.size() == vals.size());\n        for (size_t i = 0; i\
    \ < out.size(); ++i) {\n            auto const &row = out[i];\n            size_t\
    \ higher = 0;\n            for (auto const &[s, v] : score) {\n              \
    \  (void)s;\n                higher += v > row.score;\n            }\n       \
    \     ck(score.at(row.name) == row.score && row.rank == higher + 1 &&\n      \
    \         (!i || out[i - 1].score > row.score ||\n                (out[i - 1].score\
    \ == row.score && out[i - 1].name < row.name)));\n        }\n    }\n    for (unsigned\
    \ n = 0; n <= 15; ++n) {\n        vector<unsigned> good(n + 1), all(n + 1);\n\
    \        for (unsigned m = 0; m < (1u << n); ++m) {\n            int lead = 0;\n\
    \            bool ok = true;\n            for (unsigned j = 0; j < n; ++j) {\n\
    \                lead += (m >> j & 1) ? 1 : -1;\n                ok &= lead >\
    \ 0;\n            }\n            ++all[popcount(m)];\n            good[popcount(m)]\
    \ += ok;\n        }\n        for (unsigned a = 0; a <= n; ++a) {\n           \
    \ auto [p, q] = strict_ballot_lead_fraction(a, n - a);\n            ck(gcd(p,\
    \ q) == 1 && p * all[a] == q * good[a]);\n        }\n    }\n    cout << calls\
    \ << \" independent and boundary checks passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/IncreasingTwoPileOrders.hpp\"\n#include \"daily/algorithm/BisectedRectanglePerimeters.hpp\"\
    \n#include \"daily/algorithm/BulkDeadlineSeedPlanting.hpp\"\n#include \"daily/algorithm/CyclicDialConsensus.hpp\"\
    \n#include \"daily/algorithm/TwoClosestRafflePicks.hpp\"\n#include \"daily/algorithm/WarehouseStallSelection.hpp\"\
    \n#include \"daily/algorithm/RecurringToyPlaytime.hpp\"\n#include \"daily/algorithm/UnderstudyRolePairing.hpp\"\
    \n#include \"daily/algorithm/BestEventSeasonRankings.hpp\"\n#include \"daily/algorithm/StrictBallotLeadFraction.hpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#include <random>\n\
    using namespace std;\nusing namespace eez::daily;\nusing U = uint64_t;\nint main()\
    \ {\n    size_t calls = 0;\n    auto ck = [&](bool p) {\n        assert(p);\n\
    \        ++calls;\n    };\n    mt19937 g(692813);\n    for (unsigned l = 0; l\
    \ < 140; ++l) {\n        for (unsigned r = 0; r < 140; ++r) {\n            unsigned\
    \ a = l, b = r, i = 1;\n            while (max(a, b) >= i) {\n               \
    \ (a >= b ? a : b) -= i;\n                ++i;\n            }\n            auto\
    \ z = increasing_two_pile_orders(l, r);\n            ck(z.left == a && z.right\
    \ == b && z.orders == i - 1);\n        }\n    }\n    for (auto p : vector<pair<U,\
    \ U>>{{1000000000000000000ULL, 1000000000000000000ULL},\n                    \
    \                 {0, 1000000000000000000ULL},\n                             \
    \        {1, 1},\n                                     {201, 201}}) {\n      \
    \  auto z = increasing_two_pile_orders(p.first, p.second);\n        ck(z.orders\
    \ * (z.orders + 1) / 2 + z.left + z.right == p.first + p.second &&\n         \
    \  max(z.left, z.right) <= z.orders);\n    }\n    for (int it = 0; it < 420; ++it)\
    \ {\n        unsigned n = g() % 9;\n        vector<pair<uint32_t, uint32_t>> a(n);\n\
    \        unsigned base = 0;\n        for (auto &[x, y] : a) {\n            x =\
    \ 1 + g() % 10;\n            y = 1 + g() % 10;\n            base += 2 * (x + y);\n\
    \        }\n        long double cap = base + int(g() % 110) - 4.L;\n        optional<long\
    \ double> best;\n        for (unsigned m = 0; m < (1u << n); ++m) {\n        \
    \    long double lo = base, hi = base;\n            for (unsigned j = 0; j < n;\
    \ ++j)\n                if (m >> j & 1) {\n                    auto [x, y] = a[j];\n\
    \                    lo += 2 * min(x, y);\n                    hi += 2 * sqrt(static_cast<long\
    \ double>(x * x + y * y));\n                }\n            if (lo <= cap)\n  \
    \              best = max(best.value_or(0), min(hi, cap));\n        }\n      \
    \  if (cap < 0) {\n            cap = 0;\n            best = 0;\n        }\n  \
    \      auto z = bisected_rectangle_perimeters(a, cap);\n        ck(bool(z) ==\
    \ bool(best) && (!z || abs(*z - *best) < 1e-12L));\n    }\n    for (int it = 0;\
    \ it < 570; ++it) {\n        unsigned n = g() % 5, d = 1 + g() % 6, slots = g()\
    \ % 3;\n        vector<SeasonalSeedStock> a(n);\n        vector<pair<unsigned,\
    \ unsigned>> single;\n        for (auto &s : a) {\n            s = {static_cast<unsigned>(g()\
    \ % 3), static_cast<unsigned>(g() % (d + 3)),\n                 static_cast<unsigned>(g()\
    \ % 9)};\n            for (unsigned j = 0; j < s.quantity; ++j)\n            \
    \    single.emplace_back(d - min(d, s.growth), s.value);\n        }\n        U\
    \ best = 0;\n        for (unsigned m = 0; m < (1u << single.size()); ++m) {\n\
    \            vector<unsigned> ddl;\n            U value = 0;\n            for\
    \ (unsigned j = 0; j < single.size(); ++j)\n                if (m >> j & 1) {\n\
    \                    ddl.push_back(single[j].first);\n                    value\
    \ += single[j].second;\n                }\n            sort(ddl.begin(), ddl.end());\n\
    \            bool ok = true;\n            for (unsigned j = 0; j < ddl.size();\
    \ ++j)\n                ok &= (j + 1) <= slots * ddl[j];\n            if (ok)\n\
    \                best = max(best, value);\n        }\n        auto z = bulk_deadline_seed_planting(d,\
    \ slots, a);\n        ck(z.revenue == best && z.planted.size() == n);\n      \
    \  U val = 0;\n        for (unsigned i = 0; i < n; ++i) {\n            ck(z.planted[i]\
    \ <= a[i].quantity);\n            val += U(z.planted[i]) * a[i].value;\n     \
    \   }\n        ck(val == best);\n        for (unsigned day = 0; day <= d; ++day)\
    \ {\n            unsigned need = 0;\n            for (unsigned i = 0; i < n; ++i)\n\
    \                if (d - min(d, a[i].growth) <= day)\n                    need\
    \ += z.planted[i];\n            ck(need <= slots * day);\n        }\n    }\n \
    \   for (unsigned m = 1; m <= 17; ++m) {\n        for (unsigned it = 0; it < 150;\
    \ ++it) {\n            unsigned n = g() % 20;\n            vector<uint32_t> a(n);\n\
    \            for (auto &x : a)\n                x = g() % m;\n            auto\
    \ cost = [&](unsigned p) {\n                U v = 0;\n                for (auto\
    \ x : a) {\n                    unsigned diff = x > p ? x - p : p - x;\n     \
    \               v += min(diff, m - diff);\n                }\n               \
    \ return v;\n            };\n            U best = cost(0);\n            for (unsigned\
    \ p = 1; p < m; ++p)\n                best = min(best, cost(p));\n           \
    \ auto z = cyclic_dial_consensus(m, a);\n            ck(z.position < m && cost(z.position)\
    \ == best && z.steps == best);\n        }\n    }\n    for (unsigned k = 1; k <=\
    \ 9; ++k) {\n        for (unsigned m = 0; m < (1u << k); ++m) {\n            vector<uint32_t>\
    \ a;\n            for (unsigned j = 0; j < k; ++j)\n                if (m >> j\
    \ & 1)\n                    a.push_back(j + 1);\n            auto dist = [](unsigned\
    \ x, unsigned y) { return x > y ? x - y : y - x; };\n            auto wins = [&](unsigned\
    \ x, unsigned y) {\n                unsigned cnt = 0;\n                for (unsigned\
    \ j = 1; j <= k; ++j) {\n                    unsigned d = k + 1;\n           \
    \         for (auto s : a)\n                        d = min(d, dist(j, s));\n\
    \                    cnt += min(dist(x, j), dist(y, j)) < d;\n               \
    \ }\n                return cnt;\n            };\n            unsigned best =\
    \ 0;\n            for (unsigned x = 1; x <= k; ++x) {\n                for (unsigned\
    \ y = x; y <= k; ++y)\n                    best = max(best, wins(x, y));\n   \
    \         }\n            auto z = two_closest_raffle_picks(k, a);\n          \
    \  ck(z.covered == best && z.first && z.second && z.first <= k && z.second <=\
    \ k &&\n               wins(z.first, z.second) == best);\n        }\n    }\n \
    \   for (unsigned it = 0; it < 750; ++it) {\n        unsigned n = g() % 10, k\
    \ = g() % (n + 2);\n        vector<pair<int32_t, uint32_t>> a(n);\n        for\
    \ (auto &[x, y] : a) {\n            x = int(g() % 15) - 7;\n            y = g()\
    \ % 16;\n        }\n        vector<int64_t> best(n, INT64_MAX);\n        for (unsigned\
    \ f = 0; f < n; ++f) {\n            for (unsigned m = 0; m < (1u << n); ++m)\n\
    \                if (!(m >> f & 1) && unsigned(popcount(m)) == k) {\n        \
    \            int64_t v = a[f].second;\n                    for (unsigned j = 0;\
    \ j < n; ++j)\n                        if (m >> j & 1)\n                     \
    \       v += a[j].second + abs(a[f].first - a[j].first);\n                   \
    \ best[f] = min(best[f], v);\n                }\n        }\n        auto z = warehouse_stall_selection(a,\
    \ k);\n        ck(bool(z) == (k < n) &&\n           (!z || (z->warehouse < n &&\
    \ z->total_cost == *min_element(best.begin(), best.end()) &&\n               \
    \    best[z->warehouse] == z->total_cost)));\n    }\n    for (unsigned it = 0;\
    \ it < 1100; ++it) {\n        unsigned n = 1 + g() % 9;\n        vector<pair<uint32_t,\
    \ uint32_t>> a(n);\n        for (auto &[x, y] : a) {\n            x = 1 + g()\
    \ % 9;\n            y = g() % 29;\n        }\n        pair<U, int> best{0, -int(n)};\n\
    \        for (unsigned m = 1; m < (1u << n); ++m) {\n            vector<int> next(n);\n\
    \            U t = 0;\n            bool fail = false;\n            for (unsigned\
    \ pass = 0; pass < 2 && !fail; ++pass) {\n                for (unsigned j = 0;\
    \ j < n; ++j)\n                    if (m >> j & 1) {\n                       \
    \ if (t < unsigned(next[j])) {\n                            fail = true;\n   \
    \                         break;\n                        }\n                \
    \        t += a[j].first;\n                        next[j] = int(t + a[j].second);\n\
    \                    }\n            }\n            best = max(best, {fail ? t\
    \ : UINT64_MAX, popcount(m) - int(n)});\n        }\n        auto z = recurring_toy_playtime(a);\n\
    \        ck(z.duration.value_or(UINT64_MAX) == best.first && int(z.removed) ==\
    \ -best.second);\n    }\n    for (unsigned it = 0; it < 350; ++it) {\n       \
    \ unsigned n = 2 * (g() % 6);\n        vector<long double> a(n);\n        for\
    \ (auto &v : a)\n            v = (g() % 11) / 10.L;\n        auto search = [&](auto\
    \ &&self, unsigned m) -> long double {\n            if (!m)\n                return\
    \ 1;\n            unsigned i = countr_zero(m);\n            m ^= 1u << i;\n  \
    \          long double best = 0;\n            for (unsigned j = i + 1; j < n;\
    \ ++j)\n                if (m >> j & 1)\n                    best = max(best,\
    \ (1 - a[i] * a[j]) * self(self, m ^ (1u << j)));\n            return best;\n\
    \        };\n        auto z = understudy_role_pairing(a);\n        unsigned seen\
    \ = 0;\n        long double w = 1;\n        for (auto [i, j] : z.pairs) {\n  \
    \          ck(i < n && j < n && i != j && !(seen >> i & 1) && !(seen >> j & 1));\n\
    \            seen |= (1u << i) | (1u << j);\n            w *= 1 - a[i] * a[j];\n\
    \        }\n        ck(seen + 1 == (1u << n) && abs(z.probability - w) < 1e-14L\
    \ &&\n           abs(w - search(search, seen)) < 1e-14L);\n    }\n    for (unsigned\
    \ it = 0; it < 310; ++it) {\n        unsigned A = 1 + g() % 6, places = 1 + g()\
    \ % A, events = g() % 7, m = g() % 7;\n        vector<uint32_t> p(places);\n \
    \       for (auto &x : p)\n            x = g() % 10;\n        vector<SeasonRankingEvent>\
    \ e(events);\n        map<string, vector<U>> vals;\n        for (auto &q : e)\
    \ {\n            q.weight = g() % 8;\n            vector<unsigned> perm(A);\n\
    \            iota(perm.begin(), perm.end(), 0u);\n            shuffle(perm.begin(),\
    \ perm.end(), g);\n            for (unsigned j = 0; j < places; ++j) {\n     \
    \           auto name = string(1, char('A' + perm[j]));\n                q.finishers.push_back(name);\n\
    \                vals[name].push_back(q.weight * p[j]);\n            }\n     \
    \   }\n        map<string, U> score;\n        for (auto const &[s, v] : vals)\
    \ {\n            U hi = 0;\n            for (unsigned mask = 0; mask < (1u <<\
    \ v.size()); ++mask)\n                if (unsigned(popcount(mask)) <= m) {\n \
    \                   U w = 0;\n                    for (unsigned j = 0; j < v.size();\
    \ ++j)\n                        if (mask >> j & 1)\n                         \
    \   w += v[j];\n                    hi = max(hi, w);\n                }\n    \
    \        score[s] = hi;\n        }\n        auto out = best_event_season_rankings(p,\
    \ e, m);\n        ck(out.size() == vals.size());\n        for (size_t i = 0; i\
    \ < out.size(); ++i) {\n            auto const &row = out[i];\n            size_t\
    \ higher = 0;\n            for (auto const &[s, v] : score) {\n              \
    \  (void)s;\n                higher += v > row.score;\n            }\n       \
    \     ck(score.at(row.name) == row.score && row.rank == higher + 1 &&\n      \
    \         (!i || out[i - 1].score > row.score ||\n                (out[i - 1].score\
    \ == row.score && out[i - 1].name < row.name)));\n        }\n    }\n    for (unsigned\
    \ n = 0; n <= 15; ++n) {\n        vector<unsigned> good(n + 1), all(n + 1);\n\
    \        for (unsigned m = 0; m < (1u << n); ++m) {\n            int lead = 0;\n\
    \            bool ok = true;\n            for (unsigned j = 0; j < n; ++j) {\n\
    \                lead += (m >> j & 1) ? 1 : -1;\n                ok &= lead >\
    \ 0;\n            }\n            ++all[popcount(m)];\n            good[popcount(m)]\
    \ += ok;\n        }\n        for (unsigned a = 0; a <= n; ++a) {\n           \
    \ auto [p, q] = strict_ballot_lead_fraction(a, n - a);\n            ck(gcd(p,\
    \ q) == 1 && p * all[a] == q * good[a]);\n        }\n    }\n    cout << calls\
    \ << \" independent and boundary checks passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/IncreasingTwoPileOrders.hpp
  - daily/algorithm/BisectedRectanglePerimeters.hpp
  - daily/algorithm/BulkDeadlineSeedPlanting.hpp
  - daily/algorithm/CyclicDialConsensus.hpp
  - daily/algorithm/TwoClosestRafflePicks.hpp
  - daily/algorithm/WarehouseStallSelection.hpp
  - daily/algorithm/RecurringToyPlaytime.hpp
  - daily/algorithm/UnderstudyRolePairing.hpp
  - daily/algorithm/BestEventSeasonRankings.hpp
  - daily/algorithm/StrictBallotLeadFraction.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_18.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_18.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_18.cpp
- /library/tests/multiset_expansion_18.cpp.html
title: tests/multiset_expansion_18.cpp
---

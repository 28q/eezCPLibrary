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
    #line 11 \"tests/multiset_expansion_18_samples.cpp\"\n#include <iostream>\n#include\
    \ <iomanip>\nusing namespace std;\nusing namespace eez::daily;\nint main(int argc,\
    \ char **argv) {\n    if (argc != 2)\n        return 1;\n    string id = argv[1];\n\
    \    cout << setprecision(18);\n    if (id == \"edgy_baking\") {\n        unsigned\
    \ n;\n        long double cap;\n        cin >> n >> cap;\n        vector<pair<uint32_t,\
    \ uint32_t>> a(n);\n        for (auto &[x, y] : a)\n            cin >> x >> y;\n\
    \        cout << *bisected_rectangle_perimeters(a, cap);\n        return 0;\n\
    \    }\n    if (id == \"understudies\") {\n        unsigned n;\n        cin >>\
    \ n;\n        vector<long double> a(2 * n);\n        for (auto &x : a)\n     \
    \       cin >> x;\n        cout << understudy_role_pairing(a).probability;\n \
    \       return 0;\n    }\n    if (id == \"closest_pick\") {\n        unsigned\
    \ n, k;\n        cin >> n >> k;\n        vector<uint32_t> a(n);\n        for (auto\
    \ &x : a)\n            cin >> x;\n        cout << static_cast<long double>(two_closest_raffle_picks(k,\
    \ a).covered) / k;\n        return 0;\n    }\n    if (id == \"vote\") {\n    \
    \    unsigned a, b;\n        cin >> a >> b;\n        auto [p, q] = strict_ballot_lead_fraction(a,\
    \ b);\n        cout << static_cast<long double>(p) / q;\n        return 0;\n \
    \   }\n    unsigned t;\n    cin >> t;\n    for (unsigned i = 1; i <= t; ++i) {\n\
    \        cout << \"Case #\" << i << \":\";\n        if (id == \"incremental_house_of_pancakes\"\
    ) {\n            uint64_t l, r;\n            cin >> l >> r;\n            auto\
    \ z = increasing_two_pile_orders(l, r);\n            cout << ' ' << z.orders <<\
    \ ' ' << z.left << ' ' << z.right;\n        } else if (id == \"story_of_seasons\"\
    ) {\n            unsigned d, n, x;\n            cin >> d >> n >> x;\n        \
    \    vector<SeasonalSeedStock> a(n);\n            for (auto &s : a)\n        \
    \        cin >> s.quantity >> s.growth >> s.value;\n            cout << ' ' <<\
    \ bulk_deadline_seed_planting(d, x, a).revenue;\n        } else if (id == \"combination_lock\"\
    ) {\n            unsigned n, m;\n            cin >> n >> m;\n            vector<uint32_t>\
    \ a(n);\n            for (auto &x : a) {\n                cin >> x;\n        \
    \        --x;\n            }\n            cout << ' ' << cyclic_dial_consensus(m,\
    \ a).steps;\n        } else if (id == \"food_stalls\") {\n            unsigned\
    \ k, n;\n            cin >> k >> n;\n            vector<pair<int32_t, uint32_t>>\
    \ s(n);\n            for (auto &v : s)\n                cin >> v.first;\n    \
    \        for (auto &v : s)\n                cin >> v.second;\n            cout\
    \ << ' ' << warehouse_stall_selection(s, k)->total_cost;\n        } else if (id\
    \ == \"toys\") {\n            unsigned n;\n            cin >> n;\n           \
    \ vector<pair<uint32_t, uint32_t>> a(n);\n            for (auto &[x, y] : a)\n\
    \                cin >> x >> y;\n            auto z = recurring_toy_playtime(a);\n\
    \            cout << ' ' << (z.duration ? to_string(*z.duration) : \"INDEFINITELY\"\
    ) << ' ' << z.removed;\n        } else if (id == \"granks\") {\n            unsigned\
    \ p, n, m;\n            cin >> p;\n            vector<uint32_t> points(p);\n \
    \           for (auto &x : points)\n                cin >> x;\n            cin\
    \ >> n;\n            vector<SeasonRankingEvent> ev(n);\n            for (auto\
    \ &e : ev) {\n                cin >> e.weight;\n                e.finishers.resize(p);\n\
    \                for (auto &x : e.finishers)\n                    cin >> x;\n\
    \            }\n            cin >> m;\n            for (auto const &row : best_event_season_rankings(points,\
    \ ev, m))\n                cout << '\\n' << row.rank << \": \" << row.name;\n\
    \        } else\n            return 1;\n        cout << '\\n';\n    }\n}\n"
  code: "#include \"daily/algorithm/IncreasingTwoPileOrders.hpp\"\n#include \"daily/algorithm/BisectedRectanglePerimeters.hpp\"\
    \n#include \"daily/algorithm/BulkDeadlineSeedPlanting.hpp\"\n#include \"daily/algorithm/CyclicDialConsensus.hpp\"\
    \n#include \"daily/algorithm/TwoClosestRafflePicks.hpp\"\n#include \"daily/algorithm/WarehouseStallSelection.hpp\"\
    \n#include \"daily/algorithm/RecurringToyPlaytime.hpp\"\n#include \"daily/algorithm/UnderstudyRolePairing.hpp\"\
    \n#include \"daily/algorithm/BestEventSeasonRankings.hpp\"\n#include \"daily/algorithm/StrictBallotLeadFraction.hpp\"\
    \n#include <iostream>\n#include <iomanip>\nusing namespace std;\nusing namespace\
    \ eez::daily;\nint main(int argc, char **argv) {\n    if (argc != 2)\n       \
    \ return 1;\n    string id = argv[1];\n    cout << setprecision(18);\n    if (id\
    \ == \"edgy_baking\") {\n        unsigned n;\n        long double cap;\n     \
    \   cin >> n >> cap;\n        vector<pair<uint32_t, uint32_t>> a(n);\n       \
    \ for (auto &[x, y] : a)\n            cin >> x >> y;\n        cout << *bisected_rectangle_perimeters(a,\
    \ cap);\n        return 0;\n    }\n    if (id == \"understudies\") {\n       \
    \ unsigned n;\n        cin >> n;\n        vector<long double> a(2 * n);\n    \
    \    for (auto &x : a)\n            cin >> x;\n        cout << understudy_role_pairing(a).probability;\n\
    \        return 0;\n    }\n    if (id == \"closest_pick\") {\n        unsigned\
    \ n, k;\n        cin >> n >> k;\n        vector<uint32_t> a(n);\n        for (auto\
    \ &x : a)\n            cin >> x;\n        cout << static_cast<long double>(two_closest_raffle_picks(k,\
    \ a).covered) / k;\n        return 0;\n    }\n    if (id == \"vote\") {\n    \
    \    unsigned a, b;\n        cin >> a >> b;\n        auto [p, q] = strict_ballot_lead_fraction(a,\
    \ b);\n        cout << static_cast<long double>(p) / q;\n        return 0;\n \
    \   }\n    unsigned t;\n    cin >> t;\n    for (unsigned i = 1; i <= t; ++i) {\n\
    \        cout << \"Case #\" << i << \":\";\n        if (id == \"incremental_house_of_pancakes\"\
    ) {\n            uint64_t l, r;\n            cin >> l >> r;\n            auto\
    \ z = increasing_two_pile_orders(l, r);\n            cout << ' ' << z.orders <<\
    \ ' ' << z.left << ' ' << z.right;\n        } else if (id == \"story_of_seasons\"\
    ) {\n            unsigned d, n, x;\n            cin >> d >> n >> x;\n        \
    \    vector<SeasonalSeedStock> a(n);\n            for (auto &s : a)\n        \
    \        cin >> s.quantity >> s.growth >> s.value;\n            cout << ' ' <<\
    \ bulk_deadline_seed_planting(d, x, a).revenue;\n        } else if (id == \"combination_lock\"\
    ) {\n            unsigned n, m;\n            cin >> n >> m;\n            vector<uint32_t>\
    \ a(n);\n            for (auto &x : a) {\n                cin >> x;\n        \
    \        --x;\n            }\n            cout << ' ' << cyclic_dial_consensus(m,\
    \ a).steps;\n        } else if (id == \"food_stalls\") {\n            unsigned\
    \ k, n;\n            cin >> k >> n;\n            vector<pair<int32_t, uint32_t>>\
    \ s(n);\n            for (auto &v : s)\n                cin >> v.first;\n    \
    \        for (auto &v : s)\n                cin >> v.second;\n            cout\
    \ << ' ' << warehouse_stall_selection(s, k)->total_cost;\n        } else if (id\
    \ == \"toys\") {\n            unsigned n;\n            cin >> n;\n           \
    \ vector<pair<uint32_t, uint32_t>> a(n);\n            for (auto &[x, y] : a)\n\
    \                cin >> x >> y;\n            auto z = recurring_toy_playtime(a);\n\
    \            cout << ' ' << (z.duration ? to_string(*z.duration) : \"INDEFINITELY\"\
    ) << ' ' << z.removed;\n        } else if (id == \"granks\") {\n            unsigned\
    \ p, n, m;\n            cin >> p;\n            vector<uint32_t> points(p);\n \
    \           for (auto &x : points)\n                cin >> x;\n            cin\
    \ >> n;\n            vector<SeasonRankingEvent> ev(n);\n            for (auto\
    \ &e : ev) {\n                cin >> e.weight;\n                e.finishers.resize(p);\n\
    \                for (auto &x : e.finishers)\n                    cin >> x;\n\
    \            }\n            cin >> m;\n            for (auto const &row : best_event_season_rankings(points,\
    \ ev, m))\n                cout << '\\n' << row.rank << \": \" << row.name;\n\
    \        } else\n            return 1;\n        cout << '\\n';\n    }\n}\n"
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
  path: tests/multiset_expansion_18_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_18_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_18_samples.cpp
- /library/tests/multiset_expansion_18_samples.cpp.html
title: tests/multiset_expansion_18_samples.cpp
---

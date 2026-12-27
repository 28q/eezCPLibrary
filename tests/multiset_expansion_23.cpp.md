---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DualShiftQuorumCount.hpp
    title: "\u5404\u52E4\u52D9\u306B\u5FC5\u305A\u4E00\u4EBA\u4EE5\u4E0A\u3092\u914D\
      \u7F6E\u3057\u3001\u4E8C\u4EBA\u304C\u5225\u3005\u306E\u6E80\u8DB3\u5EA6\u57FA\
      \u6E96\u3092\u6E80\u305F\u3059\u5272\u5F53\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ForbiddenDrinkPreferences.hpp
    title: "\u7981\u6B62\u30EC\u30B7\u30D4\u3092\u907F\u3051\u3066\u5168\u54E1\u306E\
      \u4E8C\u629E\u5E0C\u671B\u3068\u306E\u4E0D\u4E00\u81F4\u7DCF\u6570\u304C\u6700\
      \u5C0F\u306E\u98F2\u6599\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/HouseStoneScore.hpp
    title: "\u5186\u306B\u89E6\u308C\u308B\u77F3\u306E\u3046\u3061\u76F8\u624B\u306E\
      \u6700\u3082\u8FD1\u3044\u77F3\u3088\u308A\u9060\u304F\u306A\u3044\u81EA\u8ECD\
      \u306E\u500B\u6570\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedLotTypeMatching.hpp
    title: "\u7A2E\u985E\u3068\u500B\u6570\u3067\u307E\u3068\u3081\u305F\u4E8C\u672C\
      \u306E\u51FA\u8377\u5217\u3092\u9806\u306B\u7A81\u304D\u5408\u308F\u305B\u3001\
      \u540C\u7A2E\u306E\u5BFE\u3092\u6700\u591A\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParallelTargetMixture.hpp
    title: "\u6D41\u91CF\u3068\u6E29\u5EA6\u304C\u7570\u306A\u308B\u8907\u6570\u306E\
      \u6C34\u6E90\u3092\u4E26\u5217\u306B\u4F7F\u3044\u3001\u6307\u5B9A\u6E29\u5EA6\
      \u30FB\u4F53\u7A4D\u3092\u6700\u77ED\u6642\u9593\u3067\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SharedXorCostBudget.hpp
    title: "\u5168\u8981\u7D20\u3068\u306E\u30D3\u30C3\u30C8\u76F8\u9055\u8CBB\u7528\
      \u306E\u548C\u304C\u4E88\u7B97\u3092\u8D85\u3048\u306A\u3044\u6700\u5927\u306E\
      \u5171\u901A\u5024\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ShynessThresholdInvitations.hpp
    title: "\u65E2\u306B\u7ACB\u3063\u305F\u4EBA\u6570\u304C\u95BE\u5024\u306B\u9054\
      \u3059\u308B\u3068\u7ACB\u3064\u89B3\u5BA2\u3092\u5168\u54E1\u7ACB\u305F\u305B\
      \u308B\u6700\u5C11\u306E\u62DB\u5F85\u4EBA\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SingleMaltedFlavorPreferences.hpp
    title: "\u5404\u5BA2\u306E\u597D\u307F\u306B\u4E00\u3064\u4EE5\u4E0A\u5FDC\u3048\
      \u306A\u304C\u3089\u9EA6\u82BD\u5165\u308A\u306B\u3059\u308B\u5473\u306E\u6570\
      \u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SwissBracketPrizeRanks.hpp
    title: "\u540C\u3058\u52DD\u6557\u5C65\u6B74\u3069\u3046\u3057\u304C\u5BFE\u6226\
      \u3059\u308B\u5927\u4F1A\u3067\u3001\u5165\u8CDE\u304C\u78BA\u5B9F\u30FB\u53EF\
      \u80FD\u306A\u6700\u5F31\u9806\u4F4D\u3092\u6C42\u3081\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/SingleMaltedFlavorPreferences.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMaltedFlavorPreferences.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct FlavorPreferences {\n    std::vector<std::size_t>\
    \ normal;\n    std::optional<std::size_t> malted;\n};\ninline std::optional<std::vector<bool>>\
    \ minimum_malted_flavors(std::size_t n,\n                                    \
    \                           std::span<const FlavorPreferences> a) {\n    std::vector<std::vector<std::size_t>>\
    \ customers(n);\n    std::vector<std::size_t> rem(a.size()), pending;\n    std::vector<bool>\
    \ malt(n);\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (a[i].malted\
    \ && *a[i].malted >= n)\n            throw std::out_of_range(\"malted flavor\"\
    );\n        for (auto x : a[i].normal) {\n            if (x >= n)\n          \
    \      throw std::out_of_range(\"normal flavor\");\n            customers[x].push_back(i);\n\
    \        }\n        rem[i] = a[i].normal.size();\n        if (!rem[i])\n     \
    \       pending.push_back(i);\n    }\n    while (!pending.empty()) {\n       \
    \ auto i = pending.back();\n        pending.pop_back();\n        if (!a[i].malted)\n\
    \            return std::nullopt;\n        auto x = *a[i].malted;\n        if\
    \ (malt[x])\n            continue;\n        malt[x] = true;\n        for (auto\
    \ j : customers[x])\n            if (!--rem[j])\n                pending.push_back(j);\n\
    \    }\n    return malt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedLotTypeMatching.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedLotTypeMatching.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/algorithm/OrderedLotTypeMatching.hpp\"\n\
    #include <cstdint>\n#line 9 \"daily/algorithm/OrderedLotTypeMatching.hpp\"\n\n\
    namespace eez::daily {\nstruct TypedShipmentLot {\n    std::uint64_t count;\n\
    \    std::int32_t type;\n};\ninline std::uint64_t ordered_lot_type_matches(std::span<const\
    \ TypedShipmentLot> a,\n                                              std::span<const\
    \ TypedShipmentLot> b) {\n    using U = std::uint64_t;\n    for (auto v : {a,\
    \ b}) {\n        if (v.size() > 120)\n            throw std::length_error(\"lot\
    \ count\");\n        for (auto p : v)\n            if (p.count > 100000000000000ULL)\n\
    \                throw std::out_of_range(\"lot quantity\");\n    }\n    std::vector<std::vector<U>>\
    \ d(a.size() + 1, std::vector<U>(b.size() + 1));\n    for (std::size_t i = 1;\
    \ i <= a.size(); ++i)\n        for (std::size_t j = 1; j <= b.size(); ++j) {\n\
    \            auto &z = d[i][j];\n            z = std::max(d[i - 1][j], d[i][j\
    \ - 1]);\n            auto t = a[i - 1].type;\n            if (t != b[j - 1].type)\n\
    \                continue;\n            U x = 0;\n            for (auto p = i;\
    \ p--;) {\n                if (a[p].type != t)\n                    continue;\n\
    \                x += a[p].count;\n                U y = 0;\n                for\
    \ (auto q = j; q--;) {\n                    if (b[q].type != t)\n            \
    \            continue;\n                    y += b[q].count;\n               \
    \     z = std::max(z, d[p][q] + std::min(x, y));\n                }\n        \
    \    }\n        }\n    return d.back().back();\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/SwissBracketPrizeRanks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwissBracketPrizeRanks.hpp.html\n\
    #line 5 \"daily/algorithm/SwissBracketPrizeRanks.hpp\"\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::pair<std::uint64_t, std::uint64_t> swiss_bracket_prize_ranks(unsigned\
    \ r, std::uint64_t prizes) {\n    using U = std::uint64_t;\n    if (r > 62)\n\
    \        throw std::out_of_range(\"rounds\");\n    U n = U{1} << r;\n    if (prizes\
    \ == 0 || prizes > n)\n        throw std::out_of_range(\"prizes\");\n    auto\
    \ worst = [&](U s) {\n        U rank = 0, m = n;\n        while (s) {\n      \
    \      m /= 2;\n            rank += m;\n            s = (s - 1) / 2;\n       \
    \ }\n        return rank;\n    };\n    auto last = [&](bool guaranteed) {\n  \
    \      U l = 0, h = n;\n        while (h - l > 1) {\n            U m = (l + h)\
    \ / 2;\n            auto rank = guaranteed ? worst(m) : n - 1 - worst(n - 1 -\
    \ m);\n            if (rank < prizes)\n                l = m;\n            else\n\
    \                h = m;\n        }\n        return l;\n    };\n    return {last(true),\
    \ last(false)};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ShynessThresholdInvitations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ShynessThresholdInvitations.hpp.html\n\
    #line 7 \"daily/algorithm/ShynessThresholdInvitations.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::size_t shyness_threshold_invitations(std::span<const std::uint64_t>\
    \ counts) {\n    std::size_t up = 0, added = 0;\n    for (std::size_t i = 0; i\
    \ < counts.size(); ++i)\n        if (counts[i]) {\n            if (up < i) {\n\
    \                added += i - up;\n                up = i;\n            }\n  \
    \          up += static_cast<std::size_t>(std::min<std::uint64_t>(counts[i], counts.size()\
    \ - up));\n        }\n    return added;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/ParallelTargetMixture.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelTargetMixture.hpp.html\n\
    #line 4 \"daily/algorithm/ParallelTargetMixture.hpp\"\n#include <array>\n#line\
    \ 11 \"daily/algorithm/ParallelTargetMixture.hpp\"\n\nnamespace eez::daily {\n\
    struct MixtureSource {\n    std::uint32_t rate, temperature;\n};\ninline std::optional<long\
    \ double> parallel_target_mixture(std::span<const MixtureSource> a,\n        \
    \                                                  std::uint64_t volume, std::uint32_t\
    \ target) {\n    using U = std::uint64_t;\n    if (a.size() > 1000 || target >\
    \ 100000000)\n        throw std::out_of_range(\"mixture limits\");\n    std::array<std::vector<std::pair<unsigned,\
    \ unsigned>>, 2> s;\n    std::array<U, 2> heat{}, flow{};\n    U neutral = 0;\n\
    \    for (auto [rate, temp] : a) {\n        if (rate > 100000000 || temp > 100000000)\n\
    \            throw std::out_of_range(\"source limits\");\n        if (target ==\
    \ temp) {\n            neutral += rate;\n            continue;\n        }\n  \
    \      auto g = temp > target ? 1 : 0;\n        unsigned d = g ? temp - target\
    \ : target - temp;\n        s[g].emplace_back(d, rate);\n        heat[g] += U(d)\
    \ * rate;\n        flow[g] += rate;\n    }\n    if (!volume)\n        return 0;\n\
    \    unsigned small = heat[0] < heat[1] ? 0 : 1, large = small ^ 1;\n    auto\
    \ need = heat[small];\n    long double rate = neutral + flow[small];\n    std::sort(s[large].begin(),\
    \ s[large].end());\n    for (auto [delta, r] : s[large]) {\n        U take = std::min(need,\
    \ U(delta) * r);\n        rate += static_cast<long double>(take) / delta;\n  \
    \      need -= take;\n        if (!need)\n            break;\n    }\n    if (rate\
    \ == 0)\n        return std::nullopt;\n    return volume / rate;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/ForbiddenDrinkPreferences.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenDrinkPreferences.hpp.html\n\
    #line 7 \"daily/algorithm/ForbiddenDrinkPreferences.hpp\"\n#include <limits>\n\
    #line 11 \"daily/algorithm/ForbiddenDrinkPreferences.hpp\"\n#include <string>\n\
    #line 13 \"daily/algorithm/ForbiddenDrinkPreferences.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct DrinkPreferencePlan {\n    std::uint64_t complaints;\n    std::string\
    \ recipe;\n};\ninline std::optional<DrinkPreferencePlan>\nforbidden_drink_preferences(std::size_t\
    \ p, std::span<const std::string> w, std::span<const std::string> f) {\n    using\
    \ U = std::uint64_t;\n    if (p > 1000 || w.size() > 1000000 || (p && f.size()\
    \ > 2000000 / p))\n        throw std::length_error(\"recipe limits\");\n    auto\
    \ check = [&](const auto &s) {\n        if (s.size() != p || s.find_first_not_of(\"\
    01\") != std::string::npos)\n            throw std::invalid_argument(\"binary\
    \ recipe width\");\n    };\n    std::vector<std::array<U, 2>> cost(p);\n    for\
    \ (auto &s : w) {\n        check(s);\n        for (std::size_t i = 0; i < p; ++i)\n\
    \            ++cost[i][s[i] == '0' ? 1 : 0];\n    }\n    std::vector<U> free(p\
    \ + 1);\n    for (std::size_t i = p; i--;)\n        free[i] = free[i + 1] + std::min(cost[i][0],\
    \ cost[i][1]);\n    constexpr U inf = std::numeric_limits<U>::max() / 4;\n   \
    \ struct N {\n        std::array<int, 2> go{-1, -1};\n        std::size_t depth\
    \ = 0;\n        U val = 0;\n        bool blocked = false;\n        unsigned choice\
    \ = 0;\n    };\n    std::vector<N> tr(1);\n    for (auto &s : f) {\n        check(s);\n\
    \        int v = 0;\n        for (char ch : s) {\n            unsigned c = ch\
    \ - '0';\n            if (tr[v].go[c] == -1) {\n                auto d = tr[v].depth\
    \ + 1;\n                tr[v].go[c] = static_cast<int>(tr.size());\n         \
    \       tr.emplace_back();\n                tr.back().depth = d;\n           \
    \ }\n            v = tr[v].go[c];\n        }\n        tr[v].blocked = true;\n\
    \    }\n    for (std::size_t i = tr.size(); i--;) {\n        auto &v = tr[i];\n\
    \        auto d = v.depth;\n        if (d == p) {\n            v.val = v.blocked\
    \ ? inf : 0;\n            continue;\n        }\n        v.val = inf;\n       \
    \ for (unsigned c = 0; c < 2; ++c) {\n            int j = v.go[c];\n         \
    \   U z = j < 0 ? free[d + 1] : tr[j].val;\n            if (z != inf && cost[d][c]\
    \ + z < v.val) {\n                v.choice = c;\n                v.val = z + cost[d][c];\n\
    \            }\n        }\n    }\n    if (tr[0].val == inf)\n        return std::nullopt;\n\
    \    DrinkPreferencePlan z{tr[0].val, {}};\n    int v = 0;\n    for (std::size_t\
    \ i = 0; i < p; ++i) {\n        unsigned c = v < 0 ? static_cast<unsigned>(cost[i][1]\
    \ < cost[i][0]) : tr[v].choice;\n        z.recipe.push_back(static_cast<char>('0'\
    \ + c));\n        if (v >= 0)\n            v = tr[v].go[c];\n    }\n    return\
    \ z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DualShiftQuorumCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DualShiftQuorumCount.hpp.html\n\
    #line 6 \"daily/algorithm/DualShiftQuorumCount.hpp\"\n#include <functional>\n\
    #line 11 \"daily/algorithm/DualShiftQuorumCount.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t dual_shift_quorum_count(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> s,\n                                             std::uint64_t\
    \ ga, std::uint64_t gb) {\n    using U = std::uint64_t;\n    using P = std::pair<U,\
    \ U>;\n    if (s.size() > 24)\n        throw std::length_error(\"shift limit\"\
    );\n    auto gen = [](auto a) {\n        std::vector<P> v{P{0, 0}};\n        for\
    \ (auto [x, y] : a) {\n            auto n = v.size();\n            v.resize(3\
    \ * n);\n            for (std::size_t i = 0; i < n; ++i) {\n                auto\
    \ [p, q] = v[i];\n                v[i] = {p + x, q};\n                v[i + n]\
    \ = {p, q + y};\n                v[i + 2 * n] = {p + x, q + y};\n            }\n\
    \        }\n        return v;\n    };\n    auto l = gen(s.first(s.size() / 2)),\
    \ r = gen(s.subspan(s.size() / 2));\n    std::sort(l.begin(), l.end());\n    std::sort(r.begin(),\
    \ r.end(), std::greater<P>{});\n    std::vector<U> b;\n    for (auto p : r)\n\
    \        b.push_back(p.second);\n    std::sort(b.begin(), b.end());\n    b.erase(std::unique(b.begin(),\
    \ b.end()), b.end());\n    std::vector<unsigned> bit(b.size() + 1);\n    U ans\
    \ = 0;\n    std::size_t j = 0;\n    for (auto [x, y] : l) {\n        U na = ga\
    \ > x ? ga - x : 0, nb = gb > y ? gb - y : 0;\n        while (j < r.size() &&\
    \ r[j].first >= na) {\n            auto t =\n                static_cast<std::size_t>(std::lower_bound(b.begin(),\
    \ b.end(), r[j].second) - b.begin()) + 1;\n            for (; t < bit.size();\
    \ t += t & -t)\n                ++bit[t];\n            ++j;\n        }\n     \
    \   auto k = static_cast<std::size_t>(std::lower_bound(b.begin(), b.end(), nb)\
    \ - b.begin());\n        std::size_t less = 0;\n        for (; k; k -= k & -k)\n\
    \            less += bit[k];\n        ans += j - less;\n    }\n    return ans;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SharedXorCostBudget.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedXorCostBudget.hpp.html\n\
    #line 7 \"daily/algorithm/SharedXorCostBudget.hpp\"\n\nnamespace eez::daily {\n\
    inline std::optional<std::uint64_t> shared_xor_cost_budget(std::span<const std::uint64_t>\
    \ a,\n                                                           std::uint64_t\
    \ budget) {\n    using U = std::uint64_t;\n    std::array<U, 64> ones{};\n   \
    \ for (auto x : a)\n        for (unsigned j = 0; j < 64; ++j)\n            ones[j]\
    \ += (x >> j) & 1U;\n    auto charge = [&](unsigned j, bool bit, U avail) -> std::optional<U>\
    \ {\n        U n = bit ? a.size() - ones[j] : ones[j], w = U{1} << j;\n      \
    \  if (n > avail / w)\n            return std::nullopt;\n        return n * w;\n\
    \    };\n    std::array<U, 65> low{};\n    for (unsigned j = 0; j < 64; ++j) {\n\
    \        auto z = charge(j, ones[j] > a.size() - ones[j], budget - low[j]);\n\
    \        if (!z)\n            return std::nullopt;\n        low[j + 1] = low[j]\
    \ + *z;\n    }\n    U res = 0;\n    for (unsigned j = 64; j--;) {\n        auto\
    \ x = charge(j, true, budget - low[j]);\n        if (x) {\n            res |=\
    \ U{1} << j;\n            budget -= *x;\n        } else\n            budget -=\
    \ *charge(j, false, budget - low[j]);\n    }\n    return res;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/HouseStoneScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HouseStoneScore.hpp.html\n\
    #line 10 \"daily/algorithm/HouseStoneScore.hpp\"\n\nnamespace eez::daily {\ninline\
    \ std::array<std::size_t, 2>\nhouse_stone_score(std::uint32_t h, std::uint32_t\
    \ s, std::span<const std::pair<std::int32_t, std::int32_t>> a,\n             \
    \     std::span<const std::pair<std::int32_t, std::int32_t>> b) {\n    using U\
    \ = std::uint64_t;\n    if (h > 1000000000 || s > 1000000000)\n        throw std::out_of_range(\"\
    radius limit\");\n    U rad = U(h + s) * (h + s);\n    auto dist = [](auto p)\
    \ {\n        auto [x, y] = p;\n        if (x < -1000000000 || x > 1000000000 ||\
    \ y < -1000000000 || y > 1000000000)\n            throw std::out_of_range(\"coordinate\
    \ limit\");\n        return U(std::int64_t(x) * x + std::int64_t(y) * y);\n  \
    \  };\n    std::array<std::size_t, 2> ret{};\n    std::array<U, 2> near{rad, rad};\n\
    \    std::array sides{a, b};\n    for (unsigned k = 0; k < 2; ++k)\n        for\
    \ (auto p : sides[k])\n            near[k] = std::min(near[k], dist(p));\n   \
    \ for (unsigned k = 0; k < 2; ++k)\n        for (auto p : sides[k])\n        \
    \    ret[k] += dist(p) <= near[k ^ 1];\n    return ret;\n}\n} // namespace eez::daily\n\
    #line 10 \"tests/multiset_expansion_23.cpp\"\n#include <cassert>\n#include <cmath>\n\
    #include <bit>\n#include <iostream>\n#include <random>\n#include <set>\nusing\
    \ namespace std;\nusing namespace eez::daily;\nusing U = uint64_t;\nint main()\
    \ {\n    mt19937 g(3229691);\n    size_t tests = 0;\n    auto ck = [&](bool b)\
    \ {\n        assert(b);\n        ++tests;\n    };\n    auto near = [](long double\
    \ a, long double b) { return abs(a - b) < 1e-10L * (1 + abs(b)); };\n    for (unsigned\
    \ it = 0; it < 700; ++it) {\n        unsigned n = g() % 8, m = g() % 13;\n   \
    \     vector<FlavorPreferences> a(m);\n        for (auto &p : a) {\n         \
    \   for (unsigned i = 0; i < n; ++i)\n                if (g() % 4 == 0)\n    \
    \                p.normal.push_back(i);\n            if (n && g() % 2)\n     \
    \           p.malted = g() % n;\n        }\n        unsigned best = n + 1, w =\
    \ 0;\n        for (unsigned b = 0; b < (1U << n); ++b) {\n            bool ok\
    \ = true;\n            for (const auto &p : a) {\n                bool hit = p.malted\
    \ && (b >> *p.malted & 1);\n                for (auto i : p.normal)\n        \
    \            hit |= !(b >> i & 1U);\n                ok &= hit;\n            }\n\
    \            if (ok && static_cast<unsigned>(popcount(b)) < best) {\n        \
    \        best = popcount(b);\n                w = b;\n            }\n        }\n\
    \        auto z = minimum_malted_flavors(n, a);\n        ck(bool(z) == (best <=\
    \ n));\n        if (z)\n            for (unsigned i = 0; i < n; ++i)\n       \
    \         ck((*z)[i] == bool(w >> i & 1U));\n    }\n    for (unsigned it = 0;\
    \ it < 1200; ++it) {\n        auto make = [&]() {\n            vector<TypedShipmentLot>\
    \ x(g() % 7);\n            for (auto &p : x) {\n                p.count = g()\
    \ % 5;\n                p.type = int(g() % 4) - 1;\n            }\n          \
    \  return x;\n        };\n        auto a = make(), b = make();\n        vector<int>\
    \ A, B;\n        for (auto [c, t] : a)\n            A.insert(A.end(), c, t);\n\
    \        for (auto [c, t] : b)\n            B.insert(B.end(), c, t);\n       \
    \ vector<unsigned> last(B.size() + 1);\n        for (int x : A) {\n          \
    \  auto v = last;\n            for (size_t j = 1; j <= B.size(); ++j)\n      \
    \          v[j] = max({last[j], v[j - 1], last[j - 1] + (x == B[j - 1])});\n \
    \           last = std::move(v);\n        }\n        ck(ordered_lot_type_matches(a,\
    \ b) == last.back());\n    }\n    for (unsigned r = 0; r <= 3; ++r) {\n      \
    \  unsigned n = 1U << r;\n        vector<unsigned> perm(n), lo(n, n), hi(n);\n\
    \        iota(perm.begin(), perm.end(), 0U);\n        do {\n            vector<vector<unsigned>>\
    \ group{perm};\n            for (unsigned t = 0; t < r; ++t) {\n             \
    \   vector<vector<unsigned>> next;\n                for (auto &v : group) {\n\
    \                    vector<unsigned> wins, loss;\n                    for (size_t\
    \ i = 0; i < v.size(); i += 2) {\n                        wins.push_back(min(v[i],\
    \ v[i + 1]));\n                        loss.push_back(max(v[i], v[i + 1]));\n\
    \                    }\n                    next.push_back(wins);\n          \
    \          next.push_back(loss);\n                }\n                group = std::move(next);\n\
    \            }\n            for (unsigned i = 0; i < n; ++i) {\n             \
    \   unsigned team = group[i][0];\n                lo[team] = min(lo[team], i);\n\
    \                hi[team] = max(hi[team], i);\n            }\n        } while\
    \ (next_permutation(perm.begin(), perm.end()));\n        for (unsigned p = 1;\
    \ p <= n; ++p) {\n            unsigned x = 0, y = 0;\n            for (unsigned\
    \ i = 0; i < n; ++i) {\n                if (hi[i] < p)\n                    x\
    \ = i;\n                if (lo[i] < p)\n                    y = i;\n         \
    \   }\n            ck(swiss_bracket_prize_ranks(r, p) == pair<U, U>{x, y});\n\
    \        }\n    }\n    for (unsigned it = 0; it < 750; ++it) {\n        unsigned\
    \ n = g() % 15;\n        vector<U> a(n);\n        for (auto &x : a)\n        \
    \    x = g() % 4;\n        unsigned h = 0;\n        for (;; ++h) {\n         \
    \   U up = h;\n            vector<bool> on(n);\n            for (unsigned t =\
    \ 0; t < n; ++t)\n                for (unsigned j = 0; j < n; ++j)\n         \
    \           if (!on[j] && up >= j) {\n                        up += a[j];\n  \
    \                      on[j] = true;\n                    }\n            bool\
    \ ok = true;\n            for (unsigned j = 0; j < n; ++j)\n                if\
    \ (a[j] && !on[j])\n                    ok = false;\n            if (ok)\n   \
    \             break;\n        }\n        ck(shyness_threshold_invitations(a) ==\
    \ h);\n    }\n    for (unsigned it = 0; it < 800; ++it) {\n        unsigned n\
    \ = g() % 7, target = g() % 10, volume = 1 + g() % 11;\n        vector<MixtureSource>\
    \ a(n);\n        for (auto &p : a) {\n            p.rate = g() % 6;\n        \
    \    p.temperature = g() % 10;\n        }\n        long double opt = 0;\n    \
    \    for (unsigned m = 0; m < (1U << n); ++m) {\n            long long q = 0,\
    \ h = 0;\n            for (unsigned j = 0; j < n; ++j)\n                if (m\
    \ >> j & 1) {\n                    q += a[j].rate;\n                    h += static_cast<long\
    \ long>(a[j].rate) * (int(a[j].temperature) - int(target));\n                }\n\
    \            if (!h)\n                opt = max(opt, static_cast<long double>(q));\n\
    \            for (unsigned j = 0; j < n; ++j)\n                if (!(m >> j &\
    \ 1) && a[j].temperature != target) {\n                    auto x =\n        \
    \                -static_cast<long double>(h) / (static_cast<long double>(a[j].temperature)\
    \ - target);\n                    if (x >= 0 && x <= a[j].rate)\n            \
    \            opt = max(opt, q + x);\n                }\n        }\n        auto\
    \ z = parallel_target_mixture(a, volume, target);\n        ck(z ? opt > 0 && near(*z,\
    \ volume / opt) : opt == 0);\n    }\n    for (unsigned it = 0; it < 850; ++it)\
    \ {\n        unsigned p = g() % 8;\n        auto word = [&](unsigned m) {\n  \
    \          string s(p, '0');\n            for (unsigned i = 0; i < p; ++i)\n \
    \               s[p - 1 - i] = char('0' + (m >> i & 1U));\n            return\
    \ s;\n        };\n        vector<string> w(g() % 9), f(g() % 13);\n        for\
    \ (auto &s : w)\n            s = word(g());\n        for (auto &s : f)\n     \
    \       s = word(g());\n        optional<pair<U, string>> opt;\n        for (unsigned\
    \ m = 0; m < (1U << p); ++m) {\n            auto s = word(m);\n            if\
    \ (find(f.begin(), f.end(), s) != f.end())\n                continue;\n      \
    \      U c = 0;\n            for (const auto &t : w)\n                for (unsigned\
    \ j = 0; j < p; ++j)\n                    c += s[j] != t[j];\n            auto\
    \ z = pair{c, s};\n            if (!opt || z < *opt)\n                opt = z;\n\
    \        }\n        auto z = forbidden_drink_preferences(p, w, f);\n        ck(z\
    \ ? opt && z->recipe == opt->second && z->complaints == opt->first : !opt);\n\
    \    }\n    for (unsigned it = 0; it < 700; ++it) {\n        unsigned n = g()\
    \ % 9, x = g() % 20, y = g() % 20;\n        vector<pair<uint32_t, uint32_t>> a(n);\n\
    \        for (auto &[u, v] : a) {\n            u = g() % 7;\n            v = g()\
    \ % 7;\n        }\n        U opt = 0;\n        auto f = [&](auto &&rec, unsigned\
    \ i, unsigned v, unsigned w) -> void {\n            if (i == n) {\n          \
    \      opt += v >= x && w >= y;\n                return;\n            }\n    \
    \        rec(rec, i + 1, v + a[i].first, w);\n            rec(rec, i + 1, v, w\
    \ + a[i].second);\n            rec(rec, i + 1, v + a[i].first, w + a[i].second);\n\
    \        };\n        f(f, 0, 0, 0);\n        ck(dual_shift_quorum_count(a, x,\
    \ y) == opt);\n    }\n    for (unsigned it = 0; it < 1500; ++it) {\n        unsigned\
    \ n = 1 + g() % 10, b = g() % 110;\n        vector<U> a(n);\n        for (auto\
    \ &x : a)\n            x = g() % 64;\n        optional<U> best;\n        for (U\
    \ k = 0; k < 256; ++k) {\n            U c = 0;\n            for (auto x : a)\n\
    \                c += x ^ k;\n            if (c <= b)\n                best =\
    \ k;\n        }\n        ck(shared_xor_cost_budget(a, b) == best);\n    }\n  \
    \  ck(shared_xor_cost_budget(vector<U>{0}, UINT64_MAX) == UINT64_MAX);\n    ck(shared_xor_cost_budget(vector<U>{UINT64_MAX,\
    \ 0}, UINT64_MAX) == UINT64_MAX);\n    ck(!shared_xor_cost_budget(vector<U>{UINT64_MAX,\
    \ 0}, UINT64_MAX - 1));\n    for (unsigned it = 0; it < 900; ++it) {\n       \
    \ unsigned h = g() % 7, s = g() % 4;\n        using P = pair<int32_t, int32_t>;\n\
    \        vector<P> a(g() % 10), b(g() % 10);\n        for (auto v : {&a, &b})\n\
    \            for (auto &[x, y] : *v) {\n                x = int(g() % 17) - 8;\n\
    \                y = int(g() % 17) - 8;\n            }\n        auto score = [&](const\
    \ auto &own, const auto &other) {\n            unsigned total = 0;\n         \
    \   for (auto [x, y] : own) {\n                auto d = x * x + y * y;\n     \
    \           if (d > int((h + s) * (h + s)))\n                    continue;\n \
    \               bool ok = true;\n                for (auto [u, v] : other)\n \
    \                   if (u * u + v * v < d)\n                        ok = false;\n\
    \                total += ok;\n            }\n            return total;\n    \
    \    };\n        ck(house_stone_score(h, s, a, b) == array<size_t, 2>{score(a,\
    \ b), score(b, a)});\n    }\n    cout << tests << \" independent checks passed\\\
    n\";\n}\n"
  code: "#include \"daily/algorithm/SingleMaltedFlavorPreferences.hpp\"\n#include\
    \ \"daily/algorithm/OrderedLotTypeMatching.hpp\"\n#include \"daily/algorithm/SwissBracketPrizeRanks.hpp\"\
    \n#include \"daily/algorithm/ShynessThresholdInvitations.hpp\"\n#include \"daily/algorithm/ParallelTargetMixture.hpp\"\
    \n#include \"daily/algorithm/ForbiddenDrinkPreferences.hpp\"\n#include \"daily/algorithm/DualShiftQuorumCount.hpp\"\
    \n#include \"daily/algorithm/SharedXorCostBudget.hpp\"\n#include \"daily/algorithm/HouseStoneScore.hpp\"\
    \n#include <cassert>\n#include <cmath>\n#include <bit>\n#include <iostream>\n\
    #include <random>\n#include <set>\nusing namespace std;\nusing namespace eez::daily;\n\
    using U = uint64_t;\nint main() {\n    mt19937 g(3229691);\n    size_t tests =\
    \ 0;\n    auto ck = [&](bool b) {\n        assert(b);\n        ++tests;\n    };\n\
    \    auto near = [](long double a, long double b) { return abs(a - b) < 1e-10L\
    \ * (1 + abs(b)); };\n    for (unsigned it = 0; it < 700; ++it) {\n        unsigned\
    \ n = g() % 8, m = g() % 13;\n        vector<FlavorPreferences> a(m);\n      \
    \  for (auto &p : a) {\n            for (unsigned i = 0; i < n; ++i)\n       \
    \         if (g() % 4 == 0)\n                    p.normal.push_back(i);\n    \
    \        if (n && g() % 2)\n                p.malted = g() % n;\n        }\n \
    \       unsigned best = n + 1, w = 0;\n        for (unsigned b = 0; b < (1U <<\
    \ n); ++b) {\n            bool ok = true;\n            for (const auto &p : a)\
    \ {\n                bool hit = p.malted && (b >> *p.malted & 1);\n          \
    \      for (auto i : p.normal)\n                    hit |= !(b >> i & 1U);\n \
    \               ok &= hit;\n            }\n            if (ok && static_cast<unsigned>(popcount(b))\
    \ < best) {\n                best = popcount(b);\n                w = b;\n   \
    \         }\n        }\n        auto z = minimum_malted_flavors(n, a);\n     \
    \   ck(bool(z) == (best <= n));\n        if (z)\n            for (unsigned i =\
    \ 0; i < n; ++i)\n                ck((*z)[i] == bool(w >> i & 1U));\n    }\n \
    \   for (unsigned it = 0; it < 1200; ++it) {\n        auto make = [&]() {\n  \
    \          vector<TypedShipmentLot> x(g() % 7);\n            for (auto &p : x)\
    \ {\n                p.count = g() % 5;\n                p.type = int(g() % 4)\
    \ - 1;\n            }\n            return x;\n        };\n        auto a = make(),\
    \ b = make();\n        vector<int> A, B;\n        for (auto [c, t] : a)\n    \
    \        A.insert(A.end(), c, t);\n        for (auto [c, t] : b)\n           \
    \ B.insert(B.end(), c, t);\n        vector<unsigned> last(B.size() + 1);\n   \
    \     for (int x : A) {\n            auto v = last;\n            for (size_t j\
    \ = 1; j <= B.size(); ++j)\n                v[j] = max({last[j], v[j - 1], last[j\
    \ - 1] + (x == B[j - 1])});\n            last = std::move(v);\n        }\n   \
    \     ck(ordered_lot_type_matches(a, b) == last.back());\n    }\n    for (unsigned\
    \ r = 0; r <= 3; ++r) {\n        unsigned n = 1U << r;\n        vector<unsigned>\
    \ perm(n), lo(n, n), hi(n);\n        iota(perm.begin(), perm.end(), 0U);\n   \
    \     do {\n            vector<vector<unsigned>> group{perm};\n            for\
    \ (unsigned t = 0; t < r; ++t) {\n                vector<vector<unsigned>> next;\n\
    \                for (auto &v : group) {\n                    vector<unsigned>\
    \ wins, loss;\n                    for (size_t i = 0; i < v.size(); i += 2) {\n\
    \                        wins.push_back(min(v[i], v[i + 1]));\n              \
    \          loss.push_back(max(v[i], v[i + 1]));\n                    }\n     \
    \               next.push_back(wins);\n                    next.push_back(loss);\n\
    \                }\n                group = std::move(next);\n            }\n\
    \            for (unsigned i = 0; i < n; ++i) {\n                unsigned team\
    \ = group[i][0];\n                lo[team] = min(lo[team], i);\n             \
    \   hi[team] = max(hi[team], i);\n            }\n        } while (next_permutation(perm.begin(),\
    \ perm.end()));\n        for (unsigned p = 1; p <= n; ++p) {\n            unsigned\
    \ x = 0, y = 0;\n            for (unsigned i = 0; i < n; ++i) {\n            \
    \    if (hi[i] < p)\n                    x = i;\n                if (lo[i] < p)\n\
    \                    y = i;\n            }\n            ck(swiss_bracket_prize_ranks(r,\
    \ p) == pair<U, U>{x, y});\n        }\n    }\n    for (unsigned it = 0; it < 750;\
    \ ++it) {\n        unsigned n = g() % 15;\n        vector<U> a(n);\n        for\
    \ (auto &x : a)\n            x = g() % 4;\n        unsigned h = 0;\n        for\
    \ (;; ++h) {\n            U up = h;\n            vector<bool> on(n);\n       \
    \     for (unsigned t = 0; t < n; ++t)\n                for (unsigned j = 0; j\
    \ < n; ++j)\n                    if (!on[j] && up >= j) {\n                  \
    \      up += a[j];\n                        on[j] = true;\n                  \
    \  }\n            bool ok = true;\n            for (unsigned j = 0; j < n; ++j)\n\
    \                if (a[j] && !on[j])\n                    ok = false;\n      \
    \      if (ok)\n                break;\n        }\n        ck(shyness_threshold_invitations(a)\
    \ == h);\n    }\n    for (unsigned it = 0; it < 800; ++it) {\n        unsigned\
    \ n = g() % 7, target = g() % 10, volume = 1 + g() % 11;\n        vector<MixtureSource>\
    \ a(n);\n        for (auto &p : a) {\n            p.rate = g() % 6;\n        \
    \    p.temperature = g() % 10;\n        }\n        long double opt = 0;\n    \
    \    for (unsigned m = 0; m < (1U << n); ++m) {\n            long long q = 0,\
    \ h = 0;\n            for (unsigned j = 0; j < n; ++j)\n                if (m\
    \ >> j & 1) {\n                    q += a[j].rate;\n                    h += static_cast<long\
    \ long>(a[j].rate) * (int(a[j].temperature) - int(target));\n                }\n\
    \            if (!h)\n                opt = max(opt, static_cast<long double>(q));\n\
    \            for (unsigned j = 0; j < n; ++j)\n                if (!(m >> j &\
    \ 1) && a[j].temperature != target) {\n                    auto x =\n        \
    \                -static_cast<long double>(h) / (static_cast<long double>(a[j].temperature)\
    \ - target);\n                    if (x >= 0 && x <= a[j].rate)\n            \
    \            opt = max(opt, q + x);\n                }\n        }\n        auto\
    \ z = parallel_target_mixture(a, volume, target);\n        ck(z ? opt > 0 && near(*z,\
    \ volume / opt) : opt == 0);\n    }\n    for (unsigned it = 0; it < 850; ++it)\
    \ {\n        unsigned p = g() % 8;\n        auto word = [&](unsigned m) {\n  \
    \          string s(p, '0');\n            for (unsigned i = 0; i < p; ++i)\n \
    \               s[p - 1 - i] = char('0' + (m >> i & 1U));\n            return\
    \ s;\n        };\n        vector<string> w(g() % 9), f(g() % 13);\n        for\
    \ (auto &s : w)\n            s = word(g());\n        for (auto &s : f)\n     \
    \       s = word(g());\n        optional<pair<U, string>> opt;\n        for (unsigned\
    \ m = 0; m < (1U << p); ++m) {\n            auto s = word(m);\n            if\
    \ (find(f.begin(), f.end(), s) != f.end())\n                continue;\n      \
    \      U c = 0;\n            for (const auto &t : w)\n                for (unsigned\
    \ j = 0; j < p; ++j)\n                    c += s[j] != t[j];\n            auto\
    \ z = pair{c, s};\n            if (!opt || z < *opt)\n                opt = z;\n\
    \        }\n        auto z = forbidden_drink_preferences(p, w, f);\n        ck(z\
    \ ? opt && z->recipe == opt->second && z->complaints == opt->first : !opt);\n\
    \    }\n    for (unsigned it = 0; it < 700; ++it) {\n        unsigned n = g()\
    \ % 9, x = g() % 20, y = g() % 20;\n        vector<pair<uint32_t, uint32_t>> a(n);\n\
    \        for (auto &[u, v] : a) {\n            u = g() % 7;\n            v = g()\
    \ % 7;\n        }\n        U opt = 0;\n        auto f = [&](auto &&rec, unsigned\
    \ i, unsigned v, unsigned w) -> void {\n            if (i == n) {\n          \
    \      opt += v >= x && w >= y;\n                return;\n            }\n    \
    \        rec(rec, i + 1, v + a[i].first, w);\n            rec(rec, i + 1, v, w\
    \ + a[i].second);\n            rec(rec, i + 1, v + a[i].first, w + a[i].second);\n\
    \        };\n        f(f, 0, 0, 0);\n        ck(dual_shift_quorum_count(a, x,\
    \ y) == opt);\n    }\n    for (unsigned it = 0; it < 1500; ++it) {\n        unsigned\
    \ n = 1 + g() % 10, b = g() % 110;\n        vector<U> a(n);\n        for (auto\
    \ &x : a)\n            x = g() % 64;\n        optional<U> best;\n        for (U\
    \ k = 0; k < 256; ++k) {\n            U c = 0;\n            for (auto x : a)\n\
    \                c += x ^ k;\n            if (c <= b)\n                best =\
    \ k;\n        }\n        ck(shared_xor_cost_budget(a, b) == best);\n    }\n  \
    \  ck(shared_xor_cost_budget(vector<U>{0}, UINT64_MAX) == UINT64_MAX);\n    ck(shared_xor_cost_budget(vector<U>{UINT64_MAX,\
    \ 0}, UINT64_MAX) == UINT64_MAX);\n    ck(!shared_xor_cost_budget(vector<U>{UINT64_MAX,\
    \ 0}, UINT64_MAX - 1));\n    for (unsigned it = 0; it < 900; ++it) {\n       \
    \ unsigned h = g() % 7, s = g() % 4;\n        using P = pair<int32_t, int32_t>;\n\
    \        vector<P> a(g() % 10), b(g() % 10);\n        for (auto v : {&a, &b})\n\
    \            for (auto &[x, y] : *v) {\n                x = int(g() % 17) - 8;\n\
    \                y = int(g() % 17) - 8;\n            }\n        auto score = [&](const\
    \ auto &own, const auto &other) {\n            unsigned total = 0;\n         \
    \   for (auto [x, y] : own) {\n                auto d = x * x + y * y;\n     \
    \           if (d > int((h + s) * (h + s)))\n                    continue;\n \
    \               bool ok = true;\n                for (auto [u, v] : other)\n \
    \                   if (u * u + v * v < d)\n                        ok = false;\n\
    \                total += ok;\n            }\n            return total;\n    \
    \    };\n        ck(house_stone_score(h, s, a, b) == array<size_t, 2>{score(a,\
    \ b), score(b, a)});\n    }\n    cout << tests << \" independent checks passed\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/SingleMaltedFlavorPreferences.hpp
  - daily/algorithm/OrderedLotTypeMatching.hpp
  - daily/algorithm/SwissBracketPrizeRanks.hpp
  - daily/algorithm/ShynessThresholdInvitations.hpp
  - daily/algorithm/ParallelTargetMixture.hpp
  - daily/algorithm/ForbiddenDrinkPreferences.hpp
  - daily/algorithm/DualShiftQuorumCount.hpp
  - daily/algorithm/SharedXorCostBudget.hpp
  - daily/algorithm/HouseStoneScore.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_23.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_23.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_23.cpp
- /library/tests/multiset_expansion_23.cpp.html
title: tests/multiset_expansion_23.cpp
---

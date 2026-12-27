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
    #line 10 \"tests/multiset_expansion_23_samples.cpp\"\n#include <iostream>\n#include\
    \ <cmath>\n#include <iomanip>\nusing namespace std;\nusing namespace eez::daily;\n\
    int main(int argc, char **argv) {\n    if (argc != 2)\n        return 1;\n   \
    \ string name = argv[1];\n    cout << setprecision(18);\n    if (name.starts_with(\"\
    kiddie_pool_\")) {\n        auto scaled = []() {\n            long double x;\n\
    \            cin >> x;\n            return static_cast<unsigned>(llround(x * 10000));\n\
    \        };\n        unsigned n;\n        cin >> n;\n        auto vol = scaled(),\
    \ target = scaled();\n        vector<MixtureSource> a(n);\n        for (auto &p\
    \ : a) {\n            p.rate = scaled();\n            p.temperature = scaled();\n\
    \        }\n        auto z = parallel_target_mixture(a, vol, target);\n      \
    \  if (z)\n            cout << *z;\n        else\n            cout << \"IMPOSSIBLE\"\
    ;\n        return 0;\n    }\n    unsigned tc;\n    cin >> tc;\n    for (unsigned\
    \ c = 1; c <= tc; ++c) {\n        cout << \"Case #\" << c << \": \";\n       \
    \ if (name == \"milkshakes\") {\n            unsigned n, m;\n            cin >>\
    \ n >> m;\n            vector<FlavorPreferences> a(m);\n            for (auto\
    \ &p : a) {\n                unsigned t;\n                cin >> t;\n        \
    \        while (t--) {\n                    unsigned id, b;\n                \
    \    cin >> id >> b;\n                    if (b)\n                        p.malted\
    \ = id - 1;\n                    else\n                        p.normal.push_back(id\
    \ - 1);\n                }\n            }\n            auto z = minimum_malted_flavors(n,\
    \ a);\n            if (!z)\n                cout << \"IMPOSSIBLE\";\n        \
    \    else\n                for (auto x : *z)\n                    cout << x <<\
    \ ' ';\n        } else if (name == \"box_factory\") {\n            unsigned n,\
    \ m;\n            cin >> n >> m;\n            vector<TypedShipmentLot> a(n), b(m);\n\
    \            for (auto &x : a)\n                cin >> x.count >> x.type;\n  \
    \          for (auto &x : b)\n                cin >> x.count >> x.type;\n    \
    \        cout << ordered_lot_type_matches(a, b);\n        } else if (name == \"\
    many_prizes\") {\n            unsigned r;\n            uint64_t p;\n         \
    \   cin >> r >> p;\n            auto [a, b] = swiss_bracket_prize_ranks(r, p);\n\
    \            cout << a << ' ' << b;\n        } else if (name == \"standing_ovation\"\
    ) {\n            unsigned n;\n            string s;\n            cin >> n >> s;\n\
    \            vector<uint64_t> v;\n            for (auto x : s)\n             \
    \   v.push_back(x - '0');\n            cout << shyness_threshold_invitations(v);\n\
    \        } else if (name == \"milk_tea\") {\n            unsigned n, m, p;\n \
    \           cin >> n >> m >> p;\n            vector<string> w(n), f(m);\n    \
    \        for (auto &x : w)\n                cin >> x;\n            for (auto &x\
    \ : f)\n                cin >> x;\n            cout << forbidden_drink_preferences(p,\
    \ w, f)->complaints;\n        } else if (name == \"shifts\") {\n            unsigned\
    \ n;\n            uint64_t h;\n            cin >> n >> h;\n            vector<pair<uint32_t,\
    \ uint32_t>> a(n);\n            for (auto &v : a)\n                cin >> v.first;\n\
    \            for (auto &v : a)\n                cin >> v.second;\n           \
    \ cout << dual_shift_quorum_count(a, h, h);\n        } else if (name == \"the_equation\"\
    ) {\n            unsigned n;\n            uint64_t m;\n            cin >> n >>\
    \ m;\n            vector<uint64_t> a(n);\n            for (auto &x : a)\n    \
    \            cin >> x;\n            auto z = shared_xor_cost_budget(a, m);\n \
    \           if (z)\n                cout << *z;\n            else\n          \
    \      cout << -1;\n        } else if (name == \"curling\") {\n            unsigned\
    \ s, h;\n            cin >> s >> h;\n            auto stones = []() {\n      \
    \          unsigned n;\n                cin >> n;\n                vector<pair<int32_t,\
    \ int32_t>> p(n);\n                for (auto &[x, y] : p)\n                  \
    \  cin >> x >> y;\n                return p;\n            };\n            auto\
    \ a = stones(), b = stones();\n            auto q = house_stone_score(h, s, a,\
    \ b);\n            cout << q[0] << ' ' << q[1];\n        } else\n            return\
    \ 2;\n        cout << '\\n';\n    }\n}\n"
  code: "#include \"daily/algorithm/SingleMaltedFlavorPreferences.hpp\"\n#include\
    \ \"daily/algorithm/OrderedLotTypeMatching.hpp\"\n#include \"daily/algorithm/SwissBracketPrizeRanks.hpp\"\
    \n#include \"daily/algorithm/ShynessThresholdInvitations.hpp\"\n#include \"daily/algorithm/ParallelTargetMixture.hpp\"\
    \n#include \"daily/algorithm/ForbiddenDrinkPreferences.hpp\"\n#include \"daily/algorithm/DualShiftQuorumCount.hpp\"\
    \n#include \"daily/algorithm/SharedXorCostBudget.hpp\"\n#include \"daily/algorithm/HouseStoneScore.hpp\"\
    \n#include <iostream>\n#include <cmath>\n#include <iomanip>\nusing namespace std;\n\
    using namespace eez::daily;\nint main(int argc, char **argv) {\n    if (argc !=\
    \ 2)\n        return 1;\n    string name = argv[1];\n    cout << setprecision(18);\n\
    \    if (name.starts_with(\"kiddie_pool_\")) {\n        auto scaled = []() {\n\
    \            long double x;\n            cin >> x;\n            return static_cast<unsigned>(llround(x\
    \ * 10000));\n        };\n        unsigned n;\n        cin >> n;\n        auto\
    \ vol = scaled(), target = scaled();\n        vector<MixtureSource> a(n);\n  \
    \      for (auto &p : a) {\n            p.rate = scaled();\n            p.temperature\
    \ = scaled();\n        }\n        auto z = parallel_target_mixture(a, vol, target);\n\
    \        if (z)\n            cout << *z;\n        else\n            cout << \"\
    IMPOSSIBLE\";\n        return 0;\n    }\n    unsigned tc;\n    cin >> tc;\n  \
    \  for (unsigned c = 1; c <= tc; ++c) {\n        cout << \"Case #\" << c << \"\
    : \";\n        if (name == \"milkshakes\") {\n            unsigned n, m;\n   \
    \         cin >> n >> m;\n            vector<FlavorPreferences> a(m);\n      \
    \      for (auto &p : a) {\n                unsigned t;\n                cin >>\
    \ t;\n                while (t--) {\n                    unsigned id, b;\n   \
    \                 cin >> id >> b;\n                    if (b)\n              \
    \          p.malted = id - 1;\n                    else\n                    \
    \    p.normal.push_back(id - 1);\n                }\n            }\n         \
    \   auto z = minimum_malted_flavors(n, a);\n            if (!z)\n            \
    \    cout << \"IMPOSSIBLE\";\n            else\n                for (auto x :\
    \ *z)\n                    cout << x << ' ';\n        } else if (name == \"box_factory\"\
    ) {\n            unsigned n, m;\n            cin >> n >> m;\n            vector<TypedShipmentLot>\
    \ a(n), b(m);\n            for (auto &x : a)\n                cin >> x.count >>\
    \ x.type;\n            for (auto &x : b)\n                cin >> x.count >> x.type;\n\
    \            cout << ordered_lot_type_matches(a, b);\n        } else if (name\
    \ == \"many_prizes\") {\n            unsigned r;\n            uint64_t p;\n  \
    \          cin >> r >> p;\n            auto [a, b] = swiss_bracket_prize_ranks(r,\
    \ p);\n            cout << a << ' ' << b;\n        } else if (name == \"standing_ovation\"\
    ) {\n            unsigned n;\n            string s;\n            cin >> n >> s;\n\
    \            vector<uint64_t> v;\n            for (auto x : s)\n             \
    \   v.push_back(x - '0');\n            cout << shyness_threshold_invitations(v);\n\
    \        } else if (name == \"milk_tea\") {\n            unsigned n, m, p;\n \
    \           cin >> n >> m >> p;\n            vector<string> w(n), f(m);\n    \
    \        for (auto &x : w)\n                cin >> x;\n            for (auto &x\
    \ : f)\n                cin >> x;\n            cout << forbidden_drink_preferences(p,\
    \ w, f)->complaints;\n        } else if (name == \"shifts\") {\n            unsigned\
    \ n;\n            uint64_t h;\n            cin >> n >> h;\n            vector<pair<uint32_t,\
    \ uint32_t>> a(n);\n            for (auto &v : a)\n                cin >> v.first;\n\
    \            for (auto &v : a)\n                cin >> v.second;\n           \
    \ cout << dual_shift_quorum_count(a, h, h);\n        } else if (name == \"the_equation\"\
    ) {\n            unsigned n;\n            uint64_t m;\n            cin >> n >>\
    \ m;\n            vector<uint64_t> a(n);\n            for (auto &x : a)\n    \
    \            cin >> x;\n            auto z = shared_xor_cost_budget(a, m);\n \
    \           if (z)\n                cout << *z;\n            else\n          \
    \      cout << -1;\n        } else if (name == \"curling\") {\n            unsigned\
    \ s, h;\n            cin >> s >> h;\n            auto stones = []() {\n      \
    \          unsigned n;\n                cin >> n;\n                vector<pair<int32_t,\
    \ int32_t>> p(n);\n                for (auto &[x, y] : p)\n                  \
    \  cin >> x >> y;\n                return p;\n            };\n            auto\
    \ a = stones(), b = stones();\n            auto q = house_stone_score(h, s, a,\
    \ b);\n            cout << q[0] << ' ' << q[1];\n        } else\n            return\
    \ 2;\n        cout << '\\n';\n    }\n}\n"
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
  path: tests/multiset_expansion_23_samples.cpp
  requiredBy: []
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_23_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_23_samples.cpp
- /library/tests/multiset_expansion_23_samples.cpp.html
title: tests/multiset_expansion_23_samples.cpp
---

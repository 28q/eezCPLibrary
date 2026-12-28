---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingMixClosestTemperature.hpp
    title: "\u4E8C\u3064\u306E\u6E29\u5EA6\u3092\u4EA4\u4E92\u306B\u4E00\u676F\u305A\
      \u3064\u6CE8\u304E\u3001\u76EE\u6A19\u5E73\u5747\u306B\u6700\u3082\u8FD1\u304F\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DoublingRosterTotalPlan.hpp
    title: "\u4EBA\u6570\u3092\u524D\u65E5\u4EE5\u4E0A\u4E8C\u500D\u4EE5\u4E0B\u306B\
      \u5897\u3084\u3057\u3001\u5EF6\u3079\u4EBA\u6570\u3092\u76EE\u6A19\u306B\u3059\
      \u308B\u6700\u77ED\u8A08\u753B\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PaidPrefixPermutationInventory.hpp
    title: "\u6709\u6599\u306E\u633F\u5165\u3068\u524A\u9664\u3067\u6B63\u6574\u6570\
      \u306E\u521D\u671F\u533A\u9593\u3092\u4E00\u500B\u305A\u3064\u305D\u308D\u3048\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/PricedDistinctRaises.hpp
    title: "\u8981\u7D20\u5225\u5358\u4FA1\u3067\u5897\u52A0\u3055\u305B\u3001\u5168\
      \u5024\u3092\u76F8\u7570\u306A\u308B\u6574\u6570\u306B\u3059\u308B\u6700\u5C0F\
      \u8CBB\u7528\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SchoolTeamSizeScoreProfile.hpp
    title: "\u5B66\u6821\u5225\u306E\u6210\u7E3E\u304B\u3089\u3001\u6307\u5B9A\u30C1\
      \u30FC\u30E0\u4EBA\u6570\u3054\u3068\u306E\u6709\u52B9\u5F97\u70B9\u3092\u4E00\
      \u62EC\u3067\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SelfFundedGroupPairing.hpp
    title: "\u5404\u73ED\u306E\u4E88\u7B97\u304C\u8CBB\u7528\u3092\u4E0A\u56DE\u308B\
      \u3088\u3046\u3001\u4F5C\u308C\u308B\u4E8C\u4EBA\u4EE5\u4E0A\u306E\u73ED\u6570\
      \u3092\u6700\u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeCoinContingencyWallet.hpp
    title: "\u5019\u88DC\u306E\u3069\u306E\u4E00\u4FA1\u683C\u3067\u3082\u3061\u3087\
      \u3046\u3069\u6255\u3048\u308B\u30011\u30FB2\u30FB3\u5186\u8CA8\u306E\u6700\u5C11\
      \u679A\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TricolorProductPairPacking.hpp
    title: "\u4E09\u888B\u306E\u7570\u8272\u8981\u7D20\u3092\u4E8C\u500B\u305A\u3064\
      \u7D44\u307F\u3001\u7A4D\u306E\u7DCF\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/PricedDistinctRaises.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedDistinctRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::vector<std::uint64_t>>\npriced_distinct_raises(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> a) {\n    using U = std::uint64_t;\n    auto n = a.size();\n\
    \    if (n > 100000)\n        throw std::length_error(\"items\");\n    std::vector<std::size_t>\
    \ o(n);\n    std::iota(o.begin(), o.end(), 0);\n    std::sort(o.begin(), o.end(),\
    \ [&](auto i, auto j) { return a[i].first < a[j].first; });\n    std::priority_queue<std::pair<unsigned,\
    \ std::size_t>> q;\n    std::vector<U> z(n);\n    U time = 0, cost = 0;\n    for\
    \ (std::size_t j = 0; j < n || !q.empty(); ++time) {\n        if (q.empty())\n\
    \            time = std::max<U>(time, a[o[j]].first);\n        while (j < n &&\
    \ a[o[j]].first <= time) {\n            q.emplace(a[o[j]].second, o[j]);\n   \
    \         ++j;\n        }\n        auto [w, i] = q.top();\n        q.pop();\n\
    \        z[i] = time;\n        U g = (time - a[i].first) * w;\n        if (g >\
    \ std::numeric_limits<U>::max() - cost)\n            throw std::overflow_error(\"\
    cost\");\n        cost += g;\n    }\n    return {cost, std::move(z)};\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/ThreeCoinContingencyWallet.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCoinContingencyWallet.hpp.html\n\
    #line 4 \"daily/algorithm/ThreeCoinContingencyWallet.hpp\"\n#include <array>\n\
    #line 8 \"daily/algorithm/ThreeCoinContingencyWallet.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::array<std::uint32_t, 3> three_coin_contingency_wallet(std::span<const\
    \ std::uint32_t> a) {\n    using U = std::uint32_t;\n    std::array<U, 3> z{};\n\
    \    std::uint64_t best = std::numeric_limits<std::uint64_t>::max();\n    for\
    \ (U x = 0; x < 3; ++x)\n        for (U y = 0; y < 3; ++y) {\n            U maxneed\
    \ = 0;\n            bool ok = true;\n            for (U p : a) {\n           \
    \     U m = std::numeric_limits<U>::max();\n                for (U i = 0; i <=\
    \ x; ++i)\n                    for (U j = 0; j <= y; ++j) {\n                \
    \        U v = i + 2 * j;\n                        if (v <= p && (p - v) % 3 ==\
    \ 0)\n                            m = std::min(m, (p - v) / 3);\n            \
    \        }\n                if (m == std::numeric_limits<U>::max()) {\n      \
    \              ok = false;\n                    break;\n                }\n  \
    \              maxneed = std::max(maxneed, m);\n            }\n            auto\
    \ count = std::uint64_t(x) + y + maxneed;\n            if (ok && count < best)\
    \ {\n                best = count;\n                z = {x, y, maxneed};\n   \
    \         }\n        }\n    return z;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/AlternatingMixClosestTemperature.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingMixClosestTemperature.hpp.html\n\
    #line 5 \"daily/algorithm/AlternatingMixClosestTemperature.hpp\"\n\nnamespace\
    \ eez::daily {\ninline unsigned alternating_mix_closest_temperature(unsigned h,\
    \ unsigned c, unsigned t) {\n    using U = std::uint64_t;\n    if (h > 1000000\
    \ || c >= h || t < c || t > h)\n        throw std::invalid_argument(\"temperatures\"\
    );\n    if (2 * t <= h + c)\n        return 2;\n    U d = 2 * t - h - c, e = h\
    \ - t, k = e / d;\n    U a = 2 * k + 1, b = a + 2;\n    return static_cast<unsigned>((e\
    \ - k * d) * b <= ((k + 1) * d - e) * a ? a : b);\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TricolorProductPairPacking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorProductPairPacking.hpp.html\n\
    #line 6 \"daily/algorithm/TricolorProductPairPacking.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/TricolorProductPairPacking.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t tricolor_product_pair_packing(std::array<std::vector<std::uint32_t>,\
    \ 3> a) {\n    using U = std::uint64_t;\n    for (auto &b : a) {\n        if (b.size()\
    \ > 200)\n            throw std::length_error(\"cubic DP\");\n        for (auto\
    \ v : b)\n            if (v > 1000000)\n                throw std::invalid_argument(\"\
    value\");\n        std::sort(b.begin(), b.end(), std::greater<>());\n    }\n \
    \   auto r = a[0].size(), g = a[1].size(), b = a[2].size();\n    std::vector<U>\
    \ d((r + 1) * (g + 1) * (b + 1));\n    auto at = [&](auto i, auto j, auto k) ->\
    \ U & { return d[(i * (g + 1) + j) * (b + 1) + k]; };\n    for (auto i = r + 1;\
    \ i--;)\n        for (auto j = g + 1; j--;)\n            for (auto k = b + 1;\
    \ k--;) {\n                auto &v = at(i, j, k);\n                if (i < r &&\
    \ j < g)\n                    v = std::max(v, U(a[0][i]) * a[1][j] + at(i + 1,\
    \ j + 1, k));\n                if (i < r && k < b)\n                    v = std::max(v,\
    \ U(a[0][i]) * a[2][k] + at(i + 1, j, k + 1));\n                if (j < g && k\
    \ < b)\n                    v = std::max(v, U(a[1][j]) * a[2][k] + at(i, j + 1,\
    \ k + 1));\n            }\n    return d[0];\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/SchoolTeamSizeScoreProfile.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SchoolTeamSizeScoreProfile.hpp.html\n\
    #line 7 \"daily/algorithm/SchoolTeamSizeScoreProfile.hpp\"\n#include <map>\n#line\
    \ 13 \"daily/algorithm/SchoolTeamSizeScoreProfile.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t>\nschool_team_size_score_profile(std::span<const\
    \ std::pair<int, std::uint32_t>> a) {\n    using U = std::uint64_t;\n    if (a.size()\
    \ > 1000000)\n        throw std::length_error(\"students\");\n    std::map<int,\
    \ std::vector<U>> g;\n    for (auto [s, v] : a)\n        g[s].push_back(v);\n\
    \    std::vector<U> z(a.size());\n    for (auto &row : g) {\n        auto &v =\
    \ row.second;\n        std::sort(v.begin(), v.end(), std::greater<>());\n    \
    \    std::partial_sum(v.begin(), v.end(), v.begin());\n        for (std::size_t\
    \ k = 1; k <= v.size(); ++k)\n            z[k - 1] += v[v.size() / k * k - 1];\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DoublingRosterTotalPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingRosterTotalPlan.hpp.html\n\
    #line 4 \"daily/algorithm/DoublingRosterTotalPlan.hpp\"\n#include <bit>\n#line\
    \ 8 \"daily/algorithm/DoublingRosterTotalPlan.hpp\"\n\nnamespace eez::daily {\n\
    inline std::vector<std::uint32_t> doubling_roster_total_plan(std::uint32_t n)\
    \ {\n    if (!n)\n        throw std::invalid_argument(\"positive total\");\n \
    \   auto d = std::bit_width(n) - 1;\n    std::uint64_t rem = n - 1, v = 1;\n \
    \   std::vector<std::uint32_t> z{1};\n    for (unsigned k = d; k > 0; --k) {\n\
    \        v = std::min(2 * v, rem / k);\n        rem -= v;\n        z.push_back(static_cast<std::uint32_t>(v));\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SelfFundedGroupPairing.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SelfFundedGroupPairing.hpp.html\n\
    #line 9 \"daily/algorithm/SelfFundedGroupPairing.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t, std::size_t>>\nself_funded_group_pairing(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> a) {\n    std::vector<std::pair<std::int64_t,\
    \ std::size_t>> v;\n    for (std::size_t i = 0; i < a.size(); ++i)\n        v.emplace_back(std::int64_t(a[i].second)\
    \ - a[i].first, i);\n    std::sort(v.begin(), v.end());\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> z;\n    std::size_t l = 0, r = v.size();\n    while (r - l >=\
    \ 2) {\n        if (v[l].first + v[r - 1].first >= 0) {\n            --r;\n  \
    \          z.emplace_back(v[l].second, v[r].second);\n        }\n        ++l;\n\
    \    }\n    return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PaidPrefixPermutationInventory.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PaidPrefixPermutationInventory.hpp.html\n\
    #line 9 \"daily/algorithm/PaidPrefixPermutationInventory.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint32_t>\npaid_prefix_permutation_inventory(std::vector<std::uint32_t>\
    \ a, std::uint32_t erase, std::uint32_t insert) {\n    using U = std::uint64_t;\n\
    \    if (a.size() > 1000000)\n        throw std::length_error(\"items\");\n  \
    \  std::sort(a.begin(), a.end());\n    if (!a.empty() && !a[0])\n        throw\
    \ std::invalid_argument(\"positive value\");\n    bool one = !a.empty() && a[0]\
    \ == 1;\n    std::pair<U, std::uint32_t> best{(a.size() - one) * U(erase) + (!one)\
    \ * U(insert), 1};\n    U k = 0;\n    for (std::size_t i = 0; i < a.size(); ++i)\n\
    \        if (!i || a[i - 1] != a[i]) {\n            ++k;\n            U deleted\
    \ = (a.size() - k) * erase, holes = a[i] - k;\n            if (deleted <= best.first\
    \ && (!holes || insert <= (best.first - deleted) / holes))\n                best\
    \ = std::min(best, std::pair<U, std::uint32_t>{deleted + holes * insert, a[i]});\n\
    \        }\n    return best;\n}\n} // namespace eez::daily\n#line 12 \"tests/multiset_expansion_38_samples.cpp\"\
    \n#include <cassert>\n#include <cmath>\n#line 16 \"tests/multiset_expansion_38_samples.cpp\"\
    \n#include <deque>\n#line 18 \"tests/multiset_expansion_38_samples.cpp\"\n#include\
    \ <iomanip>\n#include <iostream>\n#line 21 \"tests/multiset_expansion_38_samples.cpp\"\
    \n#include <list>\n#line 24 \"tests/multiset_expansion_38_samples.cpp\"\n#include\
    \ <optional>\n#line 26 \"tests/multiset_expansion_38_samples.cpp\"\n#include <random>\n\
    #include <set>\n#line 30 \"tests/multiset_expansion_38_samples.cpp\"\n#include\
    \ <string>\n#include <tuple>\n#line 34 \"tests/multiset_expansion_38_samples.cpp\"\
    \nusing namespace std;\nusing namespace eez::daily;\nusing U = uint64_t;\nusing\
    \ W = uint32_t;\nint main(int argc, char **argv) {\n    if (argc != 2)\n     \
    \   return 1;\n    string id = argv[1];\n    cout << setprecision(16);\n    if\
    \ (id == \"CF1310A\") {\n        unsigned n;\n        cin >> n;\n        vector<pair<W,\
    \ W>> a(n);\n        for (auto &v : a)\n            cin >> v.first;\n        for\
    \ (auto &v : a)\n            cin >> v.second;\n        cout << priced_distinct_raises(a).first;\n\
    \        return 0;\n    }\n    if (id == \"CF1620D\") {\n        unsigned t;\n\
    \        cin >> t;\n        while (t--) {\n            unsigned n;\n         \
    \   cin >> n;\n            vector<W> a(n);\n            for (auto &v : a)\n  \
    \              cin >> v;\n            auto [x, y, z] = three_coin_contingency_wallet(a);\n\
    \            cout << x + y + z << \" \";\n        }\n        return 0;\n    }\n\
    \    if (id == \"CF1359C\") {\n        unsigned q;\n        cin >> q;\n      \
    \  while (q--) {\n            unsigned h, c, t;\n            cin >> h >> c >>\
    \ t;\n            cout << alternating_mix_closest_temperature(h, c, t) << \" \"\
    ;\n        }\n        return 0;\n    }\n    if (id == \"CF1398D\") {\n       \
    \ array<unsigned, 3> n;\n        cin >> n[0] >> n[1] >> n[2];\n        array<vector<W>,\
    \ 3> a;\n        for (unsigned i = 0; i < 3; ++i) {\n            a[i].resize(n[i]);\n\
    \            for (auto &v : a[i])\n                cin >> v;\n        }\n    \
    \    cout << tricolor_product_pair_packing(a);\n        return 0;\n    }\n   \
    \ if (id == \"CF1519C\") {\n        unsigned t;\n        cin >> t;\n        while\
    \ (t--) {\n            unsigned n;\n            cin >> n;\n            vector<pair<int,\
    \ W>> a(n);\n            for (auto &v : a)\n                cin >> v.first;\n\
    \            for (auto &v : a)\n                cin >> v.second;\n           \
    \ for (auto x : school_team_size_score_profile(a))\n                cout << x\
    \ << \" \";\n        }\n        return 0;\n    }\n    if (id == \"CF1348D\") {\n\
    \        unsigned q;\n        cin >> q;\n        while (q--) {\n            W\
    \ n;\n            cin >> n;\n            auto v = doubling_roster_total_plan(n);\n\
    \            if (v.empty() || v[0] != 1 || accumulate(v.begin(), v.end(), U(0))\
    \ != n)\n                return 3;\n            for (unsigned i = 1; i < v.size();\
    \ ++i)\n                if (v[i] < v[i - 1] || v[i] > 2ULL * v[i - 1])\n     \
    \               return 3;\n            cout << v.size() - 1 << \" \";\n      \
    \  }\n        return 0;\n    }\n    if (id == \"CF1729D\") {\n        unsigned\
    \ t;\n        cin >> t;\n        while (t--) {\n            unsigned n;\n    \
    \        cin >> n;\n            vector<pair<W, W>> a(n);\n            for (auto\
    \ &v : a)\n                cin >> v.first;\n            for (auto &v : a)\n  \
    \              cin >> v.second;\n            cout << self_funded_group_pairing(a).size()\
    \ << \" \";\n        }\n        return 0;\n    }\n    if (id == \"CF1810C\") {\n\
    \        unsigned t;\n        cin >> t;\n        while (t--) {\n            unsigned\
    \ n, c, d;\n            cin >> n >> c >> d;\n            vector<W> a(n);\n   \
    \         for (auto &v : a)\n                cin >> v;\n            cout << paid_prefix_permutation_inventory(a,\
    \ c, d).first << \" \";\n        }\n        return 0;\n    }\n    return 2;\n\
    }\n"
  code: "#include \"daily/algorithm/PricedDistinctRaises.hpp\"\n#include \"daily/algorithm/ThreeCoinContingencyWallet.hpp\"\
    \n#include \"daily/algorithm/AlternatingMixClosestTemperature.hpp\"\n#include\
    \ \"daily/algorithm/TricolorProductPairPacking.hpp\"\n#include \"daily/algorithm/SchoolTeamSizeScoreProfile.hpp\"\
    \n#include \"daily/algorithm/DoublingRosterTotalPlan.hpp\"\n#include \"daily/algorithm/SelfFundedGroupPairing.hpp\"\
    \n#include \"daily/algorithm/PaidPrefixPermutationInventory.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <deque>\n#include <functional>\n#include\
    \ <iomanip>\n#include <iostream>\n#include <limits>\n#include <list>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include <random>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\nusing namespace std;\nusing\
    \ namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nint main(int\
    \ argc, char **argv) {\n    if (argc != 2)\n        return 1;\n    string id =\
    \ argv[1];\n    cout << setprecision(16);\n    if (id == \"CF1310A\") {\n    \
    \    unsigned n;\n        cin >> n;\n        vector<pair<W, W>> a(n);\n      \
    \  for (auto &v : a)\n            cin >> v.first;\n        for (auto &v : a)\n\
    \            cin >> v.second;\n        cout << priced_distinct_raises(a).first;\n\
    \        return 0;\n    }\n    if (id == \"CF1620D\") {\n        unsigned t;\n\
    \        cin >> t;\n        while (t--) {\n            unsigned n;\n         \
    \   cin >> n;\n            vector<W> a(n);\n            for (auto &v : a)\n  \
    \              cin >> v;\n            auto [x, y, z] = three_coin_contingency_wallet(a);\n\
    \            cout << x + y + z << \" \";\n        }\n        return 0;\n    }\n\
    \    if (id == \"CF1359C\") {\n        unsigned q;\n        cin >> q;\n      \
    \  while (q--) {\n            unsigned h, c, t;\n            cin >> h >> c >>\
    \ t;\n            cout << alternating_mix_closest_temperature(h, c, t) << \" \"\
    ;\n        }\n        return 0;\n    }\n    if (id == \"CF1398D\") {\n       \
    \ array<unsigned, 3> n;\n        cin >> n[0] >> n[1] >> n[2];\n        array<vector<W>,\
    \ 3> a;\n        for (unsigned i = 0; i < 3; ++i) {\n            a[i].resize(n[i]);\n\
    \            for (auto &v : a[i])\n                cin >> v;\n        }\n    \
    \    cout << tricolor_product_pair_packing(a);\n        return 0;\n    }\n   \
    \ if (id == \"CF1519C\") {\n        unsigned t;\n        cin >> t;\n        while\
    \ (t--) {\n            unsigned n;\n            cin >> n;\n            vector<pair<int,\
    \ W>> a(n);\n            for (auto &v : a)\n                cin >> v.first;\n\
    \            for (auto &v : a)\n                cin >> v.second;\n           \
    \ for (auto x : school_team_size_score_profile(a))\n                cout << x\
    \ << \" \";\n        }\n        return 0;\n    }\n    if (id == \"CF1348D\") {\n\
    \        unsigned q;\n        cin >> q;\n        while (q--) {\n            W\
    \ n;\n            cin >> n;\n            auto v = doubling_roster_total_plan(n);\n\
    \            if (v.empty() || v[0] != 1 || accumulate(v.begin(), v.end(), U(0))\
    \ != n)\n                return 3;\n            for (unsigned i = 1; i < v.size();\
    \ ++i)\n                if (v[i] < v[i - 1] || v[i] > 2ULL * v[i - 1])\n     \
    \               return 3;\n            cout << v.size() - 1 << \" \";\n      \
    \  }\n        return 0;\n    }\n    if (id == \"CF1729D\") {\n        unsigned\
    \ t;\n        cin >> t;\n        while (t--) {\n            unsigned n;\n    \
    \        cin >> n;\n            vector<pair<W, W>> a(n);\n            for (auto\
    \ &v : a)\n                cin >> v.first;\n            for (auto &v : a)\n  \
    \              cin >> v.second;\n            cout << self_funded_group_pairing(a).size()\
    \ << \" \";\n        }\n        return 0;\n    }\n    if (id == \"CF1810C\") {\n\
    \        unsigned t;\n        cin >> t;\n        while (t--) {\n            unsigned\
    \ n, c, d;\n            cin >> n >> c >> d;\n            vector<W> a(n);\n   \
    \         for (auto &v : a)\n                cin >> v;\n            cout << paid_prefix_permutation_inventory(a,\
    \ c, d).first << \" \";\n        }\n        return 0;\n    }\n    return 2;\n\
    }\n"
  dependsOn:
  - daily/algorithm/PricedDistinctRaises.hpp
  - daily/algorithm/ThreeCoinContingencyWallet.hpp
  - daily/algorithm/AlternatingMixClosestTemperature.hpp
  - daily/algorithm/TricolorProductPairPacking.hpp
  - daily/algorithm/SchoolTeamSizeScoreProfile.hpp
  - daily/algorithm/DoublingRosterTotalPlan.hpp
  - daily/algorithm/SelfFundedGroupPairing.hpp
  - daily/algorithm/PaidPrefixPermutationInventory.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_38_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_38_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_38_samples.cpp
- /library/tests/multiset_expansion_38_samples.cpp.html
title: tests/multiset_expansion_38_samples.cpp
---

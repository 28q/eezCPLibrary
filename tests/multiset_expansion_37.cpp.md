---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/DistinctAxisItemTriples.hpp
    title: "\u9078\u3093\u3060\u4E09\u54C1\u306E\u3046\u3061\u3001\u5C11\u306A\u304F\
      \u3068\u3082\u7247\u65B9\u306E\u5C5E\u6027\u304C\u5168\u54C1\u3067\u7570\u306A\
      \u308B\u9078\u3073\u65B9\u3092\u6570\u3048\u308B"
  - icon: ':warning:'
    path: daily/algorithm/DominatedSkillRoster.hpp
    title: "\u5168\u54E1\u306B\u6280\u80FD\u96C6\u5408\u3092\u5305\u542B\u3059\u308B\
      \u4EF2\u9593\u304C\u3044\u308B\u6700\u5927\u5F97\u70B9\u306E\u73ED\u3092\u9078\
      \u3076"
  - icon: ':warning:'
    path: daily/algorithm/LeftmostEqualMergeNormalForm.hpp
    title: "\u6700\u5C0F\u306E\u91CD\u8907\u5024\u306E\u5148\u982D\u4E8C\u500B\u3092\
      \u53F3\u4F4D\u7F6E\u306B\u5408\u4F75\u3057\u3001\u505C\u6B62\u6642\u306E\u5217\
      \u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NonnegativeRatingProjectSelection.hpp
    title: "\u524D\u63D0\u70B9\u3068\u6B63\u8CA0\u306E\u5897\u6E1B\u3092\u6301\u3064\
      \u4ED5\u4E8B\u304B\u3089\u3001\u7121\u7406\u306A\u304F\u5B8C\u4E86\u3067\u304D\
      \u308B\u6700\u5927\u4EF6\u6570\u3092\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/SalaryBandMedianBudget.hpp
    title: "\u5404\u4EBA\u306E\u7D66\u4E0E\u5E2F\u3068\u7DCF\u4E88\u7B97\u306B\u5F93\
      \u3044\u3001\u7D66\u4E0E\u306E\u4E2D\u592E\u5024\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/TernaryContestPairScore.hpp
    title: "\u4E09\u6BB5\u968E\u306E\u672D\u3092\u4E00\u5BFE\u4E00\u306B\u5BFE\u6226\
      \u3055\u305B\u3001\u7B26\u53F7\u4ED8\u304D\u5F97\u70B9\u3092\u6700\u5927\u5316\
      \u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TerrainLevelRelocationCost.hpp
    title: "\u8FFD\u52A0\u30FB\u9664\u53BB\u30FB\u5217\u9593\u79FB\u52D5\u306B\u8CBB\
      \u7528\u304C\u3042\u308B\u67F1\u3092\u6700\u5C0F\u8CBB\u7528\u3067\u7B49\u9AD8\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeLabelTimedPlaylists.hpp
    title: "\u4E09\u7A2E\u306E\u30E9\u30D9\u30EB\u3092\u9023\u7D9A\u3055\u305B\u305A\
      \u3001\u6307\u5B9A\u6642\u9593\u3061\u3087\u3046\u3069\u306E\u518D\u751F\u9806\
      \u3092\u6570\u3048\u308B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/DistinctAxisItemTriples.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctAxisItemTriples.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ distinct_axis_item_triples(std::span<const std::pair<int, int>> a) {\n    using\
    \ U = std::uint64_t;\n    U n = a.size();\n    if (n > 1000000)\n        throw\
    \ std::length_error(\"items\");\n    std::map<int, U> x, y;\n    std::set<std::pair<int,\
    \ int>> seen;\n    for (auto i : a) {\n        if (!seen.insert(i).second)\n \
    \           throw std::invalid_argument(\"duplicate pair\");\n        ++x[i.first];\n\
    \        ++y[i.second];\n    }\n    U ans = n < 3 ? 0 : n * (n - 1) * (n - 2)\
    \ / 6;\n    for (auto [i, j] : a)\n        ans -= (x[i] - 1) * (y[j] - 1);\n \
    \   return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DominatedSkillRoster.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedSkillRoster.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#line 10 \"daily/algorithm/DominatedSkillRoster.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::vector<std::size_t>>\ndominated_skill_roster(std::span<const std::pair<std::uint64_t,\
    \ std::uint32_t>> a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n\
    \        throw std::length_error(\"roster\");\n    std::map<U, unsigned> f;\n\
    \    for (auto i : a)\n        ++f[i.first];\n    std::vector<U> d;\n    for (auto\
    \ [x, k] : f)\n        if (k > 1)\n            d.push_back(x);\n    U score =\
    \ 0;\n    std::vector<std::size_t> z;\n    for (std::size_t i = 0; i < a.size();\
    \ ++i)\n        if (std::any_of(d.begin(), d.end(), [&](auto m) { return !(a[i].first\
    \ & ~m); })) {\n            z.push_back(i);\n            score += a[i].second;\n\
    \        }\n    return {score, std::move(z)};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/SalaryBandMedianBudget.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SalaryBandMedianBudget.hpp.html\n\
    #line 6 \"daily/algorithm/SalaryBandMedianBudget.hpp\"\n#include <functional>\n\
    #include <optional>\n#line 11 \"daily/algorithm/SalaryBandMedianBudget.hpp\"\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint32_t>\nsalary_band_median_budget(std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>> a, std::uint64_t budget) {\n    using U = std::uint64_t;\n \
    \   if (!(a.size() % 2) || a.size() > 1000000)\n        throw std::invalid_argument(\"\
    odd headcount\");\n    std::sort(a.begin(), a.end(), std::greater<>());\n    U\
    \ base = 0, lo = 0, hi = 0;\n    for (auto [l, r] : a) {\n        if (l > r)\n\
    \            throw std::invalid_argument(\"band\");\n        base += l;\n    \
    \    hi = std::max<U>(hi, r);\n    }\n    if (base > budget)\n        return std::nullopt;\n\
    \    while (lo < hi) {\n        auto m = lo + (hi - lo + 1) / 2, s = base;\n \
    \       std::size_t need = a.size() / 2 + 1;\n        for (auto [l, r] : a)\n\
    \            if (r >= m && need) {\n                s += m > l ? m - l : 0;\n\
    \                --need;\n            }\n        if (!need && s <= budget)\n \
    \           lo = m;\n        else\n            hi = m - 1;\n    }\n    return\
    \ static_cast<std::uint32_t>(lo);\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TerrainLevelRelocationCost.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainLevelRelocationCost.hpp.html\n\
    #line 5 \"daily/algorithm/TerrainLevelRelocationCost.hpp\"\n#include <limits>\n\
    #line 9 \"daily/algorithm/TerrainLevelRelocationCost.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint32_t>\nterrain_level_relocation_cost(std::span<const\
    \ std::uint32_t> a, std::uint32_t buy, std::uint32_t drop,\n                 \
    \             std::uint32_t transfer) {\n    using U = std::uint64_t;\n    if\
    \ (a.size() > 1000000)\n        throw std::invalid_argument(\"size or costs\"\
    );\n    if (a.empty())\n        return {0, 0};\n    auto lo = *std::min_element(a.begin(),\
    \ a.end()), hi = *std::max_element(a.begin(), a.end());\n    U volume = U(hi -\
    \ lo) * a.size(), bound = std::max(buy, drop);\n    if (bound && volume > std::numeric_limits<U>::max()\
    \ / bound)\n        throw std::overflow_error(\"cost bound\");\n    auto unit\
    \ = std::min<U>(transfer, U(buy) + drop);\n    auto cost = [&](auto h) {\n   \
    \     U d = 0, s = 0;\n        for (auto v : a) {\n            if (v < h)\n  \
    \              d += h - v;\n            else\n                s += v - h;\n  \
    \      }\n        auto t = std::min(d, s);\n        return t * unit + (d - t)\
    \ * buy + (s - t) * drop;\n    };\n    while (lo < hi) {\n        auto m = lo\
    \ + (hi - lo) / 2;\n        if (cost(m) <= cost(m + 1))\n            hi = m;\n\
    \        else\n            lo = m + 1;\n    }\n    return {cost(lo), lo};\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/NonnegativeRatingProjectSelection.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRatingProjectSelection.hpp.html\n\
    #line 9 \"daily/algorithm/NonnegativeRatingProjectSelection.hpp\"\n\nnamespace\
    \ eez::daily {\ninline unsigned\nnonnegative_rating_project_selection(std::span<const\
    \ std::pair<std::uint32_t, std::int32_t>> a,\n                               \
    \      std::uint32_t initial) {\n    using I = std::int64_t;\n    using T = std::pair<I,\
    \ I>;\n    if (a.size() > 5000)\n        throw std::length_error(\"quadratic negative-project\
    \ DP\");\n    std::vector<T> pos, neg;\n    for (auto [x, y] : a)\n        if\
    \ (y >= 0)\n            pos.emplace_back(x, y);\n        else\n            neg.emplace_back(std::max<I>(x,\
    \ -I(y)), y);\n    std::sort(pos.begin(), pos.end());\n    std::sort(neg.begin(),\
    \ neg.end(), [](T x, T y) { return x.first + x.second > y.first + y.second; });\n\
    \    I current = initial;\n    unsigned used = 0;\n    for (auto [r, b] : pos)\
    \ {\n        if (r > current)\n            break;\n        current += b;\n   \
    \     ++used;\n    }\n    std::vector<I> d(neg.size() + 1, -1);\n    d[0] = current;\n\
    \    unsigned k = 0;\n    for (auto [r, b] : neg) {\n        for (unsigned i =\
    \ k + 1; i > 0; --i)\n            if (d[i - 1] >= r)\n                d[i] = std::max(d[i],\
    \ d[i - 1] + b);\n        if (d[k + 1] >= 0)\n            ++k;\n    }\n    return\
    \ used + k;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LeftmostEqualMergeNormalForm.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostEqualMergeNormalForm.hpp.html\n\
    #line 12 \"daily/algorithm/LeftmostEqualMergeNormalForm.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::pair<std::size_t, std::uint64_t>>\nleftmost_equal_merge_normal_form(std::span<const\
    \ std::uint64_t> a) {\n    using U = std::uint64_t;\n    std::map<U, std::vector<std::size_t>>\
    \ b;\n    for (std::size_t i = 0; i < a.size(); ++i) {\n        if (!a[i])\n \
    \           throw std::invalid_argument(\"positive values\");\n        b[a[i]].push_back(i);\n\
    \    }\n    std::vector<std::pair<std::size_t, U>> z;\n    while (!b.empty())\
    \ {\n        auto it = b.begin();\n        auto x = it->first;\n        auto ids\
    \ = std::move(it->second);\n        b.erase(it);\n        std::sort(ids.begin(),\
    \ ids.end());\n        if (ids.size() > 1) {\n            if (x > std::numeric_limits<U>::max()\
    \ / 2)\n                throw std::overflow_error(\"merge\");\n            auto\
    \ &q = b[2 * x];\n            for (std::size_t j = 1; j < ids.size(); j += 2)\n\
    \                q.push_back(ids[j]);\n        }\n        if (ids.size() % 2)\n\
    \            z.emplace_back(ids.back(), x);\n    }\n    std::sort(z.begin(), z.end());\n\
    \    return z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TernaryContestPairScore.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryContestPairScore.hpp.html\n\
    #line 4 \"daily/algorithm/TernaryContestPairScore.hpp\"\n#include <array>\n#line\
    \ 7 \"daily/algorithm/TernaryContestPairScore.hpp\"\n\nnamespace eez::daily {\n\
    inline std::int64_t ternary_contest_pair_score(std::array<std::uint32_t, 3> a,\n\
    \                                               std::array<std::uint32_t, 3> b)\
    \ {\n    using I = std::int64_t;\n    if (I(a[0]) + a[1] + a[2] != I(b[0]) + b[1]\
    \ + b[2])\n        throw std::invalid_argument(\"card counts\");\n    I wins =\
    \ std::min(a[2], b[1]);\n    return 2 * (wins - std::max<I>(0, I(b[2]) - a[0]\
    \ - a[2] + wins));\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeLabelTimedPlaylists.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLabelTimedPlaylists.hpp.html\n\
    #line 4 \"daily/algorithm/ThreeLabelTimedPlaylists.hpp\"\n#include <bit>\n#line\
    \ 10 \"daily/algorithm/ThreeLabelTimedPlaylists.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t three_label_timed_playlists(std::span<const std::pair<std::uint32_t,\
    \ unsigned>> a,\n                                                 std::uint64_t\
    \ time, std::uint32_t mod = 1000000007) {\n    using U = std::uint64_t;\n    if\
    \ (!mod || a.size() > 20)\n        throw std::invalid_argument(\"subset DP budget\
    \ or modulus\");\n    for (auto [v, g] : a)\n        if (!v || g > 2)\n      \
    \      throw std::invalid_argument(\"track\");\n    if (!time)\n        return\
    \ 1 % mod;\n    auto m = 1u << a.size();\n    std::vector<std::array<std::uint32_t,\
    \ 3>> d(m);\n    std::vector<U> sum(m);\n    U ans = 0;\n    for (unsigned s =\
    \ 1; s < m; ++s) {\n        unsigned t = s & (s - 1);\n        sum[s] = sum[t]\
    \ + a[std::countr_zero(s)].first;\n        if (sum[s] > time)\n            continue;\n\
    \        for (unsigned bits = s; bits; bits &= bits - 1) {\n            auto bit\
    \ = bits & -bits;\n            auto c = a[std::countr_zero(bit)].second;\n   \
    \         auto &prev = d[s ^ bit];\n            U z = bit == s ? 1 : U(prev[(c\
    \ + 1) % 3]) + prev[(c + 2) % 3];\n            d[s][c] = static_cast<std::uint32_t>((d[s][c]\
    \ + z) % mod);\n        }\n        if (sum[s] == time)\n            ans = (ans\
    \ + U(d[s][0]) + d[s][1] + d[s][2]) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n#line 12 \"tests/multiset_expansion_37.cpp\"\n#include\
    \ <cassert>\n#include <cmath>\n#line 16 \"tests/multiset_expansion_37.cpp\"\n\
    #include <deque>\n#line 18 \"tests/multiset_expansion_37.cpp\"\n#include <iomanip>\n\
    #include <iostream>\n#line 21 \"tests/multiset_expansion_37.cpp\"\n#include <list>\n\
    #line 23 \"tests/multiset_expansion_37.cpp\"\n#include <numeric>\n#line 25 \"\
    tests/multiset_expansion_37.cpp\"\n#include <queue>\n#include <random>\n#line\
    \ 30 \"tests/multiset_expansion_37.cpp\"\n#include <string>\n#include <tuple>\n\
    #line 34 \"tests/multiset_expansion_37.cpp\"\nusing namespace std;\nusing namespace\
    \ eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nstatic U checks;\nstatic\
    \ void ck(bool x) {\n    ++checks;\n    assert(x);\n}\nstatic mt19937 gen(412390);\n\
    static unsigned R(unsigned k) { return gen() % k; }\nint main() {\n    {\n\n \
    \       for (int it = 0; it < 550; ++it) {\n            vector<pair<int, int>>\
    \ a;\n            for (int i = 0; i < 5; ++i)\n                for (int j = 0;\
    \ j < 4; ++j)\n                    if (R(3) == 0)\n                        a.emplace_back(i,\
    \ j);\n            unsigned k = 0;\n            for (unsigned i = 0; i < a.size();\
    \ ++i)\n                for (unsigned j = 0; j < i; ++j)\n                   \
    \ for (unsigned l = 0; l < j; ++l) {\n                        set<int> x{a[i].first,\
    \ a[j].first, a[l].first},\n                            y{a[i].second, a[j].second,\
    \ a[l].second};\n                        k += x.size() == 3 || y.size() == 3;\n\
    \                    }\n            ck(distinct_axis_item_triples(a) == k);\n\
    \        }\n    }\n    {\n\n        for (int it = 0; it < 600; ++it) {\n     \
    \       unsigned n = R(10), unionmask = 0;\n            vector<pair<U, W>> a(n);\n\
    \            for (auto &[x, w] : a)\n                x = R(16), w = R(5);\n  \
    \          U best = 0;\n            for (unsigned s = 0; s < (1u << n); ++s) {\n\
    \                bool ok = true;\n                U sum = 0;\n               \
    \ for (unsigned i = 0; i < n; ++i)\n                    if (s >> i & 1) {\n  \
    \                      sum += a[i].second;\n                        bool h = false;\n\
    \                        for (unsigned j = 0; j < n; ++j)\n                  \
    \          if (i != j && (s >> j & 1) && !(a[i].first & ~a[j].first))\n      \
    \                          h = true;\n                        ok &= h;\n     \
    \               }\n                if (ok) {\n                    best = max(best,\
    \ sum);\n                    unionmask |= s;\n                }\n            }\n\
    \            auto z = dominated_skill_roster(a);\n            unsigned mask =\
    \ 0;\n            for (auto i : z.second)\n                mask |= 1u << i;\n\
    \            ck(mask == unionmask && z.first == best);\n        }\n    }\n   \
    \ {\n\n        for (int it = 0; it < 550; ++it) {\n            unsigned n = 1\
    \ + 2 * R(4), b = R(30);\n            vector<pair<W, W>> a(n);\n            for\
    \ (auto &[l, r] : a)\n                l = R(6), r = l + R(3);\n            vector<W>\
    \ v(n);\n            int best = -1;\n            auto go = [&](auto &&self, unsigned\
    \ i, unsigned s) -> void {\n                if (s > b)\n                    return;\n\
    \                if (i == n) {\n                    auto w = v;\n            \
    \        sort(w.begin(), w.end());\n                    best = max(best, int(w[n\
    \ / 2]));\n                    return;\n                }\n                for\
    \ (v[i] = a[i].first; v[i] <= a[i].second; ++v[i])\n                    self(self,\
    \ i + 1, s + v[i]);\n            };\n            go(go, 0, 0);\n            auto\
    \ z = salary_band_median_budget(a, b);\n            ck(bool(z) == (best >= 0)\
    \ && (!z || int(*z) == best));\n        }\n    }\n    {\n\n        for (int it\
    \ = 0; it < 600; ++it) {\n            vector<W> a(1 + R(7));\n            for\
    \ (auto &v : a)\n                v = R(11);\n            unsigned x = R(8), y\
    \ = R(8), z = R(8);\n            pair<U, W> ans{UINT64_MAX, 0};\n            for\
    \ (W h = *min_element(a.begin(), a.end()); h <= *max_element(a.begin(), a.end());\
    \ ++h) {\n                unsigned u = 0, v = 0;\n                for (auto w\
    \ : a) {\n                    if (w > h)\n                        u += w - h;\n\
    \                    else\n                        v += h - w;\n             \
    \   }\n                for (unsigned g = 0; g <= min(u, v); ++g)\n           \
    \         ans = min(ans, pair<U, W>{(u - g) * y + (v - g) * x + g * z, h});\n\
    \            }\n            ck(terrain_level_relocation_cost(a, x, y, z) == ans);\n\
    \        }\n    }\n    {\n\n        for (int it = 0; it < 430; ++it) {\n     \
    \       unsigned n = R(9), b = R(9), best = 0;\n            vector<pair<W, int32_t>>\
    \ a(n);\n            for (auto &[x, y] : a)\n                x = R(10), y = int(R(10))\
    \ - 6;\n            vector<int> d(1u << n, -1);\n            d[0] = b;\n     \
    \       for (unsigned s = 0; s < d.size(); ++s)\n                if (d[s] >= 0)\
    \ {\n                    best = max(best, unsigned(popcount(s)));\n          \
    \          for (unsigned i = 0; i < n; ++i)\n                        if (!(s >>\
    \ i & 1) && int(a[i].first) <= d[s] && d[s] + a[i].second >= 0)\n            \
    \                d[s | 1u << i] = d[s] + a[i].second;\n                }\n   \
    \         ck(nonnegative_rating_project_selection(a, b) == best);\n        }\n\
    \    }\n    {\n\n        for (int it = 0; it < 650; ++it) {\n            vector<U>\
    \ a(R(16));\n            vector<pair<size_t, U>> z;\n            for (auto &v\
    \ : a) {\n                v = 1 + R(6);\n                z.emplace_back(z.size(),\
    \ v);\n            }\n            while (true) {\n                U best = UINT64_MAX;\n\
    \                size_t l = 0, r = 0;\n                for (size_t i = 0; i <\
    \ z.size(); ++i)\n                    for (size_t j = i + 1; j < z.size(); ++j)\n\
    \                        if (z[i].second == z[j].second && z[i].second < best)\
    \ {\n                            best = z[i].second;\n                       \
    \     l = i;\n                            r = j;\n                        }\n\
    \                if (best == UINT64_MAX)\n                    break;\n       \
    \         z[r].second *= 2;\n                z.erase(z.begin() + l);\n       \
    \     }\n            ck(leftmost_equal_merge_normal_form(a) == z);\n        }\n\
    \    }\n    {\n\n        for (int it = 0; it < 550; ++it) {\n            unsigned\
    \ n = R(9);\n            array<W, 3> a{}, b{};\n            vector<int> x(n),\
    \ y(n);\n            for (unsigned i = 0; i < n; ++i) {\n                ++a[x[i]\
    \ = R(3)];\n                ++b[y[i] = R(3)];\n            }\n            sort(y.begin(),\
    \ y.end());\n            int best = -999;\n            do {\n                int\
    \ s = 0;\n                for (unsigned i = 0; i < n; ++i)\n                 \
    \   s += (x[i] > y[i] ? 1 : x[i] < y[i] ? -1 : 0) * x[i] * y[i];\n           \
    \     best = max(best, s);\n            } while (next_permutation(y.begin(), y.end()));\n\
    \            ck(ternary_contest_pair_score(a, b) == best);\n        }\n    }\n\
    \    {\n\n        for (int it = 0; it < 350; ++it) {\n            unsigned n =\
    \ R(9), t = R(17), m = 1 + R(89);\n            vector<pair<W, unsigned>> a(n);\n\
    \            for (auto &[v, g] : a)\n                v = 1 + R(6), g = R(3);\n\
    \            unsigned k = 0;\n            auto go = [&](auto &&self, unsigned\
    \ used, unsigned time, unsigned last) -> void {\n                if (time == t)\
    \ {\n                    ++k;\n                    return;\n                }\n\
    \                for (unsigned i = 0; i < n; ++i)\n                    if (!(used\
    \ >> i & 1) && last != a[i].second && time + a[i].first <= t)\n              \
    \          self(self, used | 1u << i, time + a[i].first, a[i].second);\n     \
    \       };\n            go(go, 0, 0, 3);\n            ck(three_label_timed_playlists(a,\
    \ t, m) == k % m);\n        }\n    }\n    cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/DistinctAxisItemTriples.hpp\"\n#include \"daily/algorithm/DominatedSkillRoster.hpp\"\
    \n#include \"daily/algorithm/SalaryBandMedianBudget.hpp\"\n#include \"daily/algorithm/TerrainLevelRelocationCost.hpp\"\
    \n#include \"daily/algorithm/NonnegativeRatingProjectSelection.hpp\"\n#include\
    \ \"daily/algorithm/LeftmostEqualMergeNormalForm.hpp\"\n#include \"daily/algorithm/TernaryContestPairScore.hpp\"\
    \n#include \"daily/algorithm/ThreeLabelTimedPlaylists.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <deque>\n#include <functional>\n#include\
    \ <iomanip>\n#include <iostream>\n#include <limits>\n#include <list>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include <random>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\nusing namespace std;\nusing\
    \ namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nstatic U checks;\n\
    static void ck(bool x) {\n    ++checks;\n    assert(x);\n}\nstatic mt19937 gen(412390);\n\
    static unsigned R(unsigned k) { return gen() % k; }\nint main() {\n    {\n\n \
    \       for (int it = 0; it < 550; ++it) {\n            vector<pair<int, int>>\
    \ a;\n            for (int i = 0; i < 5; ++i)\n                for (int j = 0;\
    \ j < 4; ++j)\n                    if (R(3) == 0)\n                        a.emplace_back(i,\
    \ j);\n            unsigned k = 0;\n            for (unsigned i = 0; i < a.size();\
    \ ++i)\n                for (unsigned j = 0; j < i; ++j)\n                   \
    \ for (unsigned l = 0; l < j; ++l) {\n                        set<int> x{a[i].first,\
    \ a[j].first, a[l].first},\n                            y{a[i].second, a[j].second,\
    \ a[l].second};\n                        k += x.size() == 3 || y.size() == 3;\n\
    \                    }\n            ck(distinct_axis_item_triples(a) == k);\n\
    \        }\n    }\n    {\n\n        for (int it = 0; it < 600; ++it) {\n     \
    \       unsigned n = R(10), unionmask = 0;\n            vector<pair<U, W>> a(n);\n\
    \            for (auto &[x, w] : a)\n                x = R(16), w = R(5);\n  \
    \          U best = 0;\n            for (unsigned s = 0; s < (1u << n); ++s) {\n\
    \                bool ok = true;\n                U sum = 0;\n               \
    \ for (unsigned i = 0; i < n; ++i)\n                    if (s >> i & 1) {\n  \
    \                      sum += a[i].second;\n                        bool h = false;\n\
    \                        for (unsigned j = 0; j < n; ++j)\n                  \
    \          if (i != j && (s >> j & 1) && !(a[i].first & ~a[j].first))\n      \
    \                          h = true;\n                        ok &= h;\n     \
    \               }\n                if (ok) {\n                    best = max(best,\
    \ sum);\n                    unionmask |= s;\n                }\n            }\n\
    \            auto z = dominated_skill_roster(a);\n            unsigned mask =\
    \ 0;\n            for (auto i : z.second)\n                mask |= 1u << i;\n\
    \            ck(mask == unionmask && z.first == best);\n        }\n    }\n   \
    \ {\n\n        for (int it = 0; it < 550; ++it) {\n            unsigned n = 1\
    \ + 2 * R(4), b = R(30);\n            vector<pair<W, W>> a(n);\n            for\
    \ (auto &[l, r] : a)\n                l = R(6), r = l + R(3);\n            vector<W>\
    \ v(n);\n            int best = -1;\n            auto go = [&](auto &&self, unsigned\
    \ i, unsigned s) -> void {\n                if (s > b)\n                    return;\n\
    \                if (i == n) {\n                    auto w = v;\n            \
    \        sort(w.begin(), w.end());\n                    best = max(best, int(w[n\
    \ / 2]));\n                    return;\n                }\n                for\
    \ (v[i] = a[i].first; v[i] <= a[i].second; ++v[i])\n                    self(self,\
    \ i + 1, s + v[i]);\n            };\n            go(go, 0, 0);\n            auto\
    \ z = salary_band_median_budget(a, b);\n            ck(bool(z) == (best >= 0)\
    \ && (!z || int(*z) == best));\n        }\n    }\n    {\n\n        for (int it\
    \ = 0; it < 600; ++it) {\n            vector<W> a(1 + R(7));\n            for\
    \ (auto &v : a)\n                v = R(11);\n            unsigned x = R(8), y\
    \ = R(8), z = R(8);\n            pair<U, W> ans{UINT64_MAX, 0};\n            for\
    \ (W h = *min_element(a.begin(), a.end()); h <= *max_element(a.begin(), a.end());\
    \ ++h) {\n                unsigned u = 0, v = 0;\n                for (auto w\
    \ : a) {\n                    if (w > h)\n                        u += w - h;\n\
    \                    else\n                        v += h - w;\n             \
    \   }\n                for (unsigned g = 0; g <= min(u, v); ++g)\n           \
    \         ans = min(ans, pair<U, W>{(u - g) * y + (v - g) * x + g * z, h});\n\
    \            }\n            ck(terrain_level_relocation_cost(a, x, y, z) == ans);\n\
    \        }\n    }\n    {\n\n        for (int it = 0; it < 430; ++it) {\n     \
    \       unsigned n = R(9), b = R(9), best = 0;\n            vector<pair<W, int32_t>>\
    \ a(n);\n            for (auto &[x, y] : a)\n                x = R(10), y = int(R(10))\
    \ - 6;\n            vector<int> d(1u << n, -1);\n            d[0] = b;\n     \
    \       for (unsigned s = 0; s < d.size(); ++s)\n                if (d[s] >= 0)\
    \ {\n                    best = max(best, unsigned(popcount(s)));\n          \
    \          for (unsigned i = 0; i < n; ++i)\n                        if (!(s >>\
    \ i & 1) && int(a[i].first) <= d[s] && d[s] + a[i].second >= 0)\n            \
    \                d[s | 1u << i] = d[s] + a[i].second;\n                }\n   \
    \         ck(nonnegative_rating_project_selection(a, b) == best);\n        }\n\
    \    }\n    {\n\n        for (int it = 0; it < 650; ++it) {\n            vector<U>\
    \ a(R(16));\n            vector<pair<size_t, U>> z;\n            for (auto &v\
    \ : a) {\n                v = 1 + R(6);\n                z.emplace_back(z.size(),\
    \ v);\n            }\n            while (true) {\n                U best = UINT64_MAX;\n\
    \                size_t l = 0, r = 0;\n                for (size_t i = 0; i <\
    \ z.size(); ++i)\n                    for (size_t j = i + 1; j < z.size(); ++j)\n\
    \                        if (z[i].second == z[j].second && z[i].second < best)\
    \ {\n                            best = z[i].second;\n                       \
    \     l = i;\n                            r = j;\n                        }\n\
    \                if (best == UINT64_MAX)\n                    break;\n       \
    \         z[r].second *= 2;\n                z.erase(z.begin() + l);\n       \
    \     }\n            ck(leftmost_equal_merge_normal_form(a) == z);\n        }\n\
    \    }\n    {\n\n        for (int it = 0; it < 550; ++it) {\n            unsigned\
    \ n = R(9);\n            array<W, 3> a{}, b{};\n            vector<int> x(n),\
    \ y(n);\n            for (unsigned i = 0; i < n; ++i) {\n                ++a[x[i]\
    \ = R(3)];\n                ++b[y[i] = R(3)];\n            }\n            sort(y.begin(),\
    \ y.end());\n            int best = -999;\n            do {\n                int\
    \ s = 0;\n                for (unsigned i = 0; i < n; ++i)\n                 \
    \   s += (x[i] > y[i] ? 1 : x[i] < y[i] ? -1 : 0) * x[i] * y[i];\n           \
    \     best = max(best, s);\n            } while (next_permutation(y.begin(), y.end()));\n\
    \            ck(ternary_contest_pair_score(a, b) == best);\n        }\n    }\n\
    \    {\n\n        for (int it = 0; it < 350; ++it) {\n            unsigned n =\
    \ R(9), t = R(17), m = 1 + R(89);\n            vector<pair<W, unsigned>> a(n);\n\
    \            for (auto &[v, g] : a)\n                v = 1 + R(6), g = R(3);\n\
    \            unsigned k = 0;\n            auto go = [&](auto &&self, unsigned\
    \ used, unsigned time, unsigned last) -> void {\n                if (time == t)\
    \ {\n                    ++k;\n                    return;\n                }\n\
    \                for (unsigned i = 0; i < n; ++i)\n                    if (!(used\
    \ >> i & 1) && last != a[i].second && time + a[i].first <= t)\n              \
    \          self(self, used | 1u << i, time + a[i].first, a[i].second);\n     \
    \       };\n            go(go, 0, 0, 3);\n            ck(three_label_timed_playlists(a,\
    \ t, m) == k % m);\n        }\n    }\n    cout << checks << \" independent checks\
    \ passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/DistinctAxisItemTriples.hpp
  - daily/algorithm/DominatedSkillRoster.hpp
  - daily/algorithm/SalaryBandMedianBudget.hpp
  - daily/algorithm/TerrainLevelRelocationCost.hpp
  - daily/algorithm/NonnegativeRatingProjectSelection.hpp
  - daily/algorithm/LeftmostEqualMergeNormalForm.hpp
  - daily/algorithm/TernaryContestPairScore.hpp
  - daily/algorithm/ThreeLabelTimedPlaylists.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_37.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_37.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_37.cpp
- /library/tests/multiset_expansion_37.cpp.html
title: tests/multiset_expansion_37.cpp
---

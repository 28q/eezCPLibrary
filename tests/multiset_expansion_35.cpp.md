---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/ExhaustiveWishDistribution.hpp
    title: "\u5728\u5EAB\u3092\u4E00\u500B\u3082\u4F59\u3089\u305B\u305A\u3001\u5E0C\
      \u671B\u3074\u3063\u305F\u308A\u306E\u53D7\u53D6\u4EBA\u6570\u3092\u6700\u5927\
      \u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ModularPairSumBottleneck.hpp
    title: "\u5168\u8981\u7D20\u3092\u4E8C\u4EBA\u7D44\u306B\u5206\u3051\u3001\u7D44\
      \u548C\u306E\u5270\u4F59\u306E\u6700\u5927\u5024\u3092\u6700\u5C0F\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/ThreeQuotaRewardAssignment.hpp
    title: "\u4E09\u3064\u306E\u6240\u5C5E\u67A0\u3092\u3061\u3087\u3046\u3069\u6E80\
      \u305F\u3057\u3001\u500B\u4EBA\u5225\u306E\u5831\u916C\u5408\u8A08\u3092\u6700\
      \u5927\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TricolorMinSpanAllocations.hpp
    title: "\u4E09\u8272\u4E00\u500B\u305A\u3064\u914D\u308B\u5272\u5F53\u306E\u6700\
      \u5C0F\u306E\u7DCF\u5E45\u3068\u3001\u305D\u306E\u9054\u6210\u6570\u3092\u6C42\
      \u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwinDivisionAuthorKits.hpp
    title: "\u4F5C\u8005\u3054\u3068\u306E\u4E09\u96E3\u5EA6\u5728\u5EAB\u304B\u3089\
      \u3001\u4E8C\u90E8\u9580\u30BB\u30C3\u30C8\u3092\u6700\u5927\u3067\u4F55\u7D44\
      \u4F5C\u308C\u308B\u304B\u6C42\u3081\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoThresholdColorSwapCount.hpp
    title: "\u540C\u8272\u30FB\u7570\u8272\u3067\u91CD\u91CF\u306E\u95BE\u5024\u304C\
      \u7570\u306A\u308B\u4EA4\u63DB\u5F8C\u306E\u8272\u5217\u3092\u6570\u3048\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/TwoThresholdColorSwapCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThresholdColorSwapCount.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/TwoThresholdColorSwapCount.hpp\"\
    \n#include <map>\n#include <span>\n#line 10 \"daily/algorithm/TwoThresholdColorSwapCount.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t two_threshold_color_swap_count(std::span<const\
    \ std::pair<int, std::uint32_t>> a,\n                                        \
    \            std::uint64_t same, std::uint64_t diff) {\n    using U = std::uint64_t;\n\
    \    constexpr U mod = 1000000007;\n    if (a.size() > 1000000)\n        throw\
    \ std::length_error(\"balls\");\n    int n = static_cast<int>(a.size());\n   \
    \ if (!n)\n        return 1;\n    UnionFind d(n);\n    std::map<int, int> m;\n\
    \    int g = 0, other = -1;\n    for (int i = 0; i < n; ++i) {\n        auto [t,\
    \ new_color] = m.emplace(a[i].first, i);\n        if (!new_color && a[i].second\
    \ < a[t->second].second)\n            t->second = i;\n        if (a[i].second\
    \ < a[g].second)\n            g = i;\n    }\n    for (auto [c, i] : m)\n     \
    \   if (c != a[g].first && (other < 0 || a[i].second < a[other].second))\n   \
    \         other = i;\n    for (int i = 0; i < n; ++i) {\n        int s = m.at(a[i].first),\
    \ t = a[i].first == a[g].first ? other : g;\n        if (U(a[i].second) + a[s].second\
    \ <= same)\n            d.merge(i, s);\n        if (t >= 0 && U(a[i].second) +\
    \ a[t].second <= diff)\n            d.merge(i, t);\n    }\n    std::map<std::pair<int,\
    \ int>, int> freq;\n    for (int i = 0; i < n; ++i)\n        ++freq[{d.leader(i),\
    \ a[i].first}];\n    std::vector<U> fac(n + 1, 1);\n    for (int i = 1; i <= n;\
    \ ++i)\n        fac[i] = fac[i - 1] * i % mod;\n    U z = 1, den = 1;\n    for\
    \ (int i = 0; i < n; ++i)\n        if (d.leader(i) == i)\n            z = z *\
    \ fac[d.size(i)] % mod;\n    for (auto [key, k] : freq) {\n        (void)key;\n\
    \        den = den * fac[k] % mod;\n    }\n    for (U k = mod - 2; k; k /= 2,\
    \ den = den * den % mod)\n        if (k % 2)\n            z = z * den % mod;\n\
    \    return static_cast<std::uint32_t>(z);\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/ThreeQuotaRewardAssignment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeQuotaRewardAssignment.hpp.html\n\
    #include <algorithm>\n#include <array>\n#line 7 \"daily/algorithm/ThreeQuotaRewardAssignment.hpp\"\
    \n#include <functional>\n#line 9 \"daily/algorithm/ThreeQuotaRewardAssignment.hpp\"\
    \n#include <queue>\n#line 12 \"daily/algorithm/ThreeQuotaRewardAssignment.hpp\"\
    \n\nnamespace eez::daily {\ninline std::int64_t three_quota_reward_assignment(std::vector<std::array<std::int32_t,\
    \ 3>> a, unsigned x,\n                                                  unsigned\
    \ y) {\n    using I = std::int64_t;\n    auto n = a.size();\n    if (n > 1000000\
    \ || x > n || y > n - x)\n        throw std::invalid_argument(\"quota\");\n  \
    \  std::sort(a.begin(), a.end(),\n              [](const auto &u, const auto &v)\
    \ { return I(u[0]) - u[1] > I(v[0]) - v[1]; });\n    std::vector<I> pre(n + 1),\
    \ suf(n + 1);\n    I base = 0;\n    for (auto r : a)\n        base += r[2];\n\
    \    for (unsigned t = 0; t < 2; ++t) {\n        std::priority_queue<I, std::vector<I>,\
    \ std::greater<I>> h;\n        I s = 0;\n        auto k = t ? y : x;\n       \
    \ for (std::size_t j = 0; j < n; ++j) {\n            auto i = t ? n - 1 - j :\
    \ j;\n            I g = I(a[i][t]) - a[i][2];\n            s += g;\n         \
    \   h.push(g);\n            if (h.size() > k) {\n                s -= h.top();\n\
    \                h.pop();\n            }\n            if (t)\n               \
    \ suf[i] = s;\n            else\n                pre[i + 1] = s;\n        }\n\
    \    }\n    I best = std::numeric_limits<I>::min();\n    for (std::size_t i =\
    \ x; i <= n - y; ++i)\n        best = std::max(best, pre[i] + suf[i]);\n    return\
    \ base + best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ExhaustiveWishDistribution.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ExhaustiveWishDistribution.hpp.html\n\
    #line 6 \"daily/algorithm/ExhaustiveWishDistribution.hpp\"\n#include <numeric>\n\
    #include <optional>\n#line 11 \"daily/algorithm/ExhaustiveWishDistribution.hpp\"\
    \n\nnamespace eez::daily {\ninline std::optional<std::pair<std::size_t, std::vector<std::uint64_t>>>\n\
    exhaustive_wish_distribution(std::span<const std::uint64_t> a, std::uint64_t stock)\
    \ {\n    auto n = a.size();\n    if (!n && stock)\n        return std::nullopt;\n\
    \    std::vector<std::size_t> ord(n);\n    std::iota(ord.begin(), ord.end(), 0);\n\
    \    std::sort(ord.begin(), ord.end(), [&](auto i, auto j) { return a[i] < a[j];\
    \ });\n    std::vector<std::uint64_t> z(n);\n    std::size_t k = 0;\n    for (auto\
    \ i : ord) {\n        if (a[i] > stock)\n            break;\n        stock -=\
    \ a[i];\n        z[i] = a[i];\n        ++k;\n    }\n    if (stock) {\n       \
    \ if (k == n)\n            --k;\n        z[ord[k]] += stock;\n    }\n    return\
    \ std::pair{k, std::move(z)};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ModularPairSumBottleneck.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ModularPairSumBottleneck.hpp.html\n\
    #line 12 \"daily/algorithm/ModularPairSumBottleneck.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint32_t, std::vector<std::pair<std::size_t, std::size_t>>>\n\
    modular_pair_sum_bottleneck(std::span<const std::uint32_t> a, std::uint32_t m)\
    \ {\n    using U = std::uint64_t;\n    auto n = a.size();\n    if (!m || n % 2)\n\
    \        throw std::invalid_argument(\"modulus or parity\");\n    std::vector<std::size_t>\
    \ o(n);\n    std::iota(o.begin(), o.end(), 0);\n    for (auto v : a)\n       \
    \ if (v >= m)\n            throw std::invalid_argument(\"residue\");\n    std::sort(o.begin(),\
    \ o.end(), [&](auto i, auto j) { return a[i] < a[j]; });\n    auto sum = [&](auto\
    \ i, auto j) { return U(a[o[i]]) + a[o[j]]; };\n    std::size_t lo = 0, hi = n\
    \ / 2;\n    while (lo < hi) {\n        auto k = lo + (hi - lo + 1) / 2;\n    \
    \    bool ok = true;\n        for (std::size_t i = 0; i < k; ++i)\n          \
    \  if (sum(n - 2 * k + i, n - 1 - i) < m) {\n                ok = false;\n   \
    \             break;\n            }\n        if (ok)\n            lo = k;\n  \
    \      else\n            hi = k - 1;\n    }\n    std::vector<std::pair<std::size_t,\
    \ std::size_t>> z;\n    std::uint32_t best = 0;\n    const auto split = n - 2\
    \ * lo;\n    for (auto [l, r] : std::array{std::pair{std::size_t(0), split}, std::pair{split,\
    \ n}})\n        while (l < r) {\n            --r;\n            z.emplace_back(o[l],\
    \ o[r]);\n            best = std::max(best, static_cast<std::uint32_t>(sum(l,\
    \ r) % m));\n            ++l;\n        }\n    return {best, std::move(z)};\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/TricolorMinSpanAllocations.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorMinSpanAllocations.hpp.html\n\
    #line 7 \"daily/algorithm/TricolorMinSpanAllocations.hpp\"\n#include <string_view>\n\
    #line 9 \"daily/algorithm/TricolorMinSpanAllocations.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint32_t>\ntricolor_min_span_allocations(std::string_view\
    \ s, std::uint32_t mod = 998244353) {\n    if (!mod || s.size() > 3000000)\n \
    \       throw std::invalid_argument(\"size or modulus\");\n    unsigned n = static_cast<unsigned>(s.size()\
    \ / 3);\n    std::array<unsigned, 3> c{};\n    std::uint64_t sum = 0, ways = 1\
    \ % mod;\n    for (char b : s) {\n        unsigned i = b == 'R' ? 0 : b == 'G'\
    \ ? 1 : b == 'B' ? 2 : 3;\n        if (i == 3 || c[i] >= n)\n            throw\
    \ std::invalid_argument(\"unbalanced colors\");\n        unsigned x = c[i], y\
    \ = c[(i + 1) % 3], z = c[(i + 2) % 3];\n        if (y > z)\n            std::swap(y,\
    \ z);\n        auto t = x < y ? y : x < z ? z : n;\n        ways = ways * (t -\
    \ x) % mod;\n        ++c[i];\n        sum += *std::max_element(c.begin(), c.end())\
    \ - *std::min_element(c.begin(), c.end());\n    }\n    if (c[0] != n || c[1] !=\
    \ n || c[2] != n)\n        throw std::invalid_argument(\"unbalanced colors\");\n\
    \    return {sum, static_cast<std::uint32_t>(ways)};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/TwinDivisionAuthorKits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwinDivisionAuthorKits.hpp.html\n\
    #line 8 \"daily/algorithm/TwinDivisionAuthorKits.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t twin_division_author_kits(std::span<const std::array<std::uint32_t,\
    \ 3>> a) {\n    using U = std::uint64_t;\n    if (a.size() > 1000000)\n      \
    \  throw std::length_error(\"authors\");\n    U x = 0, y = 0, s = 0;\n    for\
    \ (auto [h, m, e] : a) {\n        x += std::min(h, m);\n        y += std::min(e,\
    \ m);\n        s += std::min<U>(m, U(h) + e);\n    }\n    return std::min({x,\
    \ y, s / 2});\n}\n} // namespace eez::daily\n#line 9 \"tests/multiset_expansion_35.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <cmath>\n#line 14 \"tests/multiset_expansion_35.cpp\"\
    \n#include <deque>\n#line 16 \"tests/multiset_expansion_35.cpp\"\n#include <iomanip>\n\
    #include <iostream>\n#line 19 \"tests/multiset_expansion_35.cpp\"\n#include <list>\n\
    #line 24 \"tests/multiset_expansion_35.cpp\"\n#include <random>\n#include <set>\n\
    #line 28 \"tests/multiset_expansion_35.cpp\"\n#include <string>\n#include <tuple>\n\
    #line 32 \"tests/multiset_expansion_35.cpp\"\nusing namespace std;\nusing namespace\
    \ eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nstatic U checks;\nstatic\
    \ void ck(bool x) {\n    ++checks;\n    assert(x);\n}\nstatic mt19937 gen(412388);\n\
    static unsigned R(unsigned k) { return gen() % k; }\nint main() {\n    {\n\n \
    \       for (int it = 0; it < 180; ++it) {\n            int n = R(7);\n      \
    \      unsigned x = R(8), y = R(8);\n            vector<pair<int, W>> a(n);\n\
    \            for (auto &[c, w] : a)\n                c = R(3), w = R(5);\n   \
    \         vector<int> id(n);\n            iota(id.begin(), id.end(), 0);\n   \
    \         set<vector<int>> seen{id}, colors;\n            vector<vector<int>>\
    \ q{id};\n            for (size_t i = 0; i < q.size(); ++i) {\n              \
    \  auto s = q[i];\n                vector<int> c;\n                for (int v\
    \ : s)\n                    c.push_back(a[v].first);\n                colors.insert(c);\n\
    \                for (int l = 0; l < n; ++l)\n                    for (int r =\
    \ 0; r < l; ++r) {\n                        auto u = a[s[l]], v = a[s[r]];\n \
    \                       if (u.second + v.second > (u.first == v.first ? x : y))\n\
    \                            continue;\n                        swap(s[l], s[r]);\n\
    \                        if (seen.insert(s).second)\n                        \
    \    q.push_back(s);\n                        swap(s[l], s[r]);\n            \
    \        }\n            }\n            ck(two_threshold_color_swap_count(a, x,\
    \ y) == colors.size());\n        }\n    }\n    {\n\n        for (int t = 0; t\
    \ < 550; ++t) {\n            unsigned n = R(8), x = R(n + 1), y = R(n - x + 1);\n\
    \            vector<array<int32_t, 3>> a(n);\n            for (auto &r : a)\n\
    \                for (auto &v : r)\n                    v = int(R(13)) - 6;\n\
    \            int best = -1000;\n            auto go = [&](auto &&self, unsigned\
    \ i, unsigned u, unsigned v, int s) -> void {\n                if (i == n) {\n\
    \                    if (!u && !v)\n                        best = max(best, s);\n\
    \                    return;\n                }\n                if (u)\n    \
    \                self(self, i + 1, u - 1, v, s + a[i][0]);\n                if\
    \ (v)\n                    self(self, i + 1, u, v - 1, s + a[i][1]);\n       \
    \         self(self, i + 1, u, v, s + a[i][2]);\n            };\n            go(go,\
    \ 0, x, y, 0);\n            ck(three_quota_reward_assignment(a, x, y) == best);\n\
    \        }\n    }\n    {\n\n        for (int it = 0; it < 500; ++it) {\n     \
    \       unsigned n = R(6), s = R(11);\n            vector<U> a(n);\n         \
    \   for (auto &v : a)\n                v = R(7);\n            int best = -1;\n\
    \            auto go = [&](auto &&self, unsigned i, unsigned rem, int k) -> void\
    \ {\n                if (i == n) {\n                    if (!rem)\n          \
    \              best = max(best, k);\n                    return;\n           \
    \     }\n                for (unsigned v = 0; v <= rem; ++v)\n               \
    \     self(self, i + 1, rem - v, k + (v == a[i]));\n            };\n         \
    \   go(go, 0, s, 0);\n            auto z = exhaustive_wish_distribution(a, s);\n\
    \            ck(bool(z) == (best >= 0));\n            if (z) {\n             \
    \   ck(z->first == unsigned(best) && accumulate(z->second.begin(), z->second.end(),\
    \ U(0)) == s);\n                int k = 0;\n                for (unsigned i =\
    \ 0; i < n; ++i)\n                    k += z->second[i] == a[i];\n           \
    \     ck(k == best);\n            }\n        }\n    }\n    {\n\n        for (int\
    \ it = 0; it < 650; ++it) {\n            unsigned m = 1 + R(18), n = 2 * R(6);\n\
    \            vector<W> a(n);\n            for (auto &x : a)\n                x\
    \ = R(m);\n            unsigned best = m;\n            auto go = [&](auto &&self,\
    \ unsigned mask, unsigned s) -> void {\n                if (mask == (1u << n)\
    \ - 1) {\n                    best = min(best, s);\n                    return;\n\
    \                }\n                unsigned i = 0;\n                while (mask\
    \ >> i & 1u)\n                    ++i;\n                for (unsigned j = i +\
    \ 1; j < n; ++j)\n                    if (!(mask >> j & 1u))\n               \
    \         self(self, mask | (1u << i) | (1u << j), max(s, (a[i] + a[j]) % m));\n\
    \            };\n            go(go, 0, 0);\n            auto z = modular_pair_sum_bottleneck(a,\
    \ m);\n            ck(z.first == best);\n            unsigned mask = 0, hi = 0;\n\
    \            for (auto [i, j] : z.second) {\n                ck(i < n && j < n\
    \ && i != j && !(mask & (1u << i | 1u << j)));\n                mask |= 1u <<\
    \ i | 1u << j;\n                hi = max(hi, (a[i] + a[j]) % m);\n           \
    \ }\n            ck(mask + 1 == (1u << n) && hi == best);\n        }\n    }\n\
    \    {\n\n        for (int it = 0; it < 430; ++it) {\n            int n = R(4);\n\
    \            string s;\n            for (int i = 0; i < n; ++i)\n            \
    \    s += \"RGB\";\n            shuffle(s.begin(), s.end(), gen);\n          \
    \  array<vector<int>, 3> p;\n            for (int i = 0; i < 3 * n; ++i)\n   \
    \             p[s[i] == 'R' ? 0 : s[i] == 'G' ? 1 : 2].push_back(i);\n       \
    \     int best = 999, ways = 0;\n            do {\n                do {\n    \
    \                do {\n                        int sum = 0;\n                \
    \        for (int i = 0; i < n; ++i)\n                            sum += max({p[0][i],\
    \ p[1][i], p[2][i]}) - min({p[0][i], p[1][i], p[2][i]});\n                   \
    \     if (sum < best) {\n                            best = sum;\n           \
    \                 ways = 0;\n                        }\n                     \
    \   ways += sum == best;\n                    } while (next_permutation(p[2].begin(),\
    \ p[2].end()));\n                } while (next_permutation(p[1].begin(), p[1].end()));\n\
    \            } while (next_permutation(p[0].begin(), p[0].end()));\n         \
    \   W m = 1 + R(181);\n            auto z = tricolor_min_span_allocations(s, m);\n\
    \            ck(z.first == U(best) && z.second == unsigned(ways) % m);\n     \
    \   }\n    }\n    {\n\n        for (int t = 0; t < 500; ++t) {\n            vector<array<W,\
    \ 3>> a(R(5));\n            set<pair<int, int>> v{{0, 0}};\n            for (auto\
    \ &row : a) {\n                for (auto &x : row)\n                    x = R(5);\n\
    \                set<pair<int, int>> u;\n                for (auto [p, q] : v)\n\
    \                    for (unsigned x = 0; x <= min(row[0], row[1]); ++x)\n   \
    \                     for (unsigned y = 0; y <= min(row[2], row[1] - x); ++y)\n\
    \                            u.emplace(p + x, q + y);\n                v.swap(u);\n\
    \            }\n            int k = 0;\n            for (auto [x, y] : v)\n  \
    \              k = max(k, min(x, y));\n            ck(twin_division_author_kits(a)\
    \ == U(k));\n        }\n    }\n    cout << checks << \" independent checks passed\\\
    n\";\n}\n"
  code: "#include \"daily/algorithm/TwoThresholdColorSwapCount.hpp\"\n#include \"\
    daily/algorithm/ThreeQuotaRewardAssignment.hpp\"\n#include \"daily/algorithm/ExhaustiveWishDistribution.hpp\"\
    \n#include \"daily/algorithm/ModularPairSumBottleneck.hpp\"\n#include \"daily/algorithm/TricolorMinSpanAllocations.hpp\"\
    \n#include \"daily/algorithm/TwinDivisionAuthorKits.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <bit>\n#include <cassert>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <deque>\n#include <functional>\n#include\
    \ <iomanip>\n#include <iostream>\n#include <limits>\n#include <list>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n#include <random>\n\
    #include <set>\n#include <span>\n#include <stdexcept>\n#include <string>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\nusing namespace std;\nusing\
    \ namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\nstatic U checks;\n\
    static void ck(bool x) {\n    ++checks;\n    assert(x);\n}\nstatic mt19937 gen(412388);\n\
    static unsigned R(unsigned k) { return gen() % k; }\nint main() {\n    {\n\n \
    \       for (int it = 0; it < 180; ++it) {\n            int n = R(7);\n      \
    \      unsigned x = R(8), y = R(8);\n            vector<pair<int, W>> a(n);\n\
    \            for (auto &[c, w] : a)\n                c = R(3), w = R(5);\n   \
    \         vector<int> id(n);\n            iota(id.begin(), id.end(), 0);\n   \
    \         set<vector<int>> seen{id}, colors;\n            vector<vector<int>>\
    \ q{id};\n            for (size_t i = 0; i < q.size(); ++i) {\n              \
    \  auto s = q[i];\n                vector<int> c;\n                for (int v\
    \ : s)\n                    c.push_back(a[v].first);\n                colors.insert(c);\n\
    \                for (int l = 0; l < n; ++l)\n                    for (int r =\
    \ 0; r < l; ++r) {\n                        auto u = a[s[l]], v = a[s[r]];\n \
    \                       if (u.second + v.second > (u.first == v.first ? x : y))\n\
    \                            continue;\n                        swap(s[l], s[r]);\n\
    \                        if (seen.insert(s).second)\n                        \
    \    q.push_back(s);\n                        swap(s[l], s[r]);\n            \
    \        }\n            }\n            ck(two_threshold_color_swap_count(a, x,\
    \ y) == colors.size());\n        }\n    }\n    {\n\n        for (int t = 0; t\
    \ < 550; ++t) {\n            unsigned n = R(8), x = R(n + 1), y = R(n - x + 1);\n\
    \            vector<array<int32_t, 3>> a(n);\n            for (auto &r : a)\n\
    \                for (auto &v : r)\n                    v = int(R(13)) - 6;\n\
    \            int best = -1000;\n            auto go = [&](auto &&self, unsigned\
    \ i, unsigned u, unsigned v, int s) -> void {\n                if (i == n) {\n\
    \                    if (!u && !v)\n                        best = max(best, s);\n\
    \                    return;\n                }\n                if (u)\n    \
    \                self(self, i + 1, u - 1, v, s + a[i][0]);\n                if\
    \ (v)\n                    self(self, i + 1, u, v - 1, s + a[i][1]);\n       \
    \         self(self, i + 1, u, v, s + a[i][2]);\n            };\n            go(go,\
    \ 0, x, y, 0);\n            ck(three_quota_reward_assignment(a, x, y) == best);\n\
    \        }\n    }\n    {\n\n        for (int it = 0; it < 500; ++it) {\n     \
    \       unsigned n = R(6), s = R(11);\n            vector<U> a(n);\n         \
    \   for (auto &v : a)\n                v = R(7);\n            int best = -1;\n\
    \            auto go = [&](auto &&self, unsigned i, unsigned rem, int k) -> void\
    \ {\n                if (i == n) {\n                    if (!rem)\n          \
    \              best = max(best, k);\n                    return;\n           \
    \     }\n                for (unsigned v = 0; v <= rem; ++v)\n               \
    \     self(self, i + 1, rem - v, k + (v == a[i]));\n            };\n         \
    \   go(go, 0, s, 0);\n            auto z = exhaustive_wish_distribution(a, s);\n\
    \            ck(bool(z) == (best >= 0));\n            if (z) {\n             \
    \   ck(z->first == unsigned(best) && accumulate(z->second.begin(), z->second.end(),\
    \ U(0)) == s);\n                int k = 0;\n                for (unsigned i =\
    \ 0; i < n; ++i)\n                    k += z->second[i] == a[i];\n           \
    \     ck(k == best);\n            }\n        }\n    }\n    {\n\n        for (int\
    \ it = 0; it < 650; ++it) {\n            unsigned m = 1 + R(18), n = 2 * R(6);\n\
    \            vector<W> a(n);\n            for (auto &x : a)\n                x\
    \ = R(m);\n            unsigned best = m;\n            auto go = [&](auto &&self,\
    \ unsigned mask, unsigned s) -> void {\n                if (mask == (1u << n)\
    \ - 1) {\n                    best = min(best, s);\n                    return;\n\
    \                }\n                unsigned i = 0;\n                while (mask\
    \ >> i & 1u)\n                    ++i;\n                for (unsigned j = i +\
    \ 1; j < n; ++j)\n                    if (!(mask >> j & 1u))\n               \
    \         self(self, mask | (1u << i) | (1u << j), max(s, (a[i] + a[j]) % m));\n\
    \            };\n            go(go, 0, 0);\n            auto z = modular_pair_sum_bottleneck(a,\
    \ m);\n            ck(z.first == best);\n            unsigned mask = 0, hi = 0;\n\
    \            for (auto [i, j] : z.second) {\n                ck(i < n && j < n\
    \ && i != j && !(mask & (1u << i | 1u << j)));\n                mask |= 1u <<\
    \ i | 1u << j;\n                hi = max(hi, (a[i] + a[j]) % m);\n           \
    \ }\n            ck(mask + 1 == (1u << n) && hi == best);\n        }\n    }\n\
    \    {\n\n        for (int it = 0; it < 430; ++it) {\n            int n = R(4);\n\
    \            string s;\n            for (int i = 0; i < n; ++i)\n            \
    \    s += \"RGB\";\n            shuffle(s.begin(), s.end(), gen);\n          \
    \  array<vector<int>, 3> p;\n            for (int i = 0; i < 3 * n; ++i)\n   \
    \             p[s[i] == 'R' ? 0 : s[i] == 'G' ? 1 : 2].push_back(i);\n       \
    \     int best = 999, ways = 0;\n            do {\n                do {\n    \
    \                do {\n                        int sum = 0;\n                \
    \        for (int i = 0; i < n; ++i)\n                            sum += max({p[0][i],\
    \ p[1][i], p[2][i]}) - min({p[0][i], p[1][i], p[2][i]});\n                   \
    \     if (sum < best) {\n                            best = sum;\n           \
    \                 ways = 0;\n                        }\n                     \
    \   ways += sum == best;\n                    } while (next_permutation(p[2].begin(),\
    \ p[2].end()));\n                } while (next_permutation(p[1].begin(), p[1].end()));\n\
    \            } while (next_permutation(p[0].begin(), p[0].end()));\n         \
    \   W m = 1 + R(181);\n            auto z = tricolor_min_span_allocations(s, m);\n\
    \            ck(z.first == U(best) && z.second == unsigned(ways) % m);\n     \
    \   }\n    }\n    {\n\n        for (int t = 0; t < 500; ++t) {\n            vector<array<W,\
    \ 3>> a(R(5));\n            set<pair<int, int>> v{{0, 0}};\n            for (auto\
    \ &row : a) {\n                for (auto &x : row)\n                    x = R(5);\n\
    \                set<pair<int, int>> u;\n                for (auto [p, q] : v)\n\
    \                    for (unsigned x = 0; x <= min(row[0], row[1]); ++x)\n   \
    \                     for (unsigned y = 0; y <= min(row[2], row[1] - x); ++y)\n\
    \                            u.emplace(p + x, q + y);\n                v.swap(u);\n\
    \            }\n            int k = 0;\n            for (auto [x, y] : v)\n  \
    \              k = max(k, min(x, y));\n            ck(twin_division_author_kits(a)\
    \ == U(k));\n        }\n    }\n    cout << checks << \" independent checks passed\\\
    n\";\n}\n"
  dependsOn:
  - daily/algorithm/TwoThresholdColorSwapCount.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/algorithm/ThreeQuotaRewardAssignment.hpp
  - daily/algorithm/ExhaustiveWishDistribution.hpp
  - daily/algorithm/ModularPairSumBottleneck.hpp
  - daily/algorithm/TricolorMinSpanAllocations.hpp
  - daily/algorithm/TwinDivisionAuthorKits.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_35.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_35.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_35.cpp
- /library/tests/multiset_expansion_35.cpp.html
title: tests/multiset_expansion_35.cpp
---

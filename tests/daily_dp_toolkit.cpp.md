---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/DigitDP.hpp
    title: "\u6841\u5217\u6761\u4EF6\u3092\u6E80\u305F\u3059\u6574\u6570\u306E\u500B\
      \u6570"
  - icon: ':warning:'
    path: daily/dp/HeldKarp.hpp
    title: "\u30CF\u30DF\u30EB\u30C8\u30F3\u8DEF\u30FB\u5DE1\u56DE\u8DEF\u306E\u6700\
      \u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/dp/Knapsack.hpp
    title: "\u5BB9\u91CF\u5236\u7D04\u4ED8\u304D\u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
  - icon: ':warning:'
    path: daily/dp/MeetInMiddleSubsetSum.hpp
    title: "\u90E8\u5206\u96C6\u5408\u548C\u306E\u500B\u6570\u3068\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/dp/SubsetZeta.hpp
    title: "\u90E8\u5206\u96C6\u5408\u30FB\u4E0A\u4F4D\u96C6\u5408\u306E\u30BC\u30FC\
      \u30BF\u5909\u63DB"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/DigitDP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/DigitDP.hpp.html\n\
    #include <array>\n#include <cassert>\n#include <cstddef>\n#include <vector>\n\n\
    namespace eez::daily {\n// Counts 0 <= x <= bound. Padding zeros are not consumed;\
    \ accept(state,false) decides for 0.\ntemplate<class Count, class Next, class\
    \ Accept>\nCount digit_dp(const std::vector<int>& bound, int base, int states,\
    \ int initial,\n               Next next, Accept accept) {\n    assert(base >=\
    \ 2 && states > 0 && 0 <= initial && initial < states);\n    using Cell = std::array<Count,\
    \ 4>;\n    std::vector<Cell> dp(states), ndp(states);\n    dp[initial][2] += Count{1};\n\
    \    for (int lim : bound) {\n        assert(0 <= lim && lim < base);\n      \
    \  ndp.assign(states, Cell{});\n        for (int s = 0; s < states; ++s)\n   \
    \         for (int tight = 0; tight <= 1; ++tight)\n                for (int begun\
    \ = 0; begun <= 1; ++begun)\n                    for (int d = 0; d <= (tight ?\
    \ lim : base - 1); ++d) {\n                        const bool b = begun || d;\n\
    \                        const int t = b ? next(s, d) : s;\n                 \
    \       assert(-1 <= t && t < states);\n                        if (t == -1) continue;\n\
    \                        ndp[t][2 * (tight && d == lim) + b] += dp[s][2 * tight\
    \ + begun];\n                    }\n        dp.swap(ndp);\n    }\n    Count ans{};\n\
    \    for (int s = 0; s < states; ++s)\n        for (int b = 0; b <= 1; ++b)\n\
    \            if (accept(s, b)) {\n                ans += dp[s][b];\n         \
    \       ans += dp[s][2 + b];\n            }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/dp/HeldKarp.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/HeldKarp.hpp.html\n\
    #include <algorithm>\n#line 5 \"daily/dp/HeldKarp.hpp\"\n#include <limits>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#line 10 \"daily/dp/HeldKarp.hpp\"\
    \n\nnamespace eez::daily {\nstruct HeldKarpResult {\n    long long cost;\n   \
    \ std::vector<int> path;\n};\n\n// Dense directed nonnegative cost matrix; inf\
    \ means absent. Cycle includes its repeated start.\ninline std::optional<HeldKarpResult>\
    \ held_karp(const std::vector<std::vector<long long>>& cost,\n               \
    \                                int start, int finish = -1, bool cycle = false)\
    \ {\n    if (cost.empty() || cost.size() > 22) throw std::invalid_argument(\"\
    held_karp vertex count\");\n    const int n = static_cast<int>(cost.size());\n\
    \    constexpr auto inf = std::numeric_limits<long long>::max();\n    if (start\
    \ < 0 || start >= n || finish < -1 || finish >= n || (cycle && finish != -1))\n\
    \        throw std::invalid_argument(\"held_karp terminals\");\n    for (const\
    \ auto& row : cost) {\n        if (row.size() != cost.size() ||\n            !std::all_of(row.begin(),\
    \ row.end(), [](long long x) { return x >= 0; }))\n            throw std::invalid_argument(\"\
    held_karp costs\");\n    }\n    if (n == 1) return HeldKarpResult{0, cycle ? std::vector<int>{start,\
    \ start} : std::vector<int>{start}};\n    if (n >= std::numeric_limits<std::size_t>::digits)\
    \ throw std::length_error(\"held_karp states\");\n    const auto states = std::size_t{1}\
    \ << n, first = std::size_t{1} << start;\n    if (!cycle && finish == start) return\
    \ std::nullopt;\n    if (states > std::vector<long long>{}.max_size() / n) throw\
    \ std::length_error(\"held_karp table\");\n    std::vector<long long> dp(states\
    \ * n, inf);\n    std::vector<signed char> parent(states * n, -1);\n    auto id\
    \ = [n](std::size_t mask, int v) { return mask * n + v; };\n    dp[id(first, start)]\
    \ = 0;\n    for (std::size_t mask = first; mask < states; ++mask) if (mask & first)\n\
    \        for (int v = 0; v < n; ++v) {\n            const auto d = dp[id(mask,\
    \ v)];\n            if (d == inf) continue;\n            for (int w = 0; w < n;\
    \ ++w) {\n                const auto bit = std::size_t{1} << w;\n            \
    \    if ((mask & bit) || cost[v][w] >= inf - d) continue;\n                const\
    \ auto at = id(mask | bit, w);\n                if (d + cost[v][w] < dp[at]) {\n\
    \                    dp[at] = d + cost[v][w];\n                    parent[at]\
    \ = static_cast<signed char>(v);\n                }\n            }\n        }\n\
    \    int last = -1;\n    long long best = inf;\n    for (int v = 0; v < n; ++v)\
    \ {\n        if (finish != -1 && finish != v) continue;\n        auto d = dp[id(states\
    \ - 1, v)];\n        if (d == inf) continue;\n        if (cycle) {\n         \
    \   if (cost[v][start] >= inf - d) continue;\n            d += cost[v][start];\n\
    \        }\n        if (d < best) best = d, last = v;\n    }\n    if (last ==\
    \ -1) return std::nullopt;\n    std::vector<int> path;\n    if (cycle) path.push_back(start);\n\
    \    for (auto mask = states - 1; last != -1;) {\n        path.push_back(last);\n\
    \        const int prev = parent[id(mask, last)];\n        mask ^= std::size_t{1}\
    \ << last;\n        last = prev;\n    }\n    std::reverse(path.begin(), path.end());\n\
    \    return HeldKarpResult{best, std::move(path)};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/dp/Knapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/Knapsack.hpp.html\n\
    #line 7 \"daily/dp/Knapsack.hpp\"\n\nnamespace eez::daily {\nstruct KnapsackItem\
    \ { int weight; long long value; };\nstruct KnapsackResult {\n    long long value;\n\
    \    std::vector<int> multiplicities;\n};\n\n// At most capacity; the empty choice\
    \ is allowed. All item weights must be positive.\ninline KnapsackResult knapsack(const\
    \ std::vector<KnapsackItem>& items, int capacity, bool unbounded = false) {\n\
    \    if (capacity < 0) throw std::invalid_argument(\"knapsack capacity\");\n \
    \   if (!std::in_range<std::size_t>(capacity) || static_cast<std::size_t>(capacity)\
    \ >= std::vector<long long>{}.max_size())\n        throw std::length_error(\"\
    knapsack table\");\n    const auto width = std::size_t(capacity) + 1;\n    std::vector<long\
    \ long> dp(width);\n    std::vector<std::vector<bool>> chosen(items.size(), std::vector<bool>(width));\n\
    \    for (std::size_t i = 0; i < items.size(); ++i) {\n        const auto [w,\
    \ value] = items[i];\n        if (w <= 0) throw std::invalid_argument(\"knapsack\
    \ weight\");\n        if (w > capacity || value <= 0) continue;\n        auto\
    \ update = [&](std::size_t c) {\n            const auto cand = dp[c - w] + value;\n\
    \            if (cand > dp[c]) dp[c] = cand, chosen[i][c] = true;\n        };\n\
    \        if (unbounded) for (auto c = std::size_t(w); c < width; ++c) update(c);\n\
    \        else for (auto c = width; c-- > std::size_t(w);) update(c);\n    }\n\
    \    KnapsackResult result{dp[capacity], std::vector<int>(items.size())};\n  \
    \  int c = capacity;\n    for (auto i = items.size(); i-- > 0;)\n        while\
    \ (chosen[i][c]) {\n            ++result.multiplicities[i];\n            c -=\
    \ items[i].weight;\n            if (!unbounded) break;\n        }\n    return\
    \ result;\n}\n} // namespace eez::daily\n#line 2 \"daily/dp/MeetInMiddleSubsetSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/MeetInMiddleSubsetSum.hpp.html\n\
    #line 4 \"daily/dp/MeetInMiddleSubsetSum.hpp\"\n#include <bit>\n#line 6 \"daily/dp/MeetInMiddleSubsetSum.hpp\"\
    \n#include <cstdint>\n#line 11 \"daily/dp/MeetInMiddleSubsetSum.hpp\"\n\nnamespace\
    \ eez::daily {\nclass MeetInMiddleSubsetSum {\n    struct Entry { long long sum;\
    \ std::uint32_t mask; };\n    std::vector<Entry> left_, right_;\n    std::size_t\
    \ split_;\n\n    static std::vector<Entry> build(const std::vector<long long>&\
    \ a, std::size_t l, std::size_t r) {\n        const auto n = std::uint32_t{1}\
    \ << (r - l);\n        std::vector<Entry> e(n);\n        for (std::uint32_t m\
    \ = 1; m < n; ++m)\n            e[m] = {e[m & (m - 1)].sum + a[l + std::countr_zero(m)],\
    \ m};\n        return e;\n    }\n\n    // Counts via comparisons to (bound - x),\
    \ avoiding overflow on a wide query.\n    auto cut(long long bound, long long\
    \ x, bool inclusive) const {\n        if (x > 0 && bound < std::numeric_limits<long\
    \ long>::min() + x) return right_.begin();\n        if (x < 0 && bound > std::numeric_limits<long\
    \ long>::max() + x) return right_.end();\n        const auto y = bound - x;\n\
    \        if (inclusive)\n            return std::upper_bound(right_.begin(), right_.end(),\
    \ y,\n                                    [](long long t, const Entry& e) { return\
    \ t < e.sum; });\n        return std::lower_bound(right_.begin(), right_.end(),\
    \ y,\n                                [](const Entry& e, long long t) { return\
    \ e.sum < t; });\n    }\n\npublic:\n    explicit MeetInMiddleSubsetSum(const std::vector<long\
    \ long>& a) : split_(a.size() / 2) {\n        if (a.size() > 44) throw std::invalid_argument(\"\
    meet-in-the-middle subset count\");\n        left_ = build(a, 0, split_);\n  \
    \      right_ = build(a, split_, a.size());\n        std::sort(right_.begin(),\
    \ right_.end(), [](auto a, auto b) { return a.sum < b.sum; });\n    }\n\n    //\
    \ Closed interval; counts subsets of indices, including the empty subset.\n  \
    \  std::uint64_t count(long long lo, long long hi) const {\n        if (lo > hi)\
    \ return 0;\n        std::uint64_t answer = 0;\n        for (auto [x, m] : left_)\
    \ answer += cut(hi, x, true) - cut(lo, x, false);\n        return answer;\n  \
    \  }\n    std::uint64_t count(long long target) const { return count(target, target);\
    \ }\n\n    std::optional<std::uint64_t> find(long long target) const {\n     \
    \   for (auto [x, m] : left_) {\n            auto it = cut(target, x, false);\n\
    \            if (it != cut(target, x, true))\n                return std::uint64_t(m)\
    \ | (std::uint64_t(it->mask) << split_);\n        }\n        return std::nullopt;\n\
    \    }\n};\n} // namespace eez::daily\n#line 2 \"daily/dp/SubsetZeta.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/dp/SubsetZeta.hpp.html\n#line 7 \"\
    daily/dp/SubsetZeta.hpp\"\n\nnamespace eez::daily {\n// When superset is false,\
    \ collect from subsets; otherwise collect from supersets.\ntemplate<class T>\n\
    void subset_zeta(std::vector<T>& a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n\
    \    for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] += a[k + bit];\n         \
    \       else a[k + bit] += a[k];\n}\n\ntemplate<class T>\nvoid subset_mobius(std::vector<T>&\
    \ a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n  \
    \  for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] -= a[k + bit];\n         \
    \       else a[k + bit] -= a[k];\n}\n} // namespace eez::daily\n#line 9 \"tests/daily_dp_toolkit.cpp\"\
    \n#include <numeric>\n#include <random>\n\nint main() {\n    using namespace eez::daily;\n\
    \    std::mt19937 rng(454);\n    const auto rnd = [&](int n) { return int(rng()\
    \ % n); };\n    constexpr auto inf = std::numeric_limits<long long>::max();\n\
    \    for (int z = 0; z < 300; ++z) {\n        int n = 1 + rnd(7), s = rnd(n),\
    \ t = rnd(n + 1) - 1;\n        std::vector<std::vector<long long>> a(n, std::vector<long\
    \ long>(n));\n        for (auto& row : a) for (auto& x : row) x = rnd(5) ? rnd(70)\
    \ : inf;\n        bool cycle = rnd(2);\n        if (cycle) t = -1;\n        auto\
    \ ans = held_karp(a, s, t, cycle);\n        std::vector<int> p(n);\n        std::iota(p.begin(),\
    \ p.end(), 0);\n        auto calc = [&](const std::vector<int>& q) {\n       \
    \     long long c = 0;\n            for (std::size_t i = 1; i < q.size(); ++i)\
    \ {\n                auto v = a[q[i-1]][q[i]];\n                if (v == inf)\
    \ return inf;\n                c += v;\n            }\n            return c;\n\
    \        };\n        long long best = inf;\n        do {\n            if (p.front()\
    \ != s || (t != -1 && p.back() != t)) continue;\n            auto q = p;\n   \
    \         if (cycle && n > 1) q.push_back(s);\n            best = std::min(best,\
    \ calc(q));\n        } while (std::next_permutation(p.begin(), p.end()));\n  \
    \      assert(best == inf ? !ans : ans && ans->cost == best);\n        if (ans)\
    \ {\n            auto q = ans->path;\n            assert(q.front() == s && (t\
    \ == -1 || q.back() == t));\n            if (cycle) { assert(q.back() == s); if\
    \ (n == 1) q.pop_back(); }\n            assert(calc(q) == best);\n           \
    \ if (cycle && n > 1) q.pop_back();\n            std::sort(q.begin(), q.end());\n\
    \            assert(q == p);\n        }\n    }\n    for (int z = 0; z < 600; ++z)\
    \ {\n        int n = rnd(8), w = rnd(19);\n        std::vector<KnapsackItem> a(n);\n\
    \        for (auto& x : a) x = {1 + rnd(10), rnd(37) - 11};\n        for (bool\
    \ unbounded : {false,true}) {\n            auto brute = [&](auto&& self, int i,\
    \ int left) -> long long {\n                if (i == n) return 0;\n          \
    \      auto best = self(self, i + 1, left);\n                for (int k = 1; k\
    \ * a[i].weight <= left && (unbounded || k == 1); ++k)\n                    best\
    \ = std::max(best, k * a[i].value + self(self, i+1, left-k*a[i].weight));\n  \
    \              return best;\n            };\n            auto got = knapsack(a,\
    \ w, unbounded);\n            int mass = 0;\n            long long value = 0;\n\
    \            for (int i = 0; i < n; ++i) {\n                auto k = got.multiplicities[i];\n\
    \                assert(k >= 0 && (unbounded || k <= 1));\n                mass\
    \ += k * a[i].weight;\n                value += k * a[i].value;\n            }\n\
    \            assert(mass <= w && value == got.value && value == brute(brute, 0,\
    \ w));\n        }\n    }\n    for (int z = 0; z < 700; ++z) {\n        int n =\
    \ rnd(13);\n        std::vector<long long> a(n);\n        for (auto& x : a) x\
    \ = rnd(40) - 20;\n        MeetInMiddleSubsetSum index(a);\n        int l = rnd(70)\
    \ - 45, h = l + rnd(70);\n        unsigned ways = 0, exact = 0;\n        for (unsigned\
    \ m = 0; m < (1u << n); ++m) {\n            long long sum = 0;\n            for\
    \ (int i = 0; i < n; ++i) if (m >> i & 1) sum += a[i];\n            ways += l\
    \ <= sum && sum <= h;\n            exact += sum == l;\n        }\n        assert(ways\
    \ == index.count(l,h) && exact == index.count(l));\n        auto mask = index.find(l);\n\
    \        assert(bool(mask) == (exact != 0));\n        if (mask) {\n          \
    \  long long sum = 0;\n            for (int i = 0; i < n; ++i) if (*mask >> i\
    \ & 1) sum += a[i];\n            assert(sum == l);\n        }\n    }\n    MeetInMiddleSubsetSum\
    \ wide({inf,inf});\n    assert(wide.count(-inf-1,inf) == 3 && wide.count(inf)\
    \ == 2);\n    MeetInMiddleSubsetSum wide_neg({-inf-1,-inf-1});\n    assert(wide_neg.count(-inf-1,inf)\
    \ == 3 && wide_neg.count(-inf-1) == 2);\n    for (int z = 0; z < 300; ++z) {\n\
    \        const int n = 1 << rnd(9);\n        std::vector<long long> a(n);\n  \
    \      for (auto& x : a) x = rnd(41)-20;\n        for (bool sup : {false,true})\
    \ {\n            auto b = a;\n            subset_zeta(b, sup);\n            for\
    \ (int i = 0; i < n; ++i) {\n                long long sum = 0;\n            \
    \    for (int j = 0; j < n; ++j)\n                    if ((i & j) == (sup ? i\
    \ : j)) sum += a[j];\n                assert(b[i] == sum);\n            }\n  \
    \          subset_mobius(b, sup);\n            assert(a == b);\n        }\n  \
    \  }\n    for (int z = 0; z < 700; ++z) {\n        int base = 2 + rnd(15), n =\
    \ rnd(2200), mod = 1 + rnd(15), target = rnd(mod);\n        bool incl0 = rnd(2);\n\
    \        auto digits = [&](int x) {\n            std::vector<int> d;\n       \
    \     for (; x; x /= base) d.push_back(x % base);\n            std::reverse(d.begin(),\
    \ d.end());\n            return d;\n        };\n        auto next = [&](int s,\
    \ int d) { return d == 1 ? -1 : (s+d) % mod; };\n        auto accept = [&](int\
    \ s, bool begun) { return begun ? s == target : incl0; };\n        auto bound\
    \ = digits(n);\n        bound.insert(bound.begin(), rnd(4), 0);\n        long\
    \ long brute = incl0;\n        for (int i = 1; i <= n; ++i) {\n            auto\
    \ d = digits(i);\n            brute += std::find(d.begin(), d.end(), 1) == d.end()\
    \ &&\n                     std::accumulate(d.begin(), d.end(), 0) % mod == target;\n\
    \        }\n        assert(digit_dp<long long>(bound, base, mod, 0, next, accept)\
    \ == brute);\n    }\n}\n"
  code: "#include \"../daily/dp/DigitDP.hpp\"\n#include \"../daily/dp/HeldKarp.hpp\"\
    \n#include \"../daily/dp/Knapsack.hpp\"\n#include \"../daily/dp/MeetInMiddleSubsetSum.hpp\"\
    \n#include \"../daily/dp/SubsetZeta.hpp\"\n#include <algorithm>\n#include <cassert>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n\nint main() {\n   \
    \ using namespace eez::daily;\n    std::mt19937 rng(454);\n    const auto rnd\
    \ = [&](int n) { return int(rng() % n); };\n    constexpr auto inf = std::numeric_limits<long\
    \ long>::max();\n    for (int z = 0; z < 300; ++z) {\n        int n = 1 + rnd(7),\
    \ s = rnd(n), t = rnd(n + 1) - 1;\n        std::vector<std::vector<long long>>\
    \ a(n, std::vector<long long>(n));\n        for (auto& row : a) for (auto& x :\
    \ row) x = rnd(5) ? rnd(70) : inf;\n        bool cycle = rnd(2);\n        if (cycle)\
    \ t = -1;\n        auto ans = held_karp(a, s, t, cycle);\n        std::vector<int>\
    \ p(n);\n        std::iota(p.begin(), p.end(), 0);\n        auto calc = [&](const\
    \ std::vector<int>& q) {\n            long long c = 0;\n            for (std::size_t\
    \ i = 1; i < q.size(); ++i) {\n                auto v = a[q[i-1]][q[i]];\n   \
    \             if (v == inf) return inf;\n                c += v;\n           \
    \ }\n            return c;\n        };\n        long long best = inf;\n      \
    \  do {\n            if (p.front() != s || (t != -1 && p.back() != t)) continue;\n\
    \            auto q = p;\n            if (cycle && n > 1) q.push_back(s);\n  \
    \          best = std::min(best, calc(q));\n        } while (std::next_permutation(p.begin(),\
    \ p.end()));\n        assert(best == inf ? !ans : ans && ans->cost == best);\n\
    \        if (ans) {\n            auto q = ans->path;\n            assert(q.front()\
    \ == s && (t == -1 || q.back() == t));\n            if (cycle) { assert(q.back()\
    \ == s); if (n == 1) q.pop_back(); }\n            assert(calc(q) == best);\n \
    \           if (cycle && n > 1) q.pop_back();\n            std::sort(q.begin(),\
    \ q.end());\n            assert(q == p);\n        }\n    }\n    for (int z = 0;\
    \ z < 600; ++z) {\n        int n = rnd(8), w = rnd(19);\n        std::vector<KnapsackItem>\
    \ a(n);\n        for (auto& x : a) x = {1 + rnd(10), rnd(37) - 11};\n        for\
    \ (bool unbounded : {false,true}) {\n            auto brute = [&](auto&& self,\
    \ int i, int left) -> long long {\n                if (i == n) return 0;\n   \
    \             auto best = self(self, i + 1, left);\n                for (int k\
    \ = 1; k * a[i].weight <= left && (unbounded || k == 1); ++k)\n              \
    \      best = std::max(best, k * a[i].value + self(self, i+1, left-k*a[i].weight));\n\
    \                return best;\n            };\n            auto got = knapsack(a,\
    \ w, unbounded);\n            int mass = 0;\n            long long value = 0;\n\
    \            for (int i = 0; i < n; ++i) {\n                auto k = got.multiplicities[i];\n\
    \                assert(k >= 0 && (unbounded || k <= 1));\n                mass\
    \ += k * a[i].weight;\n                value += k * a[i].value;\n            }\n\
    \            assert(mass <= w && value == got.value && value == brute(brute, 0,\
    \ w));\n        }\n    }\n    for (int z = 0; z < 700; ++z) {\n        int n =\
    \ rnd(13);\n        std::vector<long long> a(n);\n        for (auto& x : a) x\
    \ = rnd(40) - 20;\n        MeetInMiddleSubsetSum index(a);\n        int l = rnd(70)\
    \ - 45, h = l + rnd(70);\n        unsigned ways = 0, exact = 0;\n        for (unsigned\
    \ m = 0; m < (1u << n); ++m) {\n            long long sum = 0;\n            for\
    \ (int i = 0; i < n; ++i) if (m >> i & 1) sum += a[i];\n            ways += l\
    \ <= sum && sum <= h;\n            exact += sum == l;\n        }\n        assert(ways\
    \ == index.count(l,h) && exact == index.count(l));\n        auto mask = index.find(l);\n\
    \        assert(bool(mask) == (exact != 0));\n        if (mask) {\n          \
    \  long long sum = 0;\n            for (int i = 0; i < n; ++i) if (*mask >> i\
    \ & 1) sum += a[i];\n            assert(sum == l);\n        }\n    }\n    MeetInMiddleSubsetSum\
    \ wide({inf,inf});\n    assert(wide.count(-inf-1,inf) == 3 && wide.count(inf)\
    \ == 2);\n    MeetInMiddleSubsetSum wide_neg({-inf-1,-inf-1});\n    assert(wide_neg.count(-inf-1,inf)\
    \ == 3 && wide_neg.count(-inf-1) == 2);\n    for (int z = 0; z < 300; ++z) {\n\
    \        const int n = 1 << rnd(9);\n        std::vector<long long> a(n);\n  \
    \      for (auto& x : a) x = rnd(41)-20;\n        for (bool sup : {false,true})\
    \ {\n            auto b = a;\n            subset_zeta(b, sup);\n            for\
    \ (int i = 0; i < n; ++i) {\n                long long sum = 0;\n            \
    \    for (int j = 0; j < n; ++j)\n                    if ((i & j) == (sup ? i\
    \ : j)) sum += a[j];\n                assert(b[i] == sum);\n            }\n  \
    \          subset_mobius(b, sup);\n            assert(a == b);\n        }\n  \
    \  }\n    for (int z = 0; z < 700; ++z) {\n        int base = 2 + rnd(15), n =\
    \ rnd(2200), mod = 1 + rnd(15), target = rnd(mod);\n        bool incl0 = rnd(2);\n\
    \        auto digits = [&](int x) {\n            std::vector<int> d;\n       \
    \     for (; x; x /= base) d.push_back(x % base);\n            std::reverse(d.begin(),\
    \ d.end());\n            return d;\n        };\n        auto next = [&](int s,\
    \ int d) { return d == 1 ? -1 : (s+d) % mod; };\n        auto accept = [&](int\
    \ s, bool begun) { return begun ? s == target : incl0; };\n        auto bound\
    \ = digits(n);\n        bound.insert(bound.begin(), rnd(4), 0);\n        long\
    \ long brute = incl0;\n        for (int i = 1; i <= n; ++i) {\n            auto\
    \ d = digits(i);\n            brute += std::find(d.begin(), d.end(), 1) == d.end()\
    \ &&\n                     std::accumulate(d.begin(), d.end(), 0) % mod == target;\n\
    \        }\n        assert(digit_dp<long long>(bound, base, mod, 0, next, accept)\
    \ == brute);\n    }\n}\n"
  dependsOn:
  - daily/dp/DigitDP.hpp
  - daily/dp/HeldKarp.hpp
  - daily/dp/Knapsack.hpp
  - daily/dp/MeetInMiddleSubsetSum.hpp
  - daily/dp/SubsetZeta.hpp
  isVerificationFile: false
  path: tests/daily_dp_toolkit.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dp_toolkit.cpp
layout: document
redirect_from:
- /library/tests/daily_dp_toolkit.cpp
- /library/tests/daily_dp_toolkit.cpp.html
title: tests/daily_dp_toolkit.cpp
---

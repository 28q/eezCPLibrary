---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BatchedFifoStackTranscript.hpp
    title: "\u4E8C\u3064\u306E\u30B9\u30BF\u30C3\u30AF\u3067 FIFO \u306E\u4E00\u62EC\
      \u633F\u5165\u30FB\u524A\u9664\u3092\u5B9F\u73FE\u3059\u308B\u64CD\u4F5C\u5217"
  - icon: ':warning:'
    path: daily/algorithm/CallerStepCircleElimination.hpp
    title: "\u73FE\u5728\u8981\u7D20\u306B\u4F9D\u5B58\u3059\u308B\u6B69\u6570\u306E\
      \u30E8\u30BB\u30D5\u30B9\u9806\u5217"
  - icon: ':warning:'
    path: daily/algorithm/CashLimitedWholeShareTrading.hpp
    title: "\u65E2\u77E5\u306E\u4FA1\u683C\u5217\u3092\u6574\u6570\u500B\u305A\u3064\
      \u58F2\u8CB7\u3057\u3066\u6700\u7D42\u73FE\u91D1\u3092\u6700\u5927\u5316\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/DyadicSheetAssemblySeams.hpp
    title: "\u4E8C\u8981\u7D20\u3092\u4E00\u4E0A\u4F4D\u30B5\u30A4\u30BA\u3078\u4F75\
      \u5408\u3059\u308B\u76EE\u6A19\u30B5\u30A4\u30BA\u306E\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/GeneratedDurationContestScore.hpp
    title: "\u6F38\u5316\u5F0F\u3067\u751F\u6210\u3057\u305F\u51E6\u7406\u6642\u9593\
      \u5217\u306E\u6700\u5927\u51E6\u7406\u4EF6\u6570\u3068\u6700\u5C0F\u5B8C\u4E86\
      \u6642\u523B\u7DCF\u548C"
  - icon: ':warning:'
    path: daily/algorithm/GracePeriodMachineReuse.hpp
    title: "\u7D42\u4E86\u3068\u6B21\u306E\u958B\u59CB\u306E\u9593\u9694\u5236\u7D04\
      \u4ED8\u304D\u533A\u9593\u30DE\u30C3\u30C1\u30F3\u30B0\u306E\u6700\u5927\u7D44\
      \u6570"
  - icon: ':warning:'
    path: daily/algorithm/HomogeneousDistrictBooths.hpp
    title: "\u5404\u7FA4\u3092\u5C02\u7528\u67A0\u306B\u5206\u5272\u3057\u3001\u6700\
      \u5927\u306E\u67A0\u30B5\u30A4\u30BA\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PairedRackLiftingThreshold.hpp
    title: "\u8907\u6570\u5217\u3067\u540C\u5024\u8981\u7D20\u3092\u96A3\u63A5\u3055\
      \u305B\u308B\u79FB\u52D5\u53EF\u80FD\u5024\u306E\u6700\u5927\u5024\u6700\u5C0F\
      \u5316"
  - icon: ':warning:'
    path: daily/algorithm/PartnerMicLineReplay.hpp
    title: "\u6574\u6570\u5BFE\u306E\u76F8\u65B9\u7167\u4F1A\u30FB\u73FE\u5728\u4F4D\
      \u7F6E\u79FB\u52D5\u30FB\u8981\u7D20\u306E\u5217\u672B\u307E\u305F\u306F\u76F8\
      \u65B9\u76F4\u5F8C\u3078\u306E\u79FB\u52D5"
  - icon: ':warning:'
    path: daily/algorithm/StationCapacityReportCheck.hpp
    title: "\u5BB9\u91CF\u4E0A\u9650\u4ED8\u304D\u5897\u6E1B\u30FB\u5F85\u6A5F\u8A18\
      \u9332\u306E\u521D\u56DE\u77DB\u76FE\u691C\u51FA"
  - icon: ':warning:'
    path: daily/algorithm/UncountedBallotMajority.hpp
    title: "\u56FA\u5B9A\u6210\u529F\u6570\u306B\u72EC\u7ACB\u30D9\u30EB\u30CC\u30FC\
      \u30A4\u8A66\u884C\u3092\u8FFD\u52A0\u3057\u305F\u904E\u534A\u6570\u78BA\u7387"
  - icon: ':warning:'
    path: daily/algorithm/WeightPricedBuyerLots.hpp
    title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u5272\u5F53\u306B\u3088\u308B\u91CD\
      \u307F\u3068\u5358\u4FA1\u306E\u7A4D\u306E\u7DCF\u548C\u6700\u5927\u5316"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/PartnerMicLineReplay.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PartnerMicLineReplay.hpp.html\n\
    #include <iterator>\n#include <list>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::vector<unsigned>,\
    \ std::vector<unsigned>>\npartner_mic_line_replay(unsigned pairs, std::string_view\
    \ commands) {\n    if (!pairs || pairs > 1000000)\n        throw std::invalid_argument(\"\
    pairs\");\n    std::list<unsigned> q;\n    std::vector<std::list<unsigned>::iterator>\
    \ at;\n    for (unsigned i = 0; i < 2 * pairs; ++i) {\n        q.push_back(i);\n\
    \        at.push_back(std::prev(q.end()));\n    }\n    auto cur = q.begin();\n\
    \    std::vector<unsigned> said;\n    for (auto c : commands) {\n        if (c\
    \ == 'P')\n            said.push_back(*cur ^ 1u);\n        else if (c == 'F')\
    \ {\n            if (cur == q.begin())\n                throw std::out_of_range(\"\
    front\");\n            --cur;\n        } else if (c == 'B') {\n            ++cur;\n\
    \            if (cur == q.end())\n                throw std::out_of_range(\"back\"\
    );\n        } else if (c == 'R' || c == 'C') {\n            auto old = cur;\n\
    \            if (++cur == q.end())\n                cur = q.begin();\n       \
    \     auto to = c == 'R' ? q.end() : std::next(at[*old ^ 1u]);\n            q.splice(to,\
    \ q, old);\n        } else\n            throw std::invalid_argument(\"command\"\
    );\n    }\n    return {said, {q.begin(), q.end()}};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/GeneratedDurationContestScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GeneratedDurationContestScore.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#line 9 \"daily/algorithm/GeneratedDurationContestScore.hpp\"\
    \n\nnamespace eez::daily {\ninline std::pair<std::uint64_t, std::uint32_t>\ngenerated_duration_contest_score(std::uint64_t\
    \ n, std::uint64_t time, std::uint32_t a, std::uint32_t b,\n                 \
    \                unsigned c, unsigned t, std::uint32_t mod = 1000000007) {\n \
    \   using U = std::uint64_t;\n    if (!c || c > 1000000 || !t || t > c || !mod)\n\
    \        throw std::invalid_argument(\"generator\");\n    std::vector<int> first(c\
    \ + 1, -1);\n    std::vector<unsigned> seq;\n    while (seq.size() < n && first[t]\
    \ < 0) {\n        first[t] = static_cast<int>(seq.size());\n        seq.push_back(t);\n\
    \        t = 1 + static_cast<unsigned>((U(a) * t + b) % c);\n    }\n    std::vector<U>\
    \ f(c + 1);\n    for (auto x : seq)\n        ++f[x];\n    if (seq.size() < n)\
    \ {\n        auto start = static_cast<std::size_t>(first[t]), len = seq.size()\
    \ - start;\n        U extra = n - seq.size();\n        for (auto i = start; i\
    \ < seq.size(); ++i)\n            f[seq[i]] += extra / len + (i - start < extra\
    \ % len);\n    }\n    U elapsed = 0, solved = 0, s = 0;\n    auto mul = [&](U\
    \ x, U y) { return (x % mod) * (y % mod) % mod; };\n    for (unsigned x = 1; x\
    \ <= c; ++x) {\n        U k = std::min(f[x], (time - elapsed) / x);\n        if\
    \ (!k)\n            continue;\n        auto u = k % 2 ? k : k / 2, v = k % 2 ?\
    \ k / 2 + 1 : k + 1;\n        s = (s + mul(k, elapsed) + mul(x, mul(u, v))) %\
    \ mod;\n        elapsed += k * x;\n        solved += k;\n    }\n    return {solved,\
    \ static_cast<std::uint32_t>(s)};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CashLimitedWholeShareTrading.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CashLimitedWholeShareTrading.hpp.html\n\
    #line 6 \"daily/algorithm/CashLimitedWholeShareTrading.hpp\"\n#include <limits>\n\
    #include <span>\n#line 9 \"daily/algorithm/CashLimitedWholeShareTrading.hpp\"\n\
    \nnamespace eez::daily {\ninline std::uint64_t cash_limited_whole_share_trading(std::span<const\
    \ std::uint32_t> p, std::uint64_t cash,\n                                    \
    \                  std::uint32_t cap) {\n    using U = std::uint64_t;\n    for\
    \ (auto x : p)\n        if (!x)\n            throw std::invalid_argument(\"zero\
    \ price\");\n    for (std::size_t i = 1; i < p.size(); ++i)\n        if (p[i]\
    \ > p[i - 1]) {\n            auto g = std::min<U>(cap, cash / p[i - 1]) * (p[i]\
    \ - p[i - 1]);\n            if (g > std::numeric_limits<U>::max() - cash)\n  \
    \              throw std::overflow_error(\"cash\");\n            cash += g;\n\
    \        }\n    return cash;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BatchedFifoStackTranscript.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BatchedFifoStackTranscript.hpp.html\n\
    #line 4 \"daily/algorithm/BatchedFifoStackTranscript.hpp\"\n#include <array>\n\
    #line 8 \"daily/algorithm/BatchedFifoStackTranscript.hpp\"\n#include <optional>\n\
    #line 13 \"daily/algorithm/BatchedFifoStackTranscript.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::array<std::uint64_t, 3>>>\nbatched_fifo_stack_transcript(std::span<const\
    \ std::pair<bool, std::uint64_t>> q) {\n    using U = std::uint64_t;\n    U in\
    \ = 0, out = 0;\n    std::vector<std::array<U, 3>> z;\n    for (std::size_t i\
    \ = 0; i < q.size(); ++i) {\n        auto [drop, k] = q[i];\n        if (!k)\n\
    \            continue;\n        if (drop) {\n            if (k > std::numeric_limits<U>::max()\
    \ - in - out)\n                throw std::overflow_error(\"stock\");\n       \
    \     in += k;\n            z.push_back({i, 0, k});\n            continue;\n \
    \       }\n        if (k > out && k - out > in)\n            return std::nullopt;\n\
    \        auto t = std::min(k, out);\n        if (t) {\n            z.push_back({i,\
    \ 2, t});\n            out -= t;\n            k -= t;\n        }\n        if (k)\
    \ {\n            z.push_back({i, 1, in});\n            out = in - k;\n       \
    \     in = 0;\n            z.push_back({i, 2, k});\n        }\n    }\n    return\
    \ z;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HomogeneousDistrictBooths.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousDistrictBooths.hpp.html\n\
    #line 8 \"daily/algorithm/HomogeneousDistrictBooths.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint32_t> homogeneous_district_booths(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \        std::uint64_t b) {\n    if (p.size() > 1000000)\n        throw std::length_error(\"\
    districts\");\n    if (p.empty()) {\n        if (b)\n            return std::nullopt;\n\
    \        return 0;\n    }\n    if (b < p.size())\n        return std::nullopt;\n\
    \    auto hi = *std::max_element(p.begin(), p.end());\n    unsigned lo = hi ?\
    \ 1 : 0;\n    while (lo < hi) {\n        auto m = lo + (hi - lo) / 2;\n      \
    \  std::uint64_t need = 0;\n        for (auto x : p)\n            need += x ?\
    \ (x - 1) / m + 1 : 1;\n        if (need <= b)\n            hi = m;\n        else\n\
    \            lo = m + 1;\n    }\n    return lo;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/UncountedBallotMajority.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UncountedBallotMajority.hpp.html\n\
    #line 7 \"daily/algorithm/UncountedBallotMajority.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::array<std::uint64_t, 3> uncounted_ballot_majority(unsigned total,\
    \ unsigned first,\n                                                          \
    \    unsigned second, unsigned percent) {\n    using U = std::uint64_t;\n    if\
    \ (U(first) + second > total || percent > 100)\n        throw std::invalid_argument(\"\
    ballot count\");\n    unsigned n = total - first - second;\n    if (n > 62)\n\
    \        throw std::length_error(\"remaining votes\");\n    std::vector<U> d(n\
    \ + 1);\n    d[0] = 1;\n    for (unsigned i = 1; i <= n; ++i)\n        for (unsigned\
    \ j = i; j; --j)\n            d[j] += d[j - 1];\n    U w = 0, all = U{1} << n;\n\
    \    for (unsigned j = 0; j <= n; ++j)\n        if (U(first) + j > total / 2)\n\
    \            w += d[j];\n    return {w, all, w > (all / 100) * percent + (all\
    \ % 100) * percent / 100};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/DyadicSheetAssemblySeams.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicSheetAssemblySeams.hpp.html\n\
    #line 4 \"daily/algorithm/DyadicSheetAssemblySeams.hpp\"\n#include <cmath>\n#line\
    \ 12 \"daily/algorithm/DyadicSheetAssemblySeams.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<long double, std::vector<std::uint64_t>>>\n\
    dyadic_sheet_assembly_seams(std::span<const std::uint64_t> a, std::span<const\
    \ long double> s) {\n    using U = std::uint64_t;\n    if (a.size() > 60 || a.size()\
    \ != s.size())\n        throw std::invalid_argument(\"sheets\");\n    for (auto\
    \ x : s)\n        if (!std::isfinite(x) || x < 0)\n            throw std::invalid_argument(\"\
    seam\");\n    U need = 1;\n    long double cost = 0;\n    std::vector<U> used(a.size());\n\
    \    for (std::size_t i = 0; i < a.size() && need; ++i) {\n        cost += s[i]\
    \ * need;\n        if (!std::isfinite(cost))\n            throw std::overflow_error(\"\
    seams\");\n        need *= 2;\n        used[i] = std::min(a[i], need);\n     \
    \   need -= used[i];\n    }\n    if (need)\n        return std::nullopt;\n   \
    \ return std::pair{cost, used};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/WeightPricedBuyerLots.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightPricedBuyerLots.hpp.html\n\
    #line 7 \"daily/algorithm/WeightPricedBuyerLots.hpp\"\n#include <numeric>\n#line\
    \ 13 \"daily/algorithm/WeightPricedBuyerLots.hpp\"\n\nnamespace eez::daily {\n\
    inline std::pair<std::uint64_t, std::vector<std::optional<std::size_t>>>\nweight_priced_buyer_lots(std::span<const\
    \ std::uint32_t> w,\n                         std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> b) {\n    using U = std::uint64_t;\n    std::vector<std::size_t>\
    \ p(w.size()), q(b.size());\n    std::iota(p.begin(), p.end(), std::size_t{});\n\
    \    std::iota(q.begin(), q.end(), std::size_t{});\n    std::sort(p.begin(), p.end(),\
    \ [&](auto i, auto j) { return w[i] > w[j]; });\n    std::sort(q.begin(), q.end(),\
    \ [&](auto i, auto j) { return b[i].second > b[j].second; });\n    std::vector<std::optional<std::size_t>>\
    \ who(w.size());\n    U z = 0;\n    std::size_t t = 0;\n    for (auto j : q)\n\
    \        for (unsigned i = 0; i < b[j].first && t < p.size(); ++i) {\n       \
    \     auto x = p[t++];\n            auto d = U(w[x]) * b[j].second;\n        \
    \    if (d > std::numeric_limits<U>::max() - z)\n                throw std::overflow_error(\"\
    sale\");\n            z += d;\n            who[x] = j;\n        }\n    return\
    \ {z, who};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PairedRackLiftingThreshold.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRackLiftingThreshold.hpp.html\n\
    #line 5 \"daily/algorithm/PairedRackLiftingThreshold.hpp\"\n#include <map>\n#line\
    \ 8 \"daily/algorithm/PairedRackLiftingThreshold.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t paired_rack_lifting_threshold(const std::vector<std::vector<std::uint32_t>>\
    \ &r) {\n    std::map<std::uint32_t, unsigned> f;\n    std::uint32_t hi = 0;\n\
    \    for (auto &v : r)\n        for (auto x : v) {\n            if (!x || ++f[x]\
    \ > 2)\n                throw std::invalid_argument(\"weight multiplicity\");\n\
    \            hi = std::max(hi, x);\n        }\n    for (auto [x, c] : f) {\n \
    \       (void)x;\n        if (c != 2)\n            throw std::invalid_argument(\"\
    weight multiplicity\");\n    }\n    auto good = [&](auto t) {\n        for (auto\
    \ &v : r) {\n            std::uint32_t prev = 0;\n            for (auto x : v)\n\
    \                if (x > t) {\n                    if (!prev)\n              \
    \          prev = x;\n                    else if (prev != x)\n              \
    \          return false;\n                    else\n                        prev\
    \ = 0;\n                }\n            if (prev)\n                return false;\n\
    \        }\n        return true;\n    };\n    std::uint32_t lo = 0;\n    while\
    \ (lo < hi) {\n        auto m = lo + (hi - lo) / 2;\n        if (good(m))\n  \
    \          hi = m;\n        else\n            lo = m + 1;\n    }\n    return lo;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CallerStepCircleElimination.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/CallerStepCircleElimination.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 9 \"daily/algorithm/CallerStepCircleElimination.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::size_t> caller_step_circle_elimination(std::span<const\
    \ std::uint64_t> a,\n                                                        \
    \       std::size_t start = 0) {\n    auto n = a.size();\n    if (!n || n > 1000000\
    \ || start >= n)\n        throw std::invalid_argument(\"circle\");\n    for (auto\
    \ x : a)\n        if (!x)\n            throw std::invalid_argument(\"zero step\"\
    );\n    FenwickTree<int> alive(std::vector<int>(n, 1));\n    std::vector<std::size_t>\
    \ z;\n    auto r = start;\n    for (auto m = n; m > 1; --m) {\n        auto i\
    \ = alive.lower_bound(static_cast<int>(r + 1));\n        auto at = (r + (a[i]\
    \ - 1) % m) % m;\n        auto j = alive.lower_bound(static_cast<int>(at + 1));\n\
    \        alive.add(j, -1);\n        z.push_back(j);\n        r = at % (m - 1);\n\
    \    }\n    z.push_back(alive.lower_bound(1));\n    return z;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/StationCapacityReportCheck.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationCapacityReportCheck.hpp.html\n\
    #line 8 \"daily/algorithm/StationCapacityReportCheck.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::size_t>\nstation_capacity_report_check(std::uint64_t\
    \ cap, std::span<const std::array<std::uint64_t, 3>> r) {\n    std::uint64_t s\
    \ = 0;\n    for (std::size_t i = 0; i < r.size(); ++i) {\n        auto [leave,\
    \ enter, wait] = r[i];\n        if (leave > s || enter > cap - (s - leave))\n\
    \            return i;\n        s = s - leave + enter;\n        if ((wait && s\
    \ < cap) || (i + 1 == r.size() && (s || wait)))\n            return i;\n    }\n\
    \    return std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/GracePeriodMachineReuse.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/GracePeriodMachineReuse.hpp.html\n\
    #line 6 \"daily/algorithm/GracePeriodMachineReuse.hpp\"\n#include <functional>\n\
    #include <queue>\n#line 11 \"daily/algorithm/GracePeriodMachineReuse.hpp\"\n\n\
    namespace eez::daily {\ninline std::size_t grace_period_machine_reuse(std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>> visits,\n                                              std::uint32_t\
    \ grace) {\n    using U = std::uint64_t;\n    std::sort(visits.begin(), visits.end());\n\
    \    std::priority_queue<U, std::vector<U>, std::greater<>> q;\n    std::size_t\
    \ z = 0;\n    for (auto [a, d] : visits) {\n        if (!d)\n            throw\
    \ std::invalid_argument(\"zero duration\");\n        while (!q.empty() && q.top()\
    \ + grace < a)\n            q.pop();\n        if (!q.empty() && q.top() <= a)\
    \ {\n            ++z;\n            q.pop();\n        }\n        q.push(U(a) +\
    \ d);\n    }\n    return z;\n}\n} // namespace eez::daily\n#line 16 \"tests/multiset_expansion_34_samples.cpp\"\
    \n#include <cassert>\n#line 20 \"tests/multiset_expansion_34_samples.cpp\"\n#include\
    \ <deque>\n#line 22 \"tests/multiset_expansion_34_samples.cpp\"\n#include <iomanip>\n\
    #include <iostream>\n#line 30 \"tests/multiset_expansion_34_samples.cpp\"\n#include\
    \ <random>\n#include <set>\n#line 34 \"tests/multiset_expansion_34_samples.cpp\"\
    \n#include <string>\n#include <tuple>\n#line 38 \"tests/multiset_expansion_34_samples.cpp\"\
    \nusing namespace std;\nusing namespace eez::daily;\nusing U = uint64_t;\nusing\
    \ W = uint32_t;\nint main(int argc, char **argv) {\n    if (argc != 2)\n     \
    \   return 1;\n    string id = argv[1];\n    cout << setprecision(16);\n    if\
    \ (id == \"ka_congaline\") {\n        unsigned n, m;\n        cin >> n >> m;\n\
    \        vector<string> names(2 * n);\n        for (auto &s : names)\n       \
    \     cin >> s;\n        string c;\n        cin >> c;\n        auto z = partner_mic_line_replay(n,\
    \ c);\n        for (auto i : z.first)\n            cout << names[i] << \" \";\n\
    \        for (auto i : z.second)\n            cout << names[i] << \" \";\n   \
    \     return 0;\n    }\n    if (id == \"ka_pikemaneasy\") {\n        U n, t;\n\
    \        unsigned a, b, c, x;\n        cin >> n >> t >> a >> b >> c >> x;\n  \
    \      auto z = generated_duration_contest_score(n, t, a, b, c, x);\n        cout\
    \ << z.first << \" \" << z.second;\n        return 0;\n    }\n    if (id == \"\
    ka_stockbroker\") {\n        unsigned n;\n        cin >> n;\n        vector<W>\
    \ a(n);\n        for (auto &x : a)\n            cin >> x;\n        cout << cash_limited_whole_share_trading(a,\
    \ 100, 100000);\n        return 0;\n    }\n    if (id == \"ka_restaurant\") {\n\
    \        unsigned n;\n        while (cin >> n && n) {\n            vector<pair<bool,\
    \ U>> q;\n            for (unsigned i = 0; i < n; ++i) {\n                string\
    \ t;\n                U k;\n                cin >> t >> k;\n                q.emplace_back(t\
    \ == \"DROP\", k);\n            }\n            auto z = batched_fifo_stack_transcript(q);\n\
    \            for (auto [i, a, k] : z.value()) {\n                (void)i;\n  \
    \              cout << (a == 0 ? \"DROP 2 \" : a == 1 ? \"MOVE 2->1 \" : \"TAKE\
    \ 1 \") << k << \" \";\n            }\n        }\n        return 0;\n    }\n \
    \   if (id == \"ka_ballotboxes\") {\n        int n, b;\n        while (cin >>\
    \ n >> b && n != -1) {\n            vector<W> a(n);\n            for (auto &x\
    \ : a)\n                cin >> x;\n            cout << *homogeneous_district_booths(a,\
    \ b) << \" \";\n        }\n        return 0;\n    }\n    if (id == \"ka_election\"\
    ) {\n        unsigned t;\n        cin >> t;\n        while (t--) {\n         \
    \   unsigned n, a, b, p;\n            cin >> n >> a >> b >> p;\n            auto\
    \ z = uncounted_ballot_majority(n, a, b, p);\n            cout << (z[2]    ? \"\
    GET A CRATE OF CHAMPAGNE FROM THE BASEMENT!\"\n                     : !z[0] ?\
    \ \"RECOUNT!\"\n                             : \"PATIENCE, EVERYONE!\")\n    \
    \             << \" \";\n        }\n        return 0;\n    }\n    if (id == \"\
    ka_a1paper\") {\n        unsigned n;\n        cin >> n;\n        vector<U> a(n\
    \ - 1);\n        vector<long double> s(n - 1);\n        for (unsigned i = 0; i\
    \ < n - 1; ++i) {\n            cin >> a[i];\n            s[i] = pow(2.L, -0.75L\
    \ - i * 0.5L);\n        }\n        auto z = dyadic_sheet_assembly_seams(a, s);\n\
    \        cout << (z ? z->first : -1);\n        return 0;\n    }\n    if (id ==\
    \ \"ka_fishmongers\") {\n        unsigned n, m;\n        cin >> n >> m;\n    \
    \    vector<W> w(n);\n        for (auto &x : w)\n            cin >> x;\n     \
    \   vector<pair<W, W>> p(m);\n        for (auto &[a, b] : p)\n            cin\
    \ >> a >> b;\n        cout << weight_priced_buyer_lots(w, p).first;\n        return\
    \ 0;\n    }\n    if (id == \"ka_freeweights\") {\n        unsigned n;\n      \
    \  cin >> n;\n        vector<vector<W>> r(2, vector<W>(n));\n        for (auto\
    \ &v : r)\n            for (auto &x : v)\n                cin >> x;\n        cout\
    \ << paired_rack_lifting_threshold(r);\n        return 0;\n    }\n    if (id ==\
    \ \"ka_musicalchairs\") {\n        unsigned n;\n        cin >> n;\n        vector<U>\
    \ a(n);\n        for (auto &x : a)\n            cin >> x;\n        cout << 1 +\
    \ caller_step_circle_elimination(a).back();\n        return 0;\n    }\n    if\
    \ (id == \"ka_trainpassengers\") {\n        unsigned c, n;\n        cin >> c >>\
    \ n;\n        vector<array<U, 3>> a(n);\n        for (auto &v : a)\n         \
    \   for (auto &x : v)\n                cin >> x;\n        cout << (station_capacity_report_check(c,\
    \ a) ? \"impossible\" : \"possible\");\n        return 0;\n    }\n    if (id ==\
    \ \"ka_workstations\") {\n        unsigned n, g;\n        cin >> n >> g;\n   \
    \     vector<pair<W, W>> v(n);\n        for (auto &[a, d] : v)\n            cin\
    \ >> a >> d;\n        cout << grace_period_machine_reuse(v, g);\n        return\
    \ 0;\n    }\n    return 2;\n}\n"
  code: "#include \"daily/algorithm/PartnerMicLineReplay.hpp\"\n#include \"daily/algorithm/GeneratedDurationContestScore.hpp\"\
    \n#include \"daily/algorithm/CashLimitedWholeShareTrading.hpp\"\n#include \"daily/algorithm/BatchedFifoStackTranscript.hpp\"\
    \n#include \"daily/algorithm/HomogeneousDistrictBooths.hpp\"\n#include \"daily/algorithm/UncountedBallotMajority.hpp\"\
    \n#include \"daily/algorithm/DyadicSheetAssemblySeams.hpp\"\n#include \"daily/algorithm/WeightPricedBuyerLots.hpp\"\
    \n#include \"daily/algorithm/PairedRackLiftingThreshold.hpp\"\n#include \"daily/algorithm/CallerStepCircleElimination.hpp\"\
    \n#include \"daily/algorithm/StationCapacityReportCheck.hpp\"\n#include \"daily/algorithm/GracePeriodMachineReuse.hpp\"\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cmath>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n#include\
    \ <functional>\n#include <iomanip>\n#include <iostream>\n#include <limits>\n#include\
    \ <list>\n#include <map>\n#include <numeric>\n#include <optional>\n#include <queue>\n\
    #include <random>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <string>\n#include <tuple>\n#include <utility>\n#include <vector>\nusing namespace\
    \ std;\nusing namespace eez::daily;\nusing U = uint64_t;\nusing W = uint32_t;\n\
    int main(int argc, char **argv) {\n    if (argc != 2)\n        return 1;\n   \
    \ string id = argv[1];\n    cout << setprecision(16);\n    if (id == \"ka_congaline\"\
    ) {\n        unsigned n, m;\n        cin >> n >> m;\n        vector<string> names(2\
    \ * n);\n        for (auto &s : names)\n            cin >> s;\n        string\
    \ c;\n        cin >> c;\n        auto z = partner_mic_line_replay(n, c);\n   \
    \     for (auto i : z.first)\n            cout << names[i] << \" \";\n       \
    \ for (auto i : z.second)\n            cout << names[i] << \" \";\n        return\
    \ 0;\n    }\n    if (id == \"ka_pikemaneasy\") {\n        U n, t;\n        unsigned\
    \ a, b, c, x;\n        cin >> n >> t >> a >> b >> c >> x;\n        auto z = generated_duration_contest_score(n,\
    \ t, a, b, c, x);\n        cout << z.first << \" \" << z.second;\n        return\
    \ 0;\n    }\n    if (id == \"ka_stockbroker\") {\n        unsigned n;\n      \
    \  cin >> n;\n        vector<W> a(n);\n        for (auto &x : a)\n           \
    \ cin >> x;\n        cout << cash_limited_whole_share_trading(a, 100, 100000);\n\
    \        return 0;\n    }\n    if (id == \"ka_restaurant\") {\n        unsigned\
    \ n;\n        while (cin >> n && n) {\n            vector<pair<bool, U>> q;\n\
    \            for (unsigned i = 0; i < n; ++i) {\n                string t;\n \
    \               U k;\n                cin >> t >> k;\n                q.emplace_back(t\
    \ == \"DROP\", k);\n            }\n            auto z = batched_fifo_stack_transcript(q);\n\
    \            for (auto [i, a, k] : z.value()) {\n                (void)i;\n  \
    \              cout << (a == 0 ? \"DROP 2 \" : a == 1 ? \"MOVE 2->1 \" : \"TAKE\
    \ 1 \") << k << \" \";\n            }\n        }\n        return 0;\n    }\n \
    \   if (id == \"ka_ballotboxes\") {\n        int n, b;\n        while (cin >>\
    \ n >> b && n != -1) {\n            vector<W> a(n);\n            for (auto &x\
    \ : a)\n                cin >> x;\n            cout << *homogeneous_district_booths(a,\
    \ b) << \" \";\n        }\n        return 0;\n    }\n    if (id == \"ka_election\"\
    ) {\n        unsigned t;\n        cin >> t;\n        while (t--) {\n         \
    \   unsigned n, a, b, p;\n            cin >> n >> a >> b >> p;\n            auto\
    \ z = uncounted_ballot_majority(n, a, b, p);\n            cout << (z[2]    ? \"\
    GET A CRATE OF CHAMPAGNE FROM THE BASEMENT!\"\n                     : !z[0] ?\
    \ \"RECOUNT!\"\n                             : \"PATIENCE, EVERYONE!\")\n    \
    \             << \" \";\n        }\n        return 0;\n    }\n    if (id == \"\
    ka_a1paper\") {\n        unsigned n;\n        cin >> n;\n        vector<U> a(n\
    \ - 1);\n        vector<long double> s(n - 1);\n        for (unsigned i = 0; i\
    \ < n - 1; ++i) {\n            cin >> a[i];\n            s[i] = pow(2.L, -0.75L\
    \ - i * 0.5L);\n        }\n        auto z = dyadic_sheet_assembly_seams(a, s);\n\
    \        cout << (z ? z->first : -1);\n        return 0;\n    }\n    if (id ==\
    \ \"ka_fishmongers\") {\n        unsigned n, m;\n        cin >> n >> m;\n    \
    \    vector<W> w(n);\n        for (auto &x : w)\n            cin >> x;\n     \
    \   vector<pair<W, W>> p(m);\n        for (auto &[a, b] : p)\n            cin\
    \ >> a >> b;\n        cout << weight_priced_buyer_lots(w, p).first;\n        return\
    \ 0;\n    }\n    if (id == \"ka_freeweights\") {\n        unsigned n;\n      \
    \  cin >> n;\n        vector<vector<W>> r(2, vector<W>(n));\n        for (auto\
    \ &v : r)\n            for (auto &x : v)\n                cin >> x;\n        cout\
    \ << paired_rack_lifting_threshold(r);\n        return 0;\n    }\n    if (id ==\
    \ \"ka_musicalchairs\") {\n        unsigned n;\n        cin >> n;\n        vector<U>\
    \ a(n);\n        for (auto &x : a)\n            cin >> x;\n        cout << 1 +\
    \ caller_step_circle_elimination(a).back();\n        return 0;\n    }\n    if\
    \ (id == \"ka_trainpassengers\") {\n        unsigned c, n;\n        cin >> c >>\
    \ n;\n        vector<array<U, 3>> a(n);\n        for (auto &v : a)\n         \
    \   for (auto &x : v)\n                cin >> x;\n        cout << (station_capacity_report_check(c,\
    \ a) ? \"impossible\" : \"possible\");\n        return 0;\n    }\n    if (id ==\
    \ \"ka_workstations\") {\n        unsigned n, g;\n        cin >> n >> g;\n   \
    \     vector<pair<W, W>> v(n);\n        for (auto &[a, d] : v)\n            cin\
    \ >> a >> d;\n        cout << grace_period_machine_reuse(v, g);\n        return\
    \ 0;\n    }\n    return 2;\n}\n"
  dependsOn:
  - daily/algorithm/PartnerMicLineReplay.hpp
  - daily/algorithm/GeneratedDurationContestScore.hpp
  - daily/algorithm/CashLimitedWholeShareTrading.hpp
  - daily/algorithm/BatchedFifoStackTranscript.hpp
  - daily/algorithm/HomogeneousDistrictBooths.hpp
  - daily/algorithm/UncountedBallotMajority.hpp
  - daily/algorithm/DyadicSheetAssemblySeams.hpp
  - daily/algorithm/WeightPricedBuyerLots.hpp
  - daily/algorithm/PairedRackLiftingThreshold.hpp
  - daily/algorithm/CallerStepCircleElimination.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/algorithm/StationCapacityReportCheck.hpp
  - daily/algorithm/GracePeriodMachineReuse.hpp
  isVerificationFile: false
  path: tests/multiset_expansion_34_samples.cpp
  requiredBy: []
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/multiset_expansion_34_samples.cpp
layout: document
redirect_from:
- /library/tests/multiset_expansion_34_samples.cpp
- /library/tests/multiset_expansion_34_samples.cpp.html
title: tests/multiset_expansion_34_samples.cpp
---

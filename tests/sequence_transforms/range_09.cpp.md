---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AlternatingEndConsumption.hpp
    title: "\u76F4\u524D\u306E\u524A\u9664\u533A\u9593\u548C\u3092\u8D85\u3048\u308B\
      \u6700\u77ED\u533A\u9593\u306E\u5DE6\u53F3\u4EA4\u4E92\u524A\u9664\u5217"
  - icon: ':warning:'
    path: daily/algorithm/BudgetedBufferResizing.hpp
    title: "\u5BB9\u91CF\u5909\u66F4\u56DE\u6570\u3092\u5236\u9650\u3057\u305F\u533A\
      \u9593\u6700\u5927\u5024\u3068\u5143\u5024\u306E\u5DEE\u306E\u6700\u5C0F\u7DCF\
      \u548C"
  - icon: ':warning:'
    path: daily/algorithm/EndRemovalTargetSum.hpp
    title: "\u4E21\u7AEF\u304B\u3089\u53D6\u3063\u305F\u5408\u8A08\u3092\u6307\u5B9A\
      \u5024\u306B\u5408\u308F\u305B\u308B"
  - icon: ':warning:'
    path: daily/algorithm/EqualCyclicWindowSumEdits.hpp
    title: "\u5168\u3066\u306E\u5186\u74B0\u7A93\u306E\u548C\u3092\u5358\u4F4D\u7DE8\
      \u96C6\u3067\u7B49\u3057\u304F\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/MaximumMountainUnderCaps.hpp
    title: "\u5358\u4F4D\u6E1B\u7B97\u3067\u5C71\u578B\u306B\u76F4\u3059\u7DCF\u624B\
      \u6570\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/NondecreasingSegmentSumMerges.hpp
    title: "\u96A3\u63A5\u8981\u7D20\u3092\u52A0\u7B97\u7D50\u5408\u3057\u3066\u6700\
      \u9577\u306E\u975E\u6E1B\u5C11\u5217\u3092\u6B8B\u3059"
  - icon: ':warning:'
    path: daily/algorithm/SuffixHalvingKeyPlan.hpp
    title: "\u73FE\u5728\u5024\u304B\u3089\u5B9A\u6570\u6E1B\u7B97\u3057\u3066\u53D6\
      \u5F97\u3059\u308B\u304B\u63A5\u5C3E\u8F9E\u3092\u534A\u6E1B\u3057\u3066\u53D6\
      \u5F97\u3059\u308B\u7DCF\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/ThreeBlockDifferenceErasure.hpp
    title: "3N \u500B\u304B\u3089 N \u500B\u6D88\u3057\u3066\u6B8B\u308B\u524D\u534A\
      \u3068\u5F8C\u534A\u306E\u548C\u306E\u5DEE\u3092\u6700\u5C0F\u5316\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/WeightedUnequalPairRetention.hpp
    title: "\u96A3\u63A5\u4E8C\u500B\u305A\u3064\u304C\u7570\u306A\u308B\u5217\u3078\
      \u6700\u5C0F\u8CBB\u7528\u3067\u9593\u5F15\u304F"
  - icon: ':warning:'
    path: daily/algorithm/ZeroBounceClearStarts.hpp
    title: "\u6B63\u5024\u306E\u6E1B\u7B97\u3068\u65B9\u5411\u53CD\u8EE2\u3067\u5168\
      \u50240\u306B\u3059\u308B\u958B\u59CB\u4F4D\u7F6E\u3068\u65B9\u5411"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/ZeroBounceClearStarts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroBounceClearStarts.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ZeroBounceStart {\n    std::size_t index;\n    int direction;\n};\n\
    // Start on 0. Move over 0, and on a positive cell decrement once and reverse\
    \ before moving.\ninline std::optional<std::vector<ZeroBounceStart>>\nzero_bounce_clear_starts(std::span<const\
    \ int> p) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"bounce length\");\n    std::int64_t l = 0,\
    \ r = 0;\n    for (int x : p) {\n        if (x < 0)\n            return std::nullopt;\n\
    \        r += x;\n    }\n    std::vector<ZeroBounceStart> out;\n    for (std::size_t\
    \ i = 0; i < p.size(); ++i) {\n        r -= p[i];\n        if (!p[i]) {\n    \
    \        if (l == r || l == r + 1)\n                out.push_back({i, -1});\n\
    \            if (l == r || r == l + 1)\n                out.push_back({i, 1});\n\
    \        }\n        l += p[i];\n    }\n    return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/WeightedUnequalPairRetention.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedUnequalPairRetention.hpp.html\n\
    #include <algorithm>\n#line 8 \"daily/algorithm/WeightedUnequalPairRetention.hpp\"\
    \n#include <set>\n#line 11 \"daily/algorithm/WeightedUnequalPairRetention.hpp\"\
    \n#include <utility>\n#line 13 \"daily/algorithm/WeightedUnequalPairRetention.hpp\"\
    \n\nnamespace eez::daily {\nstruct UnequalRetentionPlan {\n    std::uint64_t deleted_cost;\n\
    \    std::vector<std::size_t> kept;\n};\n// Keep an even subsequence with distinct\
    \ values inside every consecutive PAIR.\ninline std::optional<UnequalRetentionPlan>\n\
    weighted_unequal_pair_retention(std::span<const int> p, std::span<const std::uint32_t>\
    \ cost) {\n    if (p.size() != cost.size())\n        return std::nullopt;\n  \
    \  if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"retention length\");\n    using U = std::uint64_t;\n   \
    \ const int n = int(p.size());\n    std::vector<int> keys(p.begin(), p.end());\n\
    \    std::sort(keys.begin(), keys.end());\n    keys.erase(std::unique(keys.begin(),\
    \ keys.end()), keys.end());\n    std::vector<std::pair<U, int>> open(keys.size(),\
    \ {0, -1});\n    std::set<std::pair<U, int>> sorted;\n    U closed = 0, total\
    \ = 0;\n    int last = -1;\n    std::vector<int> parent(n, -1), link(n, -1);\n\
    \    std::vector<std::pair<int, int>> pairs;\n    for (int i = 0; i < n; ++i)\
    \ {\n        const int c = int(std::lower_bound(keys.begin(), keys.end(), p[i])\
    \ - keys.begin());\n        const U old = closed;\n        const int prev = last;\n\
    \        total += cost[i];\n        auto it = sorted.rbegin();\n        if (it\
    \ != sorted.rend() && it->second == c)\n            ++it;\n        if (it != sorted.rend()\
    \ && it->first + cost[i] > closed) {\n            const int a = open[it->second].second;\n\
    \            closed = it->first + cost[i];\n            last = int(pairs.size());\n\
    \            pairs.emplace_back(a, i);\n            parent[last] = link[a];\n\
    \        }\n        const auto [s, j] = open[c];\n        if (j < 0 || old + cost[i]\
    \ > s) {\n            if (j >= 0) {\n                sorted.erase({s, c});\n \
    \           }\n            open[c] = {old + cost[i], i};\n            link[i]\
    \ = prev;\n            sorted.emplace(open[c].first, c);\n        }\n    }\n \
    \   std::vector<std::size_t> kept;\n    for (int j = last; j >= 0; j = parent[j])\
    \ {\n        kept.push_back(std::size_t(pairs[j].second));\n        kept.push_back(std::size_t(pairs[j].first));\n\
    \    }\n    std::reverse(kept.begin(), kept.end());\n    return UnequalRetentionPlan{total\
    \ - closed, kept};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SuffixHalvingKeyPlan.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixHalvingKeyPlan.hpp.html\n\
    #line 4 \"daily/algorithm/SuffixHalvingKeyPlan.hpp\"\n#include <array>\n#line\
    \ 12 \"daily/algorithm/SuffixHalvingKeyPlan.hpp\"\n\nnamespace eez::daily {\n\
    struct SuffixKeyPlan {\n    std::int64_t gain;\n    std::vector<bool> halves;\n\
    };\n// Process chests left to right. A paid key collects the current amount minus\
    \ price;\n// a free key first halves this and all subsequent chests (round down),\
    \ then collects.\ninline std::optional<SuffixKeyPlan> suffix_halving_key_plan(std::span<const\
    \ int> p, int price) {\n    if (price < 0)\n        return std::nullopt;\n   \
    \ for (int x : p)\n        if (x < 0)\n            return std::nullopt;\n    if\
    \ (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    chest length\");\n    std::array<std::int64_t, 32> next{};\n    std::vector<std::uint32_t>\
    \ choice(p.size());\n    for (auto j = p.size(); j > 0;) {\n        --j;\n   \
    \     auto row = next;\n        for (int h = 0; h <= 31; ++h) {\n            const\
    \ int step = std::min(31, h + 1);\n            const auto paid = next[h] + (p[j]\
    \ >> h) - price;\n            const auto free = next[step] + (p[j] >> step);\n\
    \            if (free > paid) {\n                row[h] = free;\n            \
    \    choice[j] |= (std::uint32_t(1) << h);\n            } else\n             \
    \   row[h] = paid;\n        }\n        next = row;\n    }\n    SuffixKeyPlan out{next[0],\
    \ {}};\n    int h = 0;\n    for (auto c : choice) {\n        const bool b = ((c\
    \ >> h) & 1) != 0;\n        out.halves.push_back(b);\n        if (b)\n       \
    \     h = std::min(31, h + 1);\n    }\n    return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/AlternatingEndConsumption.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingEndConsumption.hpp.html\n\
    #line 10 \"daily/algorithm/AlternatingEndConsumption.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct EndConsumptionTurn {\n    std::size_t left, right;\n    bool from_left;\n\
    \    std::int64_t amount;\n};\n// Alternate taking a shortest nonempty prefix/suffix\
    \ whose mass exceeds the last\n// turn's mass, or all remaining entries if that\
    \ threshold cannot be exceeded.\ninline std::optional<std::vector<EndConsumptionTurn>>\n\
    alternating_end_consumption(std::span<const int> p) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"candy length\");\n    for (int x : p)\n   \
    \     if (x <= 0)\n            return std::nullopt;\n    std::vector<EndConsumptionTurn>\
    \ out;\n    std::size_t l = 0, r = p.size();\n    std::int64_t last = 0;\n   \
    \ bool left = true;\n    while (l < r) {\n        const auto a = l, b = r;\n \
    \       std::int64_t sum = 0;\n        do {\n            sum += left ? p[l++]\
    \ : p[--r];\n        } while (l < r && sum <= last);\n        out.push_back({left\
    \ ? a : r, left ? l : b, left, sum});\n        last = sum;\n        left = !left;\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/EndRemovalTargetSum.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/EndRemovalTargetSum.hpp.html\n\
    #line 7 \"daily/algorithm/EndRemovalTargetSum.hpp\"\n#include <map>\n#line 11\
    \ \"daily/algorithm/EndRemovalTargetSum.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ TargetEndRemovals {\n    std::size_t left_count, right_count;\n};\n// Remove\
    \ from either end so the sum REMOVED equals target; minimize the number removed.\n\
    inline std::optional<TargetEndRemovals> end_removal_target_sum(std::span<const\
    \ int> p,\n                                                               std::int64_t\
    \ target) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"end removal length\");\n    std::int64_t positive\
    \ = 0, negative = 0;\n    for (int x : p) {\n        if (x >= 0)\n           \
    \ positive += x;\n        else\n            negative += x;\n    }\n    if (target\
    \ < negative || target > positive)\n        return std::nullopt;\n    const auto\
    \ need = positive + negative - target;\n    std::map<std::int64_t, std::size_t>\
    \ first;\n    std::optional<TargetEndRemovals> ans;\n    std::size_t best = 0;\n\
    \    std::int64_t sum = 0;\n    for (std::size_t r = 0;; ++r) {\n        first.try_emplace(sum,\
    \ r);\n        auto it = first.find(sum - need);\n        if (it != first.end()\
    \ && (!ans || r - it->second > best)) {\n            best = r - it->second;\n\
    \            ans = TargetEndRemovals{it->second, p.size() - r};\n        }\n \
    \       if (r == p.size())\n            break;\n        sum += p[r];\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ThreeBlockDifferenceErasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeBlockDifferenceErasure.hpp.html\n\
    #line 6 \"daily/algorithm/ThreeBlockDifferenceErasure.hpp\"\n#include <functional>\n\
    #line 9 \"daily/algorithm/ThreeBlockDifferenceErasure.hpp\"\n#include <queue>\n\
    #line 14 \"daily/algorithm/ThreeBlockDifferenceErasure.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ThreeBlockErasurePlan {\n    std::int64_t difference;\n    std::vector<std::size_t>\
    \ kept;\n};\n// Delete n of 3n ordered entries. Minimize first retained n sum\
    \ minus last retained n sum.\ninline std::optional<ThreeBlockErasurePlan> three_block_difference_erasure(std::span<const\
    \ int> p) {\n    if (p.size() % 3)\n        return std::nullopt;\n    if (p.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    three block length\");\n    const int n = int(p.size() / 3);\n    if (!n)\n  \
    \      return ThreeBlockErasurePlan{0, {}};\n    using Item = std::pair<int, int>;\n\
    \    std::priority_queue<Item> left;\n    std::priority_queue<Item, std::vector<Item>,\
    \ std::greater<Item>> right;\n    std::vector<std::int64_t> small(n + 1), large(n\
    \ + 1);\n    std::int64_t a = 0, b = 0;\n    for (int i = 0; i < 2 * n; ++i) {\n\
    \        left.emplace(p[i], i);\n        a += p[i];\n        if (int(left.size())\
    \ > n) {\n            a -= left.top().first;\n            left.pop();\n      \
    \  }\n        if (i + 1 >= n)\n            small[i + 1 - n] = a;\n    }\n    for\
    \ (int i = 3 * n - 1; i >= n; --i) {\n        right.emplace(p[i], i);\n      \
    \  b += p[i];\n        if (int(right.size()) > n) {\n            b -= right.top().first;\n\
    \            right.pop();\n        }\n        if (i <= 2 * n)\n            large[i\
    \ - n] = b;\n    }\n    int cut = n;\n    std::int64_t opt = small[0] - large[0];\n\
    \    for (int j = 1; j <= n; ++j)\n        if (small[j] - large[j] < opt) {\n\
    \            cut = n + j;\n            opt = small[j] - large[j];\n        }\n\
    \    std::vector<int> u, v;\n    for (int i = 0; i < cut; ++i)\n        u.push_back(i);\n\
    \    for (int i = cut; i < 3 * n; ++i)\n        v.push_back(i);\n    std::sort(u.begin(),\
    \ u.end(), [&](int x, int y) { return Item{p[x], x} < Item{p[y], y}; });\n   \
    \ std::sort(v.begin(), v.end(), [&](int x, int y) { return Item{p[x], x} > Item{p[y],\
    \ y}; });\n    u.resize(n);\n    v.resize(n);\n    u.insert(u.end(), v.begin(),\
    \ v.end());\n    std::sort(u.begin(), u.end());\n    return ThreeBlockErasurePlan{opt,\
    \ {u.begin(), u.end()}};\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/NondecreasingSegmentSumMerges.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingSegmentSumMerges.hpp.html\n\
    #line 12 \"daily/algorithm/NondecreasingSegmentSumMerges.hpp\"\n\nnamespace eez::daily\
    \ {\n// Merge consecutive positive values by addition; retain as many nondecreasing\n\
    // block sums as possible. Returns half-open end indices in order.\ninline std::optional<std::vector<std::size_t>>\n\
    nondecreasing_segment_sum_merges(std::span<const int> p, std::size_t budget =\
    \ 4'000'000) {\n    for (int x : p)\n        if (x <= 0)\n            return std::nullopt;\n\
    \    if (p.empty())\n        return std::vector<std::size_t>{};\n    if (p.size()\
    \ >= std::size_t(std::numeric_limits<int>::max()) ||\n        p.size() + 1 > budget\
    \ / (p.size() + 1))\n        throw std::length_error(\"segment sum DP budget\"\
    );\n    const int n = int(p.size()), w = n + 1;\n    std::vector<std::int64_t>\
    \ pref(w), dp(w, -1), next(w, -1);\n    std::vector<int> predecessor(std::size_t(w)\
    \ * w, -1);\n    dp[0] = 0;\n    for (int i = 0; i < n; ++i)\n        pref[i +\
    \ 1] = pref[i] + p[i];\n    int groups = 0;\n    for (int k = 1; k <= n; ++k)\
    \ {\n        std::vector<std::pair<std::int64_t, int>> events;\n        for (int\
    \ j = 0; j < n; ++j)\n            if (dp[j] >= 0)\n                events.emplace_back(pref[j]\
    \ + dp[j], j);\n        if (events.empty())\n            break;\n        std::sort(events.begin(),\
    \ events.end());\n        int best = -1;\n        std::size_t t = 0;\n       \
    \ std::fill(next.begin(), next.end(), -1);\n        for (int i = 1; i <= n; ++i)\
    \ {\n            while (t < events.size() && events[t].first <= pref[i]) {\n \
    \               best = std::max(best, events[t].second);\n                ++t;\n\
    \            }\n            if (best >= 0) {\n                next[i] = pref[i]\
    \ - pref[best];\n                predecessor[std::size_t(k) * w + i] = best;\n\
    \            }\n        }\n        if (next[n] >= 0)\n            groups = k;\n\
    \        dp.swap(next);\n    }\n    std::vector<std::size_t> ends(groups);\n \
    \   int i = n;\n    for (int k = groups; k > 0; --k) {\n        ends[k - 1] =\
    \ std::size_t(i);\n        i = predecessor[std::size_t(k) * w + i];\n    }\n \
    \   return ends;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/MaximumMountainUnderCaps.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumMountainUnderCaps.hpp.html\n\
    #line 11 \"daily/algorithm/MaximumMountainUnderCaps.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CappedMountainPlan {\n    std::size_t peak;\n    std::uint64_t decreases;\n\
    \    std::vector<int> result;\n};\n// Lower entries, minimizing total units, until\
    \ the profile is weakly rising then weakly falling.\ninline CappedMountainPlan\
    \ maximum_mountain_under_caps(std::span<const int> p) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"mountain length\");\n    if (p.empty())\n \
    \       return {0, 0, {}};\n    const int n = int(p.size());\n    std::vector<std::int64_t>\
    \ a(n), b(n);\n    std::vector<int> st;\n    for (int i = 0; i < n; ++i) {\n \
    \       while (!st.empty() && p[st.back()] >= p[i])\n            st.pop_back();\n\
    \        const int j = st.empty() ? -1 : st.back();\n        a[i] = (j < 0 ? 0\
    \ : a[j]) + std::int64_t(p[i]) * (i - j);\n        st.push_back(i);\n    }\n \
    \   st.clear();\n    for (int i = n - 1; i >= 0; --i) {\n        while (!st.empty()\
    \ && p[st.back()] >= p[i])\n            st.pop_back();\n        const int j =\
    \ st.empty() ? n : st.back();\n        b[i] = (j == n ? 0 : b[j]) + std::int64_t(p[i])\
    \ * (j - i);\n        st.push_back(i);\n    }\n    int best = 0;\n    for (int\
    \ i = 1; i < n; ++i)\n        if (a[i] - p[i] + b[i] > a[best] - p[best] + b[best])\n\
    \            best = i;\n    CappedMountainPlan out{std::size_t(best), 0, {p.begin(),\
    \ p.end()}};\n    for (int i = best; i > 0; --i)\n        out.result[i - 1] =\
    \ std::min(out.result[i - 1], out.result[i]);\n    for (int i = best + 1; i <\
    \ n; ++i)\n        out.result[i] = std::min(out.result[i], out.result[i - 1]);\n\
    \    for (int i = 0; i < n; ++i)\n        out.decreases += std::uint64_t(std::int64_t(p[i])\
    \ - out.result[i]);\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/EqualCyclicWindowSumEdits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualCyclicWindowSumEdits.hpp.html\n\
    #line 7 \"daily/algorithm/EqualCyclicWindowSumEdits.hpp\"\n#include <numeric>\n\
    #line 12 \"daily/algorithm/EqualCyclicWindowSumEdits.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct EqualCyclicWindows {\n    std::uint64_t unit_edits;\n    std::vector<int>\
    \ result;\n};\n// Make sums of all cyclic windows of the specified positive length\
    \ equal using unit point edits.\ninline std::optional<EqualCyclicWindows> equal_cyclic_window_sum_edits(std::span<const\
    \ int> p,\n                                                                  \
    \     std::size_t k) {\n    if (!k || k > p.size())\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"cyclic length\");\n    const auto g = std::gcd(p.size(),\
    \ k);\n    EqualCyclicWindows out{0, {p.begin(), p.end()}};\n    std::vector<int>\
    \ values;\n    for (std::size_t r = 0; r < g; ++r) {\n        values.clear();\n\
    \        for (auto i = r; i < p.size(); i += g)\n            values.push_back(p[i]);\n\
    \        std::sort(values.begin(), values.end());\n        const int m = values[values.size()\
    \ / 2];\n        for (auto i = r; i < p.size(); i += g) {\n            out.result[i]\
    \ = m;\n            const auto d = std::int64_t(p[i]) - m;\n            out.unit_edits\
    \ += std::uint64_t(d < 0 ? -d : d);\n        }\n    }\n    return out;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/BudgetedBufferResizing.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBufferResizing.hpp.html\n\
    #line 11 \"daily/algorithm/BudgetedBufferResizing.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BufferCapacityRun {\n    int left, right, capacity;\n};\nstruct BufferResizingPlan\
    \ {\n    std::int64_t waste;\n    std::vector<BufferCapacityRun> runs;\n};\n//\
    \ Use at most k changes after initial capacity; each request must fit.\ninline\
    \ std::optional<BufferResizingPlan> budgeted_buffer_resizing(std::span<const int>\
    \ p, int k,\n                                                                \
    \  int limit = 600) {\n    if (k < 0)\n        return std::nullopt;\n    for (int\
    \ x : p)\n        if (x < 0)\n            return std::nullopt;\n    if (limit\
    \ < 0 || p.size() > std::size_t(std::min(limit, 2000)))\n        throw std::length_error(\"\
    resizing DP limit\");\n    const int n = int(p.size());\n    if (!n)\n       \
    \ return BufferResizingPlan{0, {}};\n    const int groups = std::min(k, n - 1)\
    \ + 1;\n    constexpr auto inf = std::numeric_limits<std::int64_t>::max();\n \
    \   std::vector<std::int64_t> prev(n + 1, inf), next(n + 1);\n    prev[0] = 0;\n\
    \    std::vector<std::vector<int>> cut(groups + 1, std::vector<int>(n + 1, -1));\n\
    \    for (int g = 1; g <= groups; ++g) {\n        std::fill(next.begin(), next.end(),\
    \ inf);\n        for (int r = g; r <= n; ++r) {\n            int maximum = 0;\n\
    \            std::int64_t sum = 0;\n            for (int l = r - 1; l >= g - 1;\
    \ --l) {\n                maximum = std::max(maximum, p[l]);\n               \
    \ sum += p[l];\n                if (prev[l] == inf)\n                    continue;\n\
    \                auto val = prev[l] + std::int64_t(maximum) * (r - l) - sum;\n\
    \                if (val < next[r]) {\n                    next[r] = val;\n  \
    \                  cut[g][r] = l;\n                }\n            }\n        }\n\
    \        prev.swap(next);\n    }\n    BufferResizingPlan out{prev[n], {}};\n \
    \   int r = n;\n    for (int g = groups; g; --g) {\n        const int l = cut[g][r];\n\
    \        out.runs.push_back({l, r, *std::max_element(p.begin() + l, p.begin()\
    \ + r)});\n        r = l;\n    }\n    std::reverse(out.runs.begin(), out.runs.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 11 \"tests/sequence_transforms/range_09.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#line 15 \"tests/sequence_transforms/range_09.cpp\"\
    \nusing V = std::vector<int>;\nusing namespace eez::daily;\nauto words(int n,\
    \ int k) {\n    std::vector<V> a(1);\n    for (int i = 0; i < n; ++i) {\n    \
    \    std::vector<V> b;\n        for (auto &x : a) {\n            for (int y =\
    \ 0; y < k; ++y) {\n                auto z = x;\n                z.push_back(y);\n\
    \                b.push_back(z);\n            }\n        }\n        a.swap(b);\n\
    \    }\n    return a;\n}\nint main() {\n    long long cases = 0;\n    for (int\
    \ n = 0; n <= 7; ++n)\n        for (const auto &p : words(n, 3)) {\n         \
    \   auto a = zero_bounce_clear_starts(p);\n            assert(a);\n          \
    \  std::set<std::pair<int, int>> ans;\n            for (auto [idx, d] : *a)\n\
    \                ans.emplace(int(idx), d);\n            for (int i = 0; i < n;\
    \ ++i)\n                if (!p[i])\n                    for (int d : {-1, 1})\
    \ {\n                        auto v = p;\n                        int cur = i,\
    \ way = d;\n                        while (cur >= 0 && cur < n) {\n          \
    \                  if (v[cur]) {\n                                --v[cur];\n\
    \                                way = -way;\n                            }\n\
    \                            cur += way;\n                        }\n        \
    \                assert(ans.contains({i, d}) ==\n                            \
    \   std::ranges::all_of(v, [](int x) { return x == 0; }));\n                 \
    \       ++cases;\n                    }\n            std::vector<std::uint32_t>\
    \ prices(n);\n            for (int i = 0; i < n; ++i)\n                prices[i]\
    \ = (p[i] + i) % 5;\n            int best = 999, keys = 0;\n            for (int\
    \ m = 0; m < (1 << n); ++m) {\n                V keep;\n                int loss\
    \ = 0, shift = 0, score = 0;\n                for (int i = 0; i < n; ++i) {\n\
    \                    if (m >> i & 1) {\n                        keep.push_back(p[i]);\n\
    \                        ++shift;\n                        score += (p[i] >> shift);\n\
    \                    } else {\n                        loss += int(prices[i]);\n\
    \                        score += (p[i] >> shift) - 1;\n                    }\n\
    \                }\n                keys = std::max(keys, score);\n          \
    \      bool ok = keep.size() % 2 == 0;\n                for (int j = 1; j < int(keep.size());\
    \ j += 2)\n                    ok = ok && keep[j - 1] != keep[j];\n          \
    \      if (ok)\n                    best = std::min(best, loss);\n           \
    \ }\n            auto b = weighted_unequal_pair_retention(p, prices);\n      \
    \      assert(b && int(b->deleted_cost) == best);\n            V q;\n        \
    \    int retained = 0;\n            for (auto i : b->kept) {\n               \
    \ q.push_back(p[i]);\n                retained += int(prices[i]);\n          \
    \  }\n            assert(std::is_sorted(b->kept.begin(), b->kept.end()) && q.size()\
    \ % 2 == 0);\n            for (int i = 1; i < int(q.size()); i += 2)\n       \
    \         assert(q[i - 1] != q[i]);\n            assert(retained + best == std::accumulate(prices.begin(),\
    \ prices.end(), 0));\n            auto ky = suffix_halving_key_plan(p, 1);\n \
    \           assert(ky && ky->gain == keys);\n            int h = 0, replay = 0;\n\
    \            for (int i = 0; i < n; ++i) {\n                if (ky->halves[i])\n\
    \                    ++h;\n                replay += (p[i] >> h) - int(!ky->halves[i]);\n\
    \            }\n            assert(replay == keys);\n            cases += 2;\n\
    \            auto t = p;\n            for (auto &x : t)\n                ++x;\n\
    \            auto turns = alternating_end_consumption(t);\n            assert(turns);\n\
    \            int l = 0, r = n, last = 0, j = 0;\n            for (auto [left,\
    \ right, forward, sum] : *turns) {\n                assert(forward == (j % 2 ==\
    \ 0));\n                const auto mass = std::accumulate(t.begin() + int(left),\
    \ t.begin() + int(right), 0);\n                assert(mass == sum && (left ==\
    \ std::size_t(l) || right == std::size_t(r)));\n                if (forward) {\n\
    \                    assert(left == std::size_t(l));\n                    l =\
    \ int(right);\n                } else {\n                    assert(right == std::size_t(r));\n\
    \                    r = int(left);\n                }\n                assert((mass\
    \ > last || l == r) &&\n                       mass - (forward ? t[right - 1]\
    \ : t[left]) <= last);\n                last = mass;\n                ++j;\n \
    \           }\n            assert(l == r);\n            ++cases;\n           \
    \ int maxgroups = 0;\n            for (int m = 0; m < (1 << std::max(0, n - 1));\
    \ ++m) {\n                V sums;\n                int s = 0;\n              \
    \  for (int i = 0; i < n; ++i) {\n                    s += t[i];\n           \
    \         if (i + 1 == n || m >> i & 1) {\n                        sums.push_back(s);\n\
    \                        s = 0;\n                    }\n                }\n  \
    \              if (std::is_sorted(sums.begin(), sums.end()))\n               \
    \     maxgroups = std::max(maxgroups, int(sums.size()));\n            }\n    \
    \        auto gr = nondecreasing_segment_sum_merges(t);\n            assert(gr\
    \ && int(gr->size()) == maxgroups);\n            l = 0;\n            last = 0;\n\
    \            for (auto end : *gr) {\n                int s = std::accumulate(t.begin()\
    \ + l, t.begin() + int(end), 0);\n                assert(s >= last);\n       \
    \         l = int(end);\n                last = s;\n            }\n          \
    \  assert(l == n);\n            ++cases;\n            for (int target = -4; target\
    \ <= 4; ++target) {\n                V v = p;\n                for (auto &x :\
    \ v)\n                    --x;\n                int minimum = n + 1;\n       \
    \         for (int i = 0; i <= n; ++i)\n                    for (int j = i; j\
    \ <= n; ++j) {\n                        int s = 0;\n                        for\
    \ (int k = 0; k < n; ++k)\n                            if (k < i || k >= j)\n\
    \                                s += v[k];\n                        if (s ==\
    \ target)\n                            minimum = std::min(minimum, i + n - j);\n\
    \                    }\n                auto e = end_removal_target_sum(v, target);\n\
    \                assert((e ? int(e->left_count + e->right_count) : n + 1) == minimum);\n\
    \                if (e) {\n                    int s = 0;\n                  \
    \  for (int k = 0; k < n; ++k)\n                        if (std::size_t(k) < e->left_count\
    \ || std::size_t(n - k) <= e->right_count)\n                            s += v[k];\n\
    \                    assert(s == target);\n                }\n               \
    \ ++cases;\n            }\n            if (n % 3 == 0) {\n                int\
    \ best3 = INT32_MAX;\n                for (int m = 0; m < (1 << n); ++m)\n   \
    \                 if (std::popcount(unsigned(m)) == 2 * n / 3) {\n           \
    \             int idx = 0, s = 0;\n                        for (int i = 0; i <\
    \ n; ++i)\n                            if (m >> i & 1) {\n                   \
    \             s += (idx < n / 3 ? p[i] : -p[i]);\n                           \
    \     ++idx;\n                            }\n                        best3 = std::min(best3,\
    \ s);\n                    }\n                auto z = three_block_difference_erasure(p);\n\
    \                assert(z && z->difference == best3 && int(z->kept.size()) ==\
    \ 2 * n / 3);\n                ++cases;\n            }\n            for (int k\
    \ = 0; k <= std::min(n, 3); ++k) {\n                int waste = n ? INT32_MAX\
    \ : 0;\n                for (int m = 0; m < (1 << std::max(0, n - 1)); ++m)\n\
    \                    if (std::popcount(unsigned(m)) <= k) {\n                \
    \        int sum = 0, beg = 0;\n                        for (int i = 0; i < n;\
    \ ++i)\n                            if (i + 1 == n || m >> i & 1) {\n        \
    \                        int mx = *std::max_element(p.begin() + beg, p.begin()\
    \ + i + 1);\n                                for (int j2 = beg; j2 <= i; ++j2)\
    \ {\n                                    sum += mx - p[j2];\n                \
    \                }\n                                beg = i + 1;\n           \
    \                 }\n                        waste = std::min(waste, sum);\n \
    \                   }\n                auto z = budgeted_buffer_resizing(p, k);\n\
    \                assert(z && z->waste == waste);\n                l = 0;\n   \
    \             int s = 0;\n                for (auto [u, v, cap] : z->runs) {\n\
    \                    assert(l == u && u < v);\n                    for (int j2\
    \ = u; j2 < v; ++j2) {\n                        assert(cap >= p[j2]);\n      \
    \                  s += cap - p[j2];\n                    }\n                \
    \    l = v;\n                }\n                assert(l == n && s == waste);\n\
    \                ++cases;\n            }\n        }\n    for (int n = 0; n <=\
    \ 5; ++n) {\n        auto all = words(n, 3);\n        for (auto &p : all) {\n\
    \            int best = INT32_MAX;\n            for (auto &y : all) {\n      \
    \          bool fits = true, fall = false;\n                int loss = 0;\n  \
    \              for (int i = 0; i < n; ++i) {\n                    fits = fits\
    \ && y[i] <= p[i];\n                    loss += p[i] - y[i];\n               \
    \     if (i) {\n                        if (y[i] < y[i - 1])\n               \
    \             fall = true;\n                        if (fall && y[i] > y[i - 1])\n\
    \                            fits = false;\n                    }\n          \
    \      }\n                if (fits)\n                    best = std::min(best,\
    \ loss);\n            }\n            auto a = maximum_mountain_under_caps(p);\n\
    \            assert(int(a.decreases) == best);\n            ++cases;\n       \
    \     for (int k = 1; k <= n; ++k) {\n                int opt = INT32_MAX;\n \
    \               for (auto &y : all) {\n                    bool ok = true;\n \
    \                   int first = 0, s = 0;\n                    for (int j = 0;\
    \ j < n; ++j) {\n                        int win = 0;\n                      \
    \  for (int i = 0; i < k; ++i)\n                            win += y[(j + i) %\
    \ n];\n                        if (j == 0)\n                            first\
    \ = win;\n                        else\n                            ok = ok &&\
    \ win == first;\n                        s += std::abs(y[j] - p[j]);\n       \
    \             }\n                    if (ok)\n                        opt = std::min(opt,\
    \ s);\n                }\n                auto z = equal_cyclic_window_sum_edits(p,\
    \ k);\n                assert(z && int(z->unit_edits) == opt);\n             \
    \   for (int j = 0; j < n; ++j) {\n                    assert(z->result[j] ==\
    \ z->result[(j + k) % n]);\n                }\n                ++cases;\n    \
    \        }\n        }\n    }\n    assert(!end_removal_target_sum(V{1}, INT64_MIN));\n\
    \    assert(!nondecreasing_segment_sum_merges(V{0}));\n    std::cout << \"range\
    \ 09: \" << cases << \" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/ZeroBounceClearStarts.hpp\"\n#include \"daily/algorithm/WeightedUnequalPairRetention.hpp\"\
    \n#include \"daily/algorithm/SuffixHalvingKeyPlan.hpp\"\n#include \"daily/algorithm/AlternatingEndConsumption.hpp\"\
    \n#include \"daily/algorithm/EndRemovalTargetSum.hpp\"\n#include \"daily/algorithm/ThreeBlockDifferenceErasure.hpp\"\
    \n#include \"daily/algorithm/NondecreasingSegmentSumMerges.hpp\"\n#include \"\
    daily/algorithm/MaximumMountainUnderCaps.hpp\"\n#include \"daily/algorithm/EqualCyclicWindowSumEdits.hpp\"\
    \n#include \"daily/algorithm/BudgetedBufferResizing.hpp\"\n#include <bit>\n#include\
    \ <cassert>\n#include <iostream>\n#include <set>\nusing V = std::vector<int>;\n\
    using namespace eez::daily;\nauto words(int n, int k) {\n    std::vector<V> a(1);\n\
    \    for (int i = 0; i < n; ++i) {\n        std::vector<V> b;\n        for (auto\
    \ &x : a) {\n            for (int y = 0; y < k; ++y) {\n                auto z\
    \ = x;\n                z.push_back(y);\n                b.push_back(z);\n   \
    \         }\n        }\n        a.swap(b);\n    }\n    return a;\n}\nint main()\
    \ {\n    long long cases = 0;\n    for (int n = 0; n <= 7; ++n)\n        for (const\
    \ auto &p : words(n, 3)) {\n            auto a = zero_bounce_clear_starts(p);\n\
    \            assert(a);\n            std::set<std::pair<int, int>> ans;\n    \
    \        for (auto [idx, d] : *a)\n                ans.emplace(int(idx), d);\n\
    \            for (int i = 0; i < n; ++i)\n                if (!p[i])\n       \
    \             for (int d : {-1, 1}) {\n                        auto v = p;\n \
    \                       int cur = i, way = d;\n                        while (cur\
    \ >= 0 && cur < n) {\n                            if (v[cur]) {\n            \
    \                    --v[cur];\n                                way = -way;\n\
    \                            }\n                            cur += way;\n    \
    \                    }\n                        assert(ans.contains({i, d}) ==\n\
    \                               std::ranges::all_of(v, [](int x) { return x ==\
    \ 0; }));\n                        ++cases;\n                    }\n         \
    \   std::vector<std::uint32_t> prices(n);\n            for (int i = 0; i < n;\
    \ ++i)\n                prices[i] = (p[i] + i) % 5;\n            int best = 999,\
    \ keys = 0;\n            for (int m = 0; m < (1 << n); ++m) {\n              \
    \  V keep;\n                int loss = 0, shift = 0, score = 0;\n            \
    \    for (int i = 0; i < n; ++i) {\n                    if (m >> i & 1) {\n  \
    \                      keep.push_back(p[i]);\n                        ++shift;\n\
    \                        score += (p[i] >> shift);\n                    } else\
    \ {\n                        loss += int(prices[i]);\n                       \
    \ score += (p[i] >> shift) - 1;\n                    }\n                }\n  \
    \              keys = std::max(keys, score);\n                bool ok = keep.size()\
    \ % 2 == 0;\n                for (int j = 1; j < int(keep.size()); j += 2)\n \
    \                   ok = ok && keep[j - 1] != keep[j];\n                if (ok)\n\
    \                    best = std::min(best, loss);\n            }\n           \
    \ auto b = weighted_unequal_pair_retention(p, prices);\n            assert(b &&\
    \ int(b->deleted_cost) == best);\n            V q;\n            int retained =\
    \ 0;\n            for (auto i : b->kept) {\n                q.push_back(p[i]);\n\
    \                retained += int(prices[i]);\n            }\n            assert(std::is_sorted(b->kept.begin(),\
    \ b->kept.end()) && q.size() % 2 == 0);\n            for (int i = 1; i < int(q.size());\
    \ i += 2)\n                assert(q[i - 1] != q[i]);\n            assert(retained\
    \ + best == std::accumulate(prices.begin(), prices.end(), 0));\n            auto\
    \ ky = suffix_halving_key_plan(p, 1);\n            assert(ky && ky->gain == keys);\n\
    \            int h = 0, replay = 0;\n            for (int i = 0; i < n; ++i) {\n\
    \                if (ky->halves[i])\n                    ++h;\n              \
    \  replay += (p[i] >> h) - int(!ky->halves[i]);\n            }\n            assert(replay\
    \ == keys);\n            cases += 2;\n            auto t = p;\n            for\
    \ (auto &x : t)\n                ++x;\n            auto turns = alternating_end_consumption(t);\n\
    \            assert(turns);\n            int l = 0, r = n, last = 0, j = 0;\n\
    \            for (auto [left, right, forward, sum] : *turns) {\n             \
    \   assert(forward == (j % 2 == 0));\n                const auto mass = std::accumulate(t.begin()\
    \ + int(left), t.begin() + int(right), 0);\n                assert(mass == sum\
    \ && (left == std::size_t(l) || right == std::size_t(r)));\n                if\
    \ (forward) {\n                    assert(left == std::size_t(l));\n         \
    \           l = int(right);\n                } else {\n                    assert(right\
    \ == std::size_t(r));\n                    r = int(left);\n                }\n\
    \                assert((mass > last || l == r) &&\n                       mass\
    \ - (forward ? t[right - 1] : t[left]) <= last);\n                last = mass;\n\
    \                ++j;\n            }\n            assert(l == r);\n          \
    \  ++cases;\n            int maxgroups = 0;\n            for (int m = 0; m < (1\
    \ << std::max(0, n - 1)); ++m) {\n                V sums;\n                int\
    \ s = 0;\n                for (int i = 0; i < n; ++i) {\n                    s\
    \ += t[i];\n                    if (i + 1 == n || m >> i & 1) {\n            \
    \            sums.push_back(s);\n                        s = 0;\n            \
    \        }\n                }\n                if (std::is_sorted(sums.begin(),\
    \ sums.end()))\n                    maxgroups = std::max(maxgroups, int(sums.size()));\n\
    \            }\n            auto gr = nondecreasing_segment_sum_merges(t);\n \
    \           assert(gr && int(gr->size()) == maxgroups);\n            l = 0;\n\
    \            last = 0;\n            for (auto end : *gr) {\n                int\
    \ s = std::accumulate(t.begin() + l, t.begin() + int(end), 0);\n             \
    \   assert(s >= last);\n                l = int(end);\n                last =\
    \ s;\n            }\n            assert(l == n);\n            ++cases;\n     \
    \       for (int target = -4; target <= 4; ++target) {\n                V v =\
    \ p;\n                for (auto &x : v)\n                    --x;\n          \
    \      int minimum = n + 1;\n                for (int i = 0; i <= n; ++i)\n  \
    \                  for (int j = i; j <= n; ++j) {\n                        int\
    \ s = 0;\n                        for (int k = 0; k < n; ++k)\n              \
    \              if (k < i || k >= j)\n                                s += v[k];\n\
    \                        if (s == target)\n                            minimum\
    \ = std::min(minimum, i + n - j);\n                    }\n                auto\
    \ e = end_removal_target_sum(v, target);\n                assert((e ? int(e->left_count\
    \ + e->right_count) : n + 1) == minimum);\n                if (e) {\n        \
    \            int s = 0;\n                    for (int k = 0; k < n; ++k)\n   \
    \                     if (std::size_t(k) < e->left_count || std::size_t(n - k)\
    \ <= e->right_count)\n                            s += v[k];\n               \
    \     assert(s == target);\n                }\n                ++cases;\n    \
    \        }\n            if (n % 3 == 0) {\n                int best3 = INT32_MAX;\n\
    \                for (int m = 0; m < (1 << n); ++m)\n                    if (std::popcount(unsigned(m))\
    \ == 2 * n / 3) {\n                        int idx = 0, s = 0;\n             \
    \           for (int i = 0; i < n; ++i)\n                            if (m >>\
    \ i & 1) {\n                                s += (idx < n / 3 ? p[i] : -p[i]);\n\
    \                                ++idx;\n                            }\n     \
    \                   best3 = std::min(best3, s);\n                    }\n     \
    \           auto z = three_block_difference_erasure(p);\n                assert(z\
    \ && z->difference == best3 && int(z->kept.size()) == 2 * n / 3);\n          \
    \      ++cases;\n            }\n            for (int k = 0; k <= std::min(n, 3);\
    \ ++k) {\n                int waste = n ? INT32_MAX : 0;\n                for\
    \ (int m = 0; m < (1 << std::max(0, n - 1)); ++m)\n                    if (std::popcount(unsigned(m))\
    \ <= k) {\n                        int sum = 0, beg = 0;\n                   \
    \     for (int i = 0; i < n; ++i)\n                            if (i + 1 == n\
    \ || m >> i & 1) {\n                                int mx = *std::max_element(p.begin()\
    \ + beg, p.begin() + i + 1);\n                                for (int j2 = beg;\
    \ j2 <= i; ++j2) {\n                                    sum += mx - p[j2];\n \
    \                               }\n                                beg = i + 1;\n\
    \                            }\n                        waste = std::min(waste,\
    \ sum);\n                    }\n                auto z = budgeted_buffer_resizing(p,\
    \ k);\n                assert(z && z->waste == waste);\n                l = 0;\n\
    \                int s = 0;\n                for (auto [u, v, cap] : z->runs)\
    \ {\n                    assert(l == u && u < v);\n                    for (int\
    \ j2 = u; j2 < v; ++j2) {\n                        assert(cap >= p[j2]);\n   \
    \                     s += cap - p[j2];\n                    }\n             \
    \       l = v;\n                }\n                assert(l == n && s == waste);\n\
    \                ++cases;\n            }\n        }\n    for (int n = 0; n <=\
    \ 5; ++n) {\n        auto all = words(n, 3);\n        for (auto &p : all) {\n\
    \            int best = INT32_MAX;\n            for (auto &y : all) {\n      \
    \          bool fits = true, fall = false;\n                int loss = 0;\n  \
    \              for (int i = 0; i < n; ++i) {\n                    fits = fits\
    \ && y[i] <= p[i];\n                    loss += p[i] - y[i];\n               \
    \     if (i) {\n                        if (y[i] < y[i - 1])\n               \
    \             fall = true;\n                        if (fall && y[i] > y[i - 1])\n\
    \                            fits = false;\n                    }\n          \
    \      }\n                if (fits)\n                    best = std::min(best,\
    \ loss);\n            }\n            auto a = maximum_mountain_under_caps(p);\n\
    \            assert(int(a.decreases) == best);\n            ++cases;\n       \
    \     for (int k = 1; k <= n; ++k) {\n                int opt = INT32_MAX;\n \
    \               for (auto &y : all) {\n                    bool ok = true;\n \
    \                   int first = 0, s = 0;\n                    for (int j = 0;\
    \ j < n; ++j) {\n                        int win = 0;\n                      \
    \  for (int i = 0; i < k; ++i)\n                            win += y[(j + i) %\
    \ n];\n                        if (j == 0)\n                            first\
    \ = win;\n                        else\n                            ok = ok &&\
    \ win == first;\n                        s += std::abs(y[j] - p[j]);\n       \
    \             }\n                    if (ok)\n                        opt = std::min(opt,\
    \ s);\n                }\n                auto z = equal_cyclic_window_sum_edits(p,\
    \ k);\n                assert(z && int(z->unit_edits) == opt);\n             \
    \   for (int j = 0; j < n; ++j) {\n                    assert(z->result[j] ==\
    \ z->result[(j + k) % n]);\n                }\n                ++cases;\n    \
    \        }\n        }\n    }\n    assert(!end_removal_target_sum(V{1}, INT64_MIN));\n\
    \    assert(!nondecreasing_segment_sum_merges(V{0}));\n    std::cout << \"range\
    \ 09: \" << cases << \" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ZeroBounceClearStarts.hpp
  - daily/algorithm/WeightedUnequalPairRetention.hpp
  - daily/algorithm/SuffixHalvingKeyPlan.hpp
  - daily/algorithm/AlternatingEndConsumption.hpp
  - daily/algorithm/EndRemovalTargetSum.hpp
  - daily/algorithm/ThreeBlockDifferenceErasure.hpp
  - daily/algorithm/NondecreasingSegmentSumMerges.hpp
  - daily/algorithm/MaximumMountainUnderCaps.hpp
  - daily/algorithm/EqualCyclicWindowSumEdits.hpp
  - daily/algorithm/BudgetedBufferResizing.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_09.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:39:24+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_09.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_09.cpp
- /library/tests/sequence_transforms/range_09.cpp.html
title: tests/sequence_transforms/range_09.cpp
---

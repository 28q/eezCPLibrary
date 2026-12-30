---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AsymmetricSlopeLowering.hpp
    title: "\u8FBA\u3054\u3068\u306E\u4E0A\u4E0B\u65B9\u5411\u306E\u96A3\u63A5\u5DEE\
      \u5236\u7D04\u3092\u6E80\u305F\u3059\u6700\u5C0F\u6E1B\u7B97\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/EarliestCalendarMarking.hpp
    title: "\u4E00\u70B9\u5358\u4F4D\u6E1B\u7B97\u30FB\u6642\u523B\u5225\u6307\u5B9A\
      0\u8981\u7D20\u306E\u78BA\u5B9A\u306B\u3088\u308B\u6700\u5C0F\u5B8C\u4E86\u6642\
      \u523B"
  - icon: ':warning:'
    path: daily/algorithm/EveryWindowThresholdRaises.hpp
    title: "\u5168\u3066\u306E\u9577\u3055 W \u306E\u7A93\u306B\u3057\u304D\u3044\u5024\
      \u4EE5\u4E0A\u306E\u8981\u7D20\u3092\u4F5C\u308B"
  - icon: ':warning:'
    path: daily/algorithm/IllegalCarRemovalCosts.hpp
    title: "\u4E21\u7AEF\u524A\u9664\u3068\u5185\u90E8\u306E1\u306E\u524A\u9664\u306B\
      \u3088\u308B\u51681\u9664\u53BB\u306E\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/IndivisibleRightBulkPush.hpp
    title: "\u4E00\u70B9\u306E\u5168\u91CF\u306E\u53F3\u96A3\u3078\u306E\u79FB\u9001\
      \u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/OrderedCooldownWaits.hpp
    title: "\u540C\u7A2E\u8981\u7D20\u306E\u9078\u629E\u6642\u9593\u9593\u9694\u4E0B\
      \u9650\u4ED8\u304D\u306E\u6700\u5C0F\u7D42\u4E86\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/OrderedMonotonePairSplit.hpp
    title: "\u5404\u5024\u3092\u975E\u6E1B\u5C11\u5217\u3068\u975E\u5897\u52A0\u5217\
      \u306E\u548C\u306B\u5206\u3051\u308B"
  - icon: ':warning:'
    path: daily/algorithm/PaintExactNeighborhoodCount.hpp
    title: "\u65E2\u77E5\u306E\u8272\u3092\u4FDD\u3064\u6975\u5927\u540C\u5024\u533A\
      \u9593\u6570\u6307\u5B9A\u306E\u6700\u5C0F\u5F69\u8272\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/ParallelModuloIncrementSorting.hpp
    title: "\u4EFB\u610F\u90E8\u5206\u96C6\u5408\u3078\u306E\u540C\u6642 mod \u52A0\
      \u7B97\u3067\u975E\u6E1B\u5C11\u5217\u306B\u3059\u308B"
  - icon: ':warning:'
    path: daily/algorithm/TwoRoadCheckpointCollection.hpp
    title: "\u72ED\u7FA9\u5897\u52A0\u4E8C\u5217\u306E\u5171\u901A\u5024\u3067\u306E\
      \u9077\u79FB\u306B\u3088\u308B\u7D4C\u8DEF\u91CD\u307F\u6700\u5927\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/EveryWindowThresholdRaises.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EveryWindowThresholdRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <utility>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdWindowRaises\
    \ {\n    std::uint64_t units;\n    std::vector<std::size_t> raised;\n};\n// Raise\
    \ points by unit increments until EVERY width-w window has a point >= threshold.\n\
    inline std::optional<ThresholdWindowRaises>\nevery_window_threshold_raises(std::span<const\
    \ int> p, std::size_t w, int threshold) {\n    if (!w)\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"window length\");\n    if (w > p.size())\n        return\
    \ ThresholdWindowRaises{0, {}};\n    const int n = int(p.size()), k = int(w);\n\
    \    std::deque<std::pair<int, std::uint64_t>> dq{{-1, 0}};\n    std::vector<int>\
    \ previous(n);\n    ThresholdWindowRaises out{0, {}};\n    for (int i = 0;; ++i)\
    \ {\n        while (dq.front().first < i - k)\n            dq.pop_front();\n \
    \       const auto [prev, best] = dq.front();\n        if (i == n) {\n       \
    \     out.units = best;\n            for (int x = prev; x >= 0; x = previous[x])\n\
    \                if (p[x] < threshold)\n                    out.raised.push_back(std::size_t(x));\n\
    \            break;\n        }\n        const auto val =\n            best + std::uint64_t(std::max<std::int64_t>(0,\
    \ std::int64_t(threshold) - p[i]));\n        previous[i] = prev;\n        while\
    \ (!dq.empty() && dq.back().second >= val)\n            dq.pop_back();\n     \
    \   dq.emplace_back(i, val);\n    }\n    std::reverse(out.raised.begin(), out.raised.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PaintExactNeighborhoodCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/PaintExactNeighborhoodCount.hpp.html\n\
    #line 11 \"daily/algorithm/PaintExactNeighborhoodCount.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct NeighborhoodPaintPlan {\n    std::int64_t cost;\n    std::vector<int>\
    \ colors;\n};\n// Unpainted entries (-1) choose one of C colors at their own prices,\
    \ locked entries stay free.\ninline std::optional<NeighborhoodPaintPlan>\npaint_exact_neighborhood_count(std::span<const\
    \ int> p, int colors, int groups,\n                               std::span<const\
    \ int> price, std::size_t cells = 8'000'000) {\n    if (colors <= 0 || groups\
    \ < 0 || p.size() > std::size_t(std::numeric_limits<int>::max()))\n        return\
    \ std::nullopt;\n    const int n = int(p.size());\n    if (groups > n || (n &&\
    \ !groups))\n        return std::nullopt;\n    if (p.size() > std::numeric_limits<std::size_t>::max()\
    \ / std::size_t(colors) ||\n        price.size() != p.size() * std::size_t(colors))\n\
    \        return std::nullopt;\n    for (int v : p)\n        if (v < -1 || v >=\
    \ colors)\n            return std::nullopt;\n    for (int v : price)\n       \
    \ if (v < 0)\n            return std::nullopt;\n    if (!n)\n        return NeighborhoodPaintPlan{0,\
    \ {}};\n    const auto rows = std::size_t(groups) + 1;\n    if (rows > cells /\
    \ p.size() / std::size_t(colors))\n        throw std::length_error(\"paint DP\
    \ budget\");\n    const std::size_t w = rows * colors;\n    constexpr auto inf\
    \ = std::uint64_t(std::numeric_limits<std::int64_t>::max());\n    std::vector<std::uint64_t>\
    \ prev(w, inf), next(w);\n    std::vector<int> link(p.size() * w, -1);\n    auto\
    \ ix = [&](int g, int c) { return std::size_t(g) * colors + c; };\n    for (int\
    \ c = 0; c < colors; ++c)\n        if (p[0] == -1 || p[0] == c)\n            prev[ix(1,\
    \ c)] = p[0] < 0 ? std::uint64_t(price[c]) : 0;\n    for (int i = 1; i < n; ++i)\
    \ {\n        std::fill(next.begin(), next.end(), inf);\n        for (int g = 1;\
    \ g <= std::min(groups, i + 1); ++g) {\n            int a = -1, b = -1;\n    \
    \        for (int c = 0; c < colors; ++c) {\n                const auto s = prev[ix(g\
    \ - 1, c)];\n                if (s == inf)\n                    continue;\n  \
    \              if (a < 0 || s < prev[ix(g - 1, a)]) {\n                    b =\
    \ a;\n                    a = c;\n                } else if (b < 0 || s < prev[ix(g\
    \ - 1, b)])\n                    b = c;\n            }\n            for (int c\
    \ = 0; c < colors; ++c)\n                if (p[i] == -1 || p[i] == c) {\n    \
    \                auto s = prev[ix(g, c)];\n                    int from = c;\n\
    \                    const int other = a == c ? b : a;\n                    if\
    \ (other >= 0 && prev[ix(g - 1, other)] < s) {\n                        s = prev[ix(g\
    \ - 1, other)];\n                        from = other;\n                    }\n\
    \                    if (s == inf)\n                        continue;\n      \
    \              next[ix(g, c)] =\n                        s + (p[i] < 0 ? std::uint64_t(price[std::size_t(i)\
    \ * colors + c]) : 0);\n                    link[std::size_t(i) * w + ix(g, c)]\
    \ = from;\n                }\n        }\n        prev.swap(next);\n    }\n   \
    \ int best = 0;\n    for (int c = 1; c < colors; ++c)\n        if (prev[ix(groups,\
    \ c)] < prev[ix(groups, best)])\n            best = c;\n    if (prev[ix(groups,\
    \ best)] == inf)\n        return std::nullopt;\n    NeighborhoodPaintPlan out{std::int64_t(prev[ix(groups,\
    \ best)]), std::vector<int>(p.size())};\n    for (int i = n - 1, g = groups; i\
    \ >= 0; --i) {\n        out.colors[i] = best;\n        if (i) {\n            const\
    \ int old = link[std::size_t(i) * w + ix(g, best)];\n            g -= old != best;\n\
    \            best = old;\n        }\n    }\n    return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/TwoRoadCheckpointCollection.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRoadCheckpointCollection.hpp.html\n\
    #line 11 \"daily/algorithm/TwoRoadCheckpointCollection.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CollectionRoadRun {\n    int road;\n    std::size_t left, right;\n\
    };\nstruct CheckpointCollectionPlan {\n    std::int64_t gain;\n    std::vector<CollectionRoadRun>\
    \ runs;\n};\n// Traverse increasing roads from start to end, switching only at\
    \ shared values.\n// Every visited number, including a shared checkpoint, scores\
    \ once.\ninline std::optional<CheckpointCollectionPlan>\ntwo_road_checkpoint_collection(std::span<const\
    \ int> a, std::span<const int> b) {\n    if (a.size() > std::size_t(std::numeric_limits<int>::max())\
    \ ||\n        b.size() > std::size_t(std::numeric_limits<int>::max()))\n     \
    \   throw std::length_error(\"road length\");\n    for (std::size_t i = 1; i <\
    \ a.size(); ++i)\n        if (a[i] <= a[i - 1])\n            return std::nullopt;\n\
    \    for (std::size_t i = 1; i < b.size(); ++i)\n        if (b[i] <= b[i - 1])\n\
    \            return std::nullopt;\n    CheckpointCollectionPlan out{0, {}};\n\
    \    std::size_t l = 0, r = 0, i = 0, j = 0;\n    std::int64_t x = 0, y = 0;\n\
    \    auto settle = [&]() {\n        const bool first = x >= y;\n        out.gain\
    \ += std::max(x, y);\n        const auto s = first ? l : r, t = first ? i : j;\n\
    \        if (s < t)\n            out.runs.push_back({first ? 0 : 1, s, t});\n\
    \        l = i;\n        r = j;\n        x = y = 0;\n    };\n    while (i < a.size()\
    \ && j < b.size()) {\n        if (a[i] < b[j]) {\n            x += a[i++];\n \
    \       } else if (b[j] < a[i]) {\n            y += b[j++];\n        } else {\n\
    \            x += a[i++];\n            y += b[j++];\n            settle();\n \
    \       }\n    }\n    while (i < a.size())\n        x += a[i++];\n    while (j\
    \ < b.size())\n        y += b[j++];\n    settle();\n    return out;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/EarliestCalendarMarking.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestCalendarMarking.hpp.html\n\
    #line 11 \"daily/algorithm/EarliestCalendarMarking.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct CalendarMarkAction {\n    int index;\n    bool mark;\n}; // -1,false\
    \ = idle\n// Each day: decrement any positive counter, mark the day's named counter\
    \ if it\n// is zero and unmarked, or idle. Return the shortest prefix marking\
    \ all counters.\ninline std::optional<std::vector<CalendarMarkAction>>\nearliest_calendar_marking(std::span<const\
    \ int> p, std::span<const int> calendar) {\n    if (p.size() > std::size_t(std::numeric_limits<int>::max())\
    \ ||\n        calendar.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"calendar length\");\n    const int n = int(p.size()),\
    \ m = int(calendar.size());\n    for (int x : p)\n        if (x < 0)\n       \
    \     return std::nullopt;\n    for (int v : calendar)\n        if (v < -1 ||\
    \ v >= n)\n            return std::nullopt;\n    auto check = [&](int end, std::vector<int>\
    \ &latest) {\n        latest.assign(n, -1);\n        for (int i = 0; i < end;\
    \ ++i)\n            if (calendar[i] >= 0)\n                latest[calendar[i]]\
    \ = i;\n        if (std::find(latest.begin(), latest.end(), -1) != latest.end())\n\
    \            return false;\n        std::int64_t credits = 0;\n        for (int\
    \ i = 0; i < end; ++i) {\n            const int s = calendar[i];\n           \
    \ if (s >= 0 && latest[s] == i) {\n                credits -= p[s];\n        \
    \        if (credits < 0)\n                    return false;\n            } else\n\
    \                ++credits;\n        }\n        return true;\n    };\n    std::vector<int>\
    \ latest;\n    if (!check(m, latest))\n        return std::nullopt;\n    int lo\
    \ = 0, hi = m;\n    while (lo < hi) {\n        int mid = lo + (hi - lo) / 2;\n\
    \        if (check(mid, latest))\n            hi = mid;\n        else\n      \
    \      lo = mid + 1;\n    }\n    check(lo, latest);\n    std::vector<int> order,\
    \ rem(p.begin(), p.end());\n    for (int i = 0; i < lo; ++i)\n        if (calendar[i]\
    \ >= 0 && latest[calendar[i]] == i)\n            order.push_back(calendar[i]);\n\
    \    std::vector<CalendarMarkAction> out(lo, {-1, false});\n    std::size_t t\
    \ = 0;\n    for (int i = 0; i < lo; ++i) {\n        const int s = calendar[i];\n\
    \        if (s >= 0 && latest[s] == i) {\n            out[i] = {s, true};\n  \
    \          continue;\n        }\n        while (t < order.size() && !rem[order[t]])\n\
    \            ++t;\n        if (t < order.size()) {\n            const auto v =\
    \ order[t];\n            --rem[v];\n            out[i] = {v, false};\n       \
    \ }\n    }\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IllegalCarRemovalCosts.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IllegalCarRemovalCosts.hpp.html\n\
    #line 11 \"daily/algorithm/IllegalCarRemovalCosts.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct IllegalRemovalPlan {\n    std::int64_t cost;\n    std::size_t prefix,\
    \ suffix;\n    std::vector<std::size_t> inside;\n};\n// Remove a first / last\
    \ item at fixed prices or any marked interior item at its price.\ninline std::optional<IllegalRemovalPlan>\
    \ illegal_car_removal_costs(std::span<const int> marked,\n                   \
    \                                                int front, int back,\n      \
    \                                                             std::span<const\
    \ int> inner) {\n    if (front < 0 || back < 0 || marked.size() != inner.size())\n\
    \        return std::nullopt;\n    if (marked.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"car length\");\n    const int n = int(marked.size());\n\
    \    std::int64_t sum = 0, best_left = 0, left_total = 0, right_total = 0;\n \
    \   for (int i = 0; i < n; ++i) {\n        if ((marked[i] != 0 && marked[i] !=\
    \ 1) || inner[i] < 0)\n            return std::nullopt;\n        right_total +=\
    \ marked[i] ? std::min(back, inner[i]) : back;\n    }\n    std::int64_t answer\
    \ = right_total;\n    int l = 0, win_l = 0, win_r = 0;\n    for (int r = 1; r\
    \ <= n; ++r) {\n        const int m = marked[r - 1];\n        sum += m ? inner[r\
    \ - 1] : 0;\n        left_total += m ? std::min(front, inner[r - 1]) : front;\n\
    \        right_total -= m ? std::min(back, inner[r - 1]) : back;\n        const\
    \ auto term = left_total - sum;\n        if (term < best_left) {\n           \
    \ best_left = term;\n            l = r;\n        }\n        const auto c = best_left\
    \ + sum + right_total;\n        if (c < answer) {\n            answer = c;\n \
    \           win_l = l;\n            win_r = r;\n        }\n    }\n    IllegalRemovalPlan\
    \ out{answer, std::size_t(win_l), std::size_t(n - win_r), {}};\n    // First remove\
    \ every ID in inside at its individual price, then trim all\n    // surviving\
    \ items of the original prefix/suffix spans from those ends.\n    for (int i =\
    \ 0; i < n; ++i)\n        if (marked[i]) {\n            if ((i < win_l && inner[i]\
    \ < front) || (i >= win_r && inner[i] < back) ||\n                (win_l <= i\
    \ && i < win_r))\n                out.inside.push_back(std::size_t(i));\n    \
    \    }\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedCooldownWaits.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedCooldownWaits.hpp.html\n\
    #line 7 \"daily/algorithm/OrderedCooldownWaits.hpp\"\n#include <map>\n#line 12\
    \ \"daily/algorithm/OrderedCooldownWaits.hpp\"\n\nnamespace eez::daily {\nstruct\
    \ OrderedWaitPlan {\n    std::int64_t finish;\n    std::vector<std::int64_t> starts;\n\
    };\n// Keep task order; unit durations, release times and a task-specific cooldown\n\
    // imposed AFTER each occurrence on later occurrences of that same label.\ninline\
    \ std::optional<OrderedWaitPlan> ordered_cooldown_waits(std::span<const int> label,\n\
    \                                                             std::span<const\
    \ int> release,\n                                                            \
    \ std::span<const int> cooldown) {\n    if (label.size() != release.size() ||\
    \ label.size() != cooldown.size())\n        return std::nullopt;\n    if (label.size()\
    \ > std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    task length\");\n    OrderedWaitPlan out{0, {}};\n    std::map<int, std::int64_t>\
    \ ready;\n    for (std::size_t i = 0; i < label.size(); ++i) {\n        if (release[i]\
    \ < 0 || cooldown[i] < 0)\n            return std::nullopt;\n        auto &next\
    \ = ready[label[i]];\n        const auto s = std::max({out.finish, next, std::int64_t(release[i])});\n\
    \        out.starts.push_back(s);\n        out.finish = s + 1;\n        next =\
    \ out.finish + cooldown[i];\n    }\n    return out;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/OrderedMonotonePairSplit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMonotonePairSplit.hpp.html\n\
    #line 11 \"daily/algorithm/OrderedMonotonePairSplit.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct MonotonePairPlan {\n    std::uint32_t count;\n    std::vector<int>\
    \ increasing, decreasing;\n};\n// Split p[i]=a[i]+b[i] into NONNEGATIVE rails:\
    \ a weakly rising, b weakly falling.\n// The allowed inclusive range for a[i]\
    \ is [lo[i],hi[i]]. Count modulo mod and give one witness.\ninline std::optional<MonotonePairPlan>\n\
    ordered_monotone_pair_split(std::span<const int> p, std::span<const int> lo,\n\
    \                            std::span<const int> hi, std::uint32_t mod,\n   \
    \                         std::size_t budget = 20'000'000) {\n    if (!mod ||\
    \ p.size() != lo.size() || p.size() != hi.size())\n        return std::nullopt;\n\
    \    MonotonePairPlan out{std::uint32_t(1 % mod), {}, {}};\n    if (p.empty())\n\
    \        return out;\n    int bound = 0, prev = 0;\n    for (std::size_t i = 0;\
    \ i < p.size(); ++i) {\n        if (p[i] < 0 || lo[i] < 0 || hi[i] < lo[i] ||\
    \ hi[i] > p[i])\n            return std::nullopt;\n        const auto rise = i\
    \ ? std::max<std::int64_t>(0, std::int64_t(p[i]) - p[i - 1]) : 0;\n        const\
    \ auto a = std::max<std::int64_t>(lo[i], prev + rise);\n        if (a > hi[i])\n\
    \            return std::nullopt;\n        prev = int(a);\n        out.increasing.push_back(prev);\n\
    \        out.decreasing.push_back(p[i] - prev);\n        bound = std::max(bound,\
    \ hi[i]);\n    }\n    if (bound == std::numeric_limits<int>::max() || std::size_t(bound)\
    \ + 1 > budget / p.size())\n        throw std::length_error(\"monotone split DP\
    \ budget\");\n    std::vector<std::uint32_t> dp(bound + 1), next(bound + 1);\n\
    \    for (int x = lo[0]; x <= hi[0]; ++x)\n        dp[x] = std::uint32_t(1 % mod);\n\
    \    for (std::size_t i = 1; i < p.size(); ++i) {\n        const auto gap = std::max(0,\
    \ p[i] - p[i - 1]);\n        std::uint64_t sum = 0;\n        for (int x = 0; x\
    \ <= bound; ++x) {\n            if (x >= gap) {\n                sum += dp[x -\
    \ gap];\n                if (sum >= mod)\n                    sum -= mod;\n  \
    \          }\n            next[x] = (lo[i] <= x && x <= hi[i]) ? std::uint32_t(sum)\
    \ : 0;\n        }\n        dp.swap(next);\n    }\n    std::uint64_t sum = 0;\n\
    \    for (auto x : dp) {\n        sum += x;\n        if (sum >= mod)\n       \
    \     sum -= mod;\n    }\n    out.count = std::uint32_t(sum);\n    return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/IndivisibleRightBulkPush.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndivisibleRightBulkPush.hpp.html\n\
    #line 11 \"daily/algorithm/IndivisibleRightBulkPush.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct BulkSweep {\n    std::size_t first, destination;\n}; // Execute i\
    \ -> i+1 for first<=i<destination.\nstruct RightBulkPushPlan {\n    std::uint64_t\
    \ moves;\n    std::vector<BulkSweep> sweeps;\n};\n// Move ALL contents of one\
    \ position to its next position, without ever splitting masses.\ninline std::optional<RightBulkPushPlan>\
    \ indivisible_right_bulk_push(std::span<const int> p,\n                      \
    \                                              std::span<const int> q) {\n   \
    \ if (p.size() != q.size())\n        return std::nullopt;\n    if (p.size() >\
    \ std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    bulk push length\");\n    for (int x : p)\n        if (x < 0)\n            return\
    \ std::nullopt;\n    for (int x : q)\n        if (x < 0)\n            return std::nullopt;\n\
    \    RightBulkPushPlan out{0, {}};\n    std::size_t at = 0;\n    for (std::size_t\
    \ j = 0; j < p.size(); ++j)\n        if (q[j] > 0) {\n            while (at <\
    \ p.size() && !p[at])\n                ++at;\n            const auto l = at;\n\
    \            std::int64_t sum = 0;\n            while (at < p.size() && sum <\
    \ q[j])\n                sum += p[at++];\n            if (sum != q[j] || at -\
    \ 1 > j)\n                return std::nullopt;\n            out.moves += j - l;\n\
    \            if (l < j)\n                out.sweeps.push_back({l, j});\n     \
    \   }\n    while (at < p.size() && !p[at])\n        ++at;\n    if (at != p.size())\n\
    \        return std::nullopt;\n    std::reverse(out.sweeps.begin(), out.sweeps.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AsymmetricSlopeLowering.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/AsymmetricSlopeLowering.hpp.html\n\
    #line 11 \"daily/algorithm/AsymmetricSlopeLowering.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct SlopeLoweringPlan {\n    std::uint64_t moves;\n    std::vector<int>\
    \ result;\n};\n// Lower individual entries until each edge rise <=up[i] and fall\
    \ <=down[i].\ninline std::optional<SlopeLoweringPlan> asymmetric_slope_lowering(std::span<const\
    \ int> p,\n                                                                  std::span<const\
    \ int> up,\n                                                                 \
    \ std::span<const int> down) {\n    const auto m = p.empty() ? 0 : p.size() -\
    \ 1;\n    if (up.size() != m || down.size() != m)\n        return std::nullopt;\n\
    \    if (p.size() > std::size_t(std::numeric_limits<int>::max()))\n        throw\
    \ std::length_error(\"slope length\");\n    SlopeLoweringPlan out{0, {p.begin(),\
    \ p.end()}};\n    for (std::size_t i = 0; i < m; ++i) {\n        if (up[i] < 0\
    \ || down[i] < 0)\n            return std::nullopt;\n        out.result[i + 1]\
    \ =\n            int(std::min<std::int64_t>(out.result[i + 1], std::int64_t(out.result[i])\
    \ + up[i]));\n    }\n    for (auto j = m; j > 0; --j)\n        out.result[j -\
    \ 1] = int(\n            std::min<std::int64_t>(out.result[j - 1], std::int64_t(out.result[j])\
    \ + down[j - 1]));\n    for (std::size_t i = 0; i < p.size(); ++i)\n        out.moves\
    \ += std::uint64_t(std::int64_t(p[i]) - out.result[i]);\n    return out;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/ParallelModuloIncrementSorting.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelModuloIncrementSorting.hpp.html\n\
    #line 9 \"daily/algorithm/ParallelModuloIncrementSorting.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct ModuloIncrementPlan {\n    int rounds;\n    std::vector<int> uses,\
    \ result;\n};\n// In each round increment any subset of entries by 1 mod M. Make\
    \ P nondecreasing.\ninline std::optional<ModuloIncrementPlan> parallel_modulo_increment_sorting(std::span<const\
    \ int> p,\n                                                                  \
    \          int mod) {\n    if (mod <= 0)\n        return std::nullopt;\n    for\
    \ (int x : p)\n        if (x < 0 || x >= mod)\n            return std::nullopt;\n\
    \    auto check = [&](int k, std::vector<int> *out) {\n        int prev = 0;\n\
    \        for (int x : p) {\n            const auto far = std::int64_t(x) + k;\n\
    \            if (x <= prev) {\n                if (far < prev)\n             \
    \       return false;\n            } else if (far < std::int64_t(mod) + prev)\n\
    \                prev = x;\n            if (out)\n                out->push_back(prev);\n\
    \        }\n        return true;\n    };\n    int lo = 0, hi = mod - 1;\n    while\
    \ (lo < hi) {\n        int mid = lo + (hi - lo) / 2;\n        if (check(mid, nullptr))\n\
    \            hi = mid;\n        else\n            lo = mid + 1;\n    }\n    ModuloIncrementPlan\
    \ out{lo, {}, {}};\n    check(lo, &out.result);\n    for (std::size_t i = 0; i\
    \ < p.size(); ++i) {\n        const auto d = std::int64_t(out.result[i]) - p[i];\n\
    \        out.uses.push_back(int(d < 0 ? d + mod : d));\n    }\n    return out;\n\
    }\n} // namespace eez::daily\n#line 11 \"tests/sequence_transforms/range_10.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <iostream>\n#line 15 \"tests/sequence_transforms/range_10.cpp\"\
    \n#include <queue>\n#include <set>\nusing V = std::vector<int>;\nusing namespace\
    \ eez::daily;\nauto words(int n, int k) {\n    std::vector<V> a(1);\n    for (int\
    \ i = 0; i < n; ++i) {\n        std::vector<V> b;\n        for (auto &x : a) {\n\
    \            for (int y = 0; y < k; ++y) {\n                auto z = x;\n    \
    \            z.push_back(y);\n                b.push_back(z);\n            }\n\
    \        }\n        a.swap(b);\n    }\n    return a;\n}\nint main() {\n    int\
    \ cases = 0;\n    for (int n = 0; n <= 6; ++n)\n        for (auto &p : words(n,\
    \ 3)) {\n            for (int w = 1; w <= n + 1; ++w) {\n                int best\
    \ = 999;\n                for (int m = 0; m < (1 << n); ++m) {\n             \
    \       auto y = p;\n                    int c = 0;\n                    for (int\
    \ i = 0; i < n; ++i)\n                        if (m >> i & 1) {\n            \
    \                c += 2 - p[i];\n                            y[i] = 2;\n     \
    \                   }\n                    bool ok = true;\n                 \
    \   for (int i = 0; i + w <= n; ++i)\n                        if (*std::max_element(y.begin()\
    \ + i, y.begin() + i + w) < 2)\n                            ok = false;\n    \
    \                if (ok)\n                        best = std::min(best, c);\n\
    \                }\n                auto s = every_window_threshold_raises(p,\
    \ w, 2);\n                assert(s && int(s->units) == best);\n              \
    \  auto y = p;\n                int cost = 0;\n                for (auto i : s->raised)\
    \ {\n                    assert(y[i] < 2);\n                    cost += 2 - y[i];\n\
    \                    y[i] = 2;\n                }\n                assert(cost\
    \ == best);\n                for (int i = 0; i + w <= n; ++i) {\n            \
    \        assert(*std::max_element(y.begin() + i, y.begin() + i + w) >= 2);\n \
    \               }\n                ++cases;\n            }\n        }\n    for\
    \ (int n = 0; n <= 5; ++n)\n        for (auto p : words(n, 3)) {\n           \
    \ for (int &x : p)\n                --x;\n            V c(2 * n);\n          \
    \  for (int i = 0; i < 2 * n; ++i)\n                c[i] = (i * 5 + 3) % 7;\n\
    \            for (int g = 0; g <= n; ++g) {\n                int best = 999;\n\
    \                for (auto &y : words(n, 2)) {\n                    int val =\
    \ 0, runs = 0;\n                    bool ok = true;\n                    for (int\
    \ i = 0; i < n; ++i) {\n                        if (p[i] >= 0 && y[i] != p[i])\
    \ {\n                            ok = false;\n                        }\n    \
    \                    if (p[i] < 0)\n                            val += c[2 * i\
    \ + y[i]];\n                        runs += !i || y[i] != y[i - 1];\n        \
    \            }\n                    if (ok && runs == g)\n                   \
    \     best = std::min(best, val);\n                }\n                auto s =\
    \ paint_exact_neighborhood_count(p, 2, g, c);\n                assert((s ? int(s->cost)\
    \ : 999) == best);\n                if (s) {\n                    int val = 0,\
    \ runs = 0;\n                    for (int i = 0; i < n; ++i) {\n             \
    \           if (p[i] >= 0)\n                            assert(s->colors[i] ==\
    \ p[i]);\n                        else\n                            val += c[2\
    \ * i + s->colors[i]];\n                        runs += !i || s->colors[i] !=\
    \ s->colors[i - 1];\n                    }\n                    assert(runs ==\
    \ g && val == best);\n                }\n                ++cases;\n          \
    \  }\n        }\n    for (int m = 0; m < 128; ++m)\n        for (int k = 0; k\
    \ < 128; ++k) {\n            V roads[2];\n            for (int i = 0; i < 7; ++i)\
    \ {\n                if (m >> i & 1)\n                    roads[0].push_back(i\
    \ - 3);\n                if (k >> i & 1)\n                    roads[1].push_back(i\
    \ - 3);\n            }\n            auto dfs = [&](auto &&self, int lane, int\
    \ pos) -> int {\n                if (pos == int(roads[lane].size()))\n       \
    \             return 0;\n                const int v = roads[lane][pos];\n   \
    \             auto it = std::find(roads[1 - lane].begin(), roads[1 - lane].end(),\
    \ v);\n                int best = self(self, lane, pos + 1);\n               \
    \ if (it != roads[1 - lane].end())\n                    best =\n             \
    \           std::max(best, self(self, 1 - lane, int(it - roads[1 - lane].begin())\
    \ + 1));\n                return v + best;\n            };\n            int opt\
    \ = std::max(dfs(dfs, 0, 0), dfs(dfs, 1, 0));\n            auto a = two_road_checkpoint_collection(roads[0],\
    \ roads[1]);\n            assert(a && a->gain == opt);\n            int val =\
    \ 0;\n            for (auto [lane, l, r] : a->runs)\n                for (auto\
    \ i = l; i < r; ++i)\n                    val += roads[lane][i];\n           \
    \ assert(val == opt);\n            ++cases;\n        }\n    for (int n = 0; n\
    \ <= 3; ++n)\n        for (auto &p : words(n, 2))\n            for (auto d : words(5,\
    \ n + 1)) {\n                for (int &x : d) {\n                    --x;\n  \
    \              }\n                std::set<std::pair<V, int>> states{{p, 0}};\n\
    \                int best = n ? 99 : 0;\n                for (int t = 0; t < int(d.size());\
    \ ++t) {\n                    auto next = states;\n                    for (auto\
    \ [v, m] : states) {\n                        for (int i = 0; i < n; ++i)\n  \
    \                          if (v[i]) {\n                                --v[i];\n\
    \                                next.emplace(v, m);\n                       \
    \         ++v[i];\n                            }\n                        if (d[t]\
    \ >= 0 && v[d[t]] == 0)\n                            next.emplace(v, m | (1 <<\
    \ d[t]));\n                    }\n                    states.swap(next);\n   \
    \                 for (auto &[v, m] : states)\n                        if (m ==\
    \ (1 << n) - 1)\n                            best = std::min(best, t + 1);\n \
    \               }\n                auto a = earliest_calendar_marking(p, d);\n\
    \                assert((a ? int(a->size()) : 99) == best);\n                if\
    \ (a) {\n                    V v = p;\n                    int mask = 0;\n   \
    \                 for (int t = 0; t < int(a->size()); ++t) {\n               \
    \         auto [i, mark] = (*a)[t];\n                        if (i < 0)\n    \
    \                        continue;\n                        if (mark) {\n    \
    \                        assert(d[t] == i && !v[i] && !(mask >> i & 1));\n   \
    \                         mask |= 1 << i;\n                        } else {\n\
    \                            assert(v[i] > 0);\n                            --v[i];\n\
    \                        }\n                    }\n                    assert(mask\
    \ == (1 << n) - 1);\n                }\n                ++cases;\n           \
    \ }\n    for (int n = 0; n <= 7; ++n)\n        for (auto &a : words(n, 2))\n \
    \           for (int l = 0; l < 4; ++l)\n                for (int r = 0; r < 4;\
    \ ++r) {\n                    V inner(n);\n                    for (int i = 0;\
    \ i < n; ++i)\n                        inner[i] = (3 * i + n) % 5;\n         \
    \           V dp(1 << n, 9999);\n                    dp.back() = 0;\n        \
    \            int opt = 9999;\n                    for (int m = (1 << n) - 1; m\
    \ >= 0; --m) {\n                        int low = n, high = -1;\n            \
    \            bool clear = true;\n                        for (int i = 0; i < n;\
    \ ++i)\n                            if (m >> i & 1) {\n                      \
    \          low = std::min(low, i);\n                                high = i;\n\
    \                                if (a[i]) {\n                               \
    \     clear = false;\n                                    dp[m ^ (1 << i)] = std::min(dp[m\
    \ ^ (1 << i)], dp[m] + inner[i]);\n                                }\n       \
    \                     }\n                        if (clear)\n                \
    \            opt = std::min(opt, dp[m]);\n                        if (high >=\
    \ 0) {\n                            dp[m ^ (1 << low)] = std::min(dp[m ^ (1 <<\
    \ low)], dp[m] + l);\n                            dp[m ^ (1 << high)] = std::min(dp[m\
    \ ^ (1 << high)], dp[m] + r);\n                        }\n                   \
    \ }\n                    auto s = illegal_car_removal_costs(a, l, r, inner);\n\
    \                    assert(s && s->cost == opt);\n                    int paid\
    \ = 0;\n                    V live(n, 1);\n                    for (auto i : s->inside)\
    \ {\n                        assert(a[i] && live[i]);\n                      \
    \  live[i] = 0;\n                        paid += inner[i];\n                 \
    \   }\n                    for (int i = 0; i < n; ++i)\n                     \
    \   if (live[i]) {\n                            if (std::size_t(i) < s->prefix)\n\
    \                                paid += l;\n                            else\
    \ if (std::size_t(n - i) <= s->suffix)\n                                paid +=\
    \ r;\n                            else\n                                assert(!a[i]);\n\
    \                        }\n                    assert(paid == opt);\n       \
    \             ++cases;\n                }\n    for (int n = 0; n <= 6; ++n)\n\
    \        for (auto &p : words(n, 2)) {\n            V release(n), cool(n);\n \
    \           for (int i = 0; i < n; ++i) {\n                release[i] = (i + 1)\
    \ % 4;\n                cool[i] = (i + 2) % 4;\n            }\n            auto\
    \ s = ordered_cooldown_waits(p, release, cool);\n            assert(s);\n    \
    \        std::map<std::pair<int, V>, int> memo;\n            auto opt = [&](auto\
    \ &&self, int t, V &planned) -> int {\n                int i = int(planned.size());\n\
    \                if (i == n)\n                    return t;\n                int\
    \ best = 100;\n                for (int x = t; x <= t + 5; ++x) {\n          \
    \          bool ok = x >= release[i];\n                    for (int j = i - 1;\
    \ j >= 0; --j)\n                        if (p[i] == p[j]) {\n                \
    \            ok = ok && x >= planned[j] + 1 + cool[j];\n                     \
    \       break;\n                        }\n                    if (ok) {\n   \
    \                     planned.push_back(x);\n                        best = std::min(best,\
    \ self(self, x + 1, planned));\n                        planned.pop_back();\n\
    \                    }\n                }\n                return best;\n    \
    \        };\n            V plan;\n            assert(s->finish == opt(opt, 0,\
    \ plan));\n            ++cases;\n        }\n    for (int n = 0; n <= 5; ++n)\n\
    \        for (auto &p : words(n, 3))\n            for (int mode = 0; mode < 2;\
    \ ++mode) {\n                V a(n), b = p;\n                for (int j = 0; j\
    \ < n; ++j)\n                    if (mode && j % 2) {\n                      \
    \  a[j] = p[j] / 2;\n                        b[j] = p[j] / 2;\n              \
    \      }\n                int count = 0;\n                for (auto &x : words(n,\
    \ 3)) {\n                    bool ok = true;\n                    for (int i =\
    \ 0; i < n; ++i) {\n                        if (x[i] < a[i] || x[i] > b[i])\n\
    \                            ok = false;\n                        if (i && (x[i]\
    \ < x[i - 1] || p[i] - x[i] > p[i - 1] - x[i - 1]))\n                        \
    \    ok = false;\n                    }\n                    count += ok;\n  \
    \              }\n                for (unsigned mod : {1u, 3u, 4u, UINT32_MAX})\
    \ {\n                    auto s = ordered_monotone_pair_split(p, a, b, mod);\n\
    \                    assert(bool(s) == (count != 0));\n                    if\
    \ (s) {\n                        assert(s->count == unsigned(count) % mod &&\n\
    \                               std::is_sorted(s->increasing.begin(), s->increasing.end())\
    \ &&\n                               std::is_sorted(s->decreasing.rbegin(), s->decreasing.rend()));\n\
    \                        for (int i = 0; i < n; ++i)\n                       \
    \     assert(s->increasing[i] + s->decreasing[i] == p[i]);\n                 \
    \   }\n                    ++cases;\n                }\n            }\n    for\
    \ (int n = 0; n <= 5; ++n) {\n        auto all = words(n, 3);\n        for (auto\
    \ &p : all) {\n            std::map<V, int> d;\n            d[p] = 0;\n      \
    \      std::queue<V> q;\n            q.push(p);\n            while (!q.empty())\
    \ {\n                auto v = q.front();\n                q.pop();\n         \
    \       for (int i = 0; i + 1 < n; ++i)\n                    if (v[i]) {\n   \
    \                     auto y = v;\n                        y[i + 1] += y[i];\n\
    \                        y[i] = 0;\n                        if (d.try_emplace(y,\
    \ d[v] + 1).second)\n                            q.push(y);\n                \
    \    }\n            }\n            V up(std::max(0, n - 1)), down(up.size());\n\
    \            for (int j = 0; j + 1 < n; ++j) {\n                up[j] = (p[j]\
    \ + j) % 2;\n                down[j] = (p[j + 1] + j) % 2;\n            }\n  \
    \          int best = 999;\n            for (auto &y : all) {\n              \
    \  auto s = indivisible_right_bulk_push(p, y);\n                auto it = d.find(y);\n\
    \                assert(bool(s) == (it != d.end()));\n                if (s) {\n\
    \                    assert(int(s->moves) == it->second);\n                  \
    \  auto v = p;\n                    int t = 0;\n                    for (auto\
    \ [l, r] : s->sweeps)\n                        for (auto j = l; j < r; ++j) {\n\
    \                            v[j + 1] += v[j];\n                            v[j]\
    \ = 0;\n                            ++t;\n                        }\n        \
    \            assert(v == y && t == it->second);\n                }\n         \
    \       int cost = 0;\n                bool ok = true;\n                for (int\
    \ i = 0; i < n; ++i) {\n                    cost += p[i] - y[i];\n           \
    \         ok = ok && y[i] <= p[i];\n                    if (i)\n             \
    \           ok = ok && y[i] - y[i - 1] <= up[i - 1] && y[i - 1] - y[i] <= down[i\
    \ - 1];\n                }\n                if (ok)\n                    best\
    \ = std::min(best, cost);\n                ++cases;\n            }\n         \
    \   auto v = asymmetric_slope_lowering(p, up, down);\n            assert(v &&\
    \ int(v->moves) == best);\n            ++cases;\n        }\n    }\n    for (int\
    \ mod = 1; mod <= 4; ++mod)\n        for (int n = 0; n <= 5; ++n) {\n        \
    \    auto all = words(n, mod);\n            for (auto &p : all) {\n          \
    \      int best = mod;\n                for (auto &y : all)\n                \
    \    if (std::is_sorted(y.begin(), y.end())) {\n                        int k\
    \ = 0;\n                        for (int i = 0; i < n; ++i)\n                \
    \            k = std::max(k, (y[i] - p[i] + mod) % mod);\n                   \
    \     best = std::min(best, k);\n                    }\n                auto s\
    \ = parallel_modulo_increment_sorting(p, mod);\n                assert(s && s->rounds\
    \ == best &&\n                       std::is_sorted(s->result.begin(), s->result.end()));\n\
    \                for (int i = 0; i < n; ++i) {\n                    assert((p[i]\
    \ + s->uses[i]) % mod == s->result[i] && s->uses[i] <= best);\n              \
    \  }\n                ++cases;\n            }\n        }\n    std::cout << \"\
    range 10: \" << cases << \" independent comparisons passed\\n\";\n}\n"
  code: "#include \"daily/algorithm/EveryWindowThresholdRaises.hpp\"\n#include \"\
    daily/algorithm/PaintExactNeighborhoodCount.hpp\"\n#include \"daily/algorithm/TwoRoadCheckpointCollection.hpp\"\
    \n#include \"daily/algorithm/EarliestCalendarMarking.hpp\"\n#include \"daily/algorithm/IllegalCarRemovalCosts.hpp\"\
    \n#include \"daily/algorithm/OrderedCooldownWaits.hpp\"\n#include \"daily/algorithm/OrderedMonotonePairSplit.hpp\"\
    \n#include \"daily/algorithm/IndivisibleRightBulkPush.hpp\"\n#include \"daily/algorithm/AsymmetricSlopeLowering.hpp\"\
    \n#include \"daily/algorithm/ParallelModuloIncrementSorting.hpp\"\n#include <bit>\n\
    #include <cassert>\n#include <iostream>\n#include <map>\n#include <queue>\n#include\
    \ <set>\nusing V = std::vector<int>;\nusing namespace eez::daily;\nauto words(int\
    \ n, int k) {\n    std::vector<V> a(1);\n    for (int i = 0; i < n; ++i) {\n \
    \       std::vector<V> b;\n        for (auto &x : a) {\n            for (int y\
    \ = 0; y < k; ++y) {\n                auto z = x;\n                z.push_back(y);\n\
    \                b.push_back(z);\n            }\n        }\n        a.swap(b);\n\
    \    }\n    return a;\n}\nint main() {\n    int cases = 0;\n    for (int n = 0;\
    \ n <= 6; ++n)\n        for (auto &p : words(n, 3)) {\n            for (int w\
    \ = 1; w <= n + 1; ++w) {\n                int best = 999;\n                for\
    \ (int m = 0; m < (1 << n); ++m) {\n                    auto y = p;\n        \
    \            int c = 0;\n                    for (int i = 0; i < n; ++i)\n   \
    \                     if (m >> i & 1) {\n                            c += 2 -\
    \ p[i];\n                            y[i] = 2;\n                        }\n  \
    \                  bool ok = true;\n                    for (int i = 0; i + w\
    \ <= n; ++i)\n                        if (*std::max_element(y.begin() + i, y.begin()\
    \ + i + w) < 2)\n                            ok = false;\n                   \
    \ if (ok)\n                        best = std::min(best, c);\n               \
    \ }\n                auto s = every_window_threshold_raises(p, w, 2);\n      \
    \          assert(s && int(s->units) == best);\n                auto y = p;\n\
    \                int cost = 0;\n                for (auto i : s->raised) {\n \
    \                   assert(y[i] < 2);\n                    cost += 2 - y[i];\n\
    \                    y[i] = 2;\n                }\n                assert(cost\
    \ == best);\n                for (int i = 0; i + w <= n; ++i) {\n            \
    \        assert(*std::max_element(y.begin() + i, y.begin() + i + w) >= 2);\n \
    \               }\n                ++cases;\n            }\n        }\n    for\
    \ (int n = 0; n <= 5; ++n)\n        for (auto p : words(n, 3)) {\n           \
    \ for (int &x : p)\n                --x;\n            V c(2 * n);\n          \
    \  for (int i = 0; i < 2 * n; ++i)\n                c[i] = (i * 5 + 3) % 7;\n\
    \            for (int g = 0; g <= n; ++g) {\n                int best = 999;\n\
    \                for (auto &y : words(n, 2)) {\n                    int val =\
    \ 0, runs = 0;\n                    bool ok = true;\n                    for (int\
    \ i = 0; i < n; ++i) {\n                        if (p[i] >= 0 && y[i] != p[i])\
    \ {\n                            ok = false;\n                        }\n    \
    \                    if (p[i] < 0)\n                            val += c[2 * i\
    \ + y[i]];\n                        runs += !i || y[i] != y[i - 1];\n        \
    \            }\n                    if (ok && runs == g)\n                   \
    \     best = std::min(best, val);\n                }\n                auto s =\
    \ paint_exact_neighborhood_count(p, 2, g, c);\n                assert((s ? int(s->cost)\
    \ : 999) == best);\n                if (s) {\n                    int val = 0,\
    \ runs = 0;\n                    for (int i = 0; i < n; ++i) {\n             \
    \           if (p[i] >= 0)\n                            assert(s->colors[i] ==\
    \ p[i]);\n                        else\n                            val += c[2\
    \ * i + s->colors[i]];\n                        runs += !i || s->colors[i] !=\
    \ s->colors[i - 1];\n                    }\n                    assert(runs ==\
    \ g && val == best);\n                }\n                ++cases;\n          \
    \  }\n        }\n    for (int m = 0; m < 128; ++m)\n        for (int k = 0; k\
    \ < 128; ++k) {\n            V roads[2];\n            for (int i = 0; i < 7; ++i)\
    \ {\n                if (m >> i & 1)\n                    roads[0].push_back(i\
    \ - 3);\n                if (k >> i & 1)\n                    roads[1].push_back(i\
    \ - 3);\n            }\n            auto dfs = [&](auto &&self, int lane, int\
    \ pos) -> int {\n                if (pos == int(roads[lane].size()))\n       \
    \             return 0;\n                const int v = roads[lane][pos];\n   \
    \             auto it = std::find(roads[1 - lane].begin(), roads[1 - lane].end(),\
    \ v);\n                int best = self(self, lane, pos + 1);\n               \
    \ if (it != roads[1 - lane].end())\n                    best =\n             \
    \           std::max(best, self(self, 1 - lane, int(it - roads[1 - lane].begin())\
    \ + 1));\n                return v + best;\n            };\n            int opt\
    \ = std::max(dfs(dfs, 0, 0), dfs(dfs, 1, 0));\n            auto a = two_road_checkpoint_collection(roads[0],\
    \ roads[1]);\n            assert(a && a->gain == opt);\n            int val =\
    \ 0;\n            for (auto [lane, l, r] : a->runs)\n                for (auto\
    \ i = l; i < r; ++i)\n                    val += roads[lane][i];\n           \
    \ assert(val == opt);\n            ++cases;\n        }\n    for (int n = 0; n\
    \ <= 3; ++n)\n        for (auto &p : words(n, 2))\n            for (auto d : words(5,\
    \ n + 1)) {\n                for (int &x : d) {\n                    --x;\n  \
    \              }\n                std::set<std::pair<V, int>> states{{p, 0}};\n\
    \                int best = n ? 99 : 0;\n                for (int t = 0; t < int(d.size());\
    \ ++t) {\n                    auto next = states;\n                    for (auto\
    \ [v, m] : states) {\n                        for (int i = 0; i < n; ++i)\n  \
    \                          if (v[i]) {\n                                --v[i];\n\
    \                                next.emplace(v, m);\n                       \
    \         ++v[i];\n                            }\n                        if (d[t]\
    \ >= 0 && v[d[t]] == 0)\n                            next.emplace(v, m | (1 <<\
    \ d[t]));\n                    }\n                    states.swap(next);\n   \
    \                 for (auto &[v, m] : states)\n                        if (m ==\
    \ (1 << n) - 1)\n                            best = std::min(best, t + 1);\n \
    \               }\n                auto a = earliest_calendar_marking(p, d);\n\
    \                assert((a ? int(a->size()) : 99) == best);\n                if\
    \ (a) {\n                    V v = p;\n                    int mask = 0;\n   \
    \                 for (int t = 0; t < int(a->size()); ++t) {\n               \
    \         auto [i, mark] = (*a)[t];\n                        if (i < 0)\n    \
    \                        continue;\n                        if (mark) {\n    \
    \                        assert(d[t] == i && !v[i] && !(mask >> i & 1));\n   \
    \                         mask |= 1 << i;\n                        } else {\n\
    \                            assert(v[i] > 0);\n                            --v[i];\n\
    \                        }\n                    }\n                    assert(mask\
    \ == (1 << n) - 1);\n                }\n                ++cases;\n           \
    \ }\n    for (int n = 0; n <= 7; ++n)\n        for (auto &a : words(n, 2))\n \
    \           for (int l = 0; l < 4; ++l)\n                for (int r = 0; r < 4;\
    \ ++r) {\n                    V inner(n);\n                    for (int i = 0;\
    \ i < n; ++i)\n                        inner[i] = (3 * i + n) % 5;\n         \
    \           V dp(1 << n, 9999);\n                    dp.back() = 0;\n        \
    \            int opt = 9999;\n                    for (int m = (1 << n) - 1; m\
    \ >= 0; --m) {\n                        int low = n, high = -1;\n            \
    \            bool clear = true;\n                        for (int i = 0; i < n;\
    \ ++i)\n                            if (m >> i & 1) {\n                      \
    \          low = std::min(low, i);\n                                high = i;\n\
    \                                if (a[i]) {\n                               \
    \     clear = false;\n                                    dp[m ^ (1 << i)] = std::min(dp[m\
    \ ^ (1 << i)], dp[m] + inner[i]);\n                                }\n       \
    \                     }\n                        if (clear)\n                \
    \            opt = std::min(opt, dp[m]);\n                        if (high >=\
    \ 0) {\n                            dp[m ^ (1 << low)] = std::min(dp[m ^ (1 <<\
    \ low)], dp[m] + l);\n                            dp[m ^ (1 << high)] = std::min(dp[m\
    \ ^ (1 << high)], dp[m] + r);\n                        }\n                   \
    \ }\n                    auto s = illegal_car_removal_costs(a, l, r, inner);\n\
    \                    assert(s && s->cost == opt);\n                    int paid\
    \ = 0;\n                    V live(n, 1);\n                    for (auto i : s->inside)\
    \ {\n                        assert(a[i] && live[i]);\n                      \
    \  live[i] = 0;\n                        paid += inner[i];\n                 \
    \   }\n                    for (int i = 0; i < n; ++i)\n                     \
    \   if (live[i]) {\n                            if (std::size_t(i) < s->prefix)\n\
    \                                paid += l;\n                            else\
    \ if (std::size_t(n - i) <= s->suffix)\n                                paid +=\
    \ r;\n                            else\n                                assert(!a[i]);\n\
    \                        }\n                    assert(paid == opt);\n       \
    \             ++cases;\n                }\n    for (int n = 0; n <= 6; ++n)\n\
    \        for (auto &p : words(n, 2)) {\n            V release(n), cool(n);\n \
    \           for (int i = 0; i < n; ++i) {\n                release[i] = (i + 1)\
    \ % 4;\n                cool[i] = (i + 2) % 4;\n            }\n            auto\
    \ s = ordered_cooldown_waits(p, release, cool);\n            assert(s);\n    \
    \        std::map<std::pair<int, V>, int> memo;\n            auto opt = [&](auto\
    \ &&self, int t, V &planned) -> int {\n                int i = int(planned.size());\n\
    \                if (i == n)\n                    return t;\n                int\
    \ best = 100;\n                for (int x = t; x <= t + 5; ++x) {\n          \
    \          bool ok = x >= release[i];\n                    for (int j = i - 1;\
    \ j >= 0; --j)\n                        if (p[i] == p[j]) {\n                \
    \            ok = ok && x >= planned[j] + 1 + cool[j];\n                     \
    \       break;\n                        }\n                    if (ok) {\n   \
    \                     planned.push_back(x);\n                        best = std::min(best,\
    \ self(self, x + 1, planned));\n                        planned.pop_back();\n\
    \                    }\n                }\n                return best;\n    \
    \        };\n            V plan;\n            assert(s->finish == opt(opt, 0,\
    \ plan));\n            ++cases;\n        }\n    for (int n = 0; n <= 5; ++n)\n\
    \        for (auto &p : words(n, 3))\n            for (int mode = 0; mode < 2;\
    \ ++mode) {\n                V a(n), b = p;\n                for (int j = 0; j\
    \ < n; ++j)\n                    if (mode && j % 2) {\n                      \
    \  a[j] = p[j] / 2;\n                        b[j] = p[j] / 2;\n              \
    \      }\n                int count = 0;\n                for (auto &x : words(n,\
    \ 3)) {\n                    bool ok = true;\n                    for (int i =\
    \ 0; i < n; ++i) {\n                        if (x[i] < a[i] || x[i] > b[i])\n\
    \                            ok = false;\n                        if (i && (x[i]\
    \ < x[i - 1] || p[i] - x[i] > p[i - 1] - x[i - 1]))\n                        \
    \    ok = false;\n                    }\n                    count += ok;\n  \
    \              }\n                for (unsigned mod : {1u, 3u, 4u, UINT32_MAX})\
    \ {\n                    auto s = ordered_monotone_pair_split(p, a, b, mod);\n\
    \                    assert(bool(s) == (count != 0));\n                    if\
    \ (s) {\n                        assert(s->count == unsigned(count) % mod &&\n\
    \                               std::is_sorted(s->increasing.begin(), s->increasing.end())\
    \ &&\n                               std::is_sorted(s->decreasing.rbegin(), s->decreasing.rend()));\n\
    \                        for (int i = 0; i < n; ++i)\n                       \
    \     assert(s->increasing[i] + s->decreasing[i] == p[i]);\n                 \
    \   }\n                    ++cases;\n                }\n            }\n    for\
    \ (int n = 0; n <= 5; ++n) {\n        auto all = words(n, 3);\n        for (auto\
    \ &p : all) {\n            std::map<V, int> d;\n            d[p] = 0;\n      \
    \      std::queue<V> q;\n            q.push(p);\n            while (!q.empty())\
    \ {\n                auto v = q.front();\n                q.pop();\n         \
    \       for (int i = 0; i + 1 < n; ++i)\n                    if (v[i]) {\n   \
    \                     auto y = v;\n                        y[i + 1] += y[i];\n\
    \                        y[i] = 0;\n                        if (d.try_emplace(y,\
    \ d[v] + 1).second)\n                            q.push(y);\n                \
    \    }\n            }\n            V up(std::max(0, n - 1)), down(up.size());\n\
    \            for (int j = 0; j + 1 < n; ++j) {\n                up[j] = (p[j]\
    \ + j) % 2;\n                down[j] = (p[j + 1] + j) % 2;\n            }\n  \
    \          int best = 999;\n            for (auto &y : all) {\n              \
    \  auto s = indivisible_right_bulk_push(p, y);\n                auto it = d.find(y);\n\
    \                assert(bool(s) == (it != d.end()));\n                if (s) {\n\
    \                    assert(int(s->moves) == it->second);\n                  \
    \  auto v = p;\n                    int t = 0;\n                    for (auto\
    \ [l, r] : s->sweeps)\n                        for (auto j = l; j < r; ++j) {\n\
    \                            v[j + 1] += v[j];\n                            v[j]\
    \ = 0;\n                            ++t;\n                        }\n        \
    \            assert(v == y && t == it->second);\n                }\n         \
    \       int cost = 0;\n                bool ok = true;\n                for (int\
    \ i = 0; i < n; ++i) {\n                    cost += p[i] - y[i];\n           \
    \         ok = ok && y[i] <= p[i];\n                    if (i)\n             \
    \           ok = ok && y[i] - y[i - 1] <= up[i - 1] && y[i - 1] - y[i] <= down[i\
    \ - 1];\n                }\n                if (ok)\n                    best\
    \ = std::min(best, cost);\n                ++cases;\n            }\n         \
    \   auto v = asymmetric_slope_lowering(p, up, down);\n            assert(v &&\
    \ int(v->moves) == best);\n            ++cases;\n        }\n    }\n    for (int\
    \ mod = 1; mod <= 4; ++mod)\n        for (int n = 0; n <= 5; ++n) {\n        \
    \    auto all = words(n, mod);\n            for (auto &p : all) {\n          \
    \      int best = mod;\n                for (auto &y : all)\n                \
    \    if (std::is_sorted(y.begin(), y.end())) {\n                        int k\
    \ = 0;\n                        for (int i = 0; i < n; ++i)\n                \
    \            k = std::max(k, (y[i] - p[i] + mod) % mod);\n                   \
    \     best = std::min(best, k);\n                    }\n                auto s\
    \ = parallel_modulo_increment_sorting(p, mod);\n                assert(s && s->rounds\
    \ == best &&\n                       std::is_sorted(s->result.begin(), s->result.end()));\n\
    \                for (int i = 0; i < n; ++i) {\n                    assert((p[i]\
    \ + s->uses[i]) % mod == s->result[i] && s->uses[i] <= best);\n              \
    \  }\n                ++cases;\n            }\n        }\n    std::cout << \"\
    range 10: \" << cases << \" independent comparisons passed\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/EveryWindowThresholdRaises.hpp
  - daily/algorithm/PaintExactNeighborhoodCount.hpp
  - daily/algorithm/TwoRoadCheckpointCollection.hpp
  - daily/algorithm/EarliestCalendarMarking.hpp
  - daily/algorithm/IllegalCarRemovalCosts.hpp
  - daily/algorithm/OrderedCooldownWaits.hpp
  - daily/algorithm/OrderedMonotonePairSplit.hpp
  - daily/algorithm/IndivisibleRightBulkPush.hpp
  - daily/algorithm/AsymmetricSlopeLowering.hpp
  - daily/algorithm/ParallelModuloIncrementSorting.hpp
  isVerificationFile: false
  path: tests/sequence_transforms/range_10.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:42:58+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/range_10.cpp
layout: document
redirect_from:
- /library/tests/sequence_transforms/range_10.cpp
- /library/tests/sequence_transforms/range_10.cpp.html
title: tests/sequence_transforms/range_10.cpp
---

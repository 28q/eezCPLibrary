---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/FlightCouponItinerary.hpp
    title: "\u8F9E\u66F8\u9806\u6700\u5C0F\u306E\u6709\u5411\u30AA\u30A4\u30E9\u30FC\
      \u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/HomeJumpExcursion.hpp
    title: "\u9023\u7D9A\u5F8C\u65B9\u30B8\u30E3\u30F3\u30D7\u7981\u6B62\u30FB\u7981\
      \u6B62\u5EA7\u6A19\u4ED8\u304D\u4E00\u6B21\u5143\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/RaceCarCommands.hpp
    title: "\u4F4D\u7F6E\u306B\u901F\u5EA6\u52A0\u7B97\u3057\u901F\u5EA6\u3092\u500D\
      \u5897\u30FB\u5358\u4F4D\u901F\u5EA6\u3078\u53CD\u8EE2\u3059\u308B\u6700\u77ED\
      \u547D\u4EE4\u5217"
  - icon: ':warning:'
    path: daily/algorithm/RiverStoneRemovals.hpp
    title: "K \u70B9\u4EE5\u4E0B\u3092\u524A\u9664\u3057\u305F\u96A3\u63A5\u6700\u5C0F\
      \u8DDD\u96E2\u306E\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/RoadLaneChanges.hpp
    title: "\u969C\u5BB3\u4F4D\u7F6E\u4ED8\u304D\u591A\u72B6\u614B\u306E\u524D\u9032\
      \u8CBB\u75280\u30FB\u72B6\u614B\u5909\u66F4\u8CBB\u75281\u306E\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/SnowBootWalk.hpp
    title: "\u9806\u5E8F\u4ED8\u304D\u95BE\u5024\u30FB\u8DF3\u8E8D\u5E45\u3092\u5207\
      \u308A\u66FF\u3048\u308B\u4E00\u6B21\u5143\u6700\u5C11\u5207\u66FF\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/TideCauseway.hpp
    title: "\u4E09\u89D2\u6CE2\u306E\u6642\u9593\u4F9D\u5B58\u5236\u7D04\u4ED8\u304D\
      \u4E00\u6B21\u5143\u9077\u79FB\u306E\u5230\u9054\u6027"
  - icon: ':warning:'
    path: daily/algorithm/ToadFrogExchange.hpp
    title: "\u552F\u4E00\u7A7A\u304D\u4F4D\u7F6E\u3078\u306E\u65B9\u5411\u4ED8\u304D\
      \u96A3\u63A5\u79FB\u52D5\u30FB\u98DB\u8D8A\u306B\u3088\u308B\u6700\u77ED\u5217\
      \u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/TreeQuotaExcursion.hpp
    title: "\u6728\u3067 K \u6307\u5B9A\u9802\u70B9\u4EE5\u4E0A\u3092\u542B\u3080\u6839\
      \u767A\u7740\u306E\u6700\u77ED\u9589\u6B69\u9053"
  - icon: ':warning:'
    path: daily/algorithm/TwoBankFerryQueue.hpp
    title: "\u5BB9\u91CF\u30FB\u6642\u523B\u4ED8\u304D\u4E8C\u3064\u306EFIFO\u5217\
      \u306E\u4EA4\u4E92\u79FB\u9001\u306E\u5230\u7740\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/algorithm/TideCauseway.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TideCauseway.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TideCauseway.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/TideCauseway.hpp\"\
    \nnamespace eez::daily {\n// Tide phase goes -k,-k+1,...,k-1, then wraps. Height\
    \ is the absolute signed phase.\ninline bool tide_causeway(std::span<const int>\
    \ depth, int k, int limit) {\n    using namespace transport_detail;\n    check(k\
    \ >= 0 && limit >= 0);\n    std::int64_t phase = -std::int64_t(k);\n    bool possible\
    \ = true;\n    for (int d : depth) {\n        check(d >= 0);\n        std::int64_t\
    \ room = std::int64_t(limit) - d;\n        if (room < 0)\n            possible\
    \ = false;\n        else if (room >= k)\n            phase = -std::int64_t(k);\n\
    \        else {\n            phase = std::max(-room, phase + 1);\n           \
    \ if (phase > room)\n                possible = false;\n        }\n    }\n   \
    \ return possible;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RiverStoneRemovals.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RiverStoneRemovals.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RiverStoneRemovals.hpp.html\n\
    #line 5 \"daily/algorithm/RiverStoneRemovals.hpp\"\nnamespace eez::daily {\nstruct\
    \ RiverRemovalPlan {\n    int min_gap;\n    std::vector<int> removed;\n};\ninline\
    \ RiverRemovalPlan river_stone_removals(int length, std::span<const int> stones,\
    \ int budget) {\n    using namespace transport_detail;\n    check(length > 0 &&\
    \ budget >= 0);\n    int n = size(stones.size());\n    std::vector<std::pair<int,\
    \ int>> v;\n    for (int i = 0; i < n; ++i) {\n        check(0 < stones[i] &&\
    \ stones[i] < length);\n        v.emplace_back(stones[i], i);\n    }\n    std::sort(v.begin(),\
    \ v.end());\n    for (int i = 1; i < n; ++i)\n        check(v[i - 1].first !=\
    \ v[i].first);\n    auto run = [&](int gap, std::vector<int> *out) {\n       \
    \ int used = 0, last = 0, id = -1;\n        for (auto [x, i] : v)\n          \
    \  if (x - last < gap) {\n                ++used;\n                if (out)\n\
    \                    out->push_back(i);\n            } else {\n              \
    \  last = x;\n                id = i;\n            }\n        if (length - last\
    \ < gap) {\n            ++used;\n            if (out)\n                out->push_back(id);\n\
    \        }\n        return used <= budget;\n    };\n    std::int64_t lo = 0, hi\
    \ = std::int64_t(length) + 1;\n    while (hi - lo > 1) {\n        int mid = int((lo\
    \ + hi) / 2);\n        if (run(mid, nullptr))\n            lo = mid;\n       \
    \ else\n            hi = mid;\n    }\n    std::vector<int> ans;\n    run(int(lo),\
    \ &ans);\n    return {int(lo), std::move(ans)};\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/FlightCouponItinerary.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlightCouponItinerary.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FlightCouponItinerary.hpp.html\n\
    #line 5 \"daily/algorithm/FlightCouponItinerary.hpp\"\n#include <optional>\n#include\
    \ <utility>\nnamespace eez::daily {\n// Smallest lexicographic vertex itinerary\
    \ that consumes every directed coupon exactly once.\ninline std::optional<std::vector<int>>\n\
    flight_coupon_itinerary(int n, int start, std::span<const std::pair<int, int>>\
    \ flights) {\n    using namespace transport_detail;\n    check(n > 0 && start\
    \ >= 0 && start < n);\n    int m = size(flights.size());\n    std::vector<std::vector<int>>\
    \ g(n);\n    std::vector<std::int64_t> d(n);\n    for (auto [u, v] : flights)\
    \ {\n        check(u >= 0 && u < n && v >= 0 && v < n);\n        g[u].push_back(v);\n\
    \        ++d[u];\n        --d[v];\n    }\n    int ends = 0;\n    for (int i =\
    \ 0; i < n; ++i) {\n        if (d[i] == -1)\n            ++ends;\n        else\
    \ if (d[i] != 0 && (i != start || d[i] != 1))\n            return std::nullopt;\n\
    \    }\n    if (ends > 1)\n        return std::nullopt;\n    for (auto &v : g)\n\
    \        std::sort(v.rbegin(), v.rend());\n    std::vector<int> stack{start},\
    \ ans;\n    while (!stack.empty()) {\n        int v = stack.back();\n        if\
    \ (g[v].empty()) {\n            ans.push_back(v);\n            stack.pop_back();\n\
    \        } else {\n            int u = g[v].back();\n            g[v].pop_back();\n\
    \            stack.push_back(u);\n        }\n    }\n    if (ans.size() != std::size_t(m)\
    \ + 1)\n        return std::nullopt;\n    std::reverse(ans.begin(), ans.end());\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TwoBankFerryQueue.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBankFerryQueue.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBankFerryQueue.hpp.html\n\
    #line 6 \"daily/algorithm/TwoBankFerryQueue.hpp\"\nnamespace eez::daily {\n//\
    \ Cars given in input order; stable FIFO on each bank, ties keep original order.\n\
    inline std::vector<std::uint64_t>\ntwo_bank_ferry_queue(std::span<const std::pair<std::uint64_t,\
    \ int>> arrival, int capacity,\n                     std::uint64_t crossing) {\n\
    \    using namespace transport_detail;\n    check(capacity > 0 && crossing > 0);\n\
    \    int n = size(arrival.size());\n    std::vector<int> queue[2];\n    for (int\
    \ i = 0; i < n; ++i) {\n        auto [t, b] = arrival[i];\n        (void)t;\n\
    \        check(b == 0 || b == 1);\n        queue[b].push_back(i);\n    }\n   \
    \ for (auto &q : queue)\n        std::stable_sort(q.begin(), q.end(),\n      \
    \                   [&](int l, int r) { return arrival[l].first < arrival[r].first;\
    \ });\n    std::vector<U> finish(n);\n    int at[] = {0, 0};\n    int side = 0;\n\
    \    U tm = 0;\n    while (std::size_t(at[0]) < queue[0].size() || std::size_t(at[1])\
    \ < queue[1].size()) {\n        U next = ~U(0);\n        for (int b : {0, 1})\n\
    \            if (std::size_t(at[b]) < queue[b].size())\n                next =\
    \ std::min(next, arrival[queue[b][at[b]]].first);\n        tm = std::max(tm, next);\n\
    \        U end = add(tm, crossing);\n        for (int k = 0; k < capacity && std::size_t(at[side])\
    \ < queue[side].size() &&\n                        arrival[queue[side][at[side]]].first\
    \ <= tm;\n             ++k)\n            finish[queue[side][at[side]++]] = end;\n\
    \        side ^= 1;\n        tm = end;\n    }\n    return finish;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/ToadFrogExchange.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToadFrogExchange.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ToadFrogExchange.hpp.html\n\
    #line 6 \"daily/algorithm/ToadFrogExchange.hpp\"\n#include <map>\n#include <string>\n\
    namespace eez::daily {\n// > moves right, < moves left, into the unique hole;\
    \ jump exactly one opposing animal or slide.\ninline std::optional<std::vector<int>>\
    \ toad_frog_exchange(const std::string &p, const std::string &q,\n           \
    \                                               std::size_t limit = 100000) {\n\
    \    using namespace transport_detail;\n    check(p.size() == q.size() && limit\
    \ > 0);\n    int n = size(p.size());\n    if (n > 25)\n        throw std::length_error(\"\
    toad row width\");\n    for (auto x : {&p, &q}) {\n        check(std::count(x->begin(),\
    \ x->end(), '.') == 1);\n        for (char c : *x)\n            check(c == '>'\
    \ || c == '<' || c == '.');\n    }\n    if (std::count(p.begin(), p.end(), '>')\
    \ != std::count(q.begin(), q.end(), '>'))\n        return std::nullopt;\n    std::map<std::string,\
    \ int> seen{{p, 0}};\n    std::vector<std::string> s{p};\n    std::vector<std::pair<int,\
    \ int>> pred{{-1, -1}};\n    for (std::size_t i = 0; i < s.size(); ++i) {\n  \
    \      if (s[i] == q) {\n            std::vector<int> ans;\n            for (int\
    \ j = int(i); pred[j].first >= 0; j = pred[j].first)\n                ans.push_back(pred[j].second);\n\
    \            std::reverse(ans.begin(), ans.end());\n            return ans;\n\
    \        }\n        int h = int(s[i].find('.'));\n        for (int delta : {-2,\
    \ -1, 1, 2}) {\n            int v = h + delta;\n            char mover = delta\
    \ < 0 ? '>' : '<';\n            if (v < 0 || v >= n || s[i][v] != mover ||\n \
    \               (std::abs(delta) == 2 && s[i][(h + v) / 2] == mover))\n      \
    \          continue;\n            auto t = s[i];\n            std::swap(t[h],\
    \ t[v]);\n            if (seen.contains(t))\n                continue;\n     \
    \       if (s.size() >= limit)\n                throw std::length_error(\"toad\
    \ state budget\");\n            seen[t] = size(s.size());\n            s.push_back(std::move(t));\n\
    \            pred.emplace_back(int(i), v);\n        }\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TreeQuotaExcursion.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuotaExcursion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuotaExcursion.hpp.html\n\
    #line 6 \"daily/algorithm/TreeQuotaExcursion.hpp\"\nnamespace eez::daily {\n//\
    \ Return to the supplied root after actually visiting at least quota marked vertices.\n\
    inline std::optional<std::uint64_t> tree_quota_excursion(std::span<const int>\
    \ parent,\n                                                         std::span<const\
    \ std::uint32_t> edge,\n                                                     \
    \    std::span<const int> mark, int quota,\n                                 \
    \                        std::size_t budget = 20000000) {\n    using namespace\
    \ transport_detail;\n    check(parent.size() == edge.size() && edge.size() ==\
    \ mark.size() && quota >= 0);\n    bits(mark);\n    Tree t(parent);\n    if (std::count(mark.begin(),\
    \ mark.end(), 1) < quota)\n        return std::nullopt;\n    if (quota == 0)\n\
    \        return U(0);\n    if (std::size_t(t.n) > budget / (std::size_t(quota)\
    \ + 1))\n        throw std::length_error(\"tree quota budget\");\n    constexpr\
    \ U inf = ~U(0);\n    std::vector<std::vector<U>> dp(t.n);\n    for (auto it =\
    \ t.order.rbegin(); it != t.order.rend(); ++it) {\n        int v = *it;\n    \
    \    auto &cur = dp[v];\n        cur = {0};\n        if (mark[v])\n          \
    \  cur.push_back(0);\n        for (int u : t.child[v]) {\n            auto &sub\
    \ = dp[u];\n            std::size_t k = std::min(std::size_t(quota), cur.size()\
    \ - 1 + sub.size() - 1);\n            auto next = cur;\n            next.resize(k\
    \ + 1, inf);\n            for (std::size_t i = 0; i < cur.size(); ++i)\n     \
    \           if (cur[i] != inf)\n                    for (std::size_t j = 1; j\
    \ < sub.size(); ++j)\n                        if (sub[j] != inf) {\n         \
    \                   auto &x = next[std::min(k, i + j)];\n                    \
    \        x = std::min(x, cur[i] + sub[j] + 2 * U(edge[u]));\n                \
    \        }\n            cur.swap(next);\n            std::vector<U>().swap(sub);\n\
    \        }\n    }\n    return dp[t.root][quota];\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/SnowBootWalk.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SnowBootWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SnowBootWalk.hpp.html\n\
    #line 6 \"daily/algorithm/SnowBootWalk.hpp\"\nnamespace eez::daily {\nstruct SnowBoot\
    \ {\n    int depth, step;\n};\n// Each later boot can replace the current one\
    \ at a tile supported by BOTH boots.\ninline std::optional<int> snow_boot_walk(std::span<const\
    \ int> tiles, std::span<const SnowBoot> boots) {\n    using namespace transport_detail;\n\
    \    int n = size(tiles.size()), b = size(boots.size());\n    check(n > 0);\n\
    \    for (int a : tiles)\n        check(a >= 0);\n    for (auto boot : boots)\n\
    \        check(boot.depth >= 0 && boot.step >= 0);\n    if (!b || tiles[0] > boots[0].depth)\n\
    \        return std::nullopt;\n    std::vector<bool> reached(n);\n    reached[0]\
    \ = true;\n    for (int h = 0; h < b; ++h) {\n        auto boot = boots[h];\n\
    \        int last = -1;\n        for (int i = 0; i < n; ++i)\n            if (tiles[i]\
    \ <= boot.depth) {\n                if (reached[i] || (last >= 0 && i - last <=\
    \ boot.step)) {\n                    last = i;\n                    reached[i]\
    \ = true;\n                    if (i == n - 1)\n                        return\
    \ h;\n                }\n            }\n    }\n    return std::nullopt;\n}\n}\
    \ // namespace eez::daily\n#line 2 \"daily/algorithm/RaceCarCommands.hpp\"\n//\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaceCarCommands.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RaceCarCommands.hpp.html\n\
    #line 6 \"daily/algorithm/RaceCarCommands.hpp\"\n#include <bit>\n#include <functional>\n\
    namespace eez::daily {\n// From (0,+1), A advances by speed and doubles it; R\
    \ stays and resets speed to +/-1 opposite its sign.\ninline std::string race_car_commands(int\
    \ target, int bound = 200000) {\n    using namespace transport_detail;\n    check(target\
    \ >= 0 && bound >= 0);\n    if (target > bound || target > 2000000)\n        throw\
    \ std::length_error(\"race car target\");\n    struct Cell {\n        int cost\
    \ = 0, m = -2;\n    };\n    std::vector<Cell> dp(target + 1);\n    for (int t\
    \ = 1; t <= target; ++t) {\n        int k = std::bit_width(unsigned(t)), full\
    \ = (1 << k) - 1;\n        if (full == t) {\n            dp[t] = {k, -2};\n  \
    \          continue;\n        }\n        dp[t] = {k + 1 + dp[full - t].cost, -1};\n\
    \        for (int m = 0; m < k - 1; ++m) {\n            int rem = t - ((1 << (k\
    \ - 1)) - (1 << m));\n            int cost = k - 1 + 1 + m + 1 + dp[rem].cost;\n\
    \            if (cost < dp[t].cost)\n                dp[t] = {cost, m};\n    \
    \    }\n    }\n    std::string ans;\n    int t = target;\n    while (t) {\n  \
    \      int k = std::bit_width(unsigned(t)), m = dp[t].m;\n        if (m == -2)\
    \ {\n            ans.append(k, 'A');\n            break;\n        }\n        if\
    \ (m == -1) {\n            ans.append(k, 'A');\n            ans += 'R';\n    \
    \        t = (1 << k) - 1 - t;\n        } else {\n            ans.append(k - 1,\
    \ 'A');\n            ans += 'R';\n            ans.append(m, 'A');\n          \
    \  ans += 'R';\n            t -= (1 << (k - 1)) - (1 << m);\n        }\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RoadLaneChanges.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadLaneChanges.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadLaneChanges.hpp.html\n\
    #line 6 \"daily/algorithm/RoadLaneChanges.hpp\"\nnamespace eez::daily {\n// Obstacles\
    \ as forbidden lane masks, any sideways jump into an open lane at the CURRENT\
    \ column.\ninline std::optional<int> road_lane_changes(std::span<const int> blocked,\
    \ int lanes, int start_lane) {\n    using namespace transport_detail;\n    check(lanes\
    \ > 0 && lanes <= 30 && 0 <= start_lane && start_lane < lanes && !blocked.empty());\n\
    \    for (int x : blocked)\n        check(x >= 0 && unsigned(x) < (1u << lanes));\n\
    \    if (blocked.front() >> start_lane & 1)\n        return std::nullopt;\n  \
    \  int inf = std::numeric_limits<int>::max();\n    std::vector<int> dp(lanes,\
    \ inf);\n    dp[start_lane] = 0;\n    for (int mask : blocked) {\n        for\
    \ (int j = 0; j < lanes; ++j)\n            if (mask >> j & 1)\n              \
    \  dp[j] = inf;\n        int best = *std::min_element(dp.begin(), dp.end());\n\
    \        if (best == inf)\n            return std::nullopt;\n        for (int\
    \ j = 0; j < lanes; ++j)\n            if (!(mask >> j & 1))\n                dp[j]\
    \ = std::min(dp[j], best + 1);\n    }\n    return *std::min_element(dp.begin(),\
    \ dp.end());\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/HomeJumpExcursion.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomeJumpExcursion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HomeJumpExcursion.hpp.html\n\
    #line 6 \"daily/algorithm/HomeJumpExcursion.hpp\"\nnamespace eez::daily {\n//\
    \ Nonnegative road; fixed forward/backward strides, no two backwards in a row.\n\
    inline std::optional<int> home_jump_excursion(int forward, int back, int goal,\n\
    \                                              std::span<const int> forbidden,\n\
    \                                              std::size_t budget = 3000000) {\n\
    \    using namespace transport_detail;\n    check(forward > 0 && back > 0 && goal\
    \ >= 0);\n    int mx = goal;\n    for (int v : forbidden) {\n        check(v >=\
    \ 0);\n        mx = std::max(mx, v);\n    }\n    std::int64_t cap = std::int64_t(mx)\
    \ + forward + back;\n    if (cap >= (std::numeric_limits<int>::max() / 2) - 1\
    \ || std::uint64_t(cap + 1) > budget)\n        throw std::length_error(\"home\
    \ jump state budget\");\n    std::vector<bool> bad(std::size_t(cap) + 1);\n  \
    \  for (int v : forbidden)\n        bad[v] = true;\n    if (bad[0] || bad[goal])\n\
    \        return std::nullopt;\n    int top = int(cap);\n    std::vector<int> d(std::size_t(top\
    \ + 1) * 2, -1), q { 0 };\n    d[0] = 0;\n    for (std::size_t i = 0; i < q.size();\
    \ ++i) {\n        int s = q[i], x = s / 2;\n        if (x == goal)\n         \
    \   return d[s];\n        auto visit = [&](int j, int b) {\n            int t\
    \ = 2 * j + b;\n            if (!bad[j] && d[t] < 0) {\n                d[t] =\
    \ d[s] + 1;\n                q.push_back(t);\n            }\n        };\n    \
    \    if (x <= top - forward)\n            visit(x + forward, 0);\n        if (!(s\
    \ & 1) && x >= back)\n            visit(x - back, 1);\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch08.cpp\"\
    \n#include <iostream>\n#include <set>\n#line 14 \"tests/sequence_transport/batch08.cpp\"\
    \n#include <queue>\n#include <numeric>\n#include <cstdlib>\n#include <random>\n\
    #line 20 \"tests/sequence_transport/batch08.cpp\"\nusing namespace std;\nusing\
    \ namespace eez::daily;\nusing V = vector<int>;\nusing G = vector<V>;\nusing E\
    \ = pair<int, int>;\nusing I = int64_t;\nusing U = uint64_t;\nlong long checks\
    \ = 0;\nvoid ok(bool x) {\n    ++checks;\n    if (!x) {\n        cerr << \"failure\
    \ at \" << checks << \"\\n\";\n        abort();\n    }\n}\n\nvoid road(mt19937\
    \ &r) {\n    for (int it = 0; it < 3000; ++it) {\n        int n = 1 + r() % 8,\
    \ k = r() % 6, L = r() % 10;\n        V dep(n);\n        for (int &d : dep)\n\
    \            d = r() % 10;\n        int period = max(1, 2 * k);\n        G z(n\
    \ + 2, V(period));\n        vector<E> qq{{0, 0}};\n        z[0][0] = 1;\n    \
    \    for (size_t i = 0; i < qq.size(); ++i) {\n            auto [x, h] = qq[i];\n\
    \            int ph = (h + 1) % period;\n            for (int y = x; y <= min(x\
    \ + 1, n + 1); ++y)\n                if ((y == 0 || y == n + 1 || dep[y - 1] +\
    \ min(ph, period - ph) <= L) && !z[y][ph]) {\n                    z[y][ph] = 1;\n\
    \                    qq.emplace_back(y, ph);\n                }\n        }\n \
    \       ok(tide_causeway(dep, k, L) == (accumulate(z.back().begin(), z.back().end(),\
    \ 0) > 0));\n        int len = 2 + r() % 19;\n        V st;\n        for (int\
    \ i = 1; i < len; i++)\n            if (r() % 3 == 0 && st.size() < 11)\n    \
    \            st.push_back(i);\n        shuffle(st.begin(), st.end(), r);\n   \
    \     int rem = r() % (st.size() + 1);\n        int optimum = 0;\n        for\
    \ (unsigned m = 0; m < 1u << st.size(); ++m)\n            if (popcount(m) <= rem)\
    \ {\n                V g{0, len};\n                for (int i = 0; i < int(st.size());\
    \ ++i)\n                    if (!(m >> i & 1))\n                        g.push_back(st[i]);\n\
    \                sort(g.begin(), g.end());\n                int gap = len;\n \
    \               for (int i = 1; i < int(g.size()); ++i)\n                    gap\
    \ = min(gap, g[i] - g[i - 1]);\n                optimum = max(optimum, gap);\n\
    \            }\n        auto x = river_stone_removals(len, st, rem);\n       \
    \ ok(x.min_gap == optimum && int(x.removed.size()) <= rem);\n        set<int>\
    \ bomb(x.removed.begin(), x.removed.end());\n        V keep{0, len};\n       \
    \ for (int i = 0; i < int(st.size()); ++i)\n            if (!bomb.contains(i))\n\
    \                keep.push_back(st[i]);\n        sort(keep.begin(), keep.end());\n\
    \        for (int i = 1; i < int(keep.size()); ++i)\n            ok(keep[i] -\
    \ keep[i - 1] >= x.min_gap);\n        int b = 1 + r() % 6;\n        vector<SnowBoot>\
    \ boots;\n        for (int i = 0; i < b; ++i)\n            boots.push_back({int(r()\
    \ % 10), int(r() % 5)});\n        G reach(b, V(n));\n        if (boots[0].depth\
    \ >= dep[0])\n            reach[0][0] = 1;\n        int best = b;\n        for\
    \ (int j = 0; j < b; ++j)\n            for (int i = 0; i < n; ++i)\n         \
    \       if (reach[j][i]) {\n                    if (i == n - 1)\n            \
    \            best = min(best, j);\n                    for (int x = i + 1; x <=\
    \ min(n - 1, i + boots[j].step); ++x)\n                        if (dep[x] <= boots[j].depth)\n\
    \                            reach[j][x] = 1;\n                    for (int h\
    \ = j + 1; h < b; ++h)\n                        if (dep[i] <= boots[h].depth)\n\
    \                            reach[h][i] = 1;\n                }\n        auto\
    \ snow = snow_boot_walk(dep, boots);\n        ok(snow.value_or(b) == best);\n\
    \        int lanes = 1 + r() % 4, start = r() % lanes;\n        V mask(n);\n \
    \       for (auto &v : mask)\n            v = r() % (1 << lanes);\n        int\
    \ num = n * lanes;\n        V d(num, 999);\n        if (!(mask[0] >> start & 1))\n\
    \            d[start] = 0;\n        for (int z = 0; z < num; ++z)\n          \
    \  for (int i = 0; i < n; i++)\n                for (int a = 0; a < lanes; ++a)\n\
    \                    if (d[i * lanes + a] < 999) {\n                        for\
    \ (int b = 0; b < lanes; b++)\n                            if (!(mask[i] >> b\
    \ & 1))\n                                d[i * lanes + b] = min(d[i * lanes +\
    \ b], 1 + d[i * lanes + a]);\n                        if (i + 1 < n && !(mask[i\
    \ + 1] >> a & 1))\n                            d[(i + 1) * lanes + a] = min(d[(i\
    \ + 1) * lanes + a], d[i * lanes + a]);\n                    }\n        int val\
    \ = *min_element(d.end() - lanes, d.end());\n        ok(road_lane_changes(mask,\
    \ lanes, start).value_or(999) == val);\n        int f = 1 + r() % 8, back = 1\
    \ + r() % 8, target = r() % 26;\n        V ban;\n        set<int> blocked;\n \
    \       for (int j = 0; j <= 28; ++j)\n            if (r() % 12 == 0) {\n    \
    \            ban.push_back(j);\n                blocked.insert(j);\n         \
    \   }\n        vector<E> queue;\n        map<E, int> path;\n        if (!blocked.contains(0))\
    \ {\n            path[{0, 0}] = 0;\n            queue.emplace_back(0, 0);\n  \
    \      }\n        for (size_t j = 0; j < queue.size(); ++j) {\n            auto\
    \ [p, last] = queue[j];\n            for (int sign : {1, -1}) {\n            \
    \    int nx = p + (sign == 1 ? f : -back);\n                if (nx < 0 || nx >\
    \ 220 || blocked.contains(nx) || (last && sign == -1))\n                    continue;\n\
    \                E state{nx, sign == -1};\n                if (path.emplace(state,\
    \ path[queue[j]] + 1).second)\n                    queue.push_back(state);\n \
    \           }\n        }\n        int shortest = 999;\n        for (int v : {0,\
    \ 1})\n            if (path.contains({target, v}))\n                shortest =\
    \ min(shortest, path[{target, v}]);\n        ok(home_jump_excursion(f, back, target,\
    \ ban).value_or(999) == shortest);\n    }\n}\nvoid flight(mt19937 &r) {\n    for\
    \ (int it = 0; it < 1700; ++it) {\n        int n = 1 + r() % 4, m = r() % 8, s\
    \ = r() % n;\n        vector<E> fl;\n        for (int i = 0; i < m; ++i)\n   \
    \         fl.emplace_back(r() % n, r() % n);\n        V perm(m);\n        iota(perm.begin(),\
    \ perm.end(), 0);\n        optional<V> best;\n        do {\n            V w{s};\n\
    \            for (int i : perm) {\n                if (fl[i].first != w.back())\n\
    \                    break;\n                w.push_back(fl[i].second);\n    \
    \        }\n            if (int(w.size()) == m + 1 && (!best || *best > w))\n\
    \                best = w;\n        } while (next_permutation(perm.begin(), perm.end()));\n\
    \        ok(best == flight_coupon_itinerary(n, s, fl));\n        vector<pair<U,\
    \ int>> cars;\n        for (int i = 0; i < m; ++i)\n            cars.emplace_back(r()\
    \ % 12, r() % 2);\n        int cap = 1 + r() % 3, cost = 1 + r() % 4;\n      \
    \  vector<U> done(m, 0);\n        int side = 0, left = m;\n        U tm = 0;\n\
    \        while (left) {\n            vector<pair<U, int>> ready[2];\n        \
    \    for (int i = 0; i < m; ++i)\n                if (!done[i] && cars[i].first\
    \ <= tm)\n                    ready[cars[i].second].emplace_back(cars[i].first,\
    \ i);\n            if (ready[0].empty() && ready[1].empty()) {\n             \
    \   ++tm;\n                continue;\n            }\n            sort(ready[side].begin(),\
    \ ready[side].end());\n            tm += cost;\n            for (int j = 0; j\
    \ < min(cap, int(ready[side].size())); ++j) {\n                done[ready[side][j].second]\
    \ = tm;\n                --left;\n            }\n            side ^= 1;\n    \
    \    }\n        ok(two_bank_ferry_queue(cars, cap, cost) == done);\n    }\n}\n\
    void quota(mt19937 &r) {\n    for (int it = 0; it < 2700; ++it) {\n        int\
    \ n = 1 + r() % 9;\n        V p(n, -1), mark(n);\n        vector<uint32_t> w(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            if (i) {\n               \
    \ p[i] = r() % i;\n                w[i] = r() % 8;\n            }\n          \
    \  mark[i] = r() % 2;\n        }\n        int k = r() % (n + 2);\n        optional<U>\
    \ minc;\n        for (int m = 1; m < 1 << n; m += 2) {\n            bool conn\
    \ = true;\n            int count = 0;\n            U cost = 0;\n            for\
    \ (int i = 0; i < n; ++i)\n                if (m >> i & 1) {\n               \
    \     count += mark[i];\n                    if (i) {\n                      \
    \  conn &= m >> p[i] & 1;\n                        cost += 2 * w[i];\n       \
    \             }\n                }\n            if (conn && count >= k && (!minc\
    \ || cost < *minc))\n                minc = cost;\n        }\n        ok(tree_quota_excursion(p,\
    \ w, mark, k) == minc);\n    }\n}\nvoid puzzles() {\n    for (int n = 1; n <=\
    \ 6; ++n) {\n        set<string> all;\n        for (int i = 0; i < n; ++i)\n \
    \           for (int z = 0; z < 1 << (n - 1); ++z) {\n                string s(n,\
    \ '.');\n                int k = 0;\n                for (int j = 0; j < n; ++j)\n\
    \                    if (j != i)\n                        s[j] = (z >> k++ & 1)\
    \ ? '>' : '<';\n                all.insert(s);\n            }\n        for (auto\
    \ &p : all) {\n            map<string, int> d{{p, 0}};\n            vector<string>\
    \ open{p};\n            for (size_t h = 0; h < open.size(); ++h) {\n         \
    \       auto s = open[h];\n                for (int i = 0; i < n; ++i)\n     \
    \               if (s[i] != '.') {\n                        int step = s[i] ==\
    \ '>' ? 1 : -1;\n                        int j = i + step;\n                 \
    \       if (j >= 0 && j < n && s[j] != '.' && s[j] != s[i])\n                \
    \            j += step;\n                        if (j < 0 || j >= n || s[j] !=\
    \ '.')\n                            continue;\n                        auto t\
    \ = s;\n                        swap(t[i], t[j]);\n                        if\
    \ (d.emplace(t, d[s] + 1).second)\n                            open.push_back(t);\n\
    \                    }\n            }\n            for (auto &q : all) {\n   \
    \             auto v = toad_frog_exchange(p, q);\n                ok(bool(v) ==\
    \ d.contains(q));\n                if (v) {\n                    ok(int(v->size())\
    \ == d[q]);\n                    auto s = p;\n                    for (int i :\
    \ *v) {\n                        int h = int(s.find('.'));\n                 \
    \       int diff = h - i;\n                        ok((s[i] == '>' ? diff > 0\
    \ : diff < 0) && abs(diff) <= 2 &&\n                           (abs(diff) == 1\
    \ || s[i] != s[(h + i) / 2]));\n                        swap(s[h], s[i]);\n  \
    \                  }\n                    ok(s == q);\n                }\n   \
    \         }\n        }\n    }\n    using R = pair<int, int>;\n    map<R, int>\
    \ d{{R{0, 1}, 0}};\n    vector<R> qs{R{0, 1}};\n    V best(101, -1);\n    for\
    \ (size_t i = 0; i < qs.size(); ++i) {\n        auto [x, v] = qs[i];\n       \
    \ if (x >= 0 && x <= 100 && best[x] < 0)\n            best[x] = d[qs[i]];\n  \
    \      for (auto s : {R{x + v, 2 * v}, R{x, v > 0 ? -1 : 1}})\n            if\
    \ (abs(s.first) <= 300 && abs(s.second) <= 600 && d.emplace(s, d[qs[i]] + 1).second)\n\
    \                qs.push_back(s);\n    }\n    for (int i = 0; i <= 100; ++i) {\n\
    \        auto s = race_car_commands(i);\n        ok(int(s.size()) == best[i]);\n\
    \        int x = 0, v = 1;\n        for (char c : s) {\n            if (c == 'R')\n\
    \                v = v > 0 ? -1 : 1;\n            else {\n                x +=\
    \ v;\n                v *= 2;\n            }\n        }\n        ok(x == i);\n\
    \    }\n}\nint main() {\n    mt19937 r(18808);\n    road(r);\n    flight(r);\n\
    \    quota(r);\n    puzzles();\n    cout << \"transport VIII: \" << checks <<\
    \ \" checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/TideCauseway.hpp\"\n#include \"../../daily/algorithm/RiverStoneRemovals.hpp\"\
    \n#include \"../../daily/algorithm/FlightCouponItinerary.hpp\"\n#include \"../../daily/algorithm/TwoBankFerryQueue.hpp\"\
    \n#include \"../../daily/algorithm/ToadFrogExchange.hpp\"\n#include \"../../daily/algorithm/TreeQuotaExcursion.hpp\"\
    \n#include \"../../daily/algorithm/SnowBootWalk.hpp\"\n#include \"../../daily/algorithm/RaceCarCommands.hpp\"\
    \n#include \"../../daily/algorithm/RoadLaneChanges.hpp\"\n#include \"../../daily/algorithm/HomeJumpExcursion.hpp\"\
    \n#include <iostream>\n#include <set>\n#include <map>\n#include <queue>\n#include\
    \ <numeric>\n#include <cstdlib>\n#include <random>\n#include <bit>\n#include <functional>\n\
    using namespace std;\nusing namespace eez::daily;\nusing V = vector<int>;\nusing\
    \ G = vector<V>;\nusing E = pair<int, int>;\nusing I = int64_t;\nusing U = uint64_t;\n\
    long long checks = 0;\nvoid ok(bool x) {\n    ++checks;\n    if (!x) {\n     \
    \   cerr << \"failure at \" << checks << \"\\n\";\n        abort();\n    }\n}\n\
    \nvoid road(mt19937 &r) {\n    for (int it = 0; it < 3000; ++it) {\n        int\
    \ n = 1 + r() % 8, k = r() % 6, L = r() % 10;\n        V dep(n);\n        for\
    \ (int &d : dep)\n            d = r() % 10;\n        int period = max(1, 2 * k);\n\
    \        G z(n + 2, V(period));\n        vector<E> qq{{0, 0}};\n        z[0][0]\
    \ = 1;\n        for (size_t i = 0; i < qq.size(); ++i) {\n            auto [x,\
    \ h] = qq[i];\n            int ph = (h + 1) % period;\n            for (int y\
    \ = x; y <= min(x + 1, n + 1); ++y)\n                if ((y == 0 || y == n + 1\
    \ || dep[y - 1] + min(ph, period - ph) <= L) && !z[y][ph]) {\n               \
    \     z[y][ph] = 1;\n                    qq.emplace_back(y, ph);\n           \
    \     }\n        }\n        ok(tide_causeway(dep, k, L) == (accumulate(z.back().begin(),\
    \ z.back().end(), 0) > 0));\n        int len = 2 + r() % 19;\n        V st;\n\
    \        for (int i = 1; i < len; i++)\n            if (r() % 3 == 0 && st.size()\
    \ < 11)\n                st.push_back(i);\n        shuffle(st.begin(), st.end(),\
    \ r);\n        int rem = r() % (st.size() + 1);\n        int optimum = 0;\n  \
    \      for (unsigned m = 0; m < 1u << st.size(); ++m)\n            if (popcount(m)\
    \ <= rem) {\n                V g{0, len};\n                for (int i = 0; i <\
    \ int(st.size()); ++i)\n                    if (!(m >> i & 1))\n             \
    \           g.push_back(st[i]);\n                sort(g.begin(), g.end());\n \
    \               int gap = len;\n                for (int i = 1; i < int(g.size());\
    \ ++i)\n                    gap = min(gap, g[i] - g[i - 1]);\n               \
    \ optimum = max(optimum, gap);\n            }\n        auto x = river_stone_removals(len,\
    \ st, rem);\n        ok(x.min_gap == optimum && int(x.removed.size()) <= rem);\n\
    \        set<int> bomb(x.removed.begin(), x.removed.end());\n        V keep{0,\
    \ len};\n        for (int i = 0; i < int(st.size()); ++i)\n            if (!bomb.contains(i))\n\
    \                keep.push_back(st[i]);\n        sort(keep.begin(), keep.end());\n\
    \        for (int i = 1; i < int(keep.size()); ++i)\n            ok(keep[i] -\
    \ keep[i - 1] >= x.min_gap);\n        int b = 1 + r() % 6;\n        vector<SnowBoot>\
    \ boots;\n        for (int i = 0; i < b; ++i)\n            boots.push_back({int(r()\
    \ % 10), int(r() % 5)});\n        G reach(b, V(n));\n        if (boots[0].depth\
    \ >= dep[0])\n            reach[0][0] = 1;\n        int best = b;\n        for\
    \ (int j = 0; j < b; ++j)\n            for (int i = 0; i < n; ++i)\n         \
    \       if (reach[j][i]) {\n                    if (i == n - 1)\n            \
    \            best = min(best, j);\n                    for (int x = i + 1; x <=\
    \ min(n - 1, i + boots[j].step); ++x)\n                        if (dep[x] <= boots[j].depth)\n\
    \                            reach[j][x] = 1;\n                    for (int h\
    \ = j + 1; h < b; ++h)\n                        if (dep[i] <= boots[h].depth)\n\
    \                            reach[h][i] = 1;\n                }\n        auto\
    \ snow = snow_boot_walk(dep, boots);\n        ok(snow.value_or(b) == best);\n\
    \        int lanes = 1 + r() % 4, start = r() % lanes;\n        V mask(n);\n \
    \       for (auto &v : mask)\n            v = r() % (1 << lanes);\n        int\
    \ num = n * lanes;\n        V d(num, 999);\n        if (!(mask[0] >> start & 1))\n\
    \            d[start] = 0;\n        for (int z = 0; z < num; ++z)\n          \
    \  for (int i = 0; i < n; i++)\n                for (int a = 0; a < lanes; ++a)\n\
    \                    if (d[i * lanes + a] < 999) {\n                        for\
    \ (int b = 0; b < lanes; b++)\n                            if (!(mask[i] >> b\
    \ & 1))\n                                d[i * lanes + b] = min(d[i * lanes +\
    \ b], 1 + d[i * lanes + a]);\n                        if (i + 1 < n && !(mask[i\
    \ + 1] >> a & 1))\n                            d[(i + 1) * lanes + a] = min(d[(i\
    \ + 1) * lanes + a], d[i * lanes + a]);\n                    }\n        int val\
    \ = *min_element(d.end() - lanes, d.end());\n        ok(road_lane_changes(mask,\
    \ lanes, start).value_or(999) == val);\n        int f = 1 + r() % 8, back = 1\
    \ + r() % 8, target = r() % 26;\n        V ban;\n        set<int> blocked;\n \
    \       for (int j = 0; j <= 28; ++j)\n            if (r() % 12 == 0) {\n    \
    \            ban.push_back(j);\n                blocked.insert(j);\n         \
    \   }\n        vector<E> queue;\n        map<E, int> path;\n        if (!blocked.contains(0))\
    \ {\n            path[{0, 0}] = 0;\n            queue.emplace_back(0, 0);\n  \
    \      }\n        for (size_t j = 0; j < queue.size(); ++j) {\n            auto\
    \ [p, last] = queue[j];\n            for (int sign : {1, -1}) {\n            \
    \    int nx = p + (sign == 1 ? f : -back);\n                if (nx < 0 || nx >\
    \ 220 || blocked.contains(nx) || (last && sign == -1))\n                    continue;\n\
    \                E state{nx, sign == -1};\n                if (path.emplace(state,\
    \ path[queue[j]] + 1).second)\n                    queue.push_back(state);\n \
    \           }\n        }\n        int shortest = 999;\n        for (int v : {0,\
    \ 1})\n            if (path.contains({target, v}))\n                shortest =\
    \ min(shortest, path[{target, v}]);\n        ok(home_jump_excursion(f, back, target,\
    \ ban).value_or(999) == shortest);\n    }\n}\nvoid flight(mt19937 &r) {\n    for\
    \ (int it = 0; it < 1700; ++it) {\n        int n = 1 + r() % 4, m = r() % 8, s\
    \ = r() % n;\n        vector<E> fl;\n        for (int i = 0; i < m; ++i)\n   \
    \         fl.emplace_back(r() % n, r() % n);\n        V perm(m);\n        iota(perm.begin(),\
    \ perm.end(), 0);\n        optional<V> best;\n        do {\n            V w{s};\n\
    \            for (int i : perm) {\n                if (fl[i].first != w.back())\n\
    \                    break;\n                w.push_back(fl[i].second);\n    \
    \        }\n            if (int(w.size()) == m + 1 && (!best || *best > w))\n\
    \                best = w;\n        } while (next_permutation(perm.begin(), perm.end()));\n\
    \        ok(best == flight_coupon_itinerary(n, s, fl));\n        vector<pair<U,\
    \ int>> cars;\n        for (int i = 0; i < m; ++i)\n            cars.emplace_back(r()\
    \ % 12, r() % 2);\n        int cap = 1 + r() % 3, cost = 1 + r() % 4;\n      \
    \  vector<U> done(m, 0);\n        int side = 0, left = m;\n        U tm = 0;\n\
    \        while (left) {\n            vector<pair<U, int>> ready[2];\n        \
    \    for (int i = 0; i < m; ++i)\n                if (!done[i] && cars[i].first\
    \ <= tm)\n                    ready[cars[i].second].emplace_back(cars[i].first,\
    \ i);\n            if (ready[0].empty() && ready[1].empty()) {\n             \
    \   ++tm;\n                continue;\n            }\n            sort(ready[side].begin(),\
    \ ready[side].end());\n            tm += cost;\n            for (int j = 0; j\
    \ < min(cap, int(ready[side].size())); ++j) {\n                done[ready[side][j].second]\
    \ = tm;\n                --left;\n            }\n            side ^= 1;\n    \
    \    }\n        ok(two_bank_ferry_queue(cars, cap, cost) == done);\n    }\n}\n\
    void quota(mt19937 &r) {\n    for (int it = 0; it < 2700; ++it) {\n        int\
    \ n = 1 + r() % 9;\n        V p(n, -1), mark(n);\n        vector<uint32_t> w(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            if (i) {\n               \
    \ p[i] = r() % i;\n                w[i] = r() % 8;\n            }\n          \
    \  mark[i] = r() % 2;\n        }\n        int k = r() % (n + 2);\n        optional<U>\
    \ minc;\n        for (int m = 1; m < 1 << n; m += 2) {\n            bool conn\
    \ = true;\n            int count = 0;\n            U cost = 0;\n            for\
    \ (int i = 0; i < n; ++i)\n                if (m >> i & 1) {\n               \
    \     count += mark[i];\n                    if (i) {\n                      \
    \  conn &= m >> p[i] & 1;\n                        cost += 2 * w[i];\n       \
    \             }\n                }\n            if (conn && count >= k && (!minc\
    \ || cost < *minc))\n                minc = cost;\n        }\n        ok(tree_quota_excursion(p,\
    \ w, mark, k) == minc);\n    }\n}\nvoid puzzles() {\n    for (int n = 1; n <=\
    \ 6; ++n) {\n        set<string> all;\n        for (int i = 0; i < n; ++i)\n \
    \           for (int z = 0; z < 1 << (n - 1); ++z) {\n                string s(n,\
    \ '.');\n                int k = 0;\n                for (int j = 0; j < n; ++j)\n\
    \                    if (j != i)\n                        s[j] = (z >> k++ & 1)\
    \ ? '>' : '<';\n                all.insert(s);\n            }\n        for (auto\
    \ &p : all) {\n            map<string, int> d{{p, 0}};\n            vector<string>\
    \ open{p};\n            for (size_t h = 0; h < open.size(); ++h) {\n         \
    \       auto s = open[h];\n                for (int i = 0; i < n; ++i)\n     \
    \               if (s[i] != '.') {\n                        int step = s[i] ==\
    \ '>' ? 1 : -1;\n                        int j = i + step;\n                 \
    \       if (j >= 0 && j < n && s[j] != '.' && s[j] != s[i])\n                \
    \            j += step;\n                        if (j < 0 || j >= n || s[j] !=\
    \ '.')\n                            continue;\n                        auto t\
    \ = s;\n                        swap(t[i], t[j]);\n                        if\
    \ (d.emplace(t, d[s] + 1).second)\n                            open.push_back(t);\n\
    \                    }\n            }\n            for (auto &q : all) {\n   \
    \             auto v = toad_frog_exchange(p, q);\n                ok(bool(v) ==\
    \ d.contains(q));\n                if (v) {\n                    ok(int(v->size())\
    \ == d[q]);\n                    auto s = p;\n                    for (int i :\
    \ *v) {\n                        int h = int(s.find('.'));\n                 \
    \       int diff = h - i;\n                        ok((s[i] == '>' ? diff > 0\
    \ : diff < 0) && abs(diff) <= 2 &&\n                           (abs(diff) == 1\
    \ || s[i] != s[(h + i) / 2]));\n                        swap(s[h], s[i]);\n  \
    \                  }\n                    ok(s == q);\n                }\n   \
    \         }\n        }\n    }\n    using R = pair<int, int>;\n    map<R, int>\
    \ d{{R{0, 1}, 0}};\n    vector<R> qs{R{0, 1}};\n    V best(101, -1);\n    for\
    \ (size_t i = 0; i < qs.size(); ++i) {\n        auto [x, v] = qs[i];\n       \
    \ if (x >= 0 && x <= 100 && best[x] < 0)\n            best[x] = d[qs[i]];\n  \
    \      for (auto s : {R{x + v, 2 * v}, R{x, v > 0 ? -1 : 1}})\n            if\
    \ (abs(s.first) <= 300 && abs(s.second) <= 600 && d.emplace(s, d[qs[i]] + 1).second)\n\
    \                qs.push_back(s);\n    }\n    for (int i = 0; i <= 100; ++i) {\n\
    \        auto s = race_car_commands(i);\n        ok(int(s.size()) == best[i]);\n\
    \        int x = 0, v = 1;\n        for (char c : s) {\n            if (c == 'R')\n\
    \                v = v > 0 ? -1 : 1;\n            else {\n                x +=\
    \ v;\n                v *= 2;\n            }\n        }\n        ok(x == i);\n\
    \    }\n}\nint main() {\n    mt19937 r(18808);\n    road(r);\n    flight(r);\n\
    \    quota(r);\n    puzzles();\n    cout << \"transport VIII: \" << checks <<\
    \ \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/TideCauseway.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/RiverStoneRemovals.hpp
  - daily/algorithm/FlightCouponItinerary.hpp
  - daily/algorithm/TwoBankFerryQueue.hpp
  - daily/algorithm/ToadFrogExchange.hpp
  - daily/algorithm/TreeQuotaExcursion.hpp
  - daily/algorithm/SnowBootWalk.hpp
  - daily/algorithm/RaceCarCommands.hpp
  - daily/algorithm/RoadLaneChanges.hpp
  - daily/algorithm/HomeJumpExcursion.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch08.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch08.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch08.cpp
- /library/tests/sequence_transport/batch08.cpp.html
title: tests/sequence_transport/batch08.cpp
---

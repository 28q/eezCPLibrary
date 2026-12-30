---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/AirportGateDocking.hpp
    title: "\u672A\u5272\u5F53\u6574\u6570\u67A0\u3078\u306E\u500B\u5225\u4E0A\u9650\
      \u4ED8\u304D\u9010\u6B21\u5272\u5F53\u306E\u6700\u9577\u63A5\u982D\u8F9E"
  - icon: ':warning:'
    path: daily/algorithm/BicycleSwitchRoute.hpp
    title: "\u8A2A\u554F\u6E08\u307F\u9802\u70B9\u306E\u4FC2\u6570\u3067\u8FBA\u91CD\
      \u307F\u3092\u4E57\u7B97\u3067\u304D\u308B\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/LineHarvestBudget.hpp
    title: "\u4E00\u6B21\u5143\u7D4C\u8DEF\u306E\u8DDD\u96E2\u4E88\u7B97\u5185\u3067\
      \u521D\u56DE\u56DE\u53CE\u91CD\u307F\u548C\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/PriorityTurnstile.hpp
    title: "\u76F4\u524D\u306E\u7A2E\u5225\u3092\u512A\u5148\u3059\u308B\u5230\u7740\
      \u30A4\u30D9\u30F3\u30C8\u306E\u51E6\u7406\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/ReflectingRobotAnnihilation.hpp
    title: "\u7DDA\u5206\u4E0A\u306E\u7B49\u901F\u70B9\u306E\u7AEF\u70B9\u53CD\u5C04\
      \u30FB\u6574\u6570\u6642\u523B\u885D\u7A81\u6D88\u6EC5\u306E\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/RoadSignRemoval.hpp
    title: "\u9AD8\u3005 K \u70B9\u3092\u524A\u9664\u3059\u308B\u533A\u5206\u4E00\u5B9A\
      \u30B3\u30B9\u30C8\u306E\u6700\u5C0F\u7A4D\u5206\u5024"
  - icon: ':warning:'
    path: daily/algorithm/SwitchLitRoomAccess.hpp
    title: "\u9802\u70B9\u8A2A\u554F\u306B\u3088\u308B\u8A31\u53EF\u9802\u70B9\u96C6\
      \u5408\u306E\u8FFD\u52A0\u3092\u4F34\u3046\u5230\u9054\u9589\u5305"
  - icon: ':warning:'
    path: daily/algorithm/TreeQuarantineCut.hpp
    title: "\u6728\u306E\u6839\u3068\u5168\u6307\u5B9A\u9802\u70B9\u3092\u5206\u96E2\
      \u3059\u308B\u6700\u5C0F\u8FBA\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/algorithm/TwoCurrencyCommute.hpp
    title: "\u4E8C\u8CC7\u6E90\u306E\u7247\u65B9\u306E\u52A0\u7B97\u3068\u8FBA\u3054\
      \u3068\u306E\u6B8B\u91CF\u6D88\u8CBB\u30FB\u6642\u9593\u4ED8\u304D\u6700\u77ED\
      \u8DEF"
  - icon: ':warning:'
    path: daily/algorithm/WeightLimitedBridgeQueue.hpp
    title: "\u91CD\u307F\u5BB9\u91CF\u4ED8\u304D FIFO \u4E26\u884C\u51E6\u7406\u306E\
      \u6700\u65E9\u5B8C\u4E86\u6642\u523B"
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
  bundledCode: "#line 2 \"daily/algorithm/LineHarvestBudget.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineHarvestBudget.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineHarvestBudget.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LineHarvestBudget.hpp\"\
    \nnamespace eez::daily {\nstruct LineHarvest {\n    std::uint64_t amount;\n  \
    \  int first, last;\n    bool left_first;\n};\ninline LineHarvest line_harvest_budget(std::span<const\
    \ int> x, std::span<const std::uint32_t> mass,\n                             \
    \          int start, std::int64_t budget) {\n    using namespace transport_detail;\n\
    \    int n = size(x.size());\n    check(x.size() == mass.size() && budget >= 0\
    \ && std::is_sorted(x.begin(), x.end()));\n    using I = std::int64_t;\n    int\
    \ l = 0;\n    U sum = 0;\n    LineHarvest ans{0, 0, 0, true};\n    for (int r\
    \ = 0; r < n; r++) {\n        sum += mass[r];\n        while (l <= r) {\n    \
    \        I a = std::max<I>(0, I(start) - x[l]), b = std::max<I>(0, I(x[r]) - start);\n\
    \            if (a + b + std::min(a, b) <= budget) {\n                if (sum\
    \ > ans.amount)\n                    ans = {sum, l, r + 1, a <= b};\n        \
    \        break;\n            }\n            sum -= mass[l++];\n        }\n   \
    \ }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BicycleSwitchRoute.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BicycleSwitchRoute.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BicycleSwitchRoute.hpp.html\n\
    #line 5 \"daily/algorithm/BicycleSwitchRoute.hpp\"\n#include <queue>\n#include\
    \ <tuple>\n#include <optional>\nnamespace eez::daily {\nstruct BicycleRoad {\n\
    \    int to;\n    std::uint32_t length;\n};\n// At each city you may pick its\
    \ bicycle, paying edge length times current bicycle's multiplier.\ninline std::optional<std::uint64_t>\n\
    bicycle_switch_route(const std::vector<std::vector<BicycleRoad>> &roads,\n   \
    \                  std::span<const std::uint32_t> slow, int start, int goal,\n\
    \                     std::size_t budget = 5000000) {\n    using namespace transport_detail;\n\
    \    int n = size(roads.size());\n    check(slow.size() == roads.size() && 0 <=\
    \ start && start < n && 0 <= goal && goal < n);\n    for (auto &v : roads)\n \
    \       for (auto e : v)\n            check(e.to >= 0 && e.to < n);\n    std::vector<std::uint32_t>\
    \ a(slow.begin(), slow.end());\n    std::sort(a.begin(), a.end());\n    a.erase(std::unique(a.begin(),\
    \ a.end()), a.end());\n    int k = size(a.size());\n    if (std::size_t(n) > budget\
    \ / a.size())\n        throw std::length_error(\"bicycle budget\");\n    std::vector<int>\
    \ rank(n);\n    for (int i = 0; i < n; ++i)\n        rank[i] = int(std::lower_bound(a.begin(),\
    \ a.end(), slow[i]) - a.begin());\n    using O = std::optional<U>;\n    using\
    \ S = std::tuple<U, int, int>;\n    std::vector<O> d(std::size_t(n) * k);\n  \
    \  auto at = [&](int v, int b) -> O & { return d[std::size_t(v) * k + b]; };\n\
    \    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;\n    at(start,\
    \ rank[start]) = 0;\n    pq.emplace(0, start, rank[start]);\n    while (!pq.empty())\
    \ {\n        auto [t, v, b] = pq.top();\n        pq.pop();\n        if (at(v,\
    \ b) != t)\n            continue;\n        if (v == goal)\n            return\
    \ t;\n        for (auto [u, len] : roads[v]) {\n            U w = U(len) * a[b];\n\
    \            if (w > ~U(0) - t)\n                continue;\n            int j\
    \ = std::min(b, rank[u]);\n            auto &x = at(u, j);\n            if (!x\
    \ || *x > t + w) {\n                x = t + w;\n                pq.emplace(*x,\
    \ u, j);\n            }\n        }\n    }\n    std::vector<bool> seen(n);\n  \
    \  seen[start] = true;\n    std::vector<int> q{start};\n    for (std::size_t i\
    \ = 0; i < q.size(); ++i)\n        for (auto e : roads[q[i]])\n            if\
    \ (!seen[e.to]) {\n                q.push_back(e.to);\n                seen[e.to]\
    \ = true;\n            }\n    if (seen[goal])\n        throw std::overflow_error(\"\
    bicycle route\");\n    return std::nullopt;\n}\n} // namespace eez::daily\n#line\
    \ 2 \"daily/algorithm/TwoCurrencyCommute.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCurrencyCommute.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCurrencyCommute.hpp.html\n\
    #line 8 \"daily/algorithm/TwoCurrencyCommute.hpp\"\nnamespace eez::daily {\nstruct\
    \ CoinRoad {\n    int to;\n    std::uint32_t coins, minutes;\n};\nstruct CoinExchange\
    \ {\n    std::uint32_t gain, minutes;\n};\ninline std::vector<std::optional<std::uint64_t>>\n\
    two_currency_commute(const std::vector<std::vector<CoinRoad>> &g,\n          \
    \           std::span<const CoinExchange> exchange, int start, std::uint64_t initial,\n\
    \                     std::size_t budget = 5000000) {\n    using namespace transport_detail;\n\
    \    int n = size(g.size());\n    check(exchange.size() == g.size() && 0 <= start\
    \ && start < n);\n    std::uint32_t fee = 0;\n    for (auto &row : g)\n      \
    \  for (auto e : row) {\n            check(e.to >= 0 && e.to < n);\n         \
    \   fee = std::max(fee, e.coins);\n        }\n    U maxc = U(n - 1) * fee;\n \
    \   if (maxc >= U(std::numeric_limits<int>::max()) || std::size_t(n) > budget\
    \ / (maxc + 1))\n        throw std::length_error(\"coin commute budget\");\n \
    \   int cap = int(maxc);\n    using S = std::tuple<U, int, int>;\n    using O\
    \ = std::optional<U>;\n    std::vector<O> d(std::size_t(n) * (cap + 1)), ans(n);\n\
    \    std::priority_queue<S, std::vector<S>, std::greater<S>> pq;\n    auto put\
    \ = [&](int v, int c, U t) {\n        auto &x = d[std::size_t(v) * (cap + 1) +\
    \ c];\n        if (!x || t < *x) {\n            x = t;\n            pq.emplace(t,\
    \ v, c);\n        }\n    };\n    put(start, int(std::min(initial, maxc)), 0);\n\
    \    while (!pq.empty()) {\n        auto [t, v, c] = pq.top();\n        pq.pop();\n\
    \        if (d[std::size_t(v) * (cap + 1) + c] != t)\n            continue;\n\
    \        if (!ans[v])\n            ans[v] = t;\n        auto [gain, tm] = exchange[v];\n\
    \        if (gain)\n            put(v, int(std::min(maxc, U(c) + gain)), add(t,\
    \ tm));\n        for (auto e : g[v])\n            if (U(c) >= e.coins)\n     \
    \           put(e.to, c - int(e.coins), add(t, e.minutes));\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RoadSignRemoval.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadSignRemoval.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadSignRemoval.hpp.html\n\
    #line 5 \"daily/algorithm/RoadSignRemoval.hpp\"\nnamespace eez::daily {\nstruct\
    \ SignRemovalPlan {\n    std::uint64_t time;\n    std::vector<int> kept;\n};\n\
    inline SignRemovalPlan road_sign_removal(std::span<const int> pos,\n         \
    \                                std::span<const std::uint32_t> minutes, int length,\
    \ int k,\n                                         std::size_t budget = 10000000)\
    \ {\n    using namespace transport_detail;\n    int n = size(pos.size());\n  \
    \  check(n > 0 && pos.size() == minutes.size() && pos[0] == 0 && length > pos.back()\
    \ && k >= 0);\n    for (int i = 1; i < n; ++i)\n        check(pos[i - 1] < pos[i]);\n\
    \    k = std::min(k, n - 1);\n    if (std::size_t(n) + 1 > budget / (std::size_t(k)\
    \ + 1))\n        throw std::length_error(\"sign budget\");\n    U inf = ~U(0);\n\
    \    std::vector<std::vector<U>> d(n + 1, std::vector<U>(k + 1, inf));\n    std::vector<std::vector<int>>\
    \ prev(n + 1, std::vector<int>(k + 1, -1));\n    d[0][0] = 0;\n    for (int j\
    \ = 1; j <= n; ++j)\n        for (int i = j - 1; i >= 0 && j - i - 1 <= k; --i)\
    \ {\n            int erased = j - i - 1;\n            U fee = U((j == n ? length\
    \ : pos[j]) - pos[i]) * minutes[i];\n            for (int x = 0; x + erased <=\
    \ k; ++x)\n                if (d[i][x] != inf && d[i][x] + fee < d[j][x + erased])\
    \ {\n                    d[j][x + erased] = d[i][x] + fee;\n                 \
    \   prev[j][x + erased] = i;\n                }\n        }\n    int x = int(std::min_element(d[n].begin(),\
    \ d[n].end()) - d[n].begin());\n    SignRemovalPlan ans{d[n][x], {}};\n    int\
    \ j = n;\n    while (j) {\n        int i = prev[j][x];\n        ans.kept.push_back(i);\n\
    \        x -= j - i - 1;\n        j = i;\n    }\n    std::reverse(ans.kept.begin(),\
    \ ans.kept.end());\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/WeightLimitedBridgeQueue.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightLimitedBridgeQueue.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightLimitedBridgeQueue.hpp.html\n\
    #line 5 \"daily/algorithm/WeightLimitedBridgeQueue.hpp\"\n#include <deque>\n#line\
    \ 7 \"daily/algorithm/WeightLimitedBridgeQueue.hpp\"\nnamespace eez::daily {\n\
    inline std::optional<std::vector<std::uint64_t>>\nweight_limited_bridge_queue(std::span<const\
    \ std::uint32_t> weights, std::uint32_t duration,\n                          \
    \  std::uint64_t load_limit) {\n    using namespace transport_detail;\n    check(duration\
    \ > 0);\n    std::deque<std::pair<U, std::uint32_t>> on;\n    std::vector<U> out;\n\
    \    U total = 0, enter = 0;\n    for (auto w : weights) {\n        if (w > load_limit)\n\
    \            return std::nullopt;\n        if (!out.empty())\n            enter\
    \ = add(enter, 1);\n        for (;;) {\n            while (!on.empty() && on.front().first\
    \ <= enter) {\n                total -= on.front().second;\n                on.pop_front();\n\
    \            }\n            if (total <= load_limit - w)\n                break;\n\
    \            enter = on.front().first;\n        }\n        U end = add(enter,\
    \ duration);\n        on.emplace_back(end, w);\n        total += w;\n        out.push_back(end);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PriorityTurnstile.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityTurnstile.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityTurnstile.hpp.html\n\
    #line 6 \"daily/algorithm/PriorityTurnstile.hpp\"\nnamespace eez::daily {\ninline\
    \ std::vector<std::uint64_t> priority_turnstile(std::span<const std::uint64_t>\
    \ arrive,\n                                                     std::span<const\
    \ int> direction,\n                                                     int idle_priority\
    \ = 1) {\n    using namespace transport_detail;\n    check(arrive.size() == direction.size()\
    \ && (idle_priority == 0 || idle_priority == 1));\n    bits(direction);\n    int\
    \ n = size(arrive.size());\n    std::vector<int> order(n);\n    for (int i = 0;\
    \ i < n; ++i)\n        order[i] = i;\n    std::stable_sort(order.begin(), order.end(),\
    \ [&](int a, int b) { return arrive[a] < arrive[b]; });\n    std::deque<int> wait[2];\n\
    \    std::vector<U> out(n);\n    int i = 0, pref = idle_priority;\n    U time\
    \ = 0;\n    for (int k = 0; k < n; ++k) {\n        if (wait[0].empty() && wait[1].empty()\
    \ && i < n && time < arrive[order[i]]) {\n            time = arrive[order[i]];\n\
    \            pref = idle_priority;\n        }\n        while (i < n && arrive[order[i]]\
    \ <= time) {\n            int id = order[i++];\n            wait[direction[id]].push_back(id);\n\
    \        }\n        int b = wait[pref].empty() ? 1 - pref : pref;\n        int\
    \ id = wait[b].front();\n        wait[b].pop_front();\n        out[id] = time;\n\
    \        pref = b;\n        if (k + 1 < n)\n            time = add(time, 1);\n\
    \    }\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TreeQuarantineCut.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuarantineCut.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuarantineCut.hpp.html\n\
    #line 6 \"daily/algorithm/TreeQuarantineCut.hpp\"\nnamespace eez::daily {\nstruct\
    \ QuarantineCut {\n    std::uint64_t cost;\n    std::vector<int> detached;\n};\n\
    inline std::optional<QuarantineCut> tree_quarantine_cut(std::span<const int> parent,\n\
    \                                                        std::span<const std::uint32_t>\
    \ edge,\n                                                        std::span<const\
    \ int> infected) {\n    using namespace transport_detail;\n    Tree t(parent);\n\
    \    check(parent.size() == edge.size() && parent.size() == infected.size());\n\
    \    bits(infected);\n    if (infected[t.root])\n        return std::nullopt;\n\
    \    std::vector<U> dp(t.n);\n    std::vector<bool> cut(t.n);\n    for (auto it\
    \ = t.order.rbegin(); it != t.order.rend(); ++it) {\n        int v = *it;\n  \
    \      if (v != t.root && (infected[v] || dp[v] > edge[v])) {\n            cut[v]\
    \ = true;\n            dp[v] = edge[v];\n        }\n        if (v != t.root)\n\
    \            dp[parent[v]] += dp[v];\n    }\n    QuarantineCut ans{dp[t.root],\
    \ {}};\n    std::vector<int> q{t.root};\n    for (std::size_t i = 0; i < q.size();\
    \ ++i)\n        for (int u : t.child[q[i]]) {\n            if (cut[u])\n     \
    \           ans.detached.push_back(u);\n            else\n                q.push_back(u);\n\
    \        }\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ReflectingRobotAnnihilation.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingRobotAnnihilation.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingRobotAnnihilation.hpp.html\n\
    #line 5 \"daily/algorithm/ReflectingRobotAnnihilation.hpp\"\n#include <numeric>\n\
    namespace eez::daily {\n// Integer-time annihilation only, at equal integer positions;\
    \ a between-instant crossing is NOT a\n// collision.\ninline std::vector<std::int64_t>\
    \ reflecting_robot_annihilation(int width, std::span<const int> x,\n         \
    \                                                      std::span<const int> right)\
    \ {\n    using namespace transport_detail;\n    int n = size(x.size());\n    check(width\
    \ > 0 && right.size() == x.size());\n    bits(right);\n    std::vector<int> ord(n);\n\
    \    std::iota(ord.begin(), ord.end(), 0);\n    std::sort(ord.begin(), ord.end(),\
    \ [&](int a, int b) { return x[a] < x[b]; });\n    std::vector<int> st[2];\n \
    \   std::vector<std::int64_t> ans(n, -1);\n    using I = std::int64_t;\n    auto\
    \ pair = [&](int a, int b, I t) { ans[a] = ans[b] = t; };\n    for (int j = 0;\
    \ j < n; ++j) {\n        int i = ord[j];\n        check(x[i] > 0 && x[i] < width\
    \ && (!j || x[i] != x[ord[j - 1]]));\n        auto &s = st[x[i] % 2];\n      \
    \  if (!right[i] && !s.empty() && right[s.back()]) {\n            int a = s.back();\n\
    \            s.pop_back();\n            pair(a, i, (I(x[i]) - x[a]) / 2);\n  \
    \      } else\n            s.push_back(i);\n    }\n    for (auto &s : st) {\n\
    \        std::size_t l = 0, r = s.size();\n        while (l + 1 < r && !right[s[l\
    \ + 1]]) {\n            int a = s[l], b = s[l + 1];\n            pair(a, b, (I(x[a])\
    \ + x[b]) / 2);\n            l += 2;\n        }\n        while (l + 1 < r && right[s[r\
    \ - 2]]) {\n            int a = s[r - 2], b = s[r - 1];\n            pair(a, b,\
    \ (2 * I(width) - x[a] - x[b]) / 2);\n            r -= 2;\n        }\n       \
    \ if (l + 1 < r) {\n            int a = s[l], b = s[l + 1];\n            pair(a,\
    \ b, (2 * I(width) + x[a] - x[b]) / 2);\n        }\n    }\n    return ans;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/SwitchLitRoomAccess.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchLitRoomAccess.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchLitRoomAccess.hpp.html\n\
    #line 5 \"daily/algorithm/SwitchLitRoomAccess.hpp\"\nnamespace eez::daily {\n\
    struct LitRoomState {\n    std::vector<bool> lit, entered;\n    std::vector<int>\
    \ discovery;\n};\ninline LitRoomState switch_lit_room_access(const std::vector<std::vector<int>>\
    \ &walk,\n                                           const std::vector<std::vector<int>>\
    \ &lights,\n                                           std::span<const int> on,\
    \ int start) {\n    using namespace transport_detail;\n    int n = size(walk.size());\n\
    \    check(lights.size() == walk.size() && on.size() == walk.size() && 0 <= start\
    \ && start < n);\n    bits(on);\n    for (auto *g : {&walk, &lights})\n      \
    \  for (auto &a : *g)\n            for (int v : a)\n                check(v >=\
    \ 0 && v < n);\n    LitRoomState a{std::vector<bool>(on.begin(), on.end()), std::vector<bool>(n),\
    \ {}};\n    std::vector<bool> access(n);\n    access[start] = true;\n    auto\
    \ tryadd = [&](int v) {\n        if (access[v] && a.lit[v] && !a.entered[v]) {\n\
    \            a.entered[v] = true;\n            a.discovery.push_back(v);\n   \
    \     }\n    };\n    tryadd(start);\n    for (std::size_t i = 0; i < a.discovery.size();\
    \ ++i) {\n        int u = a.discovery[i];\n        for (int v : lights[u]) {\n\
    \            a.lit[v] = true;\n            tryadd(v);\n        }\n        for\
    \ (int v : walk[u]) {\n            access[v] = true;\n            tryadd(v);\n\
    \        }\n    }\n    return a;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/AirportGateDocking.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AirportGateDocking.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AirportGateDocking.hpp.html\n\
    #line 5 \"daily/algorithm/AirportGateDocking.hpp\"\nnamespace eez::daily {\n//\
    \ On arrival aircraft i needs an unused gate in [1,max_gate[i]]. Stop on the first\
    \ failed docking.\ninline std::vector<int> airport_gate_docking(int gates, std::span<const\
    \ int> max_gate) {\n    using namespace transport_detail;\n    check(gates >=\
    \ 0);\n    for (int x : max_gate)\n        check(x >= 0 && x <= gates);\n    std::vector<int>\
    \ rep(std::size_t(gates) + 1), lo(rep.size());\n    std::vector<std::size_t> sz(rep.size(),\
    \ 1);\n    for (std::size_t i = 0; i < rep.size(); ++i)\n        rep[i] = lo[i]\
    \ = int(i);\n    auto find = [&](int x) {\n        while (rep[x] != x) {\n   \
    \         rep[x] = rep[rep[x]];\n            x = rep[x];\n        }\n        return\
    \ x;\n    };\n    std::vector<int> ans;\n    for (int bound : max_gate) {\n  \
    \      int a = find(bound), gate = lo[a];\n        if (gate == 0)\n          \
    \  break;\n        ans.push_back(gate);\n        int b = find(gate - 1), low =\
    \ lo[b];\n        if (sz[a] < sz[b])\n            std::swap(a, b);\n        rep[b]\
    \ = a;\n        sz[a] += sz[b];\n        lo[a] = low;\n    }\n    return ans;\n\
    }\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch09.cpp\"\
    \n#include <iostream>\n#include <set>\n#include <map>\n#line 16 \"tests/sequence_transport/batch09.cpp\"\
    \n#include <cstdlib>\n#include <random>\n#include <bit>\n#include <functional>\n\
    using namespace std;\nusing namespace eez::daily;\nusing V = vector<int>;\nusing\
    \ G = vector<V>;\nusing E = pair<int, int>;\nusing I = int64_t;\nusing U = uint64_t;\n\
    long long checks = 0;\nvoid ok(bool x) {\n    ++checks;\n    if (!x) {\n     \
    \   cerr << \"failure at \" << checks << \"\\n\";\n        abort();\n    }\n}\n\
    \nvoid lines(mt19937 &r) {\n    for (int it = 0; it < 2700; ++it) {\n        int\
    \ n = 1 + r() % 8;\n        V x(n);\n        vector<uint32_t> w(n);\n        for\
    \ (int &i : x)\n            i = int(r() % 13) - 6;\n        sort(x.begin(), x.end());\n\
    \        for (auto &i : w)\n            i = r() % 7;\n        int s = int(r()\
    \ % 13) - 6, K = r() % 12;\n        U best = 0;\n        for (int a = -6; a <=\
    \ 6; ++a)\n            for (int b = a; b <= 6; ++b) {\n                int l =\
    \ min(a, s), rr = max(b, s);\n                if (min(abs(s - l), abs(s - rr))\
    \ + rr - l > K)\n                    continue;\n                U c = 0;\n   \
    \             for (int i = 0; i < n; i++)\n                    if (l <= x[i] &&\
    \ x[i] <= rr)\n                        c += w[i];\n                best = max(best,\
    \ c);\n            }\n        auto v = line_harvest_budget(x, w, s, K);\n    \
    \    ok(v.amount == best);\n        U a = 0;\n        for (int i = v.first; i\
    \ < v.last; i++)\n            a += w[i];\n        ok(a == v.amount);\n       \
    \ for (int i = 0; i < n; ++i)\n            x[i] = i * 2;\n        int del = r()\
    \ % n, len = 2 * n;\n        auto sign = road_sign_removal(x, w, len, del);\n\
    \        U opt = ~U(0);\n        for (int m = 1; m < 1 << n; m += 2) {\n     \
    \       if (n - popcount(unsigned(m)) > del)\n                continue;\n    \
    \        U t = 0, mult = 0;\n            for (int i = 0; i < n; ++i) {\n     \
    \           if (m >> i & 1)\n                    mult = w[i];\n              \
    \  t += 2 * mult;\n            }\n            opt = min(opt, t);\n        }\n\
    \        ok(sign.time == opt && int(sign.kept.size()) >= n - del);\n        U\
    \ cnt = 0;\n        for (int i = 0; i < int(sign.kept.size()); ++i) {\n      \
    \      int j = sign.kept[i], to = (i + 1 < int(sign.kept.size()) ? x[sign.kept[i\
    \ + 1]] : len);\n            cnt += w[j] * (to - x[j]);\n        }\n        ok(cnt\
    \ == opt);\n        int duration = 1 + r() % 5, lim = r() % 13;\n        auto\
    \ bridge = weight_limited_bridge_queue(w, duration, lim);\n        if (*max_element(w.begin(),\
    \ w.end()) > unsigned(lim))\n            ok(!bridge);\n        else {\n      \
    \      vector<U> time;\n            for (U tm = 0; time.size() < w.size(); ++tm)\
    \ {\n                U sum = w[time.size()];\n                for (size_t i =\
    \ 0; i < time.size(); ++i)\n                    if (time[i] > tm)\n          \
    \              sum += w[i];\n                if (sum <= unsigned(lim))\n     \
    \               time.push_back(tm + duration);\n            }\n            ok(bridge\
    \ && *bridge == time);\n        }\n        V dirs(n);\n        vector<U> arr(n),\
    \ done(n, 999);\n        for (int i = 0; i < n; ++i) {\n            arr[i] = r()\
    \ % 11;\n            dirs[i] = r() % 2;\n        }\n        int pref = r() % 2,\
    \ last = -1, served = 0;\n        for (U time = 0; served < n; ++time) {\n   \
    \         int id = -1;\n            for (int j = 0; j < n; ++j)\n            \
    \    if (done[j] == 999 && arr[j] <= time) {\n                    auto key = [&](int\
    \ u) {\n                        return tuple{dirs[u] != (last < 0 ? pref : last),\
    \ arr[u], u};\n                    };\n                    if (id < 0 || key(j)\
    \ < key(id))\n                        id = j;\n                }\n           \
    \ if (id < 0)\n                last = -1;\n            else {\n              \
    \  last = dirs[id];\n                done[id] = time;\n                served++;\n\
    \            }\n        }\n        ok(priority_turnstile(arr, dirs, pref) == done);\n\
    \        int Gs = 1 + r() % 7;\n        V gates(n);\n        for (int &v : gates)\n\
    \            v = r() % (Gs + 1);\n        function<int(int, int)> g = [&](int\
    \ j, int used) {\n            if (j == n)\n                return n;\n       \
    \     int top = j;\n            for (int a = 1; a <= gates[j]; ++a)\n        \
    \        if (!(used >> a & 1))\n                    top = max(top, g(j + 1, used\
    \ | 1 << a));\n            return top;\n        };\n        auto gate = airport_gate_docking(Gs,\
    \ gates);\n        ok(int(gate.size()) == g(0, 0));\n        set<int> uniq;\n\
    \        for (int i = 0; i < int(gate.size()); ++i)\n            ok(0 < gate[i]\
    \ && gate[i] <= gates[i] && uniq.insert(gate[i]).second);\n    }\n}\nvoid graphs(mt19937\
    \ &r) {\n    for (int it = 0; it < 1500; ++it) {\n        int n = 1 + r() % 6,\
    \ s = r() % n, t = r() % n;\n        vector<vector<BicycleRoad>> g(n);\n     \
    \   vector<vector<CoinRoad>> cg(n);\n        vector<uint32_t> rate(n);\n     \
    \   vector<CoinExchange> ex(n);\n        G walk(n), light(n);\n        V on(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            rate[i] = r() % 5;\n     \
    \       ex[i] = {uint32_t(r() % 4), uint32_t(r() % 7)};\n            on[i] = r()\
    \ % 3 == 0;\n            for (int j = 0; j < n; ++j) {\n                if (r()\
    \ % 4 == 0) {\n                    g[i].push_back({j, uint32_t(r() % 5)});\n \
    \                   cg[i].push_back({j, uint32_t(r() % 4), uint32_t(r() % 7)});\n\
    \                    walk[i].push_back(j);\n                }\n              \
    \  if (r() % 5 == 0)\n                    light[i].push_back(j);\n           \
    \ }\n        }\n        constexpr int inf = 100000;\n        G dist(n, V(n, inf));\n\
    \        dist[s][s] = 0;\n        for (int h = 0; h < n * n; ++h) {\n        \
    \    bool change = false;\n            for (int v = 0; v < n; ++v)\n         \
    \       for (int f = 0; f < n; ++f)\n                    if (dist[v][f] != inf)\
    \ {\n                        auto relax = [&](int &d, int z) {\n             \
    \               if (z < d) {\n                                d = z;\n       \
    \                         change = true;\n                            }\n    \
    \                    };\n                        relax(dist[v][v], dist[v][f]);\n\
    \                        for (auto e : g[v])\n                            relax(dist[e.to][f],\
    \ dist[v][f] + int(e.length * rate[f]));\n                    }\n            if\
    \ (!change)\n                break;\n        }\n        int val = *min_element(dist[t].begin(),\
    \ dist[t].end());\n        ok(bicycle_switch_route(g, rate, s, t).value_or(inf)\
    \ == unsigned(val));\n        int init = r() % 15, cc = 40;\n        G dm(n, V(cc\
    \ + 1, inf));\n        dm[s][init] = 0;\n        for (int h = 0; h < n * (cc +\
    \ 1); ++h) {\n            bool go = false;\n            for (int v = 0; v < n;\
    \ ++v)\n                for (int b = 0; b <= cc; ++b)\n                    if\
    \ (dm[v][b] < inf) {\n                        auto set = [&](int &d, int z) {\n\
    \                            if (z < d) {\n                                d =\
    \ z;\n                                go = true;\n                           \
    \ }\n                        };\n                        set(dm[v][min(cc, b +\
    \ int(ex[v].gain))], dm[v][b] + int(ex[v].minutes));\n                       \
    \ for (auto e : cg[v])\n                            if (unsigned(b) >= e.coins)\n\
    \                                set(dm[e.to][b - e.coins], dm[v][b] + int(e.minutes));\n\
    \                    }\n            if (!go)\n                break;\n       \
    \ }\n        auto commute = two_currency_commute(cg, ex, s, init);\n        for\
    \ (int v = 0; v < n; ++v)\n            ok(commute[v].value_or(inf) == unsigned(*min_element(dm[v].begin(),\
    \ dm[v].end())));\n        vector<bool> lit(on.begin(), on.end()), seen(n);\n\
    \        for (int h = 0; h < 2 * n + 2; ++h) {\n            if (lit[s])\n    \
    \            seen[s] = true;\n            for (int i = 0; i < n; i++)\n      \
    \          if (seen[i]) {\n                    for (int j : walk[i])\n       \
    \                 if (lit[j])\n                            seen[j] = true;\n \
    \                   for (int j : light[i])\n                        lit[j] = true;\n\
    \                }\n        }\n        auto access = switch_lit_room_access(walk,\
    \ light, on, s);\n        ok(access.entered == seen && access.lit == lit);\n \
    \   }\n}\nvoid other(mt19937 &r) {\n    for (int it = 0; it < 2500; ++it) {\n\
    \        int n = 1 + r() % 9;\n        V p(n, -1), inf(n);\n        vector<uint32_t>\
    \ w(n);\n        for (int i = 0; i < n; ++i) {\n            if (i)\n         \
    \       p[i] = r() % i;\n            inf[i] = r() % 4 == 0;\n            w[i]\
    \ = r() % 8;\n        }\n        int val = 999;\n        for (int m = 0; m < 1\
    \ << n; m += 2) {\n            int c = 0;\n            V safe(n);\n          \
    \  for (int i = 0; i < n; ++i) {\n                safe[i] = i > 0 && (safe[p[i]]\
    \ || (m >> i & 1));\n                if (m >> i & 1)\n                    c +=\
    \ w[i];\n                if (!safe[i] && inf[i])\n                    c = 999;\n\
    \            }\n            val = min(val, c);\n        }\n        auto q = tree_quarantine_cut(p,\
    \ w, inf);\n        ok((q ? int(q->cost) : 999) == val);\n        if (q) {\n \
    \           V off(n);\n            U c = 0;\n            for (int v : q->detached)\
    \ {\n                off[v] = 1;\n                c += w[v];\n            }\n\
    \            ok(c == q->cost);\n            for (int i = 0; i < n; ++i) {\n  \
    \              if (i)\n                    off[i] |= off[p[i]];\n            \
    \    ok(!inf[i] || off[i]);\n            }\n        }\n        int width = 2 +\
    \ r() % 14;\n        V pos, dir;\n        for (int i = 1; i < width; ++i)\n  \
    \          if (r() % 2) {\n                pos.push_back(i);\n               \
    \ dir.push_back(r() % 2);\n            }\n        V x = pos, v = dir;\n      \
    \  vector<I> a(x.size(), -1);\n        for (int tm = 1; tm <= 4 * width; ++tm)\
    \ {\n            map<int, V> at;\n            for (int i = 0; i < int(x.size());\
    \ ++i)\n                if (a[i] < 0) {\n                    if (x[i] == 0)\n\
    \                        v[i] = 1;\n                    if (x[i] == width)\n \
    \                       v[i] = 0;\n                    x[i] += v[i] ? 1 : -1;\n\
    \                    at[x[i]].push_back(i);\n                }\n            for\
    \ (auto &[cell, ids] : at) {\n                (void)cell;\n                if\
    \ (ids.size() == 2)\n                    for (int i : ids)\n                 \
    \       a[i] = tm;\n            }\n        }\n        ok(reflecting_robot_annihilation(width,\
    \ pos, dir) == a);\n    }\n}\nint main() {\n    mt19937 r(199);\n    lines(r);\n\
    \    graphs(r);\n    other(r);\n    cout << \"transport IX: \" << checks << \"\
    \ checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/LineHarvestBudget.hpp\"\n#include \"../../daily/algorithm/BicycleSwitchRoute.hpp\"\
    \n#include \"../../daily/algorithm/TwoCurrencyCommute.hpp\"\n#include \"../../daily/algorithm/RoadSignRemoval.hpp\"\
    \n#include \"../../daily/algorithm/WeightLimitedBridgeQueue.hpp\"\n#include \"\
    ../../daily/algorithm/PriorityTurnstile.hpp\"\n#include \"../../daily/algorithm/TreeQuarantineCut.hpp\"\
    \n#include \"../../daily/algorithm/ReflectingRobotAnnihilation.hpp\"\n#include\
    \ \"../../daily/algorithm/SwitchLitRoomAccess.hpp\"\n#include \"../../daily/algorithm/AirportGateDocking.hpp\"\
    \n#include <iostream>\n#include <set>\n#include <map>\n#include <queue>\n#include\
    \ <numeric>\n#include <cstdlib>\n#include <random>\n#include <bit>\n#include <functional>\n\
    using namespace std;\nusing namespace eez::daily;\nusing V = vector<int>;\nusing\
    \ G = vector<V>;\nusing E = pair<int, int>;\nusing I = int64_t;\nusing U = uint64_t;\n\
    long long checks = 0;\nvoid ok(bool x) {\n    ++checks;\n    if (!x) {\n     \
    \   cerr << \"failure at \" << checks << \"\\n\";\n        abort();\n    }\n}\n\
    \nvoid lines(mt19937 &r) {\n    for (int it = 0; it < 2700; ++it) {\n        int\
    \ n = 1 + r() % 8;\n        V x(n);\n        vector<uint32_t> w(n);\n        for\
    \ (int &i : x)\n            i = int(r() % 13) - 6;\n        sort(x.begin(), x.end());\n\
    \        for (auto &i : w)\n            i = r() % 7;\n        int s = int(r()\
    \ % 13) - 6, K = r() % 12;\n        U best = 0;\n        for (int a = -6; a <=\
    \ 6; ++a)\n            for (int b = a; b <= 6; ++b) {\n                int l =\
    \ min(a, s), rr = max(b, s);\n                if (min(abs(s - l), abs(s - rr))\
    \ + rr - l > K)\n                    continue;\n                U c = 0;\n   \
    \             for (int i = 0; i < n; i++)\n                    if (l <= x[i] &&\
    \ x[i] <= rr)\n                        c += w[i];\n                best = max(best,\
    \ c);\n            }\n        auto v = line_harvest_budget(x, w, s, K);\n    \
    \    ok(v.amount == best);\n        U a = 0;\n        for (int i = v.first; i\
    \ < v.last; i++)\n            a += w[i];\n        ok(a == v.amount);\n       \
    \ for (int i = 0; i < n; ++i)\n            x[i] = i * 2;\n        int del = r()\
    \ % n, len = 2 * n;\n        auto sign = road_sign_removal(x, w, len, del);\n\
    \        U opt = ~U(0);\n        for (int m = 1; m < 1 << n; m += 2) {\n     \
    \       if (n - popcount(unsigned(m)) > del)\n                continue;\n    \
    \        U t = 0, mult = 0;\n            for (int i = 0; i < n; ++i) {\n     \
    \           if (m >> i & 1)\n                    mult = w[i];\n              \
    \  t += 2 * mult;\n            }\n            opt = min(opt, t);\n        }\n\
    \        ok(sign.time == opt && int(sign.kept.size()) >= n - del);\n        U\
    \ cnt = 0;\n        for (int i = 0; i < int(sign.kept.size()); ++i) {\n      \
    \      int j = sign.kept[i], to = (i + 1 < int(sign.kept.size()) ? x[sign.kept[i\
    \ + 1]] : len);\n            cnt += w[j] * (to - x[j]);\n        }\n        ok(cnt\
    \ == opt);\n        int duration = 1 + r() % 5, lim = r() % 13;\n        auto\
    \ bridge = weight_limited_bridge_queue(w, duration, lim);\n        if (*max_element(w.begin(),\
    \ w.end()) > unsigned(lim))\n            ok(!bridge);\n        else {\n      \
    \      vector<U> time;\n            for (U tm = 0; time.size() < w.size(); ++tm)\
    \ {\n                U sum = w[time.size()];\n                for (size_t i =\
    \ 0; i < time.size(); ++i)\n                    if (time[i] > tm)\n          \
    \              sum += w[i];\n                if (sum <= unsigned(lim))\n     \
    \               time.push_back(tm + duration);\n            }\n            ok(bridge\
    \ && *bridge == time);\n        }\n        V dirs(n);\n        vector<U> arr(n),\
    \ done(n, 999);\n        for (int i = 0; i < n; ++i) {\n            arr[i] = r()\
    \ % 11;\n            dirs[i] = r() % 2;\n        }\n        int pref = r() % 2,\
    \ last = -1, served = 0;\n        for (U time = 0; served < n; ++time) {\n   \
    \         int id = -1;\n            for (int j = 0; j < n; ++j)\n            \
    \    if (done[j] == 999 && arr[j] <= time) {\n                    auto key = [&](int\
    \ u) {\n                        return tuple{dirs[u] != (last < 0 ? pref : last),\
    \ arr[u], u};\n                    };\n                    if (id < 0 || key(j)\
    \ < key(id))\n                        id = j;\n                }\n           \
    \ if (id < 0)\n                last = -1;\n            else {\n              \
    \  last = dirs[id];\n                done[id] = time;\n                served++;\n\
    \            }\n        }\n        ok(priority_turnstile(arr, dirs, pref) == done);\n\
    \        int Gs = 1 + r() % 7;\n        V gates(n);\n        for (int &v : gates)\n\
    \            v = r() % (Gs + 1);\n        function<int(int, int)> g = [&](int\
    \ j, int used) {\n            if (j == n)\n                return n;\n       \
    \     int top = j;\n            for (int a = 1; a <= gates[j]; ++a)\n        \
    \        if (!(used >> a & 1))\n                    top = max(top, g(j + 1, used\
    \ | 1 << a));\n            return top;\n        };\n        auto gate = airport_gate_docking(Gs,\
    \ gates);\n        ok(int(gate.size()) == g(0, 0));\n        set<int> uniq;\n\
    \        for (int i = 0; i < int(gate.size()); ++i)\n            ok(0 < gate[i]\
    \ && gate[i] <= gates[i] && uniq.insert(gate[i]).second);\n    }\n}\nvoid graphs(mt19937\
    \ &r) {\n    for (int it = 0; it < 1500; ++it) {\n        int n = 1 + r() % 6,\
    \ s = r() % n, t = r() % n;\n        vector<vector<BicycleRoad>> g(n);\n     \
    \   vector<vector<CoinRoad>> cg(n);\n        vector<uint32_t> rate(n);\n     \
    \   vector<CoinExchange> ex(n);\n        G walk(n), light(n);\n        V on(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            rate[i] = r() % 5;\n     \
    \       ex[i] = {uint32_t(r() % 4), uint32_t(r() % 7)};\n            on[i] = r()\
    \ % 3 == 0;\n            for (int j = 0; j < n; ++j) {\n                if (r()\
    \ % 4 == 0) {\n                    g[i].push_back({j, uint32_t(r() % 5)});\n \
    \                   cg[i].push_back({j, uint32_t(r() % 4), uint32_t(r() % 7)});\n\
    \                    walk[i].push_back(j);\n                }\n              \
    \  if (r() % 5 == 0)\n                    light[i].push_back(j);\n           \
    \ }\n        }\n        constexpr int inf = 100000;\n        G dist(n, V(n, inf));\n\
    \        dist[s][s] = 0;\n        for (int h = 0; h < n * n; ++h) {\n        \
    \    bool change = false;\n            for (int v = 0; v < n; ++v)\n         \
    \       for (int f = 0; f < n; ++f)\n                    if (dist[v][f] != inf)\
    \ {\n                        auto relax = [&](int &d, int z) {\n             \
    \               if (z < d) {\n                                d = z;\n       \
    \                         change = true;\n                            }\n    \
    \                    };\n                        relax(dist[v][v], dist[v][f]);\n\
    \                        for (auto e : g[v])\n                            relax(dist[e.to][f],\
    \ dist[v][f] + int(e.length * rate[f]));\n                    }\n            if\
    \ (!change)\n                break;\n        }\n        int val = *min_element(dist[t].begin(),\
    \ dist[t].end());\n        ok(bicycle_switch_route(g, rate, s, t).value_or(inf)\
    \ == unsigned(val));\n        int init = r() % 15, cc = 40;\n        G dm(n, V(cc\
    \ + 1, inf));\n        dm[s][init] = 0;\n        for (int h = 0; h < n * (cc +\
    \ 1); ++h) {\n            bool go = false;\n            for (int v = 0; v < n;\
    \ ++v)\n                for (int b = 0; b <= cc; ++b)\n                    if\
    \ (dm[v][b] < inf) {\n                        auto set = [&](int &d, int z) {\n\
    \                            if (z < d) {\n                                d =\
    \ z;\n                                go = true;\n                           \
    \ }\n                        };\n                        set(dm[v][min(cc, b +\
    \ int(ex[v].gain))], dm[v][b] + int(ex[v].minutes));\n                       \
    \ for (auto e : cg[v])\n                            if (unsigned(b) >= e.coins)\n\
    \                                set(dm[e.to][b - e.coins], dm[v][b] + int(e.minutes));\n\
    \                    }\n            if (!go)\n                break;\n       \
    \ }\n        auto commute = two_currency_commute(cg, ex, s, init);\n        for\
    \ (int v = 0; v < n; ++v)\n            ok(commute[v].value_or(inf) == unsigned(*min_element(dm[v].begin(),\
    \ dm[v].end())));\n        vector<bool> lit(on.begin(), on.end()), seen(n);\n\
    \        for (int h = 0; h < 2 * n + 2; ++h) {\n            if (lit[s])\n    \
    \            seen[s] = true;\n            for (int i = 0; i < n; i++)\n      \
    \          if (seen[i]) {\n                    for (int j : walk[i])\n       \
    \                 if (lit[j])\n                            seen[j] = true;\n \
    \                   for (int j : light[i])\n                        lit[j] = true;\n\
    \                }\n        }\n        auto access = switch_lit_room_access(walk,\
    \ light, on, s);\n        ok(access.entered == seen && access.lit == lit);\n \
    \   }\n}\nvoid other(mt19937 &r) {\n    for (int it = 0; it < 2500; ++it) {\n\
    \        int n = 1 + r() % 9;\n        V p(n, -1), inf(n);\n        vector<uint32_t>\
    \ w(n);\n        for (int i = 0; i < n; ++i) {\n            if (i)\n         \
    \       p[i] = r() % i;\n            inf[i] = r() % 4 == 0;\n            w[i]\
    \ = r() % 8;\n        }\n        int val = 999;\n        for (int m = 0; m < 1\
    \ << n; m += 2) {\n            int c = 0;\n            V safe(n);\n          \
    \  for (int i = 0; i < n; ++i) {\n                safe[i] = i > 0 && (safe[p[i]]\
    \ || (m >> i & 1));\n                if (m >> i & 1)\n                    c +=\
    \ w[i];\n                if (!safe[i] && inf[i])\n                    c = 999;\n\
    \            }\n            val = min(val, c);\n        }\n        auto q = tree_quarantine_cut(p,\
    \ w, inf);\n        ok((q ? int(q->cost) : 999) == val);\n        if (q) {\n \
    \           V off(n);\n            U c = 0;\n            for (int v : q->detached)\
    \ {\n                off[v] = 1;\n                c += w[v];\n            }\n\
    \            ok(c == q->cost);\n            for (int i = 0; i < n; ++i) {\n  \
    \              if (i)\n                    off[i] |= off[p[i]];\n            \
    \    ok(!inf[i] || off[i]);\n            }\n        }\n        int width = 2 +\
    \ r() % 14;\n        V pos, dir;\n        for (int i = 1; i < width; ++i)\n  \
    \          if (r() % 2) {\n                pos.push_back(i);\n               \
    \ dir.push_back(r() % 2);\n            }\n        V x = pos, v = dir;\n      \
    \  vector<I> a(x.size(), -1);\n        for (int tm = 1; tm <= 4 * width; ++tm)\
    \ {\n            map<int, V> at;\n            for (int i = 0; i < int(x.size());\
    \ ++i)\n                if (a[i] < 0) {\n                    if (x[i] == 0)\n\
    \                        v[i] = 1;\n                    if (x[i] == width)\n \
    \                       v[i] = 0;\n                    x[i] += v[i] ? 1 : -1;\n\
    \                    at[x[i]].push_back(i);\n                }\n            for\
    \ (auto &[cell, ids] : at) {\n                (void)cell;\n                if\
    \ (ids.size() == 2)\n                    for (int i : ids)\n                 \
    \       a[i] = tm;\n            }\n        }\n        ok(reflecting_robot_annihilation(width,\
    \ pos, dir) == a);\n    }\n}\nint main() {\n    mt19937 r(199);\n    lines(r);\n\
    \    graphs(r);\n    other(r);\n    cout << \"transport IX: \" << checks << \"\
    \ checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/LineHarvestBudget.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/BicycleSwitchRoute.hpp
  - daily/algorithm/TwoCurrencyCommute.hpp
  - daily/algorithm/RoadSignRemoval.hpp
  - daily/algorithm/WeightLimitedBridgeQueue.hpp
  - daily/algorithm/PriorityTurnstile.hpp
  - daily/algorithm/TreeQuarantineCut.hpp
  - daily/algorithm/ReflectingRobotAnnihilation.hpp
  - daily/algorithm/SwitchLitRoomAccess.hpp
  - daily/algorithm/AirportGateDocking.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch09.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:35:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch09.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch09.cpp
- /library/tests/sequence_transport/batch09.cpp.html
title: tests/sequence_transport/batch09.cpp
---

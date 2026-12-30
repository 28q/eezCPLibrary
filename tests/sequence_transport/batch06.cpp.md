---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CircularBouncingAnts.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u7B49\u901F\u70B9\u306E\u885D\u7A81\u53CD\u8EE2\
      \u5F8C\u306E\u30E9\u30D9\u30EB\u5225\u5EA7\u6A19"
  - icon: ':warning:'
    path: daily/algorithm/LakeDrainCompletion.hpp
    title: "\u4E8C\u5024\u72B6\u614B\u306E\u8A2D\u5B9A\u30A4\u30D9\u30F3\u30C8\u3068\
      \u4E00\u6210\u5206\u89E3\u9664\u30A4\u30D9\u30F3\u30C8\u306E\u76EE\u6A19\u72B6\
      \u614B\u5230\u9054\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/LineSokobanTargets.hpp
    title: "\u4E00\u6B21\u5143\u683C\u5B50\u306E\u9023\u7D9A\u70B9\u5217\u306E\u62BC\
      \u3057\u64CD\u4F5C\u3067\u76EE\u6A19\u70B9\u3068\u306E\u5171\u901A\u6570\u6700\
      \u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/OrderedDualChecklist.hpp
    title: "2\u672C\u306E\u8A2A\u554F\u9806\u3092\u5B88\u3063\u3066\u5168\u30C1\u30A7\
      \u30C3\u30AF\u5730\u70B9\u3092\u56DE\u308B"
  - icon: ':warning:'
    path: daily/algorithm/ParcelPickupDeliveryTour.hpp
    title: "\u5BB9\u91CF\u30FB\u958B\u59CB\u5148\u884C\u5236\u7D04\u4ED8\u304D\u5BFE\
      \u5EA7\u6A19\u8A2A\u554F\u306E\u4E00\u6B21\u5143\u6700\u77ED\u5DE1\u56DE"
  - icon: ':warning:'
    path: daily/algorithm/PricedRoadFuel.hpp
    title: "\u5BB9\u91CF\u4E0A\u9650\u4ED8\u304D\u4E00\u6B21\u5143\u79FB\u52D5\u306E\
      \u6B8B\u91CF\u8CFC\u5165\u6700\u5C0F\u8CBB\u7528"
  - icon: ':warning:'
    path: daily/algorithm/PriorityBridgeRelay.hpp
    title: "\u512A\u5148\u6761\u4EF6\u4ED8\u304D\u6392\u4ED6\u8CC7\u6E90\u3092\u5F80\
      \u5FA9\u3059\u308B\u30BF\u30B9\u30AF\u306E\u6700\u7D42\u5B8C\u4E86\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/RestrictedContainerYard.hpp
    title: "\u5BB9\u91CF\u5236\u9650\u4ED8\u304D\u8907\u6570\u30B9\u30BF\u30C3\u30AF\
      \u306E\u6307\u5B9A\u9806\u524A\u9664\u3092\u5B9F\u73FE\u3059\u308B\u6700\u5C11\
      \u79FB\u3057\u66FF\u3048"
  - icon: ':warning:'
    path: daily/algorithm/RoadRestSkipBudget.hpp
    title: "\u5230\u7740\u6642\u523B\u306E\u5207\u308A\u4E0A\u3052\u3092\u7701\u7565\
      \u3057\u3066\u7DE0\u5207\u5185\u306B\u5230\u9054\u3059\u308B\u6700\u5C11\u7701\
      \u7565\u56DE\u6570"
  - icon: ':warning:'
    path: daily/algorithm/RobotCollisionSurvivors.hpp
    title: "\u6B63\u91CD\u307F\u4ED8\u304D\u7B49\u901F\u70B9\u306E\u885D\u7A81\u306B\
      \u3088\u308B\u5F31\u70B9\u524A\u9664\u3068\u5F37\u70B9\u5358\u4F4D\u6E1B\u7B97"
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
  bundledCode: "#line 2 \"daily/algorithm/LineSokobanTargets.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineSokobanTargets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineSokobanTargets.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/LineSokobanTargets.hpp\"\
    \nnamespace eez::daily {\n// The player starts at 0, pushes a whole consecutive\
    \ line of boxes, and cannot pull.\ninline int line_sokoban_targets(std::span<const\
    \ std::int32_t> boxes,\n                                std::span<const std::int32_t>\
    \ targets) {\n    using namespace transport_detail;\n    using I = std::int64_t;\n\
    \    size(boxes.size());\n    size(targets.size());\n    std::vector<I> a[2],\
    \ b[2];\n    auto collect = [](auto s, auto &sides) {\n        for (auto x : s)\
    \ {\n            check(x != 0);\n            sides[x > 0].push_back(x > 0 ? I(x)\
    \ : -I(x));\n        }\n        for (auto &v : sides) {\n            std::sort(v.begin(),\
    \ v.end());\n            check(std::adjacent_find(v.begin(), v.end()) == v.end());\n\
    \        }\n    };\n    collect(boxes, a);\n    collect(targets, b);\n    int\
    \ answer = 0;\n    for (int side = 0; side < 2; ++side) {\n        auto &p = a[side];\n\
    \        auto &q = b[side];\n        std::vector<int> suffix(q.size() + 1);\n\
    \        for (std::size_t i = q.size(); i--;)\n            suffix[i] = suffix[i\
    \ + 1] + std::binary_search(p.begin(), p.end(), q[i]);\n        int best = suffix[0];\n\
    \        for (std::size_t i = 0; i < q.size(); ++i) {\n            I cnt = std::upper_bound(p.begin(),\
    \ p.end(), q[i]) - p.begin();\n            auto l = std::lower_bound(q.begin(),\
    \ q.begin() + i + 1, q[i] - cnt + 1);\n            best = std::max(best, int(q.begin()\
    \ + i + 1 - l) + suffix[i + 1]);\n        }\n        answer += best;\n    }\n\
    \    return answer;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/OrderedDualChecklist.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedDualChecklist.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedDualChecklist.hpp.html\n\
    #line 5 \"daily/algorithm/OrderedDualChecklist.hpp\"\n#include <array>\n#include\
    \ <optional>\n#include <utility>\nnamespace eez::daily {\nstruct OrderedChecklistVisit\
    \ {\n    int stream, index;\n};\nstruct OrderedChecklistRoute {\n    std::uint64_t\
    \ cost;\n    std::vector<OrderedChecklistVisit> visits;\n};\n// Visit each checkpoint\
    \ exactly once, preserving the orders of A and B; start and end in A.\n// Travel\
    \ costs are squared Euclidean distances.\ninline std::optional<OrderedChecklistRoute>\n\
    ordered_dual_checklist(std::span<const std::pair<int, int>> a, std::span<const\
    \ std::pair<int, int>> b,\n                       std::size_t budget = 5000000)\
    \ {\n    using namespace transport_detail;\n    check(!a.empty() && budget > 0);\n\
    \    const int n = size(a.size()), m = size(b.size());\n    for (auto s : {a,\
    \ b})\n        for (auto [x, y] : s)\n            check(x >= -1000000 && x <=\
    \ 1000000 && y >= -1000000 && y <= 1000000);\n    if (n == 1 && m)\n        return\
    \ std::nullopt;\n    if (std::size_t(n) + std::size_t(m) > 1000000 || std::size_t(n)\
    \ > budget / (std::size_t(m) + 1))\n        throw std::length_error(\"checklist\
    \ state budget\");\n    auto dist = [](std::pair<int, int> a, std::pair<int, int>\
    \ b) {\n        auto x = std::int64_t(a.first) - b.first, y = std::int64_t(a.second)\
    \ - b.second;\n        return U(x * x + y * y);\n    };\n    struct Cell {\n \
    \       std::array<U, 2> cost{~U(0), ~U(0)};\n        std::array<int, 2> prev{-1,\
    \ -1};\n    };\n    std::vector<Cell> dp(std::size_t(n) * (std::size_t(m) + 1));\n\
    \    auto at = [&](int i, int j) -> Cell & { return dp[std::size_t(i - 1) * (std::size_t(m)\
    \ + 1) + j]; };\n    at(1, 0).cost[0] = 0;\n    for (int i = 1; i <= n; ++i)\n\
    \        for (int j = 0; j <= m; ++j)\n            for (int last = 0; last < 2;\
    \ ++last) {\n                const auto base = at(i, j).cost[last];\n        \
    \        if (base == ~U(0))\n                    continue;\n                const\
    \ auto from = last ? b[j - 1] : a[i - 1];\n                auto relax = [&](int\
    \ u, int v, int k, U w) {\n                    Cell &c = at(u, v);\n         \
    \           if (base + w < c.cost[k]) {\n                        c.cost[k] = base\
    \ + w;\n                        c.prev[k] = last;\n                    }\n   \
    \             };\n                if (i < n)\n                    relax(i + 1,\
    \ j, 0, dist(from, a[i]));\n                if (j < m)\n                    relax(i,\
    \ j + 1, 1, dist(from, b[j]));\n            }\n    if (at(n, m).cost[0] == ~U(0))\n\
    \        return std::nullopt;\n    OrderedChecklistRoute ans{at(n, m).cost[0],\
    \ {}};\n    int i = n, j = m, last = 0;\n    for (;;) {\n        ans.visits.push_back({last,\
    \ last ? j - 1 : i - 1});\n        int p = at(i, j).prev[last];\n        if (p\
    \ < 0)\n            break;\n        if (last)\n            --j;\n        else\n\
    \            --i;\n        last = p;\n    }\n    std::reverse(ans.visits.begin(),\
    \ ans.visits.end());\n    return ans;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/CircularBouncingAnts.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBouncingAnts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBouncingAnts.hpp.html\n\
    #line 5 \"daily/algorithm/CircularBouncingAnts.hpp\"\n#include <numeric>\nnamespace\
    \ eez::daily {\n// Equal unit speeds on a circle; head-on collisions reverse both\
    \ ants.\ninline std::vector<std::uint32_t> circular_bouncing_ants(std::uint32_t\
    \ circumference,\n                                                         std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \ std::span<const int> clockwise,\n                                          \
    \               std::uint64_t time) {\n    using namespace transport_detail;\n\
    \    check(circumference > 0 && p.size() == clockwise.size());\n    bits(clockwise);\n\
    \    int n = size(p.size());\n    if (!n)\n        return {};\n    std::vector<int>\
    \ order(n);\n    std::iota(order.begin(), order.end(), 0);\n    std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) { return p[a] < p[b]; });\n    std::int64_t off\
    \ = 0, full = (time / circumference) % U(n), rem = time % circumference,\n   \
    \              L = circumference;\n    std::vector<std::uint32_t> ghost, answer(n);\n\
    \    for (int k = 0; k < n; ++k) {\n        int i = order[k];\n        check(p[i]\
    \ < circumference && (!k || p[order[k - 1]] != p[i]));\n        std::int64_t z\
    \ = p[i];\n        if (clockwise[i]) {\n            z += rem;\n            off\
    \ += full + (z >= L);\n            if (z >= L)\n                z -= L;\n    \
    \    } else {\n            z -= rem;\n            off -= full + (z < 0);\n   \
    \         if (z < 0)\n                z += L;\n        }\n        off %= n;\n\
    \        ghost.push_back(static_cast<std::uint32_t>(z));\n    }\n    std::sort(ghost.begin(),\
    \ ghost.end());\n    if (off < 0)\n        off += n;\n    for (int k = 0; k <\
    \ n; ++k)\n        answer[order[k]] = ghost[(k + off) % n];\n    return answer;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RobotCollisionSurvivors.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobotCollisionSurvivors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RobotCollisionSurvivors.hpp.html\n\
    #line 6 \"daily/algorithm/RobotCollisionSurvivors.hpp\"\nnamespace eez::daily\
    \ {\n// Unit speed: smaller health disappears, winner loses one, equal health\
    \ destroys both.\ninline std::vector<std::uint32_t> robot_collision_survivors(std::span<const\
    \ std::int32_t> p,\n                                                         \
    \   std::span<const int> right,\n                                            \
    \                std::span<const std::uint32_t> health) {\n    using namespace\
    \ transport_detail;\n    int n = size(p.size());\n    check(p.size() == right.size()\
    \ && p.size() == health.size());\n    bits(right);\n    std::vector<int> order(n),\
    \ stack;\n    std::iota(order.begin(), order.end(), 0);\n    std::sort(order.begin(),\
    \ order.end(), [&](int a, int b) { return p[a] < p[b]; });\n    std::vector<std::uint32_t>\
    \ h(health.begin(), health.end());\n    for (int i = 0; i < n; ++i) {\n      \
    \  int v = order[i];\n        check(h[v] > 0 && (!i || p[order[i - 1]] != p[v]));\n\
    \        if (right[v]) {\n            stack.push_back(v);\n            continue;\n\
    \        }\n        while (h[v] && !stack.empty()) {\n            int u = stack.back();\n\
    \            if (h[u] < h[v]) {\n                h[u] = 0;\n                --h[v];\n\
    \                stack.pop_back();\n            } else if (h[u] == h[v]) {\n \
    \               h[u] = h[v] = 0;\n                stack.pop_back();\n        \
    \    } else {\n                --h[u];\n                h[v] = 0;\n          \
    \  }\n        }\n    }\n    return h;\n}\n} // namespace eez::daily\n#line 2 \"\
    daily/algorithm/LakeDrainCompletion.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LakeDrainCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LakeDrainCompletion.hpp.html\n\
    #line 6 \"daily/algorithm/LakeDrainCompletion.hpp\"\n#include <set>\nnamespace\
    \ eez::daily {\n// A rain day fills its lake (spilling forbidden); a dry day may\
    \ empty one currently full lake.\ninline std::optional<std::vector<int>> lake_drain_completion(std::span<const\
    \ int> initially_full,\n                                                     \
    \        std::span<const int> finally_full,\n                                \
    \                             std::span<const int> rain) {\n    using namespace\
    \ transport_detail;\n    check(initially_full.size() == finally_full.size());\n\
    \    bits(initially_full);\n    bits(finally_full);\n    int n = size(initially_full.size()),\
    \ d = size(rain.size());\n    std::vector<int> last(n, -2), assignment(d, -1);\n\
    \    std::set<int> free;\n    for (int i = 0; i < n; ++i)\n        if (initially_full[i])\n\
    \            last[i] = -1;\n    auto drain = [&](int lake) {\n        auto it\
    \ = free.upper_bound(last[lake]);\n        if (it == free.end())\n           \
    \ return false;\n        assignment[*it] = lake;\n        free.erase(it);\n  \
    \      last[lake] = -2;\n        return true;\n    };\n    for (int k = 0; k <\
    \ d; ++k) {\n        int v = rain[k];\n        if (v == -1) {\n            free.insert(k);\n\
    \            continue;\n        }\n        check(v >= 0 && v < n);\n        if\
    \ (last[v] != -2 && !drain(v))\n            return std::nullopt;\n        last[v]\
    \ = k;\n    }\n    std::vector<std::pair<int, int>> tail;\n    for (int v = 0;\
    \ v < n; ++v) {\n        if (finally_full[v] && last[v] == -2)\n            return\
    \ std::nullopt;\n        if (!finally_full[v] && last[v] != -2)\n            tail.emplace_back(last[v],\
    \ v);\n    }\n    std::sort(tail.rbegin(), tail.rend());\n    for (auto [t, v]\
    \ : tail) {\n        (void)t;\n        if (!drain(v))\n            return std::nullopt;\n\
    \    }\n    return assignment;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PriorityBridgeRelay.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityBridgeRelay.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityBridgeRelay.hpp.html\n\
    #line 6 \"daily/algorithm/PriorityBridgeRelay.hpp\"\n#include <queue>\n#include\
    \ <tuple>\nnamespace eez::daily {\nstruct BridgeCarrier {\n    std::uint32_t outward,\
    \ pickup, inward, unload;\n};\nstruct BridgeRelayPlan {\n    std::uint64_t final_arrival;\n\
    \    std::vector<std::pair<int, bool>> crossings;\n};\n// One bridge, right-bank\
    \ waiters first, then largest (outward+inward, worker ID).\ninline std::optional<BridgeRelayPlan>\
    \ priority_bridge_relay(int boxes,\n                                         \
    \                   std::span<const BridgeCarrier> workers) {\n    using namespace\
    \ transport_detail;\n    check(boxes >= 0);\n    int k = size(workers.size());\n\
    \    if (boxes && !k)\n        return std::nullopt;\n    using E = std::pair<U,\
    \ int>;\n    std::priority_queue<E> left, right;\n    std::priority_queue<E, std::vector<E>,\
    \ std::greater<E>> back_left, loaded;\n    auto priority = [&](int v) { return\
    \ E{U(workers[v].outward) + workers[v].inward, v}; };\n    for (int i = 0; i <\
    \ k; ++i)\n        left.push(priority(i));\n    BridgeRelayPlan ans{0, {}};\n\
    \    auto &t = ans.final_arrival;\n    int free = boxes, returned = 0;\n    while\
    \ (returned < boxes) {\n        while (!loaded.empty() && loaded.top().first <=\
    \ t) {\n            right.push(priority(loaded.top().second));\n            loaded.pop();\n\
    \        }\n        while (!back_left.empty() && back_left.top().first <= t) {\n\
    \            left.push(priority(back_left.top().second));\n            back_left.pop();\n\
    \        }\n        if (!right.empty()) {\n            int v = right.top().second;\n\
    \            right.pop();\n            t = add(t, workers[v].inward);\n      \
    \      ++returned;\n            ans.crossings.emplace_back(v, true);\n       \
    \     if (free)\n                back_left.emplace(add(t, workers[v].unload),\
    \ v);\n        } else if (free && !left.empty()) {\n            int v = left.top().second;\n\
    \            left.pop();\n            --free;\n            t = add(t, workers[v].outward);\n\
    \            ans.crossings.emplace_back(v, false);\n            loaded.emplace(add(t,\
    \ workers[v].pickup), v);\n        } else {\n            U next = std::numeric_limits<U>::max();\n\
    \            if (free && !back_left.empty())\n                next = back_left.top().first;\n\
    \            if (!loaded.empty())\n                next = std::min(next, loaded.top().first);\n\
    \            t = next;\n        }\n    }\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/ParcelPickupDeliveryTour.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParcelPickupDeliveryTour.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParcelPickupDeliveryTour.hpp.html\n\
    #line 7 \"daily/algorithm/ParcelPickupDeliveryTour.hpp\"\nnamespace eez::daily\
    \ {\nstruct ParcelTour {\n    std::uint64_t distance;\n    std::vector<std::pair<int,\
    \ bool>> visits;\n};\n// Distinct requests (pickup,drop), unit size; even equal-coordinate\
    \ service events are explicit.\ninline std::optional<ParcelTour>\nparcel_pickup_delivery_tour(std::span<const\
    \ std::pair<std::int32_t, std::int32_t>> parcels,\n                          \
    \  std::int32_t start, std::int32_t goal, int capacity) {\n    using namespace\
    \ transport_detail;\n    check(capacity >= 0);\n    if (parcels.size() > 10)\n\
    \        throw std::length_error(\"parcel tour: ten parcels maximum\");\n    int\
    \ n = int(parcels.size());\n    auto dist = [](std::int64_t x, std::int64_t y)\
    \ { return U(std::max(x - y, y - x)); };\n    if (!n)\n        return ParcelTour{dist(start,\
    \ goal), {}};\n    if (!capacity)\n        return std::nullopt;\n    std::vector<int>\
    \ pow{1};\n    std::vector<std::int32_t> x(2 * n + 1);\n    for (int i = 0; i\
    \ < n; ++i) {\n        pow.push_back(3 * pow.back());\n        x[i] = parcels[i].first;\n\
    \        x[i + n] = parcels[i].second;\n    }\n    x.back() = start;\n    const\
    \ int masks = pow.back(), cols = 2 * n + 1;\n    const U inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> dp(masks * cols, inf);\n    std::vector<unsigned char> prev(masks\
    \ * cols);\n    dp[2 * n] = 0;\n    for (int m = 0; m < masks - 1; ++m) {\n  \
    \      int load = 0;\n        for (int i = 0; i < n; ++i)\n            load +=\
    \ m / pow[i] % 3 == 1;\n        for (int i = 0; i < n; ++i) {\n            int\
    \ d = m / pow[i] % 3;\n            if (d == 2 || (d == 0 && load >= capacity))\n\
    \                continue;\n            int v = i + d * n, to = (m + pow[i]) *\
    \ cols + v;\n            for (int j = 0; j < cols; ++j)\n                if (dp[m\
    \ * cols + j] != inf) {\n                    U cost = dp[m * cols + j] + dist(x[j],\
    \ x[v]);\n                    if (cost < dp[to]) {\n                        dp[to]\
    \ = cost;\n                        prev[to] = static_cast<unsigned char>(j);\n\
    \                    }\n                }\n        }\n    }\n    U best = inf;\n\
    \    int last = 0, m = masks - 1;\n    for (int j = 0; j < 2 * n; ++j)\n     \
    \   if (dp[m * cols + j] != inf) {\n            U cost = dp[m * cols + j] + dist(x[j],\
    \ goal);\n            if (cost < best) {\n                best = cost;\n     \
    \           last = j;\n            }\n        }\n    ParcelTour ans{best, {}};\n\
    \    while (m) {\n        int i = last % n;\n        ans.visits.emplace_back(i,\
    \ last >= n);\n        int j = prev[m * cols + last];\n        m -= pow[i];\n\
    \        last = j;\n    }\n    std::reverse(ans.visits.begin(), ans.visits.end());\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/PricedRoadFuel.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedRoadFuel.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PricedRoadFuel.hpp.html\n\
    #line 7 \"daily/algorithm/PricedRoadFuel.hpp\"\nnamespace eez::daily {\nstruct\
    \ RoadFuelBuy {\n    std::uint64_t cost;\n    std::vector<std::pair<int, std::uint32_t>>\
    \ at_station;\n};\n// Buy any nonnegative amount at given unit prices, subject\
    \ to a tank cap and 1 fuel per road unit.\ninline std::optional<RoadFuelBuy>\n\
    priced_road_fuel(std::uint32_t goal, std::uint32_t cap, std::uint32_t initial,\n\
    \                 std::span<const std::pair<std::uint32_t, std::uint32_t>> stations)\
    \ {\n    using namespace transport_detail;\n    check(initial <= cap);\n    int\
    \ n = size(stations.size());\n    using S = std::tuple<std::uint32_t, std::uint32_t,\
    \ int>;\n    std::vector<S> all, s;\n    for (int i = 0; i < n; ++i) {\n     \
    \   auto [x, c] = stations[i];\n        check(x <= goal);\n        if (x < goal)\n\
    \            all.emplace_back(x, c, i);\n    }\n    std::sort(all.begin(), all.end());\n\
    \    for (auto row : all)\n        if (s.empty() || std::get<0>(s.back()) != std::get<0>(row))\n\
    \            s.push_back(row);\n    s.emplace_back(goal, 0, -1);\n    if (std::get<0>(s[0])\
    \ > initial)\n        return std::nullopt;\n    std::uint32_t fuel = initial -\
    \ std::get<0>(s[0]);\n    std::vector<std::size_t> next(s.size()), stack{s.size()\
    \ - 1};\n    for (std::size_t i = s.size() - 1; i--;) {\n        while (std::get<1>(s[stack.back()])\
    \ > std::get<1>(s[i]))\n            stack.pop_back();\n        next[i] = stack.back();\n\
    \        stack.push_back(i);\n    }\n    RoadFuelBuy ans{0, {}};\n    for (std::size_t\
    \ i = 0; i + 1 < s.size(); ++i) {\n        auto [x, c, id] = s[i];\n        auto\
    \ gap = std::get<0>(s[i + 1]) - x;\n        if (gap > cap)\n            return\
    \ std::nullopt;\n        auto target = std::min(cap, std::get<0>(s[next[i]]) -\
    \ x);\n        if (fuel < target) {\n            auto buy = target - fuel;\n \
    \           ans.cost += U(buy) * c;\n            ans.at_station.emplace_back(id,\
    \ buy);\n            fuel = target;\n        }\n        fuel -= gap;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RoadRestSkipBudget.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRestSkipBudget.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRestSkipBudget.hpp.html\n\
    #line 6 \"daily/algorithm/RoadRestSkipBudget.hpp\"\nnamespace eez::daily {\n//\
    \ After each leg except the last, departures occur on a tick multiple of period\
    \ unless that rest is\n// skipped.\ninline std::optional<int> road_rest_skip_budget(std::span<const\
    \ std::uint32_t> travel_ticks,\n                                             \
    \   std::uint32_t period, std::uint64_t deadline_ticks) {\n    using namespace\
    \ transport_detail;\n    check(period > 0);\n    int n = size(travel_ticks.size());\n\
    \    if (!n)\n        return 0;\n    const U inf = std::numeric_limits<U>::max();\n\
    \    std::vector<U> cur(n, inf), next(n, inf);\n    cur[0] = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n        std::fill(next.begin(), next.end(), inf);\n  \
    \      for (int k = 0; k <= j; ++k)\n            if (cur[k] != inf) {\n      \
    \          U t = cur[k] + travel_ticks[j];\n                if (j + 1 < n) {\n\
    \                    next[k + 1] = std::min(next[k + 1], t);\n               \
    \     auto rem = t % period;\n                    if (rem)\n                 \
    \       t += period - rem;\n                }\n                next[k] = std::min(next[k],\
    \ t);\n            }\n        cur.swap(next);\n    }\n    for (int k = 0; k <\
    \ n; ++k)\n        if (cur[k] <= deadline_ticks)\n            return k;\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/RestrictedContainerYard.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RestrictedContainerYard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RestrictedContainerYard.hpp.html\n\
    #line 6 \"daily/algorithm/RestrictedContainerYard.hpp\"\n#include <map>\n#line\
    \ 8 \"daily/algorithm/RestrictedContainerYard.hpp\"\nnamespace eez::daily {\n\
    // Retrieve 0,1,... in order. Only the blocker atop the current requested stack\
    \ may be relocated.\ninline std::optional<std::vector<std::pair<int, int>>>\n\
    restricted_container_yard(const std::vector<std::vector<int>> &piles, int height,\n\
    \                          std::size_t max_states = 100000) {\n    using namespace\
    \ transport_detail;\n    check(height >= 0 && max_states > 0);\n    int k = size(piles.size());\n\
    \    if (k > 16)\n        throw std::length_error(\"yard: at most 16 stacks\"\
    );\n    int n = 0;\n    for (auto &v : piles) {\n        check(v.size() <= std::size_t(height));\n\
    \        if (v.size() > 16 || n > 16 - int(v.size()))\n            throw std::length_error(\"\
    yard: at most 16 containers\");\n        n += int(v.size());\n    }\n    std::vector<bool>\
    \ seen_id(n);\n    for (auto &v : piles)\n        for (int x : v) {\n        \
    \    check(x >= 0 && x < n && !seen_id[x]);\n            seen_id[x] = true;\n\
    \        }\n    using State = std::vector<std::vector<int>>;\n    auto drain =\
    \ [&](State &s, int &want) {\n        while (want < n) {\n            bool found\
    \ = false;\n            for (auto &v : s)\n                if (!v.empty() && v.back()\
    \ == want) {\n                    v.pop_back();\n                    ++want;\n\
    \                    found = true;\n                    break;\n             \
    \   }\n            if (!found)\n                break;\n        }\n    };\n  \
    \  struct Node {\n        State s;\n        int next, from, to;\n        std::size_t\
    \ prev;\n    };\n    State initial = piles;\n    int first = 0;\n    drain(initial,\
    \ first);\n    std::vector<Node> queue{{initial, first, -1, -1, 0}};\n    std::map<State,\
    \ bool> seen{{initial, true}};\n    for (std::size_t i = 0; i < queue.size();\
    \ ++i) {\n        const int want = queue[i].next;\n        if (want == n) {\n\
    \            std::vector<std::pair<int, int>> ans;\n            for (auto j =\
    \ i; j; j = queue[j].prev)\n                ans.emplace_back(queue[j].from, queue[j].to);\n\
    \            std::reverse(ans.begin(), ans.end());\n            return ans;\n\
    \        }\n        const State s = queue[i].s;\n        int src = 0;\n      \
    \  while (std::find(s[src].begin(), s[src].end(), want) == s[src].end())\n   \
    \         ++src;\n        for (int dest = 0; dest < k; ++dest)\n            if\
    \ (src != dest && s[dest].size() < std::size_t(height)) {\n                State\
    \ y = s;\n                y[dest].push_back(y[src].back());\n                y[src].pop_back();\n\
    \                int at = want;\n                drain(y, at);\n             \
    \   if (!seen.count(y)) {\n                    if (queue.size() == max_states)\n\
    \                        throw std::length_error(\"yard search state limit\");\n\
    \                    seen.emplace(y, true);\n                    queue.push_back({std::move(y),\
    \ at, src, dest, i});\n                }\n            }\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n#line 11 \"tests/sequence_transport/batch06.cpp\"\
    \n#include <iostream>\n#line 15 \"tests/sequence_transport/batch06.cpp\"\n#include\
    \ <random>\n#line 17 \"tests/sequence_transport/batch06.cpp\"\n#include <cstdlib>\n\
    #include <bit>\nusing namespace std;\nusing namespace eez::daily;\nusing V = vector<int>;\n\
    using W = vector<uint32_t>;\nusing U = uint64_t;\nusing P = pair<int, int>;\n\
    long long checks = 0;\nvoid ck(bool x) {\n    ++checks;\n    if (!x) {\n     \
    \   cerr << \"failed \" << checks << \"\\n\";\n        abort();\n    }\n}\ntemplate\
    \ <class S, class F> map<S, int> bfs(S s, F gen) {\n    map<S, int> d;\n    queue<S>\
    \ q;\n    d[s] = 0;\n    q.push(s);\n    while (!q.empty()) {\n        auto x\
    \ = q.front();\n        q.pop();\n        gen(x, [&](const S &y) {\n         \
    \   if (d.emplace(y, d[x] + 1).second)\n                q.push(y);\n        });\n\
    \    }\n    return d;\n}\nvoid soko(mt19937 &r) {\n    for (int n = 1; n <= 8;\
    \ ++n)\n        for (int rep = 0; rep < 110; ++rep) {\n            int cfg = int(r()\
    \ % (1 << n)), target = int(r() % (1 << n));\n            V boxes, aim;\n    \
    \        for (int i = 0; i < n; ++i) {\n                if (cfg >> i & 1)\n  \
    \                  boxes.push_back(i + 1);\n                if (target >> i &\
    \ 1)\n                    aim.push_back(i + 1);\n            }\n            int\
    \ best = popcount(unsigned(cfg & target));\n            V s = boxes;\n       \
    \     for (int player = 1; player <= n; ++player) {\n                int block\
    \ = player;\n                for (int &x : s)\n                    if (x == block)\
    \ {\n                        ++block;\n                        ++x;\n        \
    \            }\n                int hits = 0;\n                for (int x : s)\n\
    \                    hits += binary_search(aim.begin(), aim.end(), x);\n     \
    \           best = max(best, hits);\n            }\n            ck(line_sokoban_targets(boxes,\
    \ aim) == best);\n        }\n    ck(line_sokoban_targets(V{-1, 1, 5, 11, 15},\
    \ V{-4, -3, -2, 6, 7, 15}) == 4);\n}\nvoid checklists(mt19937 &r) {\n    using\
    \ I = std::int64_t;\n    auto distance = [](P a, P b) {\n        I x = I(a.first)\
    \ - b.first, y = I(a.second) - b.second;\n        return U(x * x + y * y);\n \
    \   };\n    for (int rep = 0; rep < 8000; ++rep) {\n        int n = 1 + r() %\
    \ 6, m = r() % 6;\n        vector<P> a(n), b(m);\n        for (auto &p : a)\n\
    \            p = {int(r() % 11) - 5, int(r() % 11) - 5};\n        for (auto &p\
    \ : b)\n            p = {int(r() % 11) - 5, int(r() % 11) - 5};\n        U best\
    \ = ~U(0);\n        V order(n + m);\n        fill(order.begin() + n, order.end(),\
    \ 1);\n        do {\n            if (order.front() || order.back())\n        \
    \        continue;\n            int i = 0, j = 0;\n            U cost = 0;\n \
    \           P prev = a[0];\n            for (int k : order) {\n              \
    \  P x = k ? b[j++] : a[i++];\n                cost += distance(prev, x);\n  \
    \              prev = x;\n            }\n            best = min(best, cost);\n\
    \        } while (next_permutation(order.begin(), order.end()));\n        auto\
    \ ans = ordered_dual_checklist(a, b);\n        ck(bool(ans) == (best != ~U(0)));\n\
    \        if (ans) {\n            ck(ans->cost == best && ans->visits.size() ==\
    \ a.size() + b.size());\n            ck(ans->visits.front().stream == 0 && ans->visits.back().stream\
    \ == 0);\n            P prev = a[0];\n            U cost = 0;\n            int\
    \ i = 0, j = 0;\n            for (auto v : ans->visits) {\n                ck(v.stream\
    \ == 0 || v.stream == 1);\n                ck(v.index == (v.stream ? j : i));\n\
    \                P x = v.stream ? b.at(j++) : a.at(i++);\n                cost\
    \ += distance(prev, x);\n                prev = x;\n            }\n          \
    \  ck(i == n && j == m && cost == best);\n        }\n    }\n    const vector<P>\
    \ a{{-1000000, -1000000}, {1000000, 1000000}};\n    ck(ordered_dual_checklist(a,\
    \ vector<P>{})->cost == 8000000000000ULL);\n    bool limited = false;\n    try\
    \ {\n        (void)ordered_dual_checklist(a, a, 1);\n    } catch (const length_error\
    \ &) {\n        limited = true;\n    }\n    ck(limited);\n}\nvoid collisions(mt19937\
    \ &r) {\n    for (int rep = 0; rep < 3800; ++rep) {\n        int len = 2 + r()\
    \ % 12, n = r() % len, t = r() % 32;\n        V loc(len), right(n), dir(n), x(n);\n\
    \        iota(loc.begin(), loc.end(), 0);\n        shuffle(loc.begin(), loc.end(),\
    \ r);\n        loc.resize(n);\n        W p(loc.begin(), loc.end()), health(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            right[i] = r() % 2;\n    \
    \        dir[i] = 2 * right[i] - 1;\n            x[i] = 2 * loc[i];\n        \
    \    health[i] = 1 + r() % 6;\n        }\n        auto ants = circular_bouncing_ants(len,\
    \ p, right, t);\n        for (int h = 0; h < 2 * t; ++h) {\n            for (int\
    \ i = 0; i < n; ++i)\n                x[i] = (x[i] + dir[i] + 2 * len) % (2 *\
    \ len);\n            for (int i = 0; i < n; ++i)\n                for (int j =\
    \ 0; j < i; ++j)\n                    if (x[i] == x[j])\n                    \
    \    swap(dir[i], dir[j]);\n        }\n        for (int i = 0; i < n; ++i)\n \
    \           ck(x[i] == 2 * int(ants[i]));\n        auto robot = robot_collision_survivors(loc,\
    \ right, health);\n        for (int i = 0; i < n; ++i) {\n            x[i] = 2\
    \ * loc[i];\n            dir[i] = 2 * right[i] - 1;\n        }\n        for (int\
    \ h = 0; h <= 2 * len; ++h) {\n            for (int i = 0; i < n; ++i)\n     \
    \           if (health[i])\n                    x[i] += dir[i];\n            for\
    \ (int i = 0; i < n; ++i)\n                if (health[i])\n                  \
    \  for (int j = 0; j < i; ++j)\n                        if (health[j] && x[i]\
    \ == x[j]) {\n                            if (health[i] > health[j]) {\n     \
    \                           --health[i];\n                                health[j]\
    \ = 0;\n                            } else if (health[j] > health[i]) {\n    \
    \                            --health[j];\n                                health[i]\
    \ = 0;\n                            } else\n                                health[i]\
    \ = health[j] = 0;\n                        }\n        }\n        ck(health ==\
    \ robot);\n    }\n}\nvoid lakes(mt19937 &r) {\n    for (int rep = 0; rep < 6000;\
    \ ++rep) {\n        int n = 1 + r() % 5, d = r() % 10, p = r() % (1 << n), q =\
    \ r() % (1 << n);\n        V a(n), b(n), days(d);\n        for (int i = 0; i <\
    \ n; ++i) {\n            a[i] = p >> i & 1;\n            b[i] = q >> i & 1;\n\
    \        }\n        for (auto &x : days)\n            x = r() % 2 ? int(r() %\
    \ n) : -1;\n        set<int> cur{p};\n        for (int x : days) {\n         \
    \   set<int> next;\n            for (int m : cur)\n                if (x < 0)\
    \ {\n                    next.insert(m);\n                    for (int i = 0;\
    \ i < n; ++i)\n                        if (m >> i & 1)\n                     \
    \       next.insert(m ^ (1 << i));\n                } else if (!(m >> x & 1))\n\
    \                    next.insert(m | (1 << x));\n            cur.swap(next);\n\
    \        }\n        auto s = lake_drain_completion(a, b, days);\n        ck(bool(s)\
    \ == cur.count(q));\n        if (s) {\n            int m = p;\n            for\
    \ (int i = 0; i < d; ++i)\n                if (days[i] >= 0) {\n             \
    \       ck(!(m >> days[i] & 1));\n                    m |= 1 << days[i];\n   \
    \             } else if ((*s)[i] >= 0) {\n                    ck(m >> (*s)[i]\
    \ & 1);\n                    m ^= 1 << (*s)[i];\n                }\n         \
    \   ck(m == q);\n        }\n    }\n}\nvoid bridges(mt19937 &r) {\n    for (int\
    \ rep = 0; rep < 1800; ++rep) {\n        int n = r() % 10, k = r() % 7;\n    \
    \    vector<BridgeCarrier> w(k);\n        for (auto &x : w)\n            x = {unsigned(r()\
    \ % 5), unsigned(r() % 5), unsigned(r() % 5), unsigned(r() % 5)};\n        auto\
    \ p = priority_bridge_relay(n, w);\n        ck(bool(p) == (!n || k));\n      \
    \  if (!p)\n            continue;\n        V side(k), ready(k);\n        int t\
    \ = 0, free = n, ret = 0;\n        vector<pair<int, bool>> seq;\n        while\
    \ (ret < n) {\n            int pick = -1;\n            for (int v = 0; v < k;\
    \ ++v)\n                if (ready[v] <= t && (free || side[v])) {\n          \
    \          auto rank = [&](int u) { return tuple{side[u], w[u].outward + w[u].inward,\
    \ u}; };\n                    if (pick < 0 || rank(v) > rank(pick))\n        \
    \                pick = v;\n                }\n            if (pick < 0) {\n \
    \               ++t;\n                continue;\n            }\n            int\
    \ v = pick;\n            seq.emplace_back(v, side[v]);\n            if (!side[v])\
    \ {\n                --free;\n                t += int(w[v].outward);\n      \
    \          ready[v] = t + int(w[v].pickup);\n            } else {\n          \
    \      ++ret;\n                t += int(w[v].inward);\n                ready[v]\
    \ = t + int(w[v].unload);\n            }\n            side[v] ^= 1;\n        }\n\
    \        ck(p->final_arrival == U(t) && seq == p->crossings);\n    }\n}\nvoid\
    \ parcels(mt19937 &r) {\n    for (int rep = 0; rep < 800; ++rep) {\n        int\
    \ n = r() % 5, k = r() % 5, start = int(r() % 9) - 4, goal = int(r() % 9) - 4;\n\
    \        vector<P> a(n);\n        for (auto &[x, y] : a) {\n            x = int(r()\
    \ % 11) - 5;\n            y = int(r() % 11) - 5;\n        }\n        int best\
    \ = 99999;\n        V state(n);\n        auto walk = [&](auto &&self, int pos,\
    \ int load, int steps, int cost) -> void {\n            if (steps == 2 * n) {\n\
    \                best = min(best, cost + abs(pos - goal));\n                return;\n\
    \            }\n            for (int i = 0; i < n; ++i)\n                if ((state[i]\
    \ == 0 && load < k) || state[i] == 1) {\n                    int x = state[i]\
    \ ? a[i].second : a[i].first;\n                    int add = state[i] ? -1 : 1;\n\
    \                    ++state[i];\n                    self(self, x, load + add,\
    \ steps + 1, cost + abs(pos - x));\n                    --state[i];\n        \
    \        }\n        };\n        walk(walk, start, 0, 0, 0);\n        auto p =\
    \ parcel_pickup_delivery_tour(a, start, goal, k);\n        ck(bool(p) == (best\
    \ != 99999));\n        if (p) {\n            int load = 0, pos = start, total\
    \ = 0;\n            for (auto [i, drop] : p->visits) {\n                ck(drop\
    \ ? state[i] == 1 : state[i] == 0);\n                ++state[i];\n           \
    \     load += drop ? -1 : 1;\n                ck(load >= 0 && load <= k);\n  \
    \              int x = drop ? a[i].second : a[i].first;\n                total\
    \ += abs(x - pos);\n                pos = x;\n            }\n            ck(total\
    \ + abs(pos - goal) == best && p->distance == U(best));\n        }\n    }\n}\n\
    void fuel(mt19937 &r) {\n    using S = pair<unsigned, unsigned>;\n    for (int\
    \ rep = 0; rep < 4000; ++rep) {\n        unsigned goal = r() % 11, cap = r() %\
    \ 8, init = r() % (cap + 1);\n        int n = r() % 10;\n        vector<S> s;\n\
    \        V cheap(goal + 1, 999);\n        for (int i = 0; i < n; ++i) {\n    \
    \        unsigned x = r() % (goal + 1), c = r() % 13;\n            s.emplace_back(x,\
    \ c);\n            cheap[x] = min(cheap[x], int(c));\n        }\n        V dp(cap\
    \ + 1, 9999);\n        dp[init] = 0;\n        for (unsigned i = 0; i < goal; ++i)\
    \ {\n            V next(cap + 1, 9999);\n            for (unsigned x = 0; x <=\
    \ cap; ++x)\n                if (dp[x] < 9999) {\n                    for (unsigned\
    \ buy = 0; buy + x <= cap; ++buy) {\n                        if (buy && cheap[i]\
    \ == 999)\n                            break;\n                        if (x +\
    \ buy)\n                            next[x + buy - 1] = min(next[x + buy - 1],\
    \ dp[x] + int(buy) * cheap[i]);\n                    }\n                }\n  \
    \          dp.swap(next);\n        }\n        int best = *min_element(dp.begin(),\
    \ dp.end());\n        auto sol = priced_road_fuel(goal, cap, init, s);\n     \
    \   ck(bool(sol) == (best < 9999));\n        if (sol) {\n            int cur =\
    \ 0, f = init, cost = 0;\n            for (auto [id, buy] : sol->at_station) {\n\
    \                auto [x, c] = s[id];\n                f -= int(x) - cur;\n  \
    \              ck(f >= 0);\n                f += int(buy);\n                ck(f\
    \ <= int(cap));\n                cost += int(buy * c);\n                cur =\
    \ x;\n            }\n            ck(f >= int(goal) - cur && cost == best && sol->cost\
    \ == U(best));\n        }\n    }\n}\nvoid rests(mt19937 &r) {\n    for (int rep\
    \ = 0; rep < 3400; ++rep) {\n        int n = r() % 10;\n        unsigned period\
    \ = 1 + r() % 7, deadline = r() % 55;\n        W a(n);\n        for (auto &x :\
    \ a)\n            x = r() % 8;\n        int best = 100;\n        for (int m =\
    \ 0; m < (1 << max(0, n - 1)); ++m) {\n            unsigned time = 0;\n      \
    \      for (int i = 0; i < n; ++i) {\n                time += a[i];\n        \
    \        if (i + 1 < n && !(m >> i & 1))\n                    while (time % period)\n\
    \                        ++time;\n            }\n            if (time <= deadline)\n\
    \                best = min(best, popcount(unsigned(m)));\n        }\n       \
    \ auto s = road_rest_skip_budget(a, period, deadline);\n        ck(bool(s) ==\
    \ (best < 100));\n        if (s)\n            ck(*s == best);\n    }\n}\nvoid\
    \ yards(mt19937 &r) {\n    using S = vector<V>;\n    for (int rep = 0; rep < 1600;\
    \ ++rep) {\n        int k = 1 + r() % 4, h = r() % 4, n = r() % (min(8, k * h)\
    \ + 1);\n        S p(k);\n        V labels(n);\n        iota(labels.begin(), labels.end(),\
    \ 0);\n        shuffle(labels.begin(), labels.end(), r);\n        for (int x :\
    \ labels) {\n            int i = 0;\n            do {\n                i = r()\
    \ % k;\n            } while (int(p[i].size()) == h);\n            p[i].push_back(x);\n\
    \        }\n        auto locate = [&](const S &s, int v) {\n            for (int\
    \ i = 0; i < k; ++i)\n                if (find(s[i].begin(), s[i].end(), v) !=\
    \ s[i].end())\n                    return i;\n            return -1;\n       \
    \ };\n        deque<S> q{p};\n        map<S, int> d{{p, 0}};\n        S empty(k);\n\
    \        while (!q.empty()) {\n            auto x = q.front();\n            q.pop_front();\n\
    \            int want = 0, where;\n            while (want < n && (where = locate(x,\
    \ want)) == -1)\n                ++want;\n            if (want == n)\n       \
    \         continue;\n            auto add = [&](S y, int extra) {\n          \
    \      int val = d[x] + extra;\n                auto [it, newone] = d.emplace(y,\
    \ val);\n                if (newone || it->second > val) {\n                 \
    \   it->second = val;\n                    if (extra)\n                      \
    \  q.push_back(y);\n                    else\n                        q.push_front(y);\n\
    \                }\n            };\n            if (x[where].back() == want) {\n\
    \                auto y = x;\n                y[where].pop_back();\n         \
    \       add(y, 0);\n            } else\n                for (int j = 0; j < k;\
    \ ++j)\n                    if (j != where && int(x[j].size()) < h) {\n      \
    \                  auto y = x;\n                        y[j].push_back(y[where].back());\n\
    \                        y[where].pop_back();\n                        add(y,\
    \ 1);\n                    }\n        }\n        auto s = restricted_container_yard(p,\
    \ h);\n        ck(bool(s) == d.count(empty));\n        if (s) {\n            ck(int(s->size())\
    \ == d[empty]);\n            auto y = p;\n            int j = 0;\n           \
    \ for (int want = 0; want < n; ++want) {\n                int where = locate(y,\
    \ want);\n                while (y[where].back() != want) {\n                \
    \    auto [u, v] = s->at(j++);\n                    ck(u == where && v != u &&\
    \ int(y[v].size()) < h);\n                    y[v].push_back(y[u].back());\n \
    \                   y[u].pop_back();\n                }\n                y[where].pop_back();\n\
    \            }\n            ck(j == int(s->size()));\n        }\n    }\n}\nint\
    \ main() {\n    mt19937 r(20261225);\n    soko(r);\n    checklists(r);\n    collisions(r);\n\
    \    lakes(r);\n    bridges(r);\n    parcels(r);\n    fuel(r);\n    rests(r);\n\
    \    yards(r);\n    ck(priced_road_fuel(UINT32_MAX, UINT32_MAX, 0, vector<pair<unsigned,\
    \ unsigned>>{{0, UINT32_MAX}})\n           ->cost == U(UINT32_MAX) * UINT32_MAX);\n\
    \    ck(circular_bouncing_ants(1, W{0}, V{0}, UINT64_MAX) == W{0});\n    cout\
    \ << \"transport VI: \" << checks << \" checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/LineSokobanTargets.hpp\"\n#include \"../../daily/algorithm/OrderedDualChecklist.hpp\"\
    \n#include \"../../daily/algorithm/CircularBouncingAnts.hpp\"\n#include \"../../daily/algorithm/RobotCollisionSurvivors.hpp\"\
    \n#include \"../../daily/algorithm/LakeDrainCompletion.hpp\"\n#include \"../../daily/algorithm/PriorityBridgeRelay.hpp\"\
    \n#include \"../../daily/algorithm/ParcelPickupDeliveryTour.hpp\"\n#include \"\
    ../../daily/algorithm/PricedRoadFuel.hpp\"\n#include \"../../daily/algorithm/RoadRestSkipBudget.hpp\"\
    \n#include \"../../daily/algorithm/RestrictedContainerYard.hpp\"\n#include <iostream>\n\
    #include <queue>\n#include <map>\n#include <set>\n#include <random>\n#include\
    \ <numeric>\n#include <cstdlib>\n#include <bit>\nusing namespace std;\nusing namespace\
    \ eez::daily;\nusing V = vector<int>;\nusing W = vector<uint32_t>;\nusing U =\
    \ uint64_t;\nusing P = pair<int, int>;\nlong long checks = 0;\nvoid ck(bool x)\
    \ {\n    ++checks;\n    if (!x) {\n        cerr << \"failed \" << checks << \"\
    \\n\";\n        abort();\n    }\n}\ntemplate <class S, class F> map<S, int> bfs(S\
    \ s, F gen) {\n    map<S, int> d;\n    queue<S> q;\n    d[s] = 0;\n    q.push(s);\n\
    \    while (!q.empty()) {\n        auto x = q.front();\n        q.pop();\n   \
    \     gen(x, [&](const S &y) {\n            if (d.emplace(y, d[x] + 1).second)\n\
    \                q.push(y);\n        });\n    }\n    return d;\n}\nvoid soko(mt19937\
    \ &r) {\n    for (int n = 1; n <= 8; ++n)\n        for (int rep = 0; rep < 110;\
    \ ++rep) {\n            int cfg = int(r() % (1 << n)), target = int(r() % (1 <<\
    \ n));\n            V boxes, aim;\n            for (int i = 0; i < n; ++i) {\n\
    \                if (cfg >> i & 1)\n                    boxes.push_back(i + 1);\n\
    \                if (target >> i & 1)\n                    aim.push_back(i + 1);\n\
    \            }\n            int best = popcount(unsigned(cfg & target));\n   \
    \         V s = boxes;\n            for (int player = 1; player <= n; ++player)\
    \ {\n                int block = player;\n                for (int &x : s)\n \
    \                   if (x == block) {\n                        ++block;\n    \
    \                    ++x;\n                    }\n                int hits = 0;\n\
    \                for (int x : s)\n                    hits += binary_search(aim.begin(),\
    \ aim.end(), x);\n                best = max(best, hits);\n            }\n   \
    \         ck(line_sokoban_targets(boxes, aim) == best);\n        }\n    ck(line_sokoban_targets(V{-1,\
    \ 1, 5, 11, 15}, V{-4, -3, -2, 6, 7, 15}) == 4);\n}\nvoid checklists(mt19937 &r)\
    \ {\n    using I = std::int64_t;\n    auto distance = [](P a, P b) {\n       \
    \ I x = I(a.first) - b.first, y = I(a.second) - b.second;\n        return U(x\
    \ * x + y * y);\n    };\n    for (int rep = 0; rep < 8000; ++rep) {\n        int\
    \ n = 1 + r() % 6, m = r() % 6;\n        vector<P> a(n), b(m);\n        for (auto\
    \ &p : a)\n            p = {int(r() % 11) - 5, int(r() % 11) - 5};\n        for\
    \ (auto &p : b)\n            p = {int(r() % 11) - 5, int(r() % 11) - 5};\n   \
    \     U best = ~U(0);\n        V order(n + m);\n        fill(order.begin() + n,\
    \ order.end(), 1);\n        do {\n            if (order.front() || order.back())\n\
    \                continue;\n            int i = 0, j = 0;\n            U cost\
    \ = 0;\n            P prev = a[0];\n            for (int k : order) {\n      \
    \          P x = k ? b[j++] : a[i++];\n                cost += distance(prev,\
    \ x);\n                prev = x;\n            }\n            best = min(best,\
    \ cost);\n        } while (next_permutation(order.begin(), order.end()));\n  \
    \      auto ans = ordered_dual_checklist(a, b);\n        ck(bool(ans) == (best\
    \ != ~U(0)));\n        if (ans) {\n            ck(ans->cost == best && ans->visits.size()\
    \ == a.size() + b.size());\n            ck(ans->visits.front().stream == 0 &&\
    \ ans->visits.back().stream == 0);\n            P prev = a[0];\n            U\
    \ cost = 0;\n            int i = 0, j = 0;\n            for (auto v : ans->visits)\
    \ {\n                ck(v.stream == 0 || v.stream == 1);\n                ck(v.index\
    \ == (v.stream ? j : i));\n                P x = v.stream ? b.at(j++) : a.at(i++);\n\
    \                cost += distance(prev, x);\n                prev = x;\n     \
    \       }\n            ck(i == n && j == m && cost == best);\n        }\n    }\n\
    \    const vector<P> a{{-1000000, -1000000}, {1000000, 1000000}};\n    ck(ordered_dual_checklist(a,\
    \ vector<P>{})->cost == 8000000000000ULL);\n    bool limited = false;\n    try\
    \ {\n        (void)ordered_dual_checklist(a, a, 1);\n    } catch (const length_error\
    \ &) {\n        limited = true;\n    }\n    ck(limited);\n}\nvoid collisions(mt19937\
    \ &r) {\n    for (int rep = 0; rep < 3800; ++rep) {\n        int len = 2 + r()\
    \ % 12, n = r() % len, t = r() % 32;\n        V loc(len), right(n), dir(n), x(n);\n\
    \        iota(loc.begin(), loc.end(), 0);\n        shuffle(loc.begin(), loc.end(),\
    \ r);\n        loc.resize(n);\n        W p(loc.begin(), loc.end()), health(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            right[i] = r() % 2;\n    \
    \        dir[i] = 2 * right[i] - 1;\n            x[i] = 2 * loc[i];\n        \
    \    health[i] = 1 + r() % 6;\n        }\n        auto ants = circular_bouncing_ants(len,\
    \ p, right, t);\n        for (int h = 0; h < 2 * t; ++h) {\n            for (int\
    \ i = 0; i < n; ++i)\n                x[i] = (x[i] + dir[i] + 2 * len) % (2 *\
    \ len);\n            for (int i = 0; i < n; ++i)\n                for (int j =\
    \ 0; j < i; ++j)\n                    if (x[i] == x[j])\n                    \
    \    swap(dir[i], dir[j]);\n        }\n        for (int i = 0; i < n; ++i)\n \
    \           ck(x[i] == 2 * int(ants[i]));\n        auto robot = robot_collision_survivors(loc,\
    \ right, health);\n        for (int i = 0; i < n; ++i) {\n            x[i] = 2\
    \ * loc[i];\n            dir[i] = 2 * right[i] - 1;\n        }\n        for (int\
    \ h = 0; h <= 2 * len; ++h) {\n            for (int i = 0; i < n; ++i)\n     \
    \           if (health[i])\n                    x[i] += dir[i];\n            for\
    \ (int i = 0; i < n; ++i)\n                if (health[i])\n                  \
    \  for (int j = 0; j < i; ++j)\n                        if (health[j] && x[i]\
    \ == x[j]) {\n                            if (health[i] > health[j]) {\n     \
    \                           --health[i];\n                                health[j]\
    \ = 0;\n                            } else if (health[j] > health[i]) {\n    \
    \                            --health[j];\n                                health[i]\
    \ = 0;\n                            } else\n                                health[i]\
    \ = health[j] = 0;\n                        }\n        }\n        ck(health ==\
    \ robot);\n    }\n}\nvoid lakes(mt19937 &r) {\n    for (int rep = 0; rep < 6000;\
    \ ++rep) {\n        int n = 1 + r() % 5, d = r() % 10, p = r() % (1 << n), q =\
    \ r() % (1 << n);\n        V a(n), b(n), days(d);\n        for (int i = 0; i <\
    \ n; ++i) {\n            a[i] = p >> i & 1;\n            b[i] = q >> i & 1;\n\
    \        }\n        for (auto &x : days)\n            x = r() % 2 ? int(r() %\
    \ n) : -1;\n        set<int> cur{p};\n        for (int x : days) {\n         \
    \   set<int> next;\n            for (int m : cur)\n                if (x < 0)\
    \ {\n                    next.insert(m);\n                    for (int i = 0;\
    \ i < n; ++i)\n                        if (m >> i & 1)\n                     \
    \       next.insert(m ^ (1 << i));\n                } else if (!(m >> x & 1))\n\
    \                    next.insert(m | (1 << x));\n            cur.swap(next);\n\
    \        }\n        auto s = lake_drain_completion(a, b, days);\n        ck(bool(s)\
    \ == cur.count(q));\n        if (s) {\n            int m = p;\n            for\
    \ (int i = 0; i < d; ++i)\n                if (days[i] >= 0) {\n             \
    \       ck(!(m >> days[i] & 1));\n                    m |= 1 << days[i];\n   \
    \             } else if ((*s)[i] >= 0) {\n                    ck(m >> (*s)[i]\
    \ & 1);\n                    m ^= 1 << (*s)[i];\n                }\n         \
    \   ck(m == q);\n        }\n    }\n}\nvoid bridges(mt19937 &r) {\n    for (int\
    \ rep = 0; rep < 1800; ++rep) {\n        int n = r() % 10, k = r() % 7;\n    \
    \    vector<BridgeCarrier> w(k);\n        for (auto &x : w)\n            x = {unsigned(r()\
    \ % 5), unsigned(r() % 5), unsigned(r() % 5), unsigned(r() % 5)};\n        auto\
    \ p = priority_bridge_relay(n, w);\n        ck(bool(p) == (!n || k));\n      \
    \  if (!p)\n            continue;\n        V side(k), ready(k);\n        int t\
    \ = 0, free = n, ret = 0;\n        vector<pair<int, bool>> seq;\n        while\
    \ (ret < n) {\n            int pick = -1;\n            for (int v = 0; v < k;\
    \ ++v)\n                if (ready[v] <= t && (free || side[v])) {\n          \
    \          auto rank = [&](int u) { return tuple{side[u], w[u].outward + w[u].inward,\
    \ u}; };\n                    if (pick < 0 || rank(v) > rank(pick))\n        \
    \                pick = v;\n                }\n            if (pick < 0) {\n \
    \               ++t;\n                continue;\n            }\n            int\
    \ v = pick;\n            seq.emplace_back(v, side[v]);\n            if (!side[v])\
    \ {\n                --free;\n                t += int(w[v].outward);\n      \
    \          ready[v] = t + int(w[v].pickup);\n            } else {\n          \
    \      ++ret;\n                t += int(w[v].inward);\n                ready[v]\
    \ = t + int(w[v].unload);\n            }\n            side[v] ^= 1;\n        }\n\
    \        ck(p->final_arrival == U(t) && seq == p->crossings);\n    }\n}\nvoid\
    \ parcels(mt19937 &r) {\n    for (int rep = 0; rep < 800; ++rep) {\n        int\
    \ n = r() % 5, k = r() % 5, start = int(r() % 9) - 4, goal = int(r() % 9) - 4;\n\
    \        vector<P> a(n);\n        for (auto &[x, y] : a) {\n            x = int(r()\
    \ % 11) - 5;\n            y = int(r() % 11) - 5;\n        }\n        int best\
    \ = 99999;\n        V state(n);\n        auto walk = [&](auto &&self, int pos,\
    \ int load, int steps, int cost) -> void {\n            if (steps == 2 * n) {\n\
    \                best = min(best, cost + abs(pos - goal));\n                return;\n\
    \            }\n            for (int i = 0; i < n; ++i)\n                if ((state[i]\
    \ == 0 && load < k) || state[i] == 1) {\n                    int x = state[i]\
    \ ? a[i].second : a[i].first;\n                    int add = state[i] ? -1 : 1;\n\
    \                    ++state[i];\n                    self(self, x, load + add,\
    \ steps + 1, cost + abs(pos - x));\n                    --state[i];\n        \
    \        }\n        };\n        walk(walk, start, 0, 0, 0);\n        auto p =\
    \ parcel_pickup_delivery_tour(a, start, goal, k);\n        ck(bool(p) == (best\
    \ != 99999));\n        if (p) {\n            int load = 0, pos = start, total\
    \ = 0;\n            for (auto [i, drop] : p->visits) {\n                ck(drop\
    \ ? state[i] == 1 : state[i] == 0);\n                ++state[i];\n           \
    \     load += drop ? -1 : 1;\n                ck(load >= 0 && load <= k);\n  \
    \              int x = drop ? a[i].second : a[i].first;\n                total\
    \ += abs(x - pos);\n                pos = x;\n            }\n            ck(total\
    \ + abs(pos - goal) == best && p->distance == U(best));\n        }\n    }\n}\n\
    void fuel(mt19937 &r) {\n    using S = pair<unsigned, unsigned>;\n    for (int\
    \ rep = 0; rep < 4000; ++rep) {\n        unsigned goal = r() % 11, cap = r() %\
    \ 8, init = r() % (cap + 1);\n        int n = r() % 10;\n        vector<S> s;\n\
    \        V cheap(goal + 1, 999);\n        for (int i = 0; i < n; ++i) {\n    \
    \        unsigned x = r() % (goal + 1), c = r() % 13;\n            s.emplace_back(x,\
    \ c);\n            cheap[x] = min(cheap[x], int(c));\n        }\n        V dp(cap\
    \ + 1, 9999);\n        dp[init] = 0;\n        for (unsigned i = 0; i < goal; ++i)\
    \ {\n            V next(cap + 1, 9999);\n            for (unsigned x = 0; x <=\
    \ cap; ++x)\n                if (dp[x] < 9999) {\n                    for (unsigned\
    \ buy = 0; buy + x <= cap; ++buy) {\n                        if (buy && cheap[i]\
    \ == 999)\n                            break;\n                        if (x +\
    \ buy)\n                            next[x + buy - 1] = min(next[x + buy - 1],\
    \ dp[x] + int(buy) * cheap[i]);\n                    }\n                }\n  \
    \          dp.swap(next);\n        }\n        int best = *min_element(dp.begin(),\
    \ dp.end());\n        auto sol = priced_road_fuel(goal, cap, init, s);\n     \
    \   ck(bool(sol) == (best < 9999));\n        if (sol) {\n            int cur =\
    \ 0, f = init, cost = 0;\n            for (auto [id, buy] : sol->at_station) {\n\
    \                auto [x, c] = s[id];\n                f -= int(x) - cur;\n  \
    \              ck(f >= 0);\n                f += int(buy);\n                ck(f\
    \ <= int(cap));\n                cost += int(buy * c);\n                cur =\
    \ x;\n            }\n            ck(f >= int(goal) - cur && cost == best && sol->cost\
    \ == U(best));\n        }\n    }\n}\nvoid rests(mt19937 &r) {\n    for (int rep\
    \ = 0; rep < 3400; ++rep) {\n        int n = r() % 10;\n        unsigned period\
    \ = 1 + r() % 7, deadline = r() % 55;\n        W a(n);\n        for (auto &x :\
    \ a)\n            x = r() % 8;\n        int best = 100;\n        for (int m =\
    \ 0; m < (1 << max(0, n - 1)); ++m) {\n            unsigned time = 0;\n      \
    \      for (int i = 0; i < n; ++i) {\n                time += a[i];\n        \
    \        if (i + 1 < n && !(m >> i & 1))\n                    while (time % period)\n\
    \                        ++time;\n            }\n            if (time <= deadline)\n\
    \                best = min(best, popcount(unsigned(m)));\n        }\n       \
    \ auto s = road_rest_skip_budget(a, period, deadline);\n        ck(bool(s) ==\
    \ (best < 100));\n        if (s)\n            ck(*s == best);\n    }\n}\nvoid\
    \ yards(mt19937 &r) {\n    using S = vector<V>;\n    for (int rep = 0; rep < 1600;\
    \ ++rep) {\n        int k = 1 + r() % 4, h = r() % 4, n = r() % (min(8, k * h)\
    \ + 1);\n        S p(k);\n        V labels(n);\n        iota(labels.begin(), labels.end(),\
    \ 0);\n        shuffle(labels.begin(), labels.end(), r);\n        for (int x :\
    \ labels) {\n            int i = 0;\n            do {\n                i = r()\
    \ % k;\n            } while (int(p[i].size()) == h);\n            p[i].push_back(x);\n\
    \        }\n        auto locate = [&](const S &s, int v) {\n            for (int\
    \ i = 0; i < k; ++i)\n                if (find(s[i].begin(), s[i].end(), v) !=\
    \ s[i].end())\n                    return i;\n            return -1;\n       \
    \ };\n        deque<S> q{p};\n        map<S, int> d{{p, 0}};\n        S empty(k);\n\
    \        while (!q.empty()) {\n            auto x = q.front();\n            q.pop_front();\n\
    \            int want = 0, where;\n            while (want < n && (where = locate(x,\
    \ want)) == -1)\n                ++want;\n            if (want == n)\n       \
    \         continue;\n            auto add = [&](S y, int extra) {\n          \
    \      int val = d[x] + extra;\n                auto [it, newone] = d.emplace(y,\
    \ val);\n                if (newone || it->second > val) {\n                 \
    \   it->second = val;\n                    if (extra)\n                      \
    \  q.push_back(y);\n                    else\n                        q.push_front(y);\n\
    \                }\n            };\n            if (x[where].back() == want) {\n\
    \                auto y = x;\n                y[where].pop_back();\n         \
    \       add(y, 0);\n            } else\n                for (int j = 0; j < k;\
    \ ++j)\n                    if (j != where && int(x[j].size()) < h) {\n      \
    \                  auto y = x;\n                        y[j].push_back(y[where].back());\n\
    \                        y[where].pop_back();\n                        add(y,\
    \ 1);\n                    }\n        }\n        auto s = restricted_container_yard(p,\
    \ h);\n        ck(bool(s) == d.count(empty));\n        if (s) {\n            ck(int(s->size())\
    \ == d[empty]);\n            auto y = p;\n            int j = 0;\n           \
    \ for (int want = 0; want < n; ++want) {\n                int where = locate(y,\
    \ want);\n                while (y[where].back() != want) {\n                \
    \    auto [u, v] = s->at(j++);\n                    ck(u == where && v != u &&\
    \ int(y[v].size()) < h);\n                    y[v].push_back(y[u].back());\n \
    \                   y[u].pop_back();\n                }\n                y[where].pop_back();\n\
    \            }\n            ck(j == int(s->size()));\n        }\n    }\n}\nint\
    \ main() {\n    mt19937 r(20261225);\n    soko(r);\n    checklists(r);\n    collisions(r);\n\
    \    lakes(r);\n    bridges(r);\n    parcels(r);\n    fuel(r);\n    rests(r);\n\
    \    yards(r);\n    ck(priced_road_fuel(UINT32_MAX, UINT32_MAX, 0, vector<pair<unsigned,\
    \ unsigned>>{{0, UINT32_MAX}})\n           ->cost == U(UINT32_MAX) * UINT32_MAX);\n\
    \    ck(circular_bouncing_ants(1, W{0}, V{0}, UINT64_MAX) == W{0});\n    cout\
    \ << \"transport VI: \" << checks << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/LineSokobanTargets.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/OrderedDualChecklist.hpp
  - daily/algorithm/CircularBouncingAnts.hpp
  - daily/algorithm/RobotCollisionSurvivors.hpp
  - daily/algorithm/LakeDrainCompletion.hpp
  - daily/algorithm/PriorityBridgeRelay.hpp
  - daily/algorithm/ParcelPickupDeliveryTour.hpp
  - daily/algorithm/PricedRoadFuel.hpp
  - daily/algorithm/RoadRestSkipBudget.hpp
  - daily/algorithm/RestrictedContainerYard.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch06.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:42:32+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch06.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch06.cpp
- /library/tests/sequence_transport/batch06.cpp.html
title: tests/sequence_transport/batch06.cpp
---

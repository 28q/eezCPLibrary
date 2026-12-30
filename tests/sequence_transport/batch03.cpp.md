---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/CarFleetMergeTimes.hpp
    title: "\u540C\u65B9\u5411\u306E\u7B49\u901F\u70B9\u5217\u3067\u524D\u65B9\u70B9\
      \u306B\u8FFD\u3044\u3064\u304F\u6700\u521D\u306E\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/CircularBarnEnergy.hpp
    title: "\u5186\u74B0\u4E0A\u306E\u4E00\u65B9\u5411\u5272\u5F53\u3067\u8DDD\u96E2\
      \u306E\u4E8C\u4E57\u548C\u3092\u6700\u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/CircularFuelStarts.hpp
    title: "\u5BB9\u91CF\u4E0A\u9650\u4ED8\u304D\u5186\u74B0\u306E\u5168\u59CB\u70B9\
      \u306E\u6700\u5C0F\u521D\u671F\u6B8B\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/DominoPushCompletion.hpp
    title: "\u65B9\u5411\u4ED8\u304D\u4E00\u6B21\u5143\u4F1D\u64AD\u3067\u6307\u5B9A\
      \u6700\u7D42\u72B6\u614B\u3092\u4F5C\u308B\u6700\u5C11\u521D\u671F\u8FFD\u52A0\
      \u70B9\u6570"
  - icon: ':warning:'
    path: daily/algorithm/FallingAntExitOrder.hpp
    title: "\u6570\u76F4\u7DDA\u4E0A\u306E\u7B49\u901F\u70B9\u306E\u885D\u7A81\u53CD\
      \u8EE2\u5F8C\u306E\u7AEF\u70B9\u5230\u9054\u9806"
  - icon: ':warning:'
    path: daily/algorithm/LineMachineBalance.hpp
    title: "\u96A3\u63A5\u8981\u7D20\u3078\u306E\u540C\u6642\u5358\u4F4D\u79FB\u9001\
      \u3067\u5168\u8981\u7D20\u3092\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u6642\
      \u523B"
  - icon: ':warning:'
    path: daily/algorithm/LinePegCapture.hpp
    title: "\u4E8C\u96A3\u63A5\u99D2\u306E\u98DB\u8D8A\u524A\u9664\u306B\u3088\u308B\
      \u4E00\u6B21\u5143\u914D\u7F6E\u5909\u63DB"
  - icon: ':warning:'
    path: daily/algorithm/MomentumFrogRoute.hpp
    title: "\u524D\u56DE\u8DF3\u8E8D\u8DDD\u96E2\xB11\u306E\u9077\u79FB\u5236\u7D04\
      \u4ED8\u304D\u4E00\u6B21\u5143\u70B9\u9593\u5230\u9054"
  - icon: ':warning:'
    path: daily/algorithm/ParkingArrivalOrder.hpp
    title: "\u5E0C\u671B\u6DFB\u5B57\u304B\u3089\u306E\u9010\u6B21\u7A7A\u304D\u4F4D\
      \u7F6E\u5272\u5F53\u306B\u304A\u3051\u308B\u633F\u5165\u9806\u5FA9\u5143"
  - icon: ':warning:'
    path: daily/algorithm/TwoCourierRequests.hpp
    title: "\u4E8C\u70B9\u306B\u3088\u308B\u56FA\u5B9A\u9806\u306E\u6307\u5B9A\u5EA7\
      \u6A19\u8A2A\u554F\u306E\u6700\u77ED\u7DCF\u79FB\u52D5\u8DDD\u96E2"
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
  bundledCode: "#line 2 \"daily/algorithm/ParkingArrivalOrder.hpp\"\n            \
    \ // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParkingArrivalOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParkingArrivalOrder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/ParkingArrivalOrder.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\n// A car takes the first empty\
    \ circular slot at or clockwise after its preferred slot.\ninline std::optional<std::vector<int>>\
    \ parking_arrival_order(std::span<const int> home,\n                         \
    \                                    std::span<const int> parked) {\n    using\
    \ namespace transport_detail;\n    const int n = size(parked.size()), m = size(home.size());\n\
    \    check(m <= n);\n    if (n > std::numeric_limits<int>::max() / 2)\n      \
    \  throw std::length_error(\"parking segment tree\");\n    std::vector<int> slot(m,\
    \ -1), empty(std::size_t(n) + 1);\n    for (int i = 0; i < m; ++i)\n        check(0\
    \ <= home[i] && home[i] < n);\n    for (int i = 0; i < n; ++i) {\n        int\
    \ id = parked[i];\n        empty[i + 1] = empty[i] + (id == -1);\n        if (id\
    \ != -1) {\n            check(0 <= id && id < m && slot[id] < 0);\n          \
    \  slot[id] = i;\n        }\n    }\n    if (std::find(slot.begin(), slot.end(),\
    \ -1) != slot.end())\n        return std::nullopt;\n    std::vector<std::vector<int>>\
    \ g(2 * n);\n    std::vector<int> deg(2 * n);\n    auto edge = [&](int x, int\
    \ y) {\n        g[x].push_back(y);\n        ++deg[y];\n    };\n    for (int i\
    \ = 1; i < n; ++i) {\n        edge(2 * i, i);\n        edge(2 * i + 1, i);\n \
    \   }\n    auto prior = [&](int l, int r, int v) {\n        if (empty[l] != empty[r])\n\
    \            return false;\n        for (l += n, r += n; l < r; l /= 2, r /= 2)\
    \ {\n            if (l & 1)\n                edge(l++, v);\n            if (r\
    \ & 1)\n                edge(--r, v);\n        }\n        return true;\n    };\n\
    \    for (int id = 0; id < m; ++id) {\n        int h = home[id], s = slot[id];\n\
    \        bool ok = h <= s ? prior(h, s, s + n) : (prior(h, n, s + n) && prior(0,\
    \ s, s + n));\n        if (!ok)\n            return std::nullopt;\n    }\n   \
    \ std::vector<int> todo, order;\n    for (int v = 1; v < 2 * n; ++v)\n       \
    \ if (!deg[v])\n            todo.push_back(v);\n    for (std::size_t i = 0; i\
    \ < todo.size(); ++i) {\n        int u = todo[i];\n        if (u >= n && parked[u\
    \ - n] != -1)\n            order.push_back(parked[u - n]);\n        for (int v\
    \ : g[u])\n            if (--deg[v] == 0)\n                todo.push_back(v);\n\
    \    }\n    if (order.size() != home.size())\n        return std::nullopt;\n \
    \   return order;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CircularFuelStarts.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFuelStarts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFuelStarts.hpp.html\n\
    #line 6 \"daily/algorithm/CircularFuelStarts.hpp\"\nnamespace eez::daily {\n//\
    \ For every starting station: minimum initial fuel for one clockwise lap with\
    \ a finite tank.\ninline std::vector<std::optional<std::uint32_t>>\ncircular_fuel_starts(std::span<const\
    \ std::uint32_t> refill, std::span<const std::uint32_t> cost,\n              \
    \       std::uint32_t cap) {\n    using I = std::int64_t;\n    transport_detail::check(refill.size()\
    \ == cost.size());\n    const auto n = refill.size();\n    struct Part {\n   \
    \     I need, delta, top;\n        bool ok;\n    };\n    Part identity{0, 0, cap,\
    \ true}, no{0, 0, 0, false};\n    auto then = [&](Part a, Part b) {\n        if\
    \ (!a.ok || !b.ok || a.top < b.need)\n            return no;\n        I need =\
    \ std::max(a.need, b.need - a.delta);\n        if (need > cap)\n            return\
    \ no;\n        return Part{need, std::min(I(cap), a.delta + b.delta), std::min(b.top,\
    \ a.top + b.delta), true};\n    };\n    auto station = [&](std::size_t i) {\n\
    \        I gain = std::min(refill[i], cap), w = cost[i];\n        return w > cap\
    \ ? no : Part{std::max<I>(0, w - gain), gain - w, I(cap) - w, true};\n    };\n\
    \    std::vector<Part> suffix(n + 1, identity);\n    for (std::size_t i = n; i--;)\n\
    \        suffix[i] = then(station(i), suffix[i + 1]);\n    std::vector<std::optional<std::uint32_t>>\
    \ ans(n);\n    auto prefix = identity;\n    for (std::size_t i = 0; i < n; ++i)\
    \ {\n        auto s = then(suffix[i], prefix);\n        if (s.ok)\n          \
    \  ans[i] = static_cast<std::uint32_t>(s.need);\n        prefix = then(prefix,\
    \ station(i));\n    }\n    return ans;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/LineMachineBalance.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineMachineBalance.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineMachineBalance.hpp.html\n\
    #line 6 \"daily/algorithm/LineMachineBalance.hpp\"\nnamespace eez::daily {\n//\
    \ One item per nonempty vertex may be sent to one neighbor per synchronous step.\n\
    inline std::optional<std::int64_t> line_machine_balance(std::span<const std::uint32_t>\
    \ stock) {\n    using I = std::int64_t;\n    const int n = transport_detail::size(stock.size());\n\
    \    if (!n)\n        return 0;\n    I total = 0;\n    for (auto x : stock)\n\
    \        total += x;\n    if (total % n)\n        return std::nullopt;\n    const\
    \ I mean = total / n;\n    I net = 0, steps = 0;\n    for (auto x : stock) {\n\
    \        I surplus = I(x) - mean;\n        net += surplus;\n        steps = std::max({steps,\
    \ surplus, net, -net});\n    }\n    return steps;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/MomentumFrogRoute.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MomentumFrogRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MomentumFrogRoute.hpp.html\n\
    #line 5 \"daily/algorithm/MomentumFrogRoute.hpp\"\n#include <map>\n#line 7 \"\
    daily/algorithm/MomentumFrogRoute.hpp\"\nnamespace eez::daily {\n// First jump\
    \ is 1; each next jump is previous distance + (-1,0,1) and remains positive.\n\
    inline std::optional<std::vector<int>> momentum_frog_route(std::span<const std::int32_t>\
    \ stones) {\n    using namespace transport_detail;\n    int n = size(stones.size());\n\
    \    check(n > 0 && stones[0] == 0);\n    std::map<std::int64_t, int> index;\n\
    \    for (int i = 0; i < n; ++i) {\n        check(i == 0 || stones[i - 1] < stones[i]);\n\
    \        index.emplace(stones[i], i);\n    }\n    if (n == 1)\n        return\
    \ std::vector<int>{0};\n    struct State {\n        int pos, step, prev;\n   \
    \ };\n    std::vector<State> queue{{0, 0, -1}};\n    std::vector<std::map<int,\
    \ int>> seen(n);\n    for (std::size_t i = 0; i < queue.size(); ++i) {\n     \
    \   auto s = queue[i];\n        if (s.pos == n - 1) {\n            std::vector<int>\
    \ ans;\n            for (int j = size(i); j != -1; j = queue[j].prev)\n      \
    \          ans.push_back(queue[j].pos);\n            std::reverse(ans.begin(),\
    \ ans.end());\n            return ans;\n        }\n        for (int delta = -1;\
    \ delta <= 1; ++delta) {\n            auto k = std::int64_t(s.step) + delta;\n\
    \            if (k <= 0)\n                continue;\n            auto it = index.find(std::int64_t(stones[s.pos])\
    \ + k);\n            if (it == index.end())\n                continue;\n     \
    \       if (seen[it->second].emplace(static_cast<int>(k), 0).second)\n       \
    \         queue.push_back({it->second, static_cast<int>(k), size(i)});\n     \
    \   }\n    }\n    return std::nullopt;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/LinePegCapture.hpp\"\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePegCapture.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LinePegCapture.hpp.html\n\
    #line 5 \"daily/algorithm/LinePegCapture.hpp\"\n#include <bit>\n#line 7 \"daily/algorithm/LinePegCapture.hpp\"\
    \n#include <utility>\nnamespace eez::daily {\n// Jump over an adjacent peg into\
    \ an empty slot; remove the jumped peg.\ninline std::optional<std::vector<std::pair<int,\
    \ int>>> line_peg_capture(std::span<const int> p,\n                          \
    \                                              std::span<const int> q) {\n   \
    \ using namespace transport_detail;\n    check(p.size() == q.size());\n    bits(p);\n\
    \    bits(q);\n    if (p.size() > 22)\n        throw std::length_error(\"peg capture:\
    \ N > 22\");\n    const auto n = static_cast<int>(p.size());\n    unsigned a =\
    \ 0, b = 0;\n    for (int i = 0; i < n; ++i) {\n        a |= unsigned(p[i]) <<\
    \ i;\n        b |= unsigned(q[i]) << i;\n    }\n    const int want = std::popcount(b);\n\
    \    std::vector<std::pair<int, int>> moves;\n    if (a == b)\n        return\
    \ moves;\n    if (std::popcount(a) <= want)\n        return std::nullopt;\n  \
    \  std::vector<bool> dead(1U << n);\n    auto rec = [&](auto &&self, unsigned\
    \ s, int left) -> bool {\n        if (left == want)\n            return s == b;\n\
    \        if (dead[s])\n            return false;\n        for (int i = 0; i +\
    \ 2 < n; ++i) {\n            const unsigned k = (s >> i) & 7;\n            if\
    \ (k != 3 && k != 6)\n                continue;\n            moves.emplace_back(k\
    \ == 3 ? i : i + 2, k == 3 ? i + 2 : i);\n            if (self(self, s ^ (7U <<\
    \ i), left - 1))\n                return true;\n            moves.pop_back();\n\
    \        }\n        dead[s] = true;\n        return false;\n    };\n    if (rec(rec,\
    \ a, std::popcount(a)))\n        return moves;\n    return std::nullopt;\n}\n\
    } // namespace eez::daily\n#line 2 \"daily/algorithm/TwoCourierRequests.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCourierRequests.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCourierRequests.hpp.html\n\
    #line 5 \"daily/algorithm/TwoCourierRequests.hpp\"\nnamespace eez::daily {\n//\
    \ Serve requests in their given order. Either of two couriers may travel to each\
    \ request.\ninline std::int64_t two_courier_requests(std::int32_t a, std::int32_t\
    \ b,\n                                         std::span<const std::int32_t> q)\
    \ {\n    using I = std::int64_t;\n    transport_detail::size(q.size());\n    std::vector<I>\
    \ coord(q.begin(), q.end());\n    coord.push_back(a);\n    coord.push_back(b);\n\
    \    std::sort(coord.begin(), coord.end());\n    coord.erase(std::unique(coord.begin(),\
    \ coord.end()), coord.end());\n    const auto n = coord.size();\n    const I inf\
    \ = std::numeric_limits<I>::max();\n    std::vector<I> minus(n + 1, inf), plus(n\
    \ + 1, inf);\n    auto rank = [&](I x) {\n        return std::size_t(std::lower_bound(coord.begin(),\
    \ coord.end(), x) - coord.begin());\n    };\n    auto put = [&](auto &bit, std::size_t\
    \ i, I val) {\n        for (; i <= n; i += i & -i)\n            bit[i] = std::min(bit[i],\
    \ val);\n    };\n    auto get = [&](const auto &bit, std::size_t i) {\n      \
    \  I v = inf;\n        for (; i; i -= i & -i)\n            v = std::min(v, bit[i]);\n\
    \        return v;\n    };\n    auto update = [&](I x, I val) {\n        auto\
    \ j = rank(x);\n        put(minus, j + 1, val - x);\n        put(plus, n - j,\
    \ val + x);\n    };\n    update(b, 0);\n    I offset = 0, best = 0, active = a;\n\
    \    for (I x : q) {\n        auto j = rank(x);\n        I l = get(minus, j +\
    \ 1), r = get(plus, n - j);\n        const I old = std::min(l == inf ? inf : l\
    \ + x, r == inf ? inf : r - x);\n        const I direct = std::max(x - active,\
    \ active - x), alt = old - direct;\n        update(active, alt);\n        best\
    \ = std::min(best, alt);\n        offset += direct;\n        active = x;\n   \
    \ }\n    return offset + best;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/CircularBarnEnergy.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBarnEnergy.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBarnEnergy.hpp.html\n\
    #line 5 \"daily/algorithm/CircularBarnEnergy.hpp\"\n#include <deque>\n#line 7\
    \ \"daily/algorithm/CircularBarnEnergy.hpp\"\nnamespace eez::daily {\nstruct CircularBarnPlan\
    \ {\n    struct Load {\n        int from, to;\n        std::uint32_t count;\n\
    \    };\n    std::uint64_t energy = 0;\n    std::vector<Load> assignments;\n};\n\
    // Clockwise-only assignment; moving one individually charged token d stops costs\
    \ d squared.\ninline std::optional<CircularBarnPlan> circular_barn_energy(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \    std::span<const std::uint32_t> q) {\n    using namespace transport_detail;\n\
    \    using I = std::int64_t;\n    check(p.size() == q.size());\n    int n = size(p.size());\n\
    \    I balance = 0, low = 0;\n    int cut = 0;\n    for (int i = 0; i < n; ++i)\
    \ {\n        balance += I(p[i]) - q[i];\n        if (balance < low) {\n      \
    \      low = balance;\n            cut = i + 1;\n        }\n    }\n    if (balance\
    \ != 0)\n        return std::nullopt;\n    if (cut == n)\n        cut = 0;\n \
    \   CircularBarnPlan ans;\n    std::deque<std::pair<int, std::uint32_t>> fifo;\n\
    \    for (int k = 0, i = cut; k < n; ++k, i = i + 1 == n ? 0 : i + 1) {\n    \
    \    if (p[i])\n            fifo.emplace_back(i, p[i]);\n        auto need = q[i];\n\
    \        while (need) {\n            auto &[j, left] = fifo.front();\n       \
    \     auto x = std::min(left, need);\n            U d = i >= j ? i - j : U(n)\
    \ - j + i, cost = d * d;\n            if (cost && x > (std::numeric_limits<U>::max()\
    \ - ans.energy) / cost)\n                throw std::overflow_error(\"barn energy\"\
    );\n            ans.energy += U(x) * cost;\n            ans.assignments.push_back({j,\
    \ i, x});\n            left -= x;\n            need -= x;\n            if (!left)\n\
    \                fifo.pop_front();\n        }\n    }\n    return ans;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/FallingAntExitOrder.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingAntExitOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FallingAntExitOrder.hpp.html\n\
    #line 5 \"daily/algorithm/FallingAntExitOrder.hpp\"\n#include <numeric>\n#include\
    \ <tuple>\nnamespace eez::daily {\nstruct FallingAntExit {\n    std::uint32_t\
    \ time;\n    int ant;\n    bool right;\n};\n// Equal speeds; head-on contact reverses\
    \ both ants. Return identified departures.\ninline std::vector<FallingAntExit>\
    \ falling_ant_exit_order(std::uint32_t length,\n                             \
    \                             std::span<const std::uint32_t> pos,\n          \
    \                                                std::span<const int> right) {\n\
    \    using namespace transport_detail;\n    check(pos.size() == right.size());\n\
    \    bits(right);\n    int n = size(pos.size());\n    std::vector<int> ids(n);\n\
    \    std::iota(ids.begin(), ids.end(), 0);\n    std::sort(ids.begin(), ids.end(),\
    \ [&](int u, int v) { return pos[u] < pos[v]; });\n    std::vector<std::pair<std::uint32_t,\
    \ bool>> events;\n    for (int i = 0; i < n; ++i) {\n        int v = ids[i];\n\
    \        check(pos[v] > 0 && pos[v] < length && (!i || pos[ids[i - 1]] < pos[v]));\n\
    \        events.emplace_back(right[v] ? length - pos[v] : pos[v], bool(right[v]));\n\
    \    }\n    std::sort(events.begin(), events.end());\n    int lo = 0, hi = n;\n\
    \    std::vector<FallingAntExit> out;\n    for (auto [t, r] : events)\n      \
    \  out.push_back({t, r ? ids[--hi] : ids[lo++], r});\n    return out;\n}\n} //\
    \ namespace eez::daily\n#line 2 \"daily/algorithm/CarFleetMergeTimes.hpp\"\n \
    \            // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarFleetMergeTimes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CarFleetMergeTimes.hpp.html\n\
    #line 7 \"daily/algorithm/CarFleetMergeTimes.hpp\"\nnamespace eez::daily {\nstruct\
    \ FleetContact {\n    std::uint64_t numerator, denominator;\n};\n// A rear car\
    \ catching the fleet ahead joins it at the lead speed. Sorted starting positions.\n\
    inline std::vector<std::optional<FleetContact>>\ncar_fleet_merge_times(std::span<const\
    \ std::int32_t> pos, std::span<const std::uint32_t> speed) {\n    using namespace\
    \ transport_detail;\n    check(pos.size() == speed.size());\n    int n = size(pos.size());\n\
    \    for (int i = 1; i < n; ++i)\n        check(pos[i - 1] < pos[i]);\n    std::vector<std::optional<FleetContact>>\
    \ ans(n);\n    std::vector<int> hull;\n    for (int i = n; i--;) {\n        while\
    \ (!hull.empty()) {\n            int j = hull.back();\n            if (speed[i]\
    \ > speed[j]) {\n                U dx = U(std::int64_t(pos[j]) - pos[i]), dv =\
    \ U(speed[i]) - speed[j];\n                if (!ans[j] || dx * ans[j]->denominator\
    \ <= dv * ans[j]->numerator) {\n                    U g = std::gcd(dx, dv);\n\
    \                    ans[i] = FleetContact{dx / g, dv / g};\n                \
    \    break;\n                }\n            }\n            hull.pop_back();\n\
    \        }\n        hull.push_back(i);\n    }\n    return ans;\n}\n} // namespace\
    \ eez::daily\n#line 2 \"daily/algorithm/DominoPushCompletion.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoPushCompletion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DominoPushCompletion.hpp.html\n\
    #line 6 \"daily/algorithm/DominoPushCompletion.hpp\"\n#include <string>\n#include\
    \ <string_view>\nnamespace eez::daily {\nstruct DominoPushPlan {\n    int extra;\n\
    \    std::string initial;\n};\n// Add simultaneous initial L/R pushes to reach\
    \ the specified final configuration.\ninline std::optional<DominoPushPlan> domino_push_completion(std::string_view\
    \ fixed,\n                                                            std::string_view\
    \ q) {\n    using namespace transport_detail;\n    check(fixed.size() == q.size());\n\
    \    if (q.size() > std::size_t(std::numeric_limits<int>::max() - 2))\n      \
    \  throw std::length_error(\"domino line\");\n    int n = static_cast<int>(q.size());\n\
    \    std::vector<int> ls(n + 1), rs(n + 1), forced(n + 1);\n    for (int i = 0;\
    \ i < n; ++i) {\n        auto valid = [](char x) { return x == '.' || x == 'L'\
    \ || x == 'R'; };\n        check(valid(q[i]) && valid(fixed[i]));\n        if\
    \ (fixed[i] != '.' && fixed[i] != q[i])\n            return std::nullopt;\n  \
    \      ls[i + 1] = ls[i] + (q[i] == 'L');\n        rs[i + 1] = rs[i] + (q[i] ==\
    \ 'R');\n        forced[i + 1] = forced[i] + (fixed[i] != '.');\n    }\n    auto\
    \ gap = [&](int i, int j) {\n        int l = i + 1, r = j;\n        if (forced[r]\
    \ != forced[l])\n            return false;\n        char a = i == -1 ? 'L' : q[i],\
    \ b = j == n ? 'R' : q[j];\n        int len = r - l;\n        int lc = ls[r] -\
    \ ls[l], rc = rs[r] - rs[l];\n        if (a == 'L' && b == 'R')\n            return\
    \ lc + rc == 0;\n        if (a == b)\n            return (a == 'L' ? lc : rc)\
    \ == len;\n        int h = len / 2;\n        return rs[l + h] - rs[l] == h &&\
    \ ls[r] - ls[r - h] == h && (!(len % 2) || q[l + h] == '.');\n    };\n    const\
    \ int inf = n + 1;\n    std::vector<int> dp(n + 2, inf), prev(n + 2);\n    dp[0]\
    \ = 0;\n    for (int j = 0; j <= n; ++j)\n        if (j == n || q[j] != '.')\n\
    \            for (int i = -1; i < j; ++i)\n                if (dp[i + 1] != inf)\
    \ {\n                    int cost = dp[i + 1] + (j != n && fixed[j] == '.');\n\
    \                    if (cost < dp[j + 1] && gap(i, j)) {\n                  \
    \      dp[j + 1] = cost;\n                        prev[j + 1] = i;\n         \
    \           }\n                }\n    if (dp[n + 1] == inf)\n        return std::nullopt;\n\
    \    DominoPushPlan out{dp[n + 1], std::string(fixed)};\n    for (int i = prev[n\
    \ + 1]; i >= 0; i = prev[i + 1])\n        out.initial[i] = q[i];\n    return out;\n\
    }\n} // namespace eez::daily\n#line 12 \"tests/sequence_transport/batch03.cpp\"\
    \n#include <queue>\n#include <set>\n#include <random>\n#include <iostream>\n#include\
    \ <cstdlib>\nusing namespace std;\nusing namespace eez::daily;\nusing V = vector<int>;\n\
    using W = vector<uint32_t>;\nusing U = uint64_t;\nint checks = 0;\nvoid ck(bool\
    \ x) {\n    ++checks;\n    if (!x) {\n        cerr << \"check \" << checks <<\
    \ \" failed\\n\";\n        abort();\n    }\n}\nV bits(int n, int s) {\n    V a(n);\n\
    \    for (int i = 0; i < n; ++i)\n        a[i] = s >> i & 1;\n    return a;\n\
    }\nvoid parking(mt19937 &r) {\n    for (int rep = 0; rep < 500; ++rep) {\n   \
    \     int n = r() % 8, m = n ? int(r() % (n + 1)) : 0;\n        V a(m), seq(m);\n\
    \        for (auto &x : a)\n            x = int(r() % n);\n        iota(seq.begin(),\
    \ seq.end(), 0);\n        set<V> obtainable;\n        auto run = [&](const V &order)\
    \ {\n            V parked(n, -1);\n            for (int id : order) {\n      \
    \          int j = a[id];\n                while (parked[j] >= 0)\n          \
    \          j = (j + 1) % n;\n                parked[j] = id;\n            }\n\
    \            return parked;\n        };\n        do {\n            obtainable.insert(run(seq));\n\
    \        } while (next_permutation(seq.begin(), seq.end()));\n        V target(n,\
    \ -1);\n        for (int i = 0; i < m; ++i)\n            target[i] = i;\n    \
    \    sort(target.begin(), target.end());\n        do {\n            auto w = parking_arrival_order(a,\
    \ target);\n            ck(bool(w) == obtainable.count(target));\n           \
    \ if (w)\n                ck(run(*w) == target);\n        } while (next_permutation(target.begin(),\
    \ target.end()));\n    }\n}\nvoid fuels(mt19937 &r) {\n    for (int rep = 0; rep\
    \ < 15000; ++rep) {\n        int n = r() % 11;\n        unsigned cap = r() % 12;\n\
    \        W a(n), b(n);\n        for (int i = 0; i < n; ++i) {\n            a[i]\
    \ = r() % 15;\n            b[i] = r() % 15;\n        }\n        auto out = circular_fuel_starts(a,\
    \ b, cap);\n        for (int i = 0; i < n; ++i) {\n            optional<unsigned>\
    \ best;\n            for (unsigned f = 0; f <= cap; ++f) {\n                unsigned\
    \ v = f;\n                bool ok = true;\n                for (int k = 0; k <\
    \ n; ++k) {\n                    int j = (i + k) % n;\n                    v =\
    \ min(cap, v + a[j]);\n                    if (v < b[j]) {\n                 \
    \       ok = false;\n                        break;\n                    }\n \
    \                   v -= b[j];\n                }\n                if (ok) {\n\
    \                    best = f;\n                    break;\n                }\n\
    \            }\n            ck(best == out[i]);\n        }\n    }\n}\nvoid balance(mt19937\
    \ &r) {\n    for (int rep = 0; rep < 220; ++rep) {\n        int n = 1 + r() %\
    \ 5, mean = r() % 3;\n        V a(n);\n        for (int i = 0; i < n * mean; ++i)\n\
    \            ++a[r() % n];\n        queue<V> q;\n        map<V, int> d;\n    \
    \    d[a] = 0;\n        q.push(a);\n        V target(n, mean);\n        while\
    \ (!q.empty() && !d.count(target)) {\n            auto s = q.front();\n      \
    \      q.pop();\n            V t = s;\n            int next = d[s] + 1;\n    \
    \        auto gen = [&](auto &&self, int i) -> void {\n                if (i ==\
    \ n) {\n                    if (d.emplace(t, next).second)\n                 \
    \       q.push(t);\n                    return;\n                }\n         \
    \       self(self, i + 1);\n                if (!s[i])\n                    return;\n\
    \                for (int j : {i - 1, i + 1})\n                    if (0 <= j\
    \ && j < n) {\n                        --t[i];\n                        ++t[j];\n\
    \                        self(self, i + 1);\n                        --t[j];\n\
    \                        ++t[i];\n                    }\n            };\n    \
    \        gen(gen, 0);\n        }\n        ck(line_machine_balance(W(a.begin(),\
    \ a.end())) == d.at(target));\n    }\n    ck(!line_machine_balance(W{1, 0}));\n\
    }\nvoid frogs() {\n    for (int m = 0; m < (1 << 12); ++m) {\n        V a{0};\n\
    \        for (int i = 0; i < 12; ++i)\n            if (m >> i & 1)\n         \
    \       a.push_back(i + 1);\n        int n = int(a.size()), best = 999;\n    \
    \    auto walk = [&](auto &&self, int i, int prev, int moves) -> void {\n    \
    \        if (i == n - 1) {\n                best = min(best, moves);\n       \
    \         return;\n            }\n            for (int j = i + 1; j < n; ++j)\
    \ {\n                int d = a[j] - a[i];\n                if (abs(d - prev) <=\
    \ 1)\n                    self(self, j, d, moves + 1);\n            }\n      \
    \  };\n        walk(walk, 0, 0, 0);\n        auto w = momentum_frog_route(a);\n\
    \        ck(bool(w) == (best != 999));\n        if (w) {\n            ck(int(w->size())\
    \ == best + 1 && w->front() == 0 && w->back() == n - 1);\n            int last\
    \ = 0;\n            for (size_t j = 1; j < w->size(); ++j) {\n               \
    \ int d = a[(*w)[j]] - a[(*w)[j - 1]];\n                ck(d > 0 && abs(d - last)\
    \ <= 1);\n                last = d;\n            }\n        }\n    }\n}\nvoid\
    \ pegs() {\n    for (int n = 0; n <= 8; ++n)\n        for (int s = 0; s < (1 <<\
    \ n); ++s) {\n            queue<int> q;\n            set<int> seen{s};\n     \
    \       q.push(s);\n            while (!q.empty()) {\n                int u =\
    \ q.front();\n                q.pop();\n                for (int i = 0; i < n;\
    \ ++i)\n                    if (u >> i & 1)\n                        for (int\
    \ d : {-1, 1}) {\n                            int j = i + d, k = j + d;\n    \
    \                        if (k < 0 || k >= n || !(u >> j & 1) || (u >> k & 1))\n\
    \                                continue;\n                            int v\
    \ = u ^ (1 << i) ^ (1 << j) ^ (1 << k);\n                            if (seen.insert(v).second)\n\
    \                                q.push(v);\n                        }\n     \
    \       }\n            for (int t = 0; t < (1 << n); ++t) {\n                auto\
    \ a = line_peg_capture(bits(n, s), bits(n, t));\n                ck(bool(a) ==\
    \ seen.count(t));\n                if (a) {\n                    int u = s;\n\
    \                    for (auto [i, k] : *a) {\n                        int j =\
    \ (i + k) / 2;\n                        ck(abs(i - k) == 2 && (u >> i & 1) &&\
    \ (u >> j & 1) && !(u >> k & 1));\n                        u ^= (1 << i) | (1\
    \ << j) | (1 << k);\n                    }\n                    ck(u == t);\n\
    \                }\n            }\n        }\n}\nvoid couriers(mt19937 &r) {\n\
    \    for (int rep = 0; rep < 2200; ++rep) {\n        int n = r() % 10, a = int(r()\
    \ % 21) - 10, b = int(r() % 21) - 10;\n        V q(n);\n        for (auto &x :\
    \ q)\n            x = int(r() % 21) - 10;\n        long long best = 100000;\n\
    \        for (int m = 0; m < (1 << n); ++m) {\n            long long val = 0;\n\
    \            int p[2] = {a, b};\n            for (int i = 0; i < n; ++i) {\n \
    \               int k = m >> i & 1;\n                val += abs(p[k] - q[i]);\n\
    \                p[k] = q[i];\n            }\n            best = min(best, val);\n\
    \        }\n        ck(two_courier_requests(a, b, q) == best);\n    }\n}\nvoid\
    \ barns(mt19937 &r) {\n    for (int rep = 0; rep < 7500; ++rep) {\n        int\
    \ n = 1 + r() % 9, m = r() % 8;\n        W p(n), q(n);\n        V src(m), dst(m);\n\
    \        for (int i = 0; i < m; ++i) {\n            src[i] = int(r() % n);\n \
    \           dst[i] = int(r() % n);\n            ++p[src[i]];\n            ++q[dst[i]];\n\
    \        }\n        sort(dst.begin(), dst.end());\n        int best = 100000;\n\
    \        do {\n            int cost = 0;\n            for (int i = 0; i < m; ++i)\
    \ {\n                int d = (dst[i] - src[i] + n) % n;\n                cost\
    \ += d * d;\n            }\n            best = min(best, cost);\n        } while\
    \ (next_permutation(dst.begin(), dst.end()));\n        auto s = circular_barn_energy(p,\
    \ q);\n        ck(s && s->energy == U(best));\n        W used(n), got(n);\n  \
    \      U cost = 0;\n        for (auto [from, to, count] : s->assignments) {\n\
    \            used[from] += count;\n            got[to] += count;\n           \
    \ int d = (to - from + n) % n;\n            cost += U(d * d) * count;\n      \
    \  }\n        ck(used == p && got == q && cost == U(best));\n    }\n}\nvoid ants(mt19937\
    \ &r) {\n    for (int rep = 0; rep < 2500; ++rep) {\n        int len = 2 + r()\
    \ % 13, n = r() % len;\n        V sites(len - 1);\n        iota(sites.begin(),\
    \ sites.end(), 1);\n        shuffle(sites.begin(), sites.end(), r);\n        sites.resize(n);\n\
    \        W pos(sites.begin(), sites.end());\n        V right(n), v(n), x(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            right[i] = r() % 2;\n    \
    \        v[i] = right[i] ? 1 : -1;\n            x[i] = 2 * sites[i];\n       \
    \ }\n        auto out = falling_ant_exit_order(len, pos, right);\n        vector<tuple<int,\
    \ int, int>> actual, expect;\n        for (int t = 1; t <= 2 * len; ++t) {\n \
    \           for (int i = 0; i < n; ++i)\n                if (v[i]) {\n       \
    \             x[i] += v[i];\n                    if (!x[i] || x[i] == 2 * len)\
    \ {\n                        expect.emplace_back(t, x[i] != 0, i);\n         \
    \               v[i] = 0;\n                    }\n                }\n        \
    \    for (int i = 0; i < n; ++i)\n                if (v[i])\n                \
    \    for (int j = i + 1; j < n; ++j)\n                        if (v[j] && x[i]\
    \ == x[j])\n                            swap(v[i], v[j]);\n        }\n       \
    \ for (auto e : out)\n            actual.emplace_back(2 * int(e.time), int(e.right),\
    \ e.ant);\n        sort(expect.begin(), expect.end());\n        ck(actual == expect);\n\
    \    }\n}\nvoid fleets(mt19937 &r) {\n    for (int rep = 0; rep < 3500; ++rep)\
    \ {\n        int n = r() % 20;\n        V p(n);\n        W v(n);\n        for\
    \ (int i = 0; i < n; ++i) {\n            p[i] = (i ? p[i - 1] : -200) + 1 + int(r()\
    \ % 10);\n            v[i] = r() % 15;\n        }\n        auto s = car_fleet_merge_times(p,\
    \ v);\n        for (int i = 0; i < n; ++i) {\n            optional<pair<U, U>>\
    \ ans;\n            for (int j = i + 1; j < n; ++j)\n                if (v[j]\
    \ < v[i]) {\n                    U x = p[j] - p[i], y = v[i] - v[j];\n       \
    \             if (!ans || x * ans->second < y * ans->first)\n                \
    \        ans = pair{x, y};\n                }\n            ck(bool(ans) == bool(s[i]));\n\
    \            if (ans)\n                ck(s[i]->numerator * ans->second == s[i]->denominator\
    \ * ans->first);\n        }\n    }\n}\nstring fall(string s) {\n    string front\
    \ = s;\n    for (size_t k = 0; k < s.size(); ++k) {\n        string ns = s, f(s.size(),\
    \ '.');\n        for (size_t i = 0; i < s.size(); ++i)\n            if (s[i] ==\
    \ '.') {\n                bool right = i > 0 && front[i - 1] == 'R',\n       \
    \              left = i + 1 < s.size() && front[i + 1] == 'L';\n             \
    \   if (right != left)\n                    ns[i] = f[i] = right ? 'R' : 'L';\n\
    \            }\n        if (ns == s)\n            break;\n        s = ns;\n  \
    \      front = f;\n    }\n    return s;\n}\nvoid domino(mt19937 &r) {\n    string\
    \ chars = \".LR\";\n    for (int n = 0; n <= 7; ++n) {\n        int m = 1;\n \
    \       for (int i = 0; i < n; ++i)\n            m *= 3;\n        vector<string>\
    \ all;\n        for (int z = 0; z < m; ++z) {\n            int v = z;\n      \
    \      string s(n, '.');\n            for (char &c : s) {\n                c =\
    \ chars[v % 3];\n                v /= 3;\n            }\n            all.push_back(s);\n\
    \        }\n        for (int rep = 0; rep < (n <= 4 ? m : 30); ++rep) {\n    \
    \        string fixed = n <= 4 ? all[rep] : all[r() % m];\n            map<string,\
    \ int> best;\n            for (auto &s : all) {\n                int extra = 0;\n\
    \                bool ok = true;\n                for (int j = 0; j < n; ++j)\
    \ {\n                    if (fixed[j] != '.' && s[j] != fixed[j])\n          \
    \              ok = false;\n                    extra += s[j] != '.' && fixed[j]\
    \ == '.';\n                }\n                if (ok) {\n                    auto\
    \ [it, added] = best.emplace(fall(s), extra);\n                    if (!added)\n\
    \                        it->second = min(it->second, extra);\n              \
    \  }\n            }\n            for (auto &goal : all) {\n                auto\
    \ sol = domino_push_completion(fixed, goal);\n                ck(bool(sol) ==\
    \ best.count(goal));\n                if (sol) {\n                    ck(sol->extra\
    \ == best[goal] && fall(sol->initial) == goal);\n                    for (int\
    \ j = 0; j < n; ++j)\n                        ck(fixed[j] == '.' || sol->initial[j]\
    \ == fixed[j]);\n                }\n            }\n        }\n    }\n}\nint main()\
    \ {\n    mt19937 rng(20261225);\n    parking(rng);\n    fuels(rng);\n    balance(rng);\n\
    \    frogs();\n    pegs();\n    couriers(rng);\n    barns(rng);\n    ants(rng);\n\
    \    fleets(rng);\n    domino(rng);\n    ck(circular_fuel_starts(W{UINT32_MAX,\
    \ UINT32_MAX}, W{UINT32_MAX, UINT32_MAX}, UINT32_MAX)[0] == 0);\n    ck(two_courier_requests(INT32_MIN,\
    \ INT32_MAX, V{INT32_MAX, INT32_MIN}) == 0);\n    int n = 200000;\n    V ids(n),\
    \ home(n);\n    iota(ids.begin(), ids.end(), 0);\n    ck(parking_arrival_order(home,\
    \ ids)->size() == size_t(n));\n    cout << \"transport line: \" << checks << \"\
    \ checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/ParkingArrivalOrder.hpp\"\n#include \"../../daily/algorithm/CircularFuelStarts.hpp\"\
    \n#include \"../../daily/algorithm/LineMachineBalance.hpp\"\n#include \"../../daily/algorithm/MomentumFrogRoute.hpp\"\
    \n#include \"../../daily/algorithm/LinePegCapture.hpp\"\n#include \"../../daily/algorithm/TwoCourierRequests.hpp\"\
    \n#include \"../../daily/algorithm/CircularBarnEnergy.hpp\"\n#include \"../../daily/algorithm/FallingAntExitOrder.hpp\"\
    \n#include \"../../daily/algorithm/CarFleetMergeTimes.hpp\"\n#include \"../../daily/algorithm/DominoPushCompletion.hpp\"\
    \n#include <map>\n#include <queue>\n#include <set>\n#include <random>\n#include\
    \ <iostream>\n#include <cstdlib>\nusing namespace std;\nusing namespace eez::daily;\n\
    using V = vector<int>;\nusing W = vector<uint32_t>;\nusing U = uint64_t;\nint\
    \ checks = 0;\nvoid ck(bool x) {\n    ++checks;\n    if (!x) {\n        cerr <<\
    \ \"check \" << checks << \" failed\\n\";\n        abort();\n    }\n}\nV bits(int\
    \ n, int s) {\n    V a(n);\n    for (int i = 0; i < n; ++i)\n        a[i] = s\
    \ >> i & 1;\n    return a;\n}\nvoid parking(mt19937 &r) {\n    for (int rep =\
    \ 0; rep < 500; ++rep) {\n        int n = r() % 8, m = n ? int(r() % (n + 1))\
    \ : 0;\n        V a(m), seq(m);\n        for (auto &x : a)\n            x = int(r()\
    \ % n);\n        iota(seq.begin(), seq.end(), 0);\n        set<V> obtainable;\n\
    \        auto run = [&](const V &order) {\n            V parked(n, -1);\n    \
    \        for (int id : order) {\n                int j = a[id];\n            \
    \    while (parked[j] >= 0)\n                    j = (j + 1) % n;\n          \
    \      parked[j] = id;\n            }\n            return parked;\n        };\n\
    \        do {\n            obtainable.insert(run(seq));\n        } while (next_permutation(seq.begin(),\
    \ seq.end()));\n        V target(n, -1);\n        for (int i = 0; i < m; ++i)\n\
    \            target[i] = i;\n        sort(target.begin(), target.end());\n   \
    \     do {\n            auto w = parking_arrival_order(a, target);\n         \
    \   ck(bool(w) == obtainable.count(target));\n            if (w)\n           \
    \     ck(run(*w) == target);\n        } while (next_permutation(target.begin(),\
    \ target.end()));\n    }\n}\nvoid fuels(mt19937 &r) {\n    for (int rep = 0; rep\
    \ < 15000; ++rep) {\n        int n = r() % 11;\n        unsigned cap = r() % 12;\n\
    \        W a(n), b(n);\n        for (int i = 0; i < n; ++i) {\n            a[i]\
    \ = r() % 15;\n            b[i] = r() % 15;\n        }\n        auto out = circular_fuel_starts(a,\
    \ b, cap);\n        for (int i = 0; i < n; ++i) {\n            optional<unsigned>\
    \ best;\n            for (unsigned f = 0; f <= cap; ++f) {\n                unsigned\
    \ v = f;\n                bool ok = true;\n                for (int k = 0; k <\
    \ n; ++k) {\n                    int j = (i + k) % n;\n                    v =\
    \ min(cap, v + a[j]);\n                    if (v < b[j]) {\n                 \
    \       ok = false;\n                        break;\n                    }\n \
    \                   v -= b[j];\n                }\n                if (ok) {\n\
    \                    best = f;\n                    break;\n                }\n\
    \            }\n            ck(best == out[i]);\n        }\n    }\n}\nvoid balance(mt19937\
    \ &r) {\n    for (int rep = 0; rep < 220; ++rep) {\n        int n = 1 + r() %\
    \ 5, mean = r() % 3;\n        V a(n);\n        for (int i = 0; i < n * mean; ++i)\n\
    \            ++a[r() % n];\n        queue<V> q;\n        map<V, int> d;\n    \
    \    d[a] = 0;\n        q.push(a);\n        V target(n, mean);\n        while\
    \ (!q.empty() && !d.count(target)) {\n            auto s = q.front();\n      \
    \      q.pop();\n            V t = s;\n            int next = d[s] + 1;\n    \
    \        auto gen = [&](auto &&self, int i) -> void {\n                if (i ==\
    \ n) {\n                    if (d.emplace(t, next).second)\n                 \
    \       q.push(t);\n                    return;\n                }\n         \
    \       self(self, i + 1);\n                if (!s[i])\n                    return;\n\
    \                for (int j : {i - 1, i + 1})\n                    if (0 <= j\
    \ && j < n) {\n                        --t[i];\n                        ++t[j];\n\
    \                        self(self, i + 1);\n                        --t[j];\n\
    \                        ++t[i];\n                    }\n            };\n    \
    \        gen(gen, 0);\n        }\n        ck(line_machine_balance(W(a.begin(),\
    \ a.end())) == d.at(target));\n    }\n    ck(!line_machine_balance(W{1, 0}));\n\
    }\nvoid frogs() {\n    for (int m = 0; m < (1 << 12); ++m) {\n        V a{0};\n\
    \        for (int i = 0; i < 12; ++i)\n            if (m >> i & 1)\n         \
    \       a.push_back(i + 1);\n        int n = int(a.size()), best = 999;\n    \
    \    auto walk = [&](auto &&self, int i, int prev, int moves) -> void {\n    \
    \        if (i == n - 1) {\n                best = min(best, moves);\n       \
    \         return;\n            }\n            for (int j = i + 1; j < n; ++j)\
    \ {\n                int d = a[j] - a[i];\n                if (abs(d - prev) <=\
    \ 1)\n                    self(self, j, d, moves + 1);\n            }\n      \
    \  };\n        walk(walk, 0, 0, 0);\n        auto w = momentum_frog_route(a);\n\
    \        ck(bool(w) == (best != 999));\n        if (w) {\n            ck(int(w->size())\
    \ == best + 1 && w->front() == 0 && w->back() == n - 1);\n            int last\
    \ = 0;\n            for (size_t j = 1; j < w->size(); ++j) {\n               \
    \ int d = a[(*w)[j]] - a[(*w)[j - 1]];\n                ck(d > 0 && abs(d - last)\
    \ <= 1);\n                last = d;\n            }\n        }\n    }\n}\nvoid\
    \ pegs() {\n    for (int n = 0; n <= 8; ++n)\n        for (int s = 0; s < (1 <<\
    \ n); ++s) {\n            queue<int> q;\n            set<int> seen{s};\n     \
    \       q.push(s);\n            while (!q.empty()) {\n                int u =\
    \ q.front();\n                q.pop();\n                for (int i = 0; i < n;\
    \ ++i)\n                    if (u >> i & 1)\n                        for (int\
    \ d : {-1, 1}) {\n                            int j = i + d, k = j + d;\n    \
    \                        if (k < 0 || k >= n || !(u >> j & 1) || (u >> k & 1))\n\
    \                                continue;\n                            int v\
    \ = u ^ (1 << i) ^ (1 << j) ^ (1 << k);\n                            if (seen.insert(v).second)\n\
    \                                q.push(v);\n                        }\n     \
    \       }\n            for (int t = 0; t < (1 << n); ++t) {\n                auto\
    \ a = line_peg_capture(bits(n, s), bits(n, t));\n                ck(bool(a) ==\
    \ seen.count(t));\n                if (a) {\n                    int u = s;\n\
    \                    for (auto [i, k] : *a) {\n                        int j =\
    \ (i + k) / 2;\n                        ck(abs(i - k) == 2 && (u >> i & 1) &&\
    \ (u >> j & 1) && !(u >> k & 1));\n                        u ^= (1 << i) | (1\
    \ << j) | (1 << k);\n                    }\n                    ck(u == t);\n\
    \                }\n            }\n        }\n}\nvoid couriers(mt19937 &r) {\n\
    \    for (int rep = 0; rep < 2200; ++rep) {\n        int n = r() % 10, a = int(r()\
    \ % 21) - 10, b = int(r() % 21) - 10;\n        V q(n);\n        for (auto &x :\
    \ q)\n            x = int(r() % 21) - 10;\n        long long best = 100000;\n\
    \        for (int m = 0; m < (1 << n); ++m) {\n            long long val = 0;\n\
    \            int p[2] = {a, b};\n            for (int i = 0; i < n; ++i) {\n \
    \               int k = m >> i & 1;\n                val += abs(p[k] - q[i]);\n\
    \                p[k] = q[i];\n            }\n            best = min(best, val);\n\
    \        }\n        ck(two_courier_requests(a, b, q) == best);\n    }\n}\nvoid\
    \ barns(mt19937 &r) {\n    for (int rep = 0; rep < 7500; ++rep) {\n        int\
    \ n = 1 + r() % 9, m = r() % 8;\n        W p(n), q(n);\n        V src(m), dst(m);\n\
    \        for (int i = 0; i < m; ++i) {\n            src[i] = int(r() % n);\n \
    \           dst[i] = int(r() % n);\n            ++p[src[i]];\n            ++q[dst[i]];\n\
    \        }\n        sort(dst.begin(), dst.end());\n        int best = 100000;\n\
    \        do {\n            int cost = 0;\n            for (int i = 0; i < m; ++i)\
    \ {\n                int d = (dst[i] - src[i] + n) % n;\n                cost\
    \ += d * d;\n            }\n            best = min(best, cost);\n        } while\
    \ (next_permutation(dst.begin(), dst.end()));\n        auto s = circular_barn_energy(p,\
    \ q);\n        ck(s && s->energy == U(best));\n        W used(n), got(n);\n  \
    \      U cost = 0;\n        for (auto [from, to, count] : s->assignments) {\n\
    \            used[from] += count;\n            got[to] += count;\n           \
    \ int d = (to - from + n) % n;\n            cost += U(d * d) * count;\n      \
    \  }\n        ck(used == p && got == q && cost == U(best));\n    }\n}\nvoid ants(mt19937\
    \ &r) {\n    for (int rep = 0; rep < 2500; ++rep) {\n        int len = 2 + r()\
    \ % 13, n = r() % len;\n        V sites(len - 1);\n        iota(sites.begin(),\
    \ sites.end(), 1);\n        shuffle(sites.begin(), sites.end(), r);\n        sites.resize(n);\n\
    \        W pos(sites.begin(), sites.end());\n        V right(n), v(n), x(n);\n\
    \        for (int i = 0; i < n; ++i) {\n            right[i] = r() % 2;\n    \
    \        v[i] = right[i] ? 1 : -1;\n            x[i] = 2 * sites[i];\n       \
    \ }\n        auto out = falling_ant_exit_order(len, pos, right);\n        vector<tuple<int,\
    \ int, int>> actual, expect;\n        for (int t = 1; t <= 2 * len; ++t) {\n \
    \           for (int i = 0; i < n; ++i)\n                if (v[i]) {\n       \
    \             x[i] += v[i];\n                    if (!x[i] || x[i] == 2 * len)\
    \ {\n                        expect.emplace_back(t, x[i] != 0, i);\n         \
    \               v[i] = 0;\n                    }\n                }\n        \
    \    for (int i = 0; i < n; ++i)\n                if (v[i])\n                \
    \    for (int j = i + 1; j < n; ++j)\n                        if (v[j] && x[i]\
    \ == x[j])\n                            swap(v[i], v[j]);\n        }\n       \
    \ for (auto e : out)\n            actual.emplace_back(2 * int(e.time), int(e.right),\
    \ e.ant);\n        sort(expect.begin(), expect.end());\n        ck(actual == expect);\n\
    \    }\n}\nvoid fleets(mt19937 &r) {\n    for (int rep = 0; rep < 3500; ++rep)\
    \ {\n        int n = r() % 20;\n        V p(n);\n        W v(n);\n        for\
    \ (int i = 0; i < n; ++i) {\n            p[i] = (i ? p[i - 1] : -200) + 1 + int(r()\
    \ % 10);\n            v[i] = r() % 15;\n        }\n        auto s = car_fleet_merge_times(p,\
    \ v);\n        for (int i = 0; i < n; ++i) {\n            optional<pair<U, U>>\
    \ ans;\n            for (int j = i + 1; j < n; ++j)\n                if (v[j]\
    \ < v[i]) {\n                    U x = p[j] - p[i], y = v[i] - v[j];\n       \
    \             if (!ans || x * ans->second < y * ans->first)\n                \
    \        ans = pair{x, y};\n                }\n            ck(bool(ans) == bool(s[i]));\n\
    \            if (ans)\n                ck(s[i]->numerator * ans->second == s[i]->denominator\
    \ * ans->first);\n        }\n    }\n}\nstring fall(string s) {\n    string front\
    \ = s;\n    for (size_t k = 0; k < s.size(); ++k) {\n        string ns = s, f(s.size(),\
    \ '.');\n        for (size_t i = 0; i < s.size(); ++i)\n            if (s[i] ==\
    \ '.') {\n                bool right = i > 0 && front[i - 1] == 'R',\n       \
    \              left = i + 1 < s.size() && front[i + 1] == 'L';\n             \
    \   if (right != left)\n                    ns[i] = f[i] = right ? 'R' : 'L';\n\
    \            }\n        if (ns == s)\n            break;\n        s = ns;\n  \
    \      front = f;\n    }\n    return s;\n}\nvoid domino(mt19937 &r) {\n    string\
    \ chars = \".LR\";\n    for (int n = 0; n <= 7; ++n) {\n        int m = 1;\n \
    \       for (int i = 0; i < n; ++i)\n            m *= 3;\n        vector<string>\
    \ all;\n        for (int z = 0; z < m; ++z) {\n            int v = z;\n      \
    \      string s(n, '.');\n            for (char &c : s) {\n                c =\
    \ chars[v % 3];\n                v /= 3;\n            }\n            all.push_back(s);\n\
    \        }\n        for (int rep = 0; rep < (n <= 4 ? m : 30); ++rep) {\n    \
    \        string fixed = n <= 4 ? all[rep] : all[r() % m];\n            map<string,\
    \ int> best;\n            for (auto &s : all) {\n                int extra = 0;\n\
    \                bool ok = true;\n                for (int j = 0; j < n; ++j)\
    \ {\n                    if (fixed[j] != '.' && s[j] != fixed[j])\n          \
    \              ok = false;\n                    extra += s[j] != '.' && fixed[j]\
    \ == '.';\n                }\n                if (ok) {\n                    auto\
    \ [it, added] = best.emplace(fall(s), extra);\n                    if (!added)\n\
    \                        it->second = min(it->second, extra);\n              \
    \  }\n            }\n            for (auto &goal : all) {\n                auto\
    \ sol = domino_push_completion(fixed, goal);\n                ck(bool(sol) ==\
    \ best.count(goal));\n                if (sol) {\n                    ck(sol->extra\
    \ == best[goal] && fall(sol->initial) == goal);\n                    for (int\
    \ j = 0; j < n; ++j)\n                        ck(fixed[j] == '.' || sol->initial[j]\
    \ == fixed[j]);\n                }\n            }\n        }\n    }\n}\nint main()\
    \ {\n    mt19937 rng(20261225);\n    parking(rng);\n    fuels(rng);\n    balance(rng);\n\
    \    frogs();\n    pegs();\n    couriers(rng);\n    barns(rng);\n    ants(rng);\n\
    \    fleets(rng);\n    domino(rng);\n    ck(circular_fuel_starts(W{UINT32_MAX,\
    \ UINT32_MAX}, W{UINT32_MAX, UINT32_MAX}, UINT32_MAX)[0] == 0);\n    ck(two_courier_requests(INT32_MIN,\
    \ INT32_MAX, V{INT32_MAX, INT32_MIN}) == 0);\n    int n = 200000;\n    V ids(n),\
    \ home(n);\n    iota(ids.begin(), ids.end(), 0);\n    ck(parking_arrival_order(home,\
    \ ids)->size() == size_t(n));\n    cout << \"transport line: \" << checks << \"\
    \ checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/ParkingArrivalOrder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/CircularFuelStarts.hpp
  - daily/algorithm/LineMachineBalance.hpp
  - daily/algorithm/MomentumFrogRoute.hpp
  - daily/algorithm/LinePegCapture.hpp
  - daily/algorithm/TwoCourierRequests.hpp
  - daily/algorithm/CircularBarnEnergy.hpp
  - daily/algorithm/FallingAntExitOrder.hpp
  - daily/algorithm/CarFleetMergeTimes.hpp
  - daily/algorithm/DominoPushCompletion.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch03.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch03.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch03.cpp
- /library/tests/sequence_transport/batch03.cpp.html
title: tests/sequence_transport/batch03.cpp
---

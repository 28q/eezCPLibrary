---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/BrickLadderClimb.hpp
    title: "\u4E0A\u6607\u5DEE\u5206\u548C\u306E\u4E88\u7B97\u3068\u514D\u9664\u500B\
      \u6570\u4E0A\u9650\u4ED8\u304D\u6700\u9060\u5230\u9054\u4F4D\u7F6E"
  - icon: ':warning:'
    path: daily/algorithm/BusyRobotCommands.hpp
    title: "\u505C\u6B62\u6642\u306E\u307F\u65B0\u76EE\u7684\u5730\u3092\u53D7\u7406\
      \u3059\u308B\u6642\u523B\u4ED8\u304D\u547D\u4EE4\u5217\u306E\u901A\u904E\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: daily/algorithm/GuardStackMargin.hpp
    title: "\u9AD8\u3055\u4E0B\u9650\u30FB\u7D2F\u7A4D\u91CD\u307F\u5236\u7D04\u4ED8\
      \u304D\u30B9\u30BF\u30C3\u30AF\u9806\u5E8F\u306E\u4F59\u88D5\u6700\u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/LineCascadeRadius.hpp
    title: "\u534A\u5F84\u304C1\u305A\u3064\u6E1B\u5C11\u3059\u308B\u4E00\u6B21\u5143\
      \u8FD1\u508D\u4F1D\u64AD\u3067\u5168\u70B9\u3092\u8986\u3046\u6700\u5C0F\u521D\
      \u671F\u534A\u5F84"
  - icon: ':warning:'
    path: daily/algorithm/ReturningWorkerDispatch.hpp
    title: "\u96E2\u5E2D\u6642\u9593\u4ED8\u304D\u6700\u5C0F\u756A\u53F7\u306E\u7A7A\
      \u304D\u51E6\u7406\u5668\u3078\u306E\u9010\u6B21\u5272\u5F53"
  - icon: ':warning:'
    path: daily/algorithm/RoundRobinTickets.hpp
    title: "\u5DE1\u56DE\u30AD\u30E5\u30FC\u3067\u306E\u56FA\u5B9A\u5FC5\u8981\u56DE\
      \u6570\u306E\u5404\u8981\u7D20\u5B8C\u4E86\u6642\u523B"
  - icon: ':warning:'
    path: daily/algorithm/SunChargeWalk.hpp
    title: "\u4E8C\u7A2E\u985E\u306E\u6B8B\u91CF\u3068\u6761\u4EF6\u4ED8\u304D\u7247\
      \u5074\u56DE\u5FA9\u306B\u3088\u308B\u6700\u5927\u79FB\u52D5\u9577"
  - icon: ':warning:'
    path: daily/algorithm/TrainSpeedEnvelope.hpp
    title: "\u533A\u9593\u5225\u901F\u5EA6\u4E0A\u9650\u30FB\u52A0\u901F\u5EA6\u4E0A\
      \u9650\u306E\u901F\u5EA6\u95A2\u6570\u306E\u6700\u5927\u7A4D\u5206\u5024"
  - icon: ':warning:'
    path: daily/algorithm/TreeGateRace.hpp
    title: "\u6839\u8449\u30D1\u30B9\u3068\u56FA\u5B9A\u7956\u5148\u30D1\u30B9\u306E\
      \u5148\u7740\u6642\u523B\u306B\u5FDC\u3058\u305F\u9802\u70B9\u5831\u916C\u6700\
      \u5927\u5316"
  - icon: ':warning:'
    path: daily/algorithm/WindAssistedVoyage.hpp
    title: "\u5468\u671F\u5F37\u5236\u79FB\u52D5\u3068\u4EFB\u610F\u5358\u4F4D\u79FB\
      \u52D5\u3067\u6307\u5B9A\u5EA7\u6A19\u3078\u81F3\u308B\u6700\u5C11\u6642\u523B"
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
  bundledCode: "#line 2 \"daily/algorithm/WindAssistedVoyage.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WindAssistedVoyage.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WindAssistedVoyage.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/WindAssistedVoyage.hpp\"\
    \n#include <string>\n#include <optional>\n#include <utility>\nnamespace eez::daily\
    \ {\n// Each day the cyclic wind moves the ship one unit and the captain may add\
    \ one cardinal step or stay.\ninline std::optional<std::int64_t> wind_assisted_voyage(int\
    \ sx, int sy, int tx, int ty,\n                                              \
    \          const std::string &wind) {\n    using namespace transport_detail;\n\
    \    using I = std::int64_t;\n    check(!wind.empty());\n    if (wind.size() >\
    \ 1000000)\n        throw std::length_error(\"wind period\");\n    int n = int(wind.size());\n\
    \    std::vector<std::pair<I, I>> p{{0, 0}};\n    for (char c : wind) {\n    \
    \    auto [x, y] = p.back();\n        if (c == 'U')\n            ++y;\n      \
    \  else if (c == 'D')\n            --y;\n        else if (c == 'L')\n        \
    \    --x;\n        else if (c == 'R')\n            ++x;\n        else\n      \
    \      check(false);\n        p.emplace_back(x, y);\n    }\n    I dx = I(tx) -\
    \ sx, dy = I(ty) - sy;\n    auto abs = [](I x) { return x < 0 ? -x : x; };\n \
    \   auto can = [&](I t) {\n        auto [x, y] = p[t % n];\n        return abs(dx\
    \ - x - t / n * p[n].first) + abs(dy - y - t / n * p[n].second) <= t;\n    };\n\
    \    I hi = (abs(dx) + abs(dy) + 1) * n, lo = -1;\n    if (!can(hi))\n       \
    \ return std::nullopt;\n    while (hi - lo > 1) {\n        I md = lo + (hi - lo)\
    \ / 2;\n        if (can(md))\n            hi = md;\n        else\n           \
    \ lo = md;\n    }\n    return hi;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/BusyRobotCommands.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BusyRobotCommands.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BusyRobotCommands.hpp.html\n\
    #line 5 \"daily/algorithm/BusyRobotCommands.hpp\"\nnamespace eez::daily {\n//\
    \ At each request, accept its destination only if stopped. All requests score\
    \ if crossed before the\n// next.\ninline std::vector<bool> busy_robot_commands(std::span<const\
    \ std::uint64_t> time,\n                                             std::span<const\
    \ int> target, int origin = 0) {\n    using namespace transport_detail;\n    using\
    \ I = std::int64_t;\n    check(time.size() == target.size());\n    for (std::size_t\
    \ i = 1; i < time.size(); ++i)\n        check(time[i - 1] < time[i]);\n    int\
    \ from = origin, to = origin;\n    U since = 0;\n    auto pos = [&](U now) {\n\
    \        I d = I(to) - from;\n        U dt = std::min(now - since, U(d < 0 ? -d\
    \ : d));\n        return I(from) + (d < 0 ? -I(dt) : I(dt));\n    };\n    std::vector<bool>\
    \ out;\n    for (std::size_t i = 0; i < time.size(); ++i) {\n        I prev =\
    \ pos(time[i]);\n        if (prev == to) {\n            from = to;\n         \
    \   to = target[i];\n            since = time[i];\n        }\n        I end =\
    \ i + 1 < time.size() ? pos(time[i + 1]) : to;\n        out.push_back(std::min(prev,\
    \ end) <= target[i] && target[i] <= std::max(prev, end));\n    }\n    return out;\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TrainSpeedEnvelope.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrainSpeedEnvelope.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TrainSpeedEnvelope.hpp.html\n\
    #line 5 \"daily/algorithm/TrainSpeedEnvelope.hpp\"\nnamespace eez::daily {\n//\
    \ Unit acceleration magnitude, piecewise constant caps, start and finish at rest.\
    \ Returns 4*maximum\n// distance.\ninline std::uint64_t train_speed_envelope(std::span<const\
    \ std::uint32_t> duration,\n                                          std::span<const\
    \ std::uint32_t> cap) {\n    using namespace transport_detail;\n    check(duration.size()\
    \ == cap.size());\n    int n = size(cap.size());\n    std::vector<U> b(std::size_t(n)\
    \ + 1);\n    for (int i = 0; i < n; ++i) {\n        check(duration[i] > 0 && duration[i]\
    \ <= 1000000000u && cap[i] <= 1000000000u);\n        if (i)\n            b[i]\
    \ = std::min(cap[i - 1], cap[i]);\n    }\n    for (int i = 0; i < n; ++i)\n  \
    \      b[i + 1] = std::min(b[i + 1], b[i] + duration[i]);\n    for (int i = n;\
    \ i-- > 0;)\n        b[i] = std::min(b[i], b[i + 1] + duration[i]);\n    U ans\
    \ = 0;\n    for (int i = 0; i < n; ++i) {\n        U h = std::min(2 * U(cap[i]),\
    \ b[i] + b[i + 1] + duration[i]), up = h - 2 * b[i],\n          dn = h - 2 * b[i\
    \ + 1];\n        U eight = 4 * h * duration[i] - up * up - dn * dn;\n        ans\
    \ = add(ans, eight / 2);\n    }\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/BrickLadderClimb.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickLadderClimb.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BrickLadderClimb.hpp.html\n\
    #line 5 \"daily/algorithm/BrickLadderClimb.hpp\"\n#include <queue>\nnamespace\
    \ eez::daily {\nstruct BrickLadderPlan {\n    int furthest;\n    std::vector<int>\
    \ ladder_edges;\n};\ninline BrickLadderPlan brick_ladder_climb(std::span<const\
    \ int> height, std::uint64_t bricks,\n                                       \
    \   int ladders) {\n    using namespace transport_detail;\n    int n = size(height.size());\n\
    \    check(n > 0 && ladders >= 0);\n    using E = std::pair<U, int>;\n    std::priority_queue<E,\
    \ std::vector<E>, std::greater<E>> q;\n    int stop = n - 1;\n    for (int i =\
    \ 0; i + 1 < n; ++i) {\n        auto delta = std::int64_t(height[i + 1]) - height[i];\n\
    \        if (delta <= 0)\n            continue;\n        E e{U(delta), i};\n \
    \       if (q.size() < std::size_t(ladders))\n            q.push(e);\n       \
    \ else if (!q.empty() && q.top().first < e.first) {\n            if (q.top().first\
    \ > bricks) {\n                stop = i;\n                break;\n           \
    \ }\n            bricks -= q.top().first;\n            q.pop();\n            q.push(e);\n\
    \        } else {\n            if (e.first > bricks) {\n                stop =\
    \ i;\n                break;\n            }\n            bricks -= e.first;\n\
    \        }\n    }\n    BrickLadderPlan ans{stop, {}};\n    while (!q.empty())\
    \ {\n        ans.ladder_edges.push_back(q.top().second);\n        q.pop();\n \
    \   }\n    std::sort(ans.ladder_edges.begin(), ans.ladder_edges.end());\n    return\
    \ ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/ReturningWorkerDispatch.hpp\"\
    \n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReturningWorkerDispatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReturningWorkerDispatch.hpp.html\n\
    #line 5 \"daily/algorithm/ReturningWorkerDispatch.hpp\"\n#include <functional>\n\
    #include <numeric>\n#line 9 \"daily/algorithm/ReturningWorkerDispatch.hpp\"\n\
    namespace eez::daily {\nstruct ReturningWorkerRequest {\n    std::uint64_t time,\
    \ amount, away_duration;\n};\nstruct ReturningWorkerPlan {\n    std::vector<std::uint64_t>\
    \ received;\n    std::vector<int> recipient;\n};\n// Deliver each arriving load\
    \ to the lowest-numbered available worker, who then becomes unavailable.\ninline\
    \ ReturningWorkerPlan returning_worker_dispatch(int workers,\n               \
    \                                      std::span<const ReturningWorkerRequest>\
    \ requests) {\n    using namespace transport_detail;\n    check(workers >= 0);\n\
    \    for (std::size_t i = 1; i < requests.size(); ++i)\n        check(requests[i\
    \ - 1].time <= requests[i].time);\n    std::vector<int> ready(workers);\n    std::iota(ready.begin(),\
    \ ready.end(), 0);\n    std::priority_queue<int, std::vector<int>, std::greater<int>>\
    \ available(std::greater<int>{},\n                                           \
    \                                 std::move(ready));\n    using Event = std::pair<U,\
    \ int>;\n    std::priority_queue<Event, std::vector<Event>, std::greater<Event>>\
    \ returning;\n    ReturningWorkerPlan out{std::vector<U>(workers), {}};\n    out.recipient.reserve(requests.size());\n\
    \    for (auto [t, amount, d] : requests) {\n        while (!returning.empty()\
    \ && returning.top().first <= t) {\n            available.push(returning.top().second);\n\
    \            returning.pop();\n        }\n        if (available.empty()) {\n \
    \           out.recipient.push_back(-1);\n            continue;\n        }\n \
    \       int v = available.top();\n        available.pop();\n        out.received[v]\
    \ = add(out.received[v], amount);\n        out.recipient.push_back(v);\n     \
    \   // A return beyond all representable request times cannot affect any future\
    \ assignment.\n        if (d <= ~U(0) - t)\n            returning.emplace(t +\
    \ d, v);\n    }\n    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/LineCascadeRadius.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineCascadeRadius.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LineCascadeRadius.hpp.html\n\
    #line 5 \"daily/algorithm/LineCascadeRadius.hpp\"\nnamespace eez::daily {\n//\
    \ Initial pulse from any real x, radius R. Each newly reached marker relays once\
    \ with radius R-1, etc.\ninline std::int64_t line_cascade_radius_twice(std::vector<int>\
    \ markers) {\n    using namespace transport_detail;\n    using I = std::int64_t;\n\
    \    int n = size(markers.size());\n    std::sort(markers.begin(), markers.end());\n\
    \    check(std::adjacent_find(markers.begin(), markers.end()) == markers.end());\n\
    \    if (n <= 1)\n        return 0;\n    std::vector<I> x(markers.begin(), markers.end());\n\
    \    auto pre = [](const std::vector<I> &p) {\n        int z = int(p.size());\n\
    \        std::vector<I> w(z, -1);\n        for (int i = 1; i < z; ++i) {\n   \
    \         int l = 0, r = i;\n            while (l < r) {\n                int\
    \ j = l + (r - l) / 2;\n                if (p[i] - p[j] <= w[j] + 1)\n       \
    \             r = j;\n                else\n                    l = j + 1;\n \
    \           }\n            I ans = p[i] - p[0];\n            for (int j = std::max(0,\
    \ l - 1); j <= std::min(i - 1, l); ++j)\n                ans = std::min(ans, std::max(p[i]\
    \ - p[j], w[j] + 1));\n            w[i] = ans;\n        }\n        return w;\n\
    \    };\n    auto left = pre(x);\n    auto rev = x;\n    std::reverse(rev.begin(),\
    \ rev.end());\n    for (I &v : rev)\n        v = -v;\n    auto right = pre(rev);\n\
    \    std::reverse(right.begin(), right.end());\n    auto works = [&](I p) {\n\
    \        int l = 0, r = n - 1;\n        while (l + 1 < n && 2 * (left[l + 1] +\
    \ 1) <= p)\n            ++l;\n        while (r > 0 && 2 * (right[r - 1] + 1) <=\
    \ p)\n            --r;\n        return x[r] - x[l] <= p;\n    };\n    I lo = -1,\
    \ hi = x.back() - x.front();\n    while (hi - lo > 1) {\n        I m = lo + (hi\
    \ - lo) / 2;\n        if (works(m))\n            hi = m;\n        else\n     \
    \       lo = m;\n    }\n    return hi;\n}\n} // namespace eez::daily\n#line 2\
    \ \"daily/algorithm/GuardStackMargin.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuardStackMargin.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuardStackMargin.hpp.html\n\
    #line 5 \"daily/algorithm/GuardStackMargin.hpp\"\n#include <bit>\n#line 7 \"daily/algorithm/GuardStackMargin.hpp\"\
    \nnamespace eez::daily {\nstruct GuardCrate {\n    std::uint32_t height, weight,\
    \ strength;\n};\nstruct GuardStack {\n    std::uint64_t margin;\n    std::vector<int>\
    \ bottom_to_top;\n};\ninline std::optional<GuardStack> guard_stack_margin(std::span<const\
    \ GuardCrate> boxes,\n                                                    std::uint64_t\
    \ required) {\n    using namespace transport_detail;\n    int n = size(boxes.size());\n\
    \    check(required > 0);\n    if (n > 20)\n        throw std::length_error(\"\
    guard stack maximum 20\");\n    int s = 1 << n;\n    std::vector<std::int64_t>\
    \ d(s, -1);\n    d[0] = std::numeric_limits<std::int64_t>::max();\n    std::vector<U>\
    \ height(s);\n    std::vector<int> add(s, -1);\n    int best = -1;\n    for (int\
    \ m = 1; m < s; ++m) {\n        int bit = std::countr_zero(unsigned(m));\n   \
    \     height[m] = height[m ^ (1 << bit)] + boxes[bit].height;\n        for (int\
    \ j = 0; j < n; ++j)\n            if (m >> j & 1) {\n                auto slack\
    \ = d[m ^ (1 << j)];\n                if (slack < boxes[j].weight)\n         \
    \           continue;\n                auto val = std::min<std::int64_t>(slack\
    \ - boxes[j].weight, boxes[j].strength);\n                if (val > d[m]) {\n\
    \                    d[m] = val;\n                    add[m] = j;\n          \
    \      }\n            }\n        if (height[m] >= required && d[m] >= 0 && (best\
    \ < 0 || d[best] < d[m]))\n            best = m;\n    }\n    if (best < 0)\n \
    \       return std::nullopt;\n    GuardStack out{U(d[best]), {}};\n    for (int\
    \ m = best; m;) {\n        int j = add[m];\n        out.bottom_to_top.push_back(j);\n\
    \        m ^= 1 << j;\n    }\n    std::reverse(out.bottom_to_top.begin(), out.bottom_to_top.end());\n\
    \    return out;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/SunChargeWalk.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SunChargeWalk.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SunChargeWalk.hpp.html\n\
    #line 5 \"daily/algorithm/SunChargeWalk.hpp\"\nnamespace eez::daily {\nstruct\
    \ SunChargePlan {\n    int reached;\n    std::vector<bool> use_battery;\n};\n\
    inline SunChargePlan sun_charge_walk(std::span<const int> sun, std::uint64_t battery,\n\
    \                                     std::uint64_t maxcharge) {\n    using namespace\
    \ transport_detail;\n    bits(sun);\n    size(sun.size());\n    U acc = maxcharge;\n\
    \    SunChargePlan ans{0, {}};\n    for (int bright : sun) {\n        bool b =\
    \ false;\n        if (bright && battery && acc < maxcharge) {\n            b =\
    \ true;\n            --battery;\n            ++acc;\n        } else if (acc)\n\
    \            --acc;\n        else if (battery) {\n            b = true;\n    \
    \        --battery;\n        } else\n            break;\n        ans.use_battery.push_back(b);\n\
    \        ++ans.reached;\n    }\n    return ans;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/algorithm/RoundRobinTickets.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundRobinTickets.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundRobinTickets.hpp.html\n\
    #line 5 \"daily/algorithm/RoundRobinTickets.hpp\"\nnamespace eez::daily {\n//\
    \ All clients queue at time zero. One ticket per tick then go to the back if more\
    \ are needed.\ninline std::vector<std::uint64_t> round_robin_tickets(std::span<const\
    \ std::uint32_t> need) {\n    using namespace transport_detail;\n    int n = size(need.size());\n\
    \    std::vector<int> ord;\n    for (int i = 0; i < n; ++i)\n        if (need[i])\n\
    \            ord.push_back(i);\n    std::sort(ord.begin(), ord.end(), [&](int\
    \ a, int b) { return need[a] < need[b]; });\n    std::vector<int> bit(std::size_t(n)\
    \ + 1);\n    auto add = [&](std::size_t i, int v) {\n        for (++i; i < bit.size();\
    \ i += i & -i)\n            bit[i] += v;\n    };\n    auto prefix = [&](std::size_t\
    \ i) {\n        int s = 0;\n        for (++i; i; i -= i & -i)\n            s +=\
    \ bit[i];\n        return s;\n    };\n    for (int i : ord)\n        add(i, 1);\n\
    \    std::vector<U> ans(n);\n    U small = 0;\n    for (std::size_t j = 0; j <\
    \ ord.size();) {\n        std::size_t k = j;\n        auto val = need[ord[j]];\n\
    \        while (k < ord.size() && need[ord[k]] == val)\n            ++k;\n   \
    \     U before = small + U(ord.size() - j) * (val - 1);\n        for (auto i =\
    \ j; i < k; ++i) {\n            int id = ord[i];\n            ans[id] = before\
    \ + prefix(id);\n        }\n        for (auto i = j; i < k; ++i)\n           \
    \ add(ord[i], -1);\n        small += U(k - j) * val;\n        j = k;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n#line 2 \"daily/algorithm/TreeGateRace.hpp\"\
    \n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeGateRace.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeGateRace.hpp.html\n\
    #line 5 \"daily/algorithm/TreeGateRace.hpp\"\nnamespace eez::daily {\nstruct TreeGateReward\
    \ {\n    std::int64_t reward_twice;\n    std::vector<int> path;\n};\ninline TreeGateReward\
    \ tree_gate_race(std::span<const int> parent, std::span<const int> reward,\n \
    \                                    int rival) {\n    using namespace transport_detail;\n\
    \    Tree t(parent);\n    check(reward.size() == parent.size() && rival >= 0 &&\
    \ rival < t.n);\n    std::vector<int> when(t.n, -1);\n    int tm = 0;\n    for\
    \ (int u = rival; u >= 0; u = parent[u])\n        when[u] = tm++;\n    std::vector<std::int64_t>\
    \ sum(t.n);\n    int best = -1;\n    for (int u : t.order) {\n        int d =\
    \ t.depth[u];\n        std::int64_t gain = when[u] < 0 || d < when[u] ? 2 * std::int64_t(reward[u])\n\
    \                            : d == when[u]             ? reward[u]\n        \
    \                                               : 0;\n        sum[u] = (u == t.root\
    \ ? 0 : sum[parent[u]]) + gain;\n        if (t.child[u].empty() && (best < 0 ||\
    \ sum[u] > sum[best]))\n            best = u;\n    }\n    TreeGateReward ans{sum[best],\
    \ {}};\n    for (int u = best; u >= 0; u = parent[u])\n        ans.path.push_back(u);\n\
    \    std::reverse(ans.path.begin(), ans.path.end());\n    return ans;\n}\n} //\
    \ namespace eez::daily\n#line 11 \"tests/sequence_transport/batch10.cpp\"\n#include\
    \ <iostream>\n#include <set>\n#include <map>\n#line 16 \"tests/sequence_transport/batch10.cpp\"\
    \n#include <cstdlib>\n#include <random>\n#line 20 \"tests/sequence_transport/batch10.cpp\"\
    \nusing namespace std;\nusing namespace eez::daily;\nusing V = vector<int>;\n\
    using G = vector<V>;\nusing E = pair<int, int>;\nusing I = int64_t;\nusing U =\
    \ uint64_t;\nlong long checks = 0;\nvoid ok(bool x) {\n    ++checks;\n    if (!x)\
    \ {\n        cerr << \"failure at \" << checks << \"\\n\";\n        abort();\n\
    \    }\n}\n\nvoid wind(mt19937 &r) {\n    for (int it = 0; it < 500; ++it) {\n\
    \        int n = 1 + r() % 5, x = int(r() % 9) - 4, y = int(r() % 9) - 4;\n  \
    \      string w;\n        for (int i = 0; i < n; i++)\n            w += \"UDLR\"\
    [r() % 4];\n        optional<I> v;\n        set<E> s{{0, 0}};\n        int maxT\
    \ = (abs(x) + abs(y) + 1) * n;\n        for (int t = 0; t <= maxT && !v; ++t)\
    \ {\n            if (s.contains({x, y})) {\n                v = t;\n         \
    \       break;\n            }\n            auto c = w[t % n];\n            int\
    \ dx = (c == 'R') - (c == 'L'), dy = (c == 'U') - (c == 'D');\n            set<E>\
    \ b;\n            for (auto [a, z] : s)\n                for (auto [p, q] : {E{0,\
    \ 0}, E{0, 1}, E{0, -1}, E{1, 0}, E{-1, 0}})\n                    b.emplace(a\
    \ + dx + p, z + dy + q);\n            s.swap(b);\n        }\n        ok(wind_assisted_voyage(0,\
    \ 0, x, y, w) == v);\n    }\n}\nvoid transport(mt19937 &r) {\n    for (int it\
    \ = 0; it < 3500; ++it) {\n        int n = 1 + r() % 7;\n        vector<U> tm;\n\
    \        V target;\n        U last = 0;\n        for (int i = 0; i < n; ++i) {\n\
    \            last += 1 + r() % 3;\n            tm.push_back(last);\n         \
    \   target.push_back(int(r() % 17) - 8);\n        }\n        int pos = 0, want\
    \ = 0, idx = -1;\n        vector<bool> answer(n);\n        for (U t = 0; t <=\
    \ last + 20; ++t) {\n            if (idx >= 0 && pos == target[idx])\n       \
    \         answer[idx] = true;\n            if (idx + 1 < n && tm[idx + 1] == t)\
    \ {\n                ++idx;\n                if (pos == want)\n              \
    \      want = target[idx];\n                if (pos == target[idx])\n        \
    \            answer[idx] = true;\n            }\n            pos += (want > pos)\
    \ - (want < pos);\n        }\n        ok(busy_robot_commands(tm, target) == answer);\n\
    \        vector<uint32_t> d(n), v(n);\n        int total = 0;\n        for (int\
    \ i = 0; i < n; i++) {\n            d[i] = 1 + r() % 4;\n            total +=\
    \ d[i];\n            v[i] = r() % 6;\n        }\n        V cap(2 * total + 1,\
    \ 20);\n        cap[0] = cap.back() = 0;\n        int off = 0;\n        for (int\
    \ i = 0; i < n; i++) {\n            for (int j = 0; j <= 2 * int(d[i]); ++j)\n\
    \                cap[off + j] = min(cap[off + j], 2 * int(v[i]));\n          \
    \  off += 2 * d[i];\n        }\n        V dp(25, -100000);\n        dp[0] = 0;\n\
    \        for (int j = 1; j <= 2 * total; ++j) {\n            V nd(25, -100000);\n\
    \            for (int a = 0; a <= cap[j - 1]; ++a)\n                for (int b\
    \ = max(0, a - 1); b <= min(cap[j], a + 1); ++b)\n                    nd[b] =\
    \ max(nd[b], dp[a] + a + b);\n            dp.swap(nd);\n        }\n        ok(2\
    \ * train_speed_envelope(d, v) == unsigned(dp[0]));\n        V h(n);\n       \
    \ for (int &x : h)\n            x = int(r() % 20) - 10;\n        int br = r()\
    \ % 15, ld = r() % 4, far = 0;\n        for (int m = 0; m < 1 << (n - 1); ++m)\n\
    \            if (popcount(unsigned(m)) <= ld) {\n                int cash = br,\
    \ i = 0;\n                for (; i + 1 < n; i++) {\n                    if (!(m\
    \ >> i & 1))\n                        cash -= max(0, h[i + 1] - h[i]);\n     \
    \               if (cash < 0)\n                        break;\n              \
    \  }\n                far = max(far, i);\n            }\n        auto plan = brick_ladder_climb(h,\
    \ br, ld);\n        ok(plan.furthest == far && int(plan.ladder_edges.size()) <=\
    \ ld);\n        int cost = 0;\n        for (int i = 0; i < far; ++i)\n       \
    \     if (!binary_search(plan.ladder_edges.begin(), plan.ladder_edges.end(), i))\n\
    \                cost += max(0, h[i + 1] - h[i]);\n        ok(cost <= br);\n \
    \       V sun(n);\n        for (int &a : sun)\n            a = r() % 2;\n    \
    \    int bat = r() % 5, capacity = r() % 5;\n        int fur = 0;\n        for\
    \ (int m = 0; m < 1 << n; ++m) {\n            int b = bat, a = capacity;\n   \
    \         int i = 0;\n            for (; i < n; ++i)\n                if (m >>\
    \ i & 1) {\n                    if (!b)\n                        break;\n    \
    \                --b;\n                    if (sun[i])\n                     \
    \   a = min(capacity, a + 1);\n                } else {\n                    if\
    \ (!a)\n                        break;\n                    --a;\n           \
    \     }\n            fur = max(fur, i);\n        }\n        auto u = sun_charge_walk(sun,\
    \ bat, capacity);\n        ok(u.reached == fur && int(u.use_battery.size()) ==\
    \ fur);\n        for (int i = 0, a = capacity; i < fur; i++) {\n            if\
    \ (u.use_battery[i]) {\n                ok(--bat >= 0);\n                if (sun[i])\n\
    \                    a = min(capacity, a + 1);\n            } else\n         \
    \       ok(--a >= 0);\n        }\n        vector<uint32_t> need(n);\n        queue<int>\
    \ q;\n        for (int i = 0; i < n; ++i) {\n            need[i] = r() % 8;\n\
    \            if (need[i])\n                q.push(i);\n        }\n        auto\
    \ cnt = need;\n        vector<U> done(n);\n        U t = 0;\n        while (!q.empty())\
    \ {\n            int v = q.front();\n            q.pop();\n            ++t;\n\
    \            if (--cnt[v])\n                q.push(v);\n            else\n   \
    \             done[v] = t;\n        }\n        ok(round_robin_tickets(need) ==\
    \ done);\n        V par(n, -1), value(n);\n        for (int i = 0; i < n; ++i)\
    \ {\n            if (i)\n                par[i] = r() % i;\n            value[i]\
    \ = int(r() % 15) - 7;\n        }\n        int bob = r() % n;\n        V back;\n\
    \        for (int u = bob; u >= 0; u = par[u])\n            back.push_back(u);\n\
    \        I best = numeric_limits<I>::min();\n        for (int k = 0; k < n; ++k)\n\
    \            if (find(par.begin(), par.end(), k) == par.end()) {\n           \
    \     V path;\n                for (int u = k; u >= 0; u = par[u])\n         \
    \           path.push_back(u);\n                reverse(path.begin(), path.end());\n\
    \                I score = 0;\n                for (int i = 0; i < int(path.size());\
    \ ++i) {\n                    auto it = find(back.begin(), back.end(), path[i]);\n\
    \                    if (it == back.end() || it - back.begin() > i)\n        \
    \                score += 2 * value[path[i]];\n                    else if (it\
    \ - back.begin() == i)\n                        score += value[path[i]];\n   \
    \             }\n                best = max(best, score);\n            }\n   \
    \     auto gate = tree_gate_race(par, value, bob);\n        ok(gate.reward_twice\
    \ == best && gate.path.front() == 0 &&\n           find(par.begin(), par.end(),\
    \ gate.path.back()) == par.end());\n    }\n}\nvoid dispatch(mt19937 &r) {\n  \
    \  for (int it = 0; it < 10000; ++it) {\n        int n = r() % 10, m = r() % 13;\n\
    \        U time = 0;\n        vector<ReturningWorkerRequest> jobs;\n        vector<U>\
    \ free(n), received(n);\n        V who;\n        for (int j = 0; j < m; ++j) {\n\
    \            time += r() % 4;\n            U amount = r() % 7, d = r() % 10;\n\
    \            jobs.push_back({time, amount, d});\n            int v = -1;\n   \
    \         for (int k = 0; k < n; ++k)\n                if (free[k] <= time) {\n\
    \                    v = k;\n                    break;\n                }\n \
    \           who.push_back(v);\n            if (v >= 0) {\n                received[v]\
    \ += amount;\n                free[v] = time + d;\n            }\n        }\n\
    \        auto ans = returning_worker_dispatch(n, jobs);\n        ok(ans.recipient\
    \ == who && ans.received == received);\n    }\n    const U max = ~U(0);\n    auto\
    \ a = returning_worker_dispatch(\n        1, vector<ReturningWorkerRequest>{{0,\
    \ 2, max}, {max, 3, 0}, {max, 4, 1}, {max, 5, 0}});\n    ok(a.received == vector<U>{9}\
    \ && (a.recipient == V{0, 0, 0, -1}));\n    bool overflow = false;\n    try {\n\
    \        (void)returning_worker_dispatch(1, vector<ReturningWorkerRequest>{{0,\
    \ max, 0}, {0, 1, 0}});\n    } catch (const overflow_error &) {\n        overflow\
    \ = true;\n    }\n    ok(overflow);\n}\nvoid cascade() {\n    for (int mask =\
    \ 0; mask < 1 << 10; ++mask) {\n        V x;\n        for (int i = 0; i < 10;\
    \ i++)\n            if (mask >> i & 1)\n                x.push_back(i);\n    \
    \    int ans = 0;\n        if (x.size() >= 2) {\n            bool found = false;\n\
    \            for (int p = 0; !found; ++p)\n                for (int c = 2 * x.front();\
    \ c <= 2 * x.back(); ++c) {\n                    V cur{c}, seen(x.size());\n \
    \                   for (int pow = p; pow >= 0 && !cur.empty(); pow -= 2) {\n\
    \                        V nx;\n                        for (int i = 0; i < int(x.size());\
    \ ++i)\n                            if (!seen[i])\n                          \
    \      for (int j : cur)\n                                    if (abs(j - 2 *\
    \ x[i]) <= pow) {\n                                        seen[i] = 1;\n    \
    \                                    nx.push_back(2 * x[i]);\n               \
    \                         break;\n                                    }\n    \
    \                    cur.swap(nx);\n                    }\n                  \
    \  if (all_of(seen.begin(), seen.end(), [](int x) { return x != 0; })) {\n   \
    \                     ans = p;\n                        found = true;\n      \
    \                  break;\n                    }\n                }\n        }\n\
    \        ok(line_cascade_radius_twice(x) == ans);\n    }\n}\nvoid stack_cases(mt19937\
    \ &r) {\n    for (int it = 0; it < 1100; ++it) {\n        int n = 1 + r() % 7;\n\
    \        vector<GuardCrate> c(n);\n        for (auto &x : c)\n            x =\
    \ {uint32_t(r() % 5), uint32_t(r() % 7), uint32_t(r() % 10)};\n        int req\
    \ = 1 + r() % 19;\n        V p(n);\n        iota(p.begin(), p.end(), 0);\n   \
    \     int m = -1;\n        do {\n            int h = 0, w = 0, margin = 999;\n\
    \            for (int i : p) {\n                margin = min(margin, int(c[i].strength)\
    \ - w);\n                h += c[i].height;\n                w += c[i].weight;\n\
    \                if (h >= req)\n                    m = max(m, margin);\n    \
    \        }\n        } while (next_permutation(p.begin(), p.end()));\n        auto\
    \ g = guard_stack_margin(c, req);\n        ok((g ? int(g->margin) : -1) == m);\n\
    \        if (g) {\n            int ww = 0, hh = 0, rem = 999;\n            set<int>\
    \ s;\n            for (auto it = g->bottom_to_top.rbegin(); it != g->bottom_to_top.rend();\
    \ ++it) {\n                ok(s.insert(*it).second);\n                rem = min(rem,\
    \ int(c[*it].strength) - ww);\n                hh += c[*it].height;\n        \
    \        ww += c[*it].weight;\n            }\n            ok(hh >= req && rem\
    \ == m);\n        }\n    }\n}\nint main() {\n    mt19937 r(1810);\n    wind(r);\n\
    \    transport(r);\n    dispatch(r);\n    cascade();\n    stack_cases(r);\n  \
    \  cout << \"transport X: \" << checks << \" checks\\n\";\n}\n"
  code: "#include \"../../daily/algorithm/WindAssistedVoyage.hpp\"\n#include \"../../daily/algorithm/BusyRobotCommands.hpp\"\
    \n#include \"../../daily/algorithm/TrainSpeedEnvelope.hpp\"\n#include \"../../daily/algorithm/BrickLadderClimb.hpp\"\
    \n#include \"../../daily/algorithm/ReturningWorkerDispatch.hpp\"\n#include \"\
    ../../daily/algorithm/LineCascadeRadius.hpp\"\n#include \"../../daily/algorithm/GuardStackMargin.hpp\"\
    \n#include \"../../daily/algorithm/SunChargeWalk.hpp\"\n#include \"../../daily/algorithm/RoundRobinTickets.hpp\"\
    \n#include \"../../daily/algorithm/TreeGateRace.hpp\"\n#include <iostream>\n#include\
    \ <set>\n#include <map>\n#include <queue>\n#include <numeric>\n#include <cstdlib>\n\
    #include <random>\n#include <bit>\n#include <functional>\nusing namespace std;\n\
    using namespace eez::daily;\nusing V = vector<int>;\nusing G = vector<V>;\nusing\
    \ E = pair<int, int>;\nusing I = int64_t;\nusing U = uint64_t;\nlong long checks\
    \ = 0;\nvoid ok(bool x) {\n    ++checks;\n    if (!x) {\n        cerr << \"failure\
    \ at \" << checks << \"\\n\";\n        abort();\n    }\n}\n\nvoid wind(mt19937\
    \ &r) {\n    for (int it = 0; it < 500; ++it) {\n        int n = 1 + r() % 5,\
    \ x = int(r() % 9) - 4, y = int(r() % 9) - 4;\n        string w;\n        for\
    \ (int i = 0; i < n; i++)\n            w += \"UDLR\"[r() % 4];\n        optional<I>\
    \ v;\n        set<E> s{{0, 0}};\n        int maxT = (abs(x) + abs(y) + 1) * n;\n\
    \        for (int t = 0; t <= maxT && !v; ++t) {\n            if (s.contains({x,\
    \ y})) {\n                v = t;\n                break;\n            }\n    \
    \        auto c = w[t % n];\n            int dx = (c == 'R') - (c == 'L'), dy\
    \ = (c == 'U') - (c == 'D');\n            set<E> b;\n            for (auto [a,\
    \ z] : s)\n                for (auto [p, q] : {E{0, 0}, E{0, 1}, E{0, -1}, E{1,\
    \ 0}, E{-1, 0}})\n                    b.emplace(a + dx + p, z + dy + q);\n   \
    \         s.swap(b);\n        }\n        ok(wind_assisted_voyage(0, 0, x, y, w)\
    \ == v);\n    }\n}\nvoid transport(mt19937 &r) {\n    for (int it = 0; it < 3500;\
    \ ++it) {\n        int n = 1 + r() % 7;\n        vector<U> tm;\n        V target;\n\
    \        U last = 0;\n        for (int i = 0; i < n; ++i) {\n            last\
    \ += 1 + r() % 3;\n            tm.push_back(last);\n            target.push_back(int(r()\
    \ % 17) - 8);\n        }\n        int pos = 0, want = 0, idx = -1;\n        vector<bool>\
    \ answer(n);\n        for (U t = 0; t <= last + 20; ++t) {\n            if (idx\
    \ >= 0 && pos == target[idx])\n                answer[idx] = true;\n         \
    \   if (idx + 1 < n && tm[idx + 1] == t) {\n                ++idx;\n         \
    \       if (pos == want)\n                    want = target[idx];\n          \
    \      if (pos == target[idx])\n                    answer[idx] = true;\n    \
    \        }\n            pos += (want > pos) - (want < pos);\n        }\n     \
    \   ok(busy_robot_commands(tm, target) == answer);\n        vector<uint32_t> d(n),\
    \ v(n);\n        int total = 0;\n        for (int i = 0; i < n; i++) {\n     \
    \       d[i] = 1 + r() % 4;\n            total += d[i];\n            v[i] = r()\
    \ % 6;\n        }\n        V cap(2 * total + 1, 20);\n        cap[0] = cap.back()\
    \ = 0;\n        int off = 0;\n        for (int i = 0; i < n; i++) {\n        \
    \    for (int j = 0; j <= 2 * int(d[i]); ++j)\n                cap[off + j] =\
    \ min(cap[off + j], 2 * int(v[i]));\n            off += 2 * d[i];\n        }\n\
    \        V dp(25, -100000);\n        dp[0] = 0;\n        for (int j = 1; j <=\
    \ 2 * total; ++j) {\n            V nd(25, -100000);\n            for (int a =\
    \ 0; a <= cap[j - 1]; ++a)\n                for (int b = max(0, a - 1); b <= min(cap[j],\
    \ a + 1); ++b)\n                    nd[b] = max(nd[b], dp[a] + a + b);\n     \
    \       dp.swap(nd);\n        }\n        ok(2 * train_speed_envelope(d, v) ==\
    \ unsigned(dp[0]));\n        V h(n);\n        for (int &x : h)\n            x\
    \ = int(r() % 20) - 10;\n        int br = r() % 15, ld = r() % 4, far = 0;\n \
    \       for (int m = 0; m < 1 << (n - 1); ++m)\n            if (popcount(unsigned(m))\
    \ <= ld) {\n                int cash = br, i = 0;\n                for (; i +\
    \ 1 < n; i++) {\n                    if (!(m >> i & 1))\n                    \
    \    cash -= max(0, h[i + 1] - h[i]);\n                    if (cash < 0)\n   \
    \                     break;\n                }\n                far = max(far,\
    \ i);\n            }\n        auto plan = brick_ladder_climb(h, br, ld);\n   \
    \     ok(plan.furthest == far && int(plan.ladder_edges.size()) <= ld);\n     \
    \   int cost = 0;\n        for (int i = 0; i < far; ++i)\n            if (!binary_search(plan.ladder_edges.begin(),\
    \ plan.ladder_edges.end(), i))\n                cost += max(0, h[i + 1] - h[i]);\n\
    \        ok(cost <= br);\n        V sun(n);\n        for (int &a : sun)\n    \
    \        a = r() % 2;\n        int bat = r() % 5, capacity = r() % 5;\n      \
    \  int fur = 0;\n        for (int m = 0; m < 1 << n; ++m) {\n            int b\
    \ = bat, a = capacity;\n            int i = 0;\n            for (; i < n; ++i)\n\
    \                if (m >> i & 1) {\n                    if (!b)\n            \
    \            break;\n                    --b;\n                    if (sun[i])\n\
    \                        a = min(capacity, a + 1);\n                } else {\n\
    \                    if (!a)\n                        break;\n               \
    \     --a;\n                }\n            fur = max(fur, i);\n        }\n   \
    \     auto u = sun_charge_walk(sun, bat, capacity);\n        ok(u.reached == fur\
    \ && int(u.use_battery.size()) == fur);\n        for (int i = 0, a = capacity;\
    \ i < fur; i++) {\n            if (u.use_battery[i]) {\n                ok(--bat\
    \ >= 0);\n                if (sun[i])\n                    a = min(capacity, a\
    \ + 1);\n            } else\n                ok(--a >= 0);\n        }\n      \
    \  vector<uint32_t> need(n);\n        queue<int> q;\n        for (int i = 0; i\
    \ < n; ++i) {\n            need[i] = r() % 8;\n            if (need[i])\n    \
    \            q.push(i);\n        }\n        auto cnt = need;\n        vector<U>\
    \ done(n);\n        U t = 0;\n        while (!q.empty()) {\n            int v\
    \ = q.front();\n            q.pop();\n            ++t;\n            if (--cnt[v])\n\
    \                q.push(v);\n            else\n                done[v] = t;\n\
    \        }\n        ok(round_robin_tickets(need) == done);\n        V par(n, -1),\
    \ value(n);\n        for (int i = 0; i < n; ++i) {\n            if (i)\n     \
    \           par[i] = r() % i;\n            value[i] = int(r() % 15) - 7;\n   \
    \     }\n        int bob = r() % n;\n        V back;\n        for (int u = bob;\
    \ u >= 0; u = par[u])\n            back.push_back(u);\n        I best = numeric_limits<I>::min();\n\
    \        for (int k = 0; k < n; ++k)\n            if (find(par.begin(), par.end(),\
    \ k) == par.end()) {\n                V path;\n                for (int u = k;\
    \ u >= 0; u = par[u])\n                    path.push_back(u);\n              \
    \  reverse(path.begin(), path.end());\n                I score = 0;\n        \
    \        for (int i = 0; i < int(path.size()); ++i) {\n                    auto\
    \ it = find(back.begin(), back.end(), path[i]);\n                    if (it ==\
    \ back.end() || it - back.begin() > i)\n                        score += 2 * value[path[i]];\n\
    \                    else if (it - back.begin() == i)\n                      \
    \  score += value[path[i]];\n                }\n                best = max(best,\
    \ score);\n            }\n        auto gate = tree_gate_race(par, value, bob);\n\
    \        ok(gate.reward_twice == best && gate.path.front() == 0 &&\n         \
    \  find(par.begin(), par.end(), gate.path.back()) == par.end());\n    }\n}\nvoid\
    \ dispatch(mt19937 &r) {\n    for (int it = 0; it < 10000; ++it) {\n        int\
    \ n = r() % 10, m = r() % 13;\n        U time = 0;\n        vector<ReturningWorkerRequest>\
    \ jobs;\n        vector<U> free(n), received(n);\n        V who;\n        for\
    \ (int j = 0; j < m; ++j) {\n            time += r() % 4;\n            U amount\
    \ = r() % 7, d = r() % 10;\n            jobs.push_back({time, amount, d});\n \
    \           int v = -1;\n            for (int k = 0; k < n; ++k)\n           \
    \     if (free[k] <= time) {\n                    v = k;\n                   \
    \ break;\n                }\n            who.push_back(v);\n            if (v\
    \ >= 0) {\n                received[v] += amount;\n                free[v] = time\
    \ + d;\n            }\n        }\n        auto ans = returning_worker_dispatch(n,\
    \ jobs);\n        ok(ans.recipient == who && ans.received == received);\n    }\n\
    \    const U max = ~U(0);\n    auto a = returning_worker_dispatch(\n        1,\
    \ vector<ReturningWorkerRequest>{{0, 2, max}, {max, 3, 0}, {max, 4, 1}, {max,\
    \ 5, 0}});\n    ok(a.received == vector<U>{9} && (a.recipient == V{0, 0, 0, -1}));\n\
    \    bool overflow = false;\n    try {\n        (void)returning_worker_dispatch(1,\
    \ vector<ReturningWorkerRequest>{{0, max, 0}, {0, 1, 0}});\n    } catch (const\
    \ overflow_error &) {\n        overflow = true;\n    }\n    ok(overflow);\n}\n\
    void cascade() {\n    for (int mask = 0; mask < 1 << 10; ++mask) {\n        V\
    \ x;\n        for (int i = 0; i < 10; i++)\n            if (mask >> i & 1)\n \
    \               x.push_back(i);\n        int ans = 0;\n        if (x.size() >=\
    \ 2) {\n            bool found = false;\n            for (int p = 0; !found; ++p)\n\
    \                for (int c = 2 * x.front(); c <= 2 * x.back(); ++c) {\n     \
    \               V cur{c}, seen(x.size());\n                    for (int pow =\
    \ p; pow >= 0 && !cur.empty(); pow -= 2) {\n                        V nx;\n  \
    \                      for (int i = 0; i < int(x.size()); ++i)\n             \
    \               if (!seen[i])\n                                for (int j : cur)\n\
    \                                    if (abs(j - 2 * x[i]) <= pow) {\n       \
    \                                 seen[i] = 1;\n                             \
    \           nx.push_back(2 * x[i]);\n                                        break;\n\
    \                                    }\n                        cur.swap(nx);\n\
    \                    }\n                    if (all_of(seen.begin(), seen.end(),\
    \ [](int x) { return x != 0; })) {\n                        ans = p;\n       \
    \                 found = true;\n                        break;\n            \
    \        }\n                }\n        }\n        ok(line_cascade_radius_twice(x)\
    \ == ans);\n    }\n}\nvoid stack_cases(mt19937 &r) {\n    for (int it = 0; it\
    \ < 1100; ++it) {\n        int n = 1 + r() % 7;\n        vector<GuardCrate> c(n);\n\
    \        for (auto &x : c)\n            x = {uint32_t(r() % 5), uint32_t(r() %\
    \ 7), uint32_t(r() % 10)};\n        int req = 1 + r() % 19;\n        V p(n);\n\
    \        iota(p.begin(), p.end(), 0);\n        int m = -1;\n        do {\n   \
    \         int h = 0, w = 0, margin = 999;\n            for (int i : p) {\n   \
    \             margin = min(margin, int(c[i].strength) - w);\n                h\
    \ += c[i].height;\n                w += c[i].weight;\n                if (h >=\
    \ req)\n                    m = max(m, margin);\n            }\n        } while\
    \ (next_permutation(p.begin(), p.end()));\n        auto g = guard_stack_margin(c,\
    \ req);\n        ok((g ? int(g->margin) : -1) == m);\n        if (g) {\n     \
    \       int ww = 0, hh = 0, rem = 999;\n            set<int> s;\n            for\
    \ (auto it = g->bottom_to_top.rbegin(); it != g->bottom_to_top.rend(); ++it) {\n\
    \                ok(s.insert(*it).second);\n                rem = min(rem, int(c[*it].strength)\
    \ - ww);\n                hh += c[*it].height;\n                ww += c[*it].weight;\n\
    \            }\n            ok(hh >= req && rem == m);\n        }\n    }\n}\n\
    int main() {\n    mt19937 r(1810);\n    wind(r);\n    transport(r);\n    dispatch(r);\n\
    \    cascade();\n    stack_cases(r);\n    cout << \"transport X: \" << checks\
    \ << \" checks\\n\";\n}\n"
  dependsOn:
  - daily/algorithm/WindAssistedVoyage.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/algorithm/BusyRobotCommands.hpp
  - daily/algorithm/TrainSpeedEnvelope.hpp
  - daily/algorithm/BrickLadderClimb.hpp
  - daily/algorithm/ReturningWorkerDispatch.hpp
  - daily/algorithm/LineCascadeRadius.hpp
  - daily/algorithm/GuardStackMargin.hpp
  - daily/algorithm/SunChargeWalk.hpp
  - daily/algorithm/RoundRobinTickets.hpp
  - daily/algorithm/TreeGateRace.hpp
  isVerificationFile: false
  path: tests/sequence_transport/batch10.cpp
  requiredBy: []
  timestamp: '2026-12-25 02:43:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transport/batch10.cpp
layout: document
redirect_from:
- /library/tests/sequence_transport/batch10.cpp
- /library/tests/sequence_transport/batch10.cpp.html
title: tests/sequence_transport/batch10.cpp
---

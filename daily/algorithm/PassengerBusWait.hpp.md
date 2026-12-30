---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch05.cpp
    title: tests/sequence_transport/batch05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PassengerBusWait.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PassengerBusWait.hpp
  bundledCode: "#line 2 \"daily/algorithm/PassengerBusWait.hpp\"\n             //\
    \ https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PassengerBusWait.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PassengerBusWait.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 5 \"daily/algorithm/PassengerBusWait.hpp\"\
    \n#include <optional>\n#include <utility>\nnamespace eez::daily {\nstruct PassengerBuses\
    \ {\n    std::uint32_t wait;\n    std::vector<std::vector<int>> groups;\n};\n\
    // One-use buses; each leaves once at the last assigned passenger's arrival time.\n\
    inline std::optional<PassengerBuses> passenger_bus_wait(std::span<const std::uint32_t>\
    \ arrivals,\n                                                        int buses,\
    \ int seats) {\n    using namespace transport_detail;\n    check(buses >= 0 &&\
    \ seats >= 0);\n    int n = size(arrivals.size());\n    if (!n)\n        return\
    \ PassengerBuses{0, {}};\n    if (std::int64_t(buses) * seats < n)\n        return\
    \ std::nullopt;\n    std::vector<std::pair<std::uint32_t, int>> a;\n    for (int\
    \ i = 0; i < n; ++i)\n        a.emplace_back(arrivals[i], i);\n    std::sort(a.begin(),\
    \ a.end());\n    auto fit = [&](std::int64_t limit, PassengerBuses *plan) {\n\
    \        int i = 0, used = 0;\n        while (i < n) {\n            if (++used\
    \ > buses)\n                return false;\n            int l = i;\n          \
    \  auto first = a[i].first;\n            if (plan)\n                plan->groups.emplace_back();\n\
    \            while (i < n && i - l < seats && a[i].first - first <= limit) {\n\
    \                if (plan)\n                    plan->groups.back().push_back(a[i].second);\n\
    \                ++i;\n            }\n        }\n        return true;\n    };\n\
    \    std::int64_t lo = -1, hi = a.back().first - a.front().first;\n    while (hi\
    \ - lo > 1) {\n        auto mid = lo + (hi - lo) / 2;\n        if (fit(mid, nullptr))\n\
    \            hi = mid;\n        else\n            lo = mid;\n    }\n    PassengerBuses\
    \ ans{static_cast<std::uint32_t>(hi), {}};\n    fit(hi, &ans);\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PassengerBusWait.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PassengerBusWait.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    namespace eez::daily {\nstruct PassengerBuses {\n    std::uint32_t wait;\n   \
    \ std::vector<std::vector<int>> groups;\n};\n// One-use buses; each leaves once\
    \ at the last assigned passenger's arrival time.\ninline std::optional<PassengerBuses>\
    \ passenger_bus_wait(std::span<const std::uint32_t> arrivals,\n              \
    \                                          int buses, int seats) {\n    using\
    \ namespace transport_detail;\n    check(buses >= 0 && seats >= 0);\n    int n\
    \ = size(arrivals.size());\n    if (!n)\n        return PassengerBuses{0, {}};\n\
    \    if (std::int64_t(buses) * seats < n)\n        return std::nullopt;\n    std::vector<std::pair<std::uint32_t,\
    \ int>> a;\n    for (int i = 0; i < n; ++i)\n        a.emplace_back(arrivals[i],\
    \ i);\n    std::sort(a.begin(), a.end());\n    auto fit = [&](std::int64_t limit,\
    \ PassengerBuses *plan) {\n        int i = 0, used = 0;\n        while (i < n)\
    \ {\n            if (++used > buses)\n                return false;\n        \
    \    int l = i;\n            auto first = a[i].first;\n            if (plan)\n\
    \                plan->groups.emplace_back();\n            while (i < n && i -\
    \ l < seats && a[i].first - first <= limit) {\n                if (plan)\n   \
    \                 plan->groups.back().push_back(a[i].second);\n              \
    \  ++i;\n            }\n        }\n        return true;\n    };\n    std::int64_t\
    \ lo = -1, hi = a.back().first - a.front().first;\n    while (hi - lo > 1) {\n\
    \        auto mid = lo + (hi - lo) / 2;\n        if (fit(mid, nullptr))\n    \
    \        hi = mid;\n        else\n            lo = mid;\n    }\n    PassengerBuses\
    \ ans{static_cast<std::uint32_t>(hi), {}};\n    fit(hi, &ans);\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PassengerBusWait.hpp
  requiredBy:
  - tests/sequence_transport/batch05.cpp
  timestamp: '2026-12-25 02:14:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PassengerBusWait.hpp
layout: document
title: "\u5230\u7740\u5217\u306E\u5BB9\u91CF\u4ED8\u304D\u5206\u5272\u3067\u5404\u7D44\
  \u306E\u6700\u5927\u5F85\u3061\u6642\u9593\u3092\u6700\u5C0F\u5316"
---

## 問題

到着時刻を持つ乗客、使えるバス台数、定員が与えられる。バスは乗客がそろった時刻に出発できるとき、乗客の待ち時間の最大値を最小にする。

## API

`passenger_bus_wait(arrivals,buses,seats)` は最小の最大待ち時間・各バスの入力乗客番号を返す。

各バスは1便だけ、出発時刻を独立に選べる。入力時刻は uint32_t、到着順に整列不要。総定員不足なら nullopt。

## 計算量

$N$ は乗客数、$W$ は到着時刻の幅。 時間 $O(N\log N+N\log(W+2))$、領域 $O(N)$。

## なぜ正しいか

候補待ち時間を固定し、最も早い未乗車客から、定員と待ち時間を満たすだけ順に乗せる。担当が交差する2台は到着順の連続ブロックに直せるため、最初の便が取れる最長接頭辞を取っても残りの条件は悪化しない。必要台数の単調性で時間を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PassengerBusWait.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{1,2,10,12};auto s=passenger_bus_wait(t,2,2);
    assert(s && s->wait==2);
}
~~~
{% endraw %}

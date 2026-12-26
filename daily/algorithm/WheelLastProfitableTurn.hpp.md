---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_04.cpp
    title: tests/sequence_transport/batch2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_04.cpp
    title: tests/sequence_transport/official2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WheelLastProfitableTurn.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WheelLastProfitableTurn.hpp
  bundledCode: "#line 2 \"daily/algorithm/WheelLastProfitableTurn.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WheelLastProfitableTurn.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WheelLastProfitableTurn.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::int64_t,std::uint64_t>\
    \ best_wheel_turn(std::span<const std::uint32_t> a,std::uint32_t capacity,std::uint32_t\
    \ fare,std::uint32_t cost){\n    using namespace transport_detail;check(capacity>0);size(a.size());using\
    \ I=std::int64_t;using P=std::pair<I,U>;\n    // If a full turn never pays then\
    \ no nonempty prefix can beat not starting.\n    if(U(capacity)*fare<=cost)return\
    \ {0,0};\n    constexpr U hi=U(std::numeric_limits<I>::max());I profit=0;U waiting=0,turn=0;P\
    \ best{0,0};\n    auto run=[&](U boarded,U times){if(!times)return;U take=boarded*fare;\n\
    \        if(take>=cost){U x=take-cost;U room=hi-U(profit);if(x&&times>room/x)throw\
    \ std::overflow_error(\"wheel profit overflow\");\n            U gain=x*times;\n\
    \            if(profit<0&&gain>hi){U lost=U(0)-U(profit);profit=I(gain-lost);}else\
    \ profit+=I(gain);\n        }else{I loss=I(cost-take);if(times>hi/U(loss)||profit<std::numeric_limits<I>::min()+I(times*loss))throw\
    \ std::overflow_error(\"wheel profit underflow\");profit-=I(times*loss);}\n  \
    \      turn+=times;if(profit>best.first)best={profit,turn};};\n    for(auto x:a){waiting+=x;U\
    \ riders=std::min<U>(capacity,waiting);waiting-=riders;run(riders,1);}\n    run(capacity,waiting/capacity);if(waiting%capacity)run(waiting%capacity,1);return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WheelLastProfitableTurn.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WheelLastProfitableTurn.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::int64_t,std::uint64_t> best_wheel_turn(std::span<const\
    \ std::uint32_t> a,std::uint32_t capacity,std::uint32_t fare,std::uint32_t cost){\n\
    \    using namespace transport_detail;check(capacity>0);size(a.size());using I=std::int64_t;using\
    \ P=std::pair<I,U>;\n    // If a full turn never pays then no nonempty prefix\
    \ can beat not starting.\n    if(U(capacity)*fare<=cost)return {0,0};\n    constexpr\
    \ U hi=U(std::numeric_limits<I>::max());I profit=0;U waiting=0,turn=0;P best{0,0};\n\
    \    auto run=[&](U boarded,U times){if(!times)return;U take=boarded*fare;\n \
    \       if(take>=cost){U x=take-cost;U room=hi-U(profit);if(x&&times>room/x)throw\
    \ std::overflow_error(\"wheel profit overflow\");\n            U gain=x*times;\n\
    \            if(profit<0&&gain>hi){U lost=U(0)-U(profit);profit=I(gain-lost);}else\
    \ profit+=I(gain);\n        }else{I loss=I(cost-take);if(times>hi/U(loss)||profit<std::numeric_limits<I>::min()+I(times*loss))throw\
    \ std::overflow_error(\"wheel profit underflow\");profit-=I(times*loss);}\n  \
    \      turn+=times;if(profit>best.first)best={profit,turn};};\n    for(auto x:a){waiting+=x;U\
    \ riders=std::min<U>(capacity,waiting);waiting-=riders;run(riders,1);}\n    run(capacity,waiting/capacity);if(waiting%capacity)run(waiting%capacity,1);return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WheelLastProfitableTurn.hpp
  requiredBy:
  - tests/sequence_transport/batch2_04.cpp
  - tests/sequence_transport/official2_04.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WheelLastProfitableTurn.hpp
layout: document
title: "\u5F85\u3061\u5BA2\u3092\u8F09\u305B\u308B\u89B3\u89A7\u8ECA\u306E\u5229\u76CA\
  \u304C\u6700\u5927\u306B\u306A\u308B\u904B\u8EE2\u56DE\u6570"
---

## 問題

各回の到着客・定員・運賃・運転費を与え、先頭から連続して営業して累積利益が最大になる停止時点。

## API

`best_wheel_turn(arrivals,capacity,fare,cost)` は `(int64_t純利益,uint64_t運転回数)`。到着客・定員・乗車料金・一回の経費は `uint32_t`。一度も回さない選択を許し、同率は最小回数。収益が `int64_t` 範囲に収まらない場合は `overflow_error`。

## 計算量

$N$ を到着回数とし、時間 $O(N)$、空間 $O(1)$。最後の到着以降は残り客の満席回をまとめて処理する。

## なぜ正しいか

停止時点を決めたら、毎回乗せられるだけ乗せるのが最善。到着中は全停止時点を比較する。それ以後の満席回は毎回同じ純利益変化なので、その区間の両端と最後の端数回だけを調べればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WheelLastProfitableTurn.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,3};auto x=best_wheel_turn(a,4,5,6);
    assert(x.first==37 && x.second==3);
}
~~~
{% endraw %}

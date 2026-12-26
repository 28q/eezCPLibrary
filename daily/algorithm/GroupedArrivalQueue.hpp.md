---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedArrivalQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedArrivalQueue.hpp
  bundledCode: "#line 2 \"daily/algorithm/GroupedArrivalQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedArrivalQueue.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/GroupedArrivalQueue.hpp\"\
    \n#include <deque>\n#include <optional>\n\nnamespace eez::daily {\nclass GroupedArrivalQueue\
    \ {\n    std::vector<std::deque<int>> members;\n    std::deque<int> teams;\npublic:\n\
    \    explicit GroupedArrivalQueue(int n){transport_detail::check(n>=0);members.resize(n);}\n\
    \    void enter(int team,int person){\n        transport_detail::check(team>=0&&static_cast<std::size_t>(team)<members.size());\n\
    \        if(members[team].empty())teams.push_back(team);\n        members[team].push_back(person);\n\
    \    }\n    std::optional<int> leave(){\n        if(teams.empty())return {};\n\
    \        int t=teams.front(),p=members[t].front();members[t].pop_front();\n  \
    \      if(members[t].empty())teams.pop_front();\n        return p;\n    }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GroupedArrivalQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GroupedArrivalQueue.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <optional>\n\
    \nnamespace eez::daily {\nclass GroupedArrivalQueue {\n    std::vector<std::deque<int>>\
    \ members;\n    std::deque<int> teams;\npublic:\n    explicit GroupedArrivalQueue(int\
    \ n){transport_detail::check(n>=0);members.resize(n);}\n    void enter(int team,int\
    \ person){\n        transport_detail::check(team>=0&&static_cast<std::size_t>(team)<members.size());\n\
    \        if(members[team].empty())teams.push_back(team);\n        members[team].push_back(person);\n\
    \    }\n    std::optional<int> leave(){\n        if(teams.empty())return {};\n\
    \        int t=teams.front(),p=members[t].front();members[t].pop_front();\n  \
    \      if(members[t].empty())teams.pop_front();\n        return p;\n    }\n};\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/GroupedArrivalQueue.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GroupedArrivalQueue.hpp
layout: document
title: "\u540C\u6240\u5C5E\u306E\u6700\u5F8C\u5C3E\u306B\u7D9A\u3051\u3066\u4E26\u3076\
  \u30C1\u30FC\u30E0\u5F85\u3061\u884C\u5217"
---

## 問題

入場者は、同じ所属の人がすでにいればその所属の最後の人の直後、いなければ待ち行列の末尾に加わる。入退場をオンラインで処理して次に退場する人を求める。

## API

`GroupedArrivalQueue(teams)` に `enter(team,person)` で入場、`leave()` で先頭の人の ID を返す。空なら `nullopt`。人 ID は任意の `int`、所属 ID は0始まり。空になった所属が再び入場したときは全体の末尾に付く。

## 計算量

所属数 $T$ の初期化は $O(T)$。各操作 $O(1)$、領域は在列者数 $N$ として $O(T+N)$。

## なぜ正しいか

同所属の人は常に1個の連続区間をなす。所属内部の FIFO と、現在参加している所属を区間順に並べた FIFO を別々に保てば、真ん中への挿入そのものは不要になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GroupedArrivalQueue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    GroupedArrivalQueue q(2);q.enter(0,10);q.enter(1,20);q.enter(0,11);
    assert(q.leave()==10 && q.leave()==11 && q.leave()==20 && !q.leave());
}
~~~
{% endraw %}

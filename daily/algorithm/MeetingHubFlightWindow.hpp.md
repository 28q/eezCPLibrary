---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_44.cpp
    title: tests/sequence_transport/batch2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_44.cpp
    title: tests/sequence_transport/official2_44.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MeetingHubFlightWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MeetingHubFlightWindow.hpp
  bundledCode: "#line 2 \"daily/algorithm/MeetingHubFlightWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MeetingHubFlightWindow.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MeetingHubFlightWindow.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct MeetingHubFlightWindow\
    \ {\n    struct Flight{int day,city;bool inbound;std::uint32_t fare;};\n    static\
    \ std::optional<std::uint64_t> minimum(int cities,int days,std::vector<Flight>\
    \ f){\n        using U=std::uint64_t;transport_detail::check(cities>0&&days>=0);\n\
    \        for(auto x:f)transport_detail::check(x.city>=0&&x.city<cities);\n   \
    \     std::sort(f.begin(),f.end(),[](auto a,auto b){return a.day<b.day;});\n \
    \       auto scan=[&](bool in){\n            std::vector<std::pair<int,U>> s;std::vector<std::optional<U>>\
    \ best(cities);int got=0;U sum=0;\n            for(auto x:f)if(x.inbound==in){auto&\
    \ v=best[x.city];\n                if(!v){v=x.fare;sum+=*v;++got;}else if(x.fare<*v){sum-=*v-x.fare;v=x.fare;}\n\
    \                if(got==cities){if(!s.empty()&&s.back().first==x.day)s.back().second=sum;else\
    \ s.emplace_back(x.day,sum);}\n            }\n            return s;\n        };\n\
    \        auto inbound=scan(true);std::reverse(f.begin(),f.end());auto out=scan(false);std::reverse(out.begin(),out.end());\n\
    \        std::optional<U>ans;\n        for(auto[d,b]:inbound){std::int64_t e=std::int64_t(d)+days+1;\n\
    \            auto it=std::lower_bound(out.begin(),out.end(),e,[](auto p,auto date){return\
    \ p.first<date;});\n            if(it!=out.end()){U total=b+it->second;if(!ans||total<*ans)ans=total;}\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MeetingHubFlightWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MeetingHubFlightWindow.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct MeetingHubFlightWindow {\n    struct Flight{int\
    \ day,city;bool inbound;std::uint32_t fare;};\n    static std::optional<std::uint64_t>\
    \ minimum(int cities,int days,std::vector<Flight> f){\n        using U=std::uint64_t;transport_detail::check(cities>0&&days>=0);\n\
    \        for(auto x:f)transport_detail::check(x.city>=0&&x.city<cities);\n   \
    \     std::sort(f.begin(),f.end(),[](auto a,auto b){return a.day<b.day;});\n \
    \       auto scan=[&](bool in){\n            std::vector<std::pair<int,U>> s;std::vector<std::optional<U>>\
    \ best(cities);int got=0;U sum=0;\n            for(auto x:f)if(x.inbound==in){auto&\
    \ v=best[x.city];\n                if(!v){v=x.fare;sum+=*v;++got;}else if(x.fare<*v){sum-=*v-x.fare;v=x.fare;}\n\
    \                if(got==cities){if(!s.empty()&&s.back().first==x.day)s.back().second=sum;else\
    \ s.emplace_back(x.day,sum);}\n            }\n            return s;\n        };\n\
    \        auto inbound=scan(true);std::reverse(f.begin(),f.end());auto out=scan(false);std::reverse(out.begin(),out.end());\n\
    \        std::optional<U>ans;\n        for(auto[d,b]:inbound){std::int64_t e=std::int64_t(d)+days+1;\n\
    \            auto it=std::lower_bound(out.begin(),out.end(),e,[](auto p,auto date){return\
    \ p.first<date;});\n            if(it!=out.end()){U total=b+it->second;if(!ans||total<*ans)ans=total;}\n\
    \        }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MeetingHubFlightWindow.hpp
  requiredBy:
  - tests/sequence_transport/batch2_44.cpp
  - tests/sequence_transport/official2_44.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MeetingHubFlightWindow.hpp
layout: document
title: "\u5168\u9802\u70B9\u304B\u3089\u540C\u4E00\u9802\u70B9\u3078\u306E\u5F80\u5FA9\
  \u6642\u523B\u4ED8\u304D\u8FBA\u306E\u5171\u901A\u6EDE\u5728\u671F\u9593\u6700\u5C0F\
  \u8CBB\u7528"
---

## 問題

日付指定の発着便から各都市一人ずつを中央会場へ往復させる。全員が会場で指定の日数を丸ごと過ごせる最小運賃を求める。

## API

`minimum(cities,days,flights)`。各 `Flight{day,city,inbound,fare}` の `city` は0始まり、`inbound=true` は中央会場へ向かう便。到着日・出発日は滞在日数に数えない。

## 計算量

便数 \(M\)、都市数 \(N\) に対して時間 \(O(M\log M+N)\)、空間 \(O(M+N)\)。

## なぜ正しいか

往路の最終許容日以前と復路の最初の許容日以後で、それぞれ都市別最安を独立に選べる。往路の最安値が改善するのは新しい到着便の日だけなので、その日を列挙して復路の集計を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MeetingHubFlightWindow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=MeetingHubFlightWindow;
    assert(A::minimum(1,2,{{4,0,true,6},{7,0,false,5}})==11);
}
~~~
{% endraw %}

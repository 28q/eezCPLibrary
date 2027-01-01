---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_31.cpp
    title: tests/sequence_transport/batch2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_31.cpp
    title: tests/sequence_transport/official2_31.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCapacityUnitHandoffs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularCapacityUnitHandoffs.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularCapacityUnitHandoffs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCapacityUnitHandoffs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CircularCapacityUnitHandoffs.hpp\"\
    \n#include <string_view>\n\nnamespace eez::daily {\nstruct CircularCapacityUnitHandoffs\
    \ {\n    using U=std::uint64_t;\n    static U remaining(std::span<const std::uint32_t>\
    \ cap,std::string_view dir,U minutes){\n        using namespace transport_detail;int\
    \ n=size(cap.size());check(dir.size()==cap.size());U total=0;std::size_t start=0;\n\
    \        for(int i=0;i<n;++i){check(cap[i]>0&&(dir[i]=='L'||dir[i]=='R'));total+=cap[i];if(i&&dir[i]!=dir[i-1])start=std::size_t(i);}\n\
    \        if(!start)return total;\n        for(std::size_t t=0;t<cap.size();){std::size_t\
    \ first=(start+t)%cap.size(),end=first;char d=dir[first];U sum=0;\n          \
    \  do{end=(start+t)%cap.size();sum+=cap[end];++t;}while(t<cap.size()&&dir[(start+t)%cap.size()]==d);\n\
    \            U branch=sum-cap[d=='R'?end:first];total-=std::min(minutes,branch);}\n\
    \        return total;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularCapacityUnitHandoffs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularCapacityUnitHandoffs.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <string_view>\n\nnamespace eez::daily\
    \ {\nstruct CircularCapacityUnitHandoffs {\n    using U=std::uint64_t;\n    static\
    \ U remaining(std::span<const std::uint32_t> cap,std::string_view dir,U minutes){\n\
    \        using namespace transport_detail;int n=size(cap.size());check(dir.size()==cap.size());U\
    \ total=0;std::size_t start=0;\n        for(int i=0;i<n;++i){check(cap[i]>0&&(dir[i]=='L'||dir[i]=='R'));total+=cap[i];if(i&&dir[i]!=dir[i-1])start=std::size_t(i);}\n\
    \        if(!start)return total;\n        for(std::size_t t=0;t<cap.size();){std::size_t\
    \ first=(start+t)%cap.size(),end=first;char d=dir[first];U sum=0;\n          \
    \  do{end=(start+t)%cap.size();sum+=cap[end];++t;}while(t<cap.size()&&dir[(start+t)%cap.size()]==d);\n\
    \            U branch=sum-cap[d=='R'?end:first];total-=std::min(minutes,branch);}\n\
    \        return total;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularCapacityUnitHandoffs.hpp
  requiredBy:
  - tests/sequence_transport/batch2_31.cpp
  - tests/sequence_transport/official2_31.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularCapacityUnitHandoffs.hpp
layout: document
title: "\u5BB9\u91CF\u4ED8\u304D\u5186\u74B0\u306E\u65B9\u5411\u6307\u5B9A\u5358\u4F4D\
  \u79FB\u9001\u306E\u53CD\u5FA9\u5F8C\u306E\u7DCF\u91CF"
---

## 問題

容量まで満たされた容器が円環上に並ぶ。各容器は毎分、空でなければ指定した隣へ一単位を同時に送り、受取後の容量超過分は失われる。指定時間後の全残量を求める。

## API

`remaining(capacity, direction, minutes)`。容量は正の `uint32_t`、方向は各点で `L` または `R`。空の環も可。`minutes` は `uint64_t`。

## 計算量

容器数を $N$ として時間 $O(N)$、補助空間 $O(1)$。時間刻みシミュレーションはしない。

## なぜ正しいか

全員の向きが同じなら減らない。向きが混在すると、$R,L$ と向かい合う二点は毎分一単位を互いに交換する。その対へ流れ込む同方向の鎖は、対の端を除く初期在庫一単位につき一分、端で余剰を一単位ずつ生む。端に隣接する容器から順に空になるのではなく、供給のない上流端から在庫が尽きるため、途中に空白時間はない。同一方向の各極大列で、対の端以外の容量和と経過時間の小さい方を失う。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularCapacityUnitHandoffs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,1,1};assert(CircularCapacityUnitHandoffs::remaining(a,"RRL",1)==2);
}
~~~
{% endraw %}

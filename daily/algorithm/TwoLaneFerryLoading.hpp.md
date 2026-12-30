---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLaneFerryLoading.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLaneFerryLoading.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoLaneFerryLoading.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLaneFerryLoading.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoLaneFerryLoading.hpp\"\
    \n#include <string>\nnamespace eez::daily {\n// Maximize the loaded prefix; every\
    \ car goes on exactly one of the independent decks.\ninline std::string two_lane_ferry_loading(std::span<const\
    \ int> cars,int left,int right){\n    using namespace transport_detail;check(left>=0\
    \ && right>=0);size(cars.size());\n    for(int x:cars)check(x>0);\n    std::vector<std::string>\
    \ row(1,std::string(std::size_t(left)+1,'?'));row[0][0]='*';\n    std::int64_t\
    \ pref=0;\n    for(int w:cars){\n        const auto& prev=row.back();std::string\
    \ next(prev.size(),'?');bool any=false;\n        for(std::size_t l=0;l<prev.size();++l)if(prev[l]!='?'){\n\
    \            if(w<=left-int(l)){next[l+std::size_t(w)]='L';any=true;}\n      \
    \      if(pref-std::int64_t(l)+w<=right){next[l]='R';any=true;}\n        }\n \
    \       if(!any)break;\n        pref+=w;row.push_back(std::move(next));\n    }\n\
    \    const auto count=row.size()-1;std::string ans(count,'?');\n    auto l=row.back().find_first_not_of('?');\n\
    \    for(auto k=count;k>0;--k){ans[k-1]=row[k][l];if(ans[k-1]=='L')l-=cars[k-1];}\n\
    \    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLaneFerryLoading.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLaneFerryLoading.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <string>\nnamespace eez::daily\
    \ {\n// Maximize the loaded prefix; every car goes on exactly one of the independent\
    \ decks.\ninline std::string two_lane_ferry_loading(std::span<const int> cars,int\
    \ left,int right){\n    using namespace transport_detail;check(left>=0 && right>=0);size(cars.size());\n\
    \    for(int x:cars)check(x>0);\n    std::vector<std::string> row(1,std::string(std::size_t(left)+1,'?'));row[0][0]='*';\n\
    \    std::int64_t pref=0;\n    for(int w:cars){\n        const auto& prev=row.back();std::string\
    \ next(prev.size(),'?');bool any=false;\n        for(std::size_t l=0;l<prev.size();++l)if(prev[l]!='?'){\n\
    \            if(w<=left-int(l)){next[l+std::size_t(w)]='L';any=true;}\n      \
    \      if(pref-std::int64_t(l)+w<=right){next[l]='R';any=true;}\n        }\n \
    \       if(!any)break;\n        pref+=w;row.push_back(std::move(next));\n    }\n\
    \    const auto count=row.size()-1;std::string ans(count,'?');\n    auto l=row.back().find_first_not_of('?');\n\
    \    for(auto k=count;k>0;--k){ans[k-1]=row[k][l];if(ans[k-1]=='L')l-=cars[k-1];}\n\
    \    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoLaneFerryLoading.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoLaneFerryLoading.hpp
layout: document
title: "\u4E8C\u5BB9\u91CF\u306E\u9806\u5E8F\u56FA\u5B9A\u63A5\u982D\u8F9E\u5272\u5F53\
  \u306E\u6700\u5927\u500B\u6570"
---

## 問題

各車の長さと左右2本の甲板の長さが与えられる。順番を飛ばさず、各車をどちらかに積むとき、積載できる最長の接頭辞を求める。

## API

`two_lane_ferry_loading(cars,left,right)` は最長接頭辞の長さと各車の左右の配置を返す。

返り値は L/R の文字列で、長さが積載台数。車長は正、左右の甲板長は非負の int。長さを離散単位に直して使う擬多項式DPで、甲板長が大きい問題には向かない。

## 計算量

$N$ は入力台数、$K$ は積載台数、$L$ は左甲板長。 時間 $O(N+(K+1)(L+1))$、領域 $O((K+1)(L+1))$。

## なぜ正しいか

何台まで載せたかと左の使用長を決めると、右の使用長は累積車長との差で決まる。次の車を左右へ置く両方を調べ、到達状態がなくなる直前の層から配置を復元する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoLaneFerryLoading.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> cars{3,2,4,4};
    auto s=two_lane_ferry_loading(cars,5,4);assert(s.size()==3);
}
~~~
{% endraw %}

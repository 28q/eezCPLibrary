---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeElevatorRoutes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkybridgeElevatorRoutes.hpp
  bundledCode: "#line 2 \"daily/algorithm/SkybridgeElevatorRoutes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeElevatorRoutes.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SkybridgeElevatorRoutes.hpp\"\
    \n#include <optional>\n#include <utility>\n#include <bit>\n\nnamespace eez::daily\
    \ {\nstruct LiftSpan{int building;std::int32_t low,high;};\nclass SkybridgeElevatorRoutes{\n\
    \    using I=std::int32_t;using U=std::uint64_t;using P=std::pair<I,I>;\n    std::vector<std::vector<P>>\
    \ local_;std::vector<I> starts_,upper_,ends_;std::vector<std::vector<int>> jump_;\n\
    \    P reach(int a,I x)const{const auto& row=local_[a];auto it=std::upper_bound(row.begin(),row.end(),P{x,std::numeric_limits<I>::max()});\n\
    \        if(it!=row.begin()){--it;if(x<=it->second)return *it;}return {x,x};}\n\
    \    std::optional<I> advance(I x)const{auto it=std::upper_bound(starts_.begin(),starts_.end(),x);if(it==starts_.begin())return\
    \ {};\n        I y=upper_[std::size_t(it-starts_.begin()-1)];return y>x?std::optional<I>(y):std::nullopt;}\n\
    public:\n    SkybridgeElevatorRoutes(int n,std::span<const LiftSpan> lifts){using\
    \ namespace transport_detail;check(n>=0);size(lifts.size());local_.resize(n);\n\
    \        for(auto [a,l,r]:lifts){check(a>=0&&a<n&&l<=r);local_[a].emplace_back(l,r);}std::vector<P>ranges;\n\
    \        for(auto& row:local_){std::sort(row.begin(),row.end());std::vector<P>\
    \ v;\n            for(auto [l,r]:row){if(v.empty()||v.back().second<l)v.emplace_back(l,r);else\
    \ v.back().second=std::max(v.back().second,r);}\n            row.swap(v);ranges.insert(ranges.end(),row.begin(),row.end());}\n\
    \        std::sort(ranges.begin(),ranges.end());for(auto [l,r]:ranges){starts_.push_back(l);upper_.push_back(upper_.empty()?r:std::max(upper_.back(),r));ends_.push_back(r);}\n\
    \        std::sort(ends_.begin(),ends_.end());ends_.erase(std::unique(ends_.begin(),ends_.end()),ends_.end());int\
    \ h=size(ends_.size());\n        if(!h)return;\n        jump_.assign(std::bit_width(unsigned(h)),std::vector<int>(h));\n\
    \        for(int i=0;i<h;++i){auto y=advance(ends_[i]);jump_[0][i]=y?int(std::lower_bound(ends_.begin(),ends_.end(),*y)-ends_.begin()):i;}\n\
    \        for(std::size_t k=1;k<jump_.size();++k)for(int i=0;i<h;++i)jump_[k][i]=jump_[k-1][jump_[k-1][i]];\n\
    \    }\n    std::optional<U> travel(int a,I y,int b,I w)const{using namespace\
    \ transport_detail;check(a>=0&&std::size_t(a)<local_.size()&&b>=0&&std::size_t(b)<local_.size());\n\
    \        if(y>w){std::swap(a,b);std::swap(y,w);}U vertical=U(std::int64_t(w)-y);I\
    \ x=reach(a,y).second;\n        if(a==b&&x>=w)return vertical;\n        I goal=reach(b,w).first;if(x>=goal)return\
    \ vertical+1;\n        auto first=advance(x);if(!first)return {};U inside=1;int\
    \ i=int(std::lower_bound(ends_.begin(),ends_.end(),*first)-ends_.begin());\n \
    \       if(ends_[i]<goal){for(int k=int(jump_.size())-1;k>=0;--k){int j=jump_[k][i];if(j!=i&&ends_[j]<goal){i=j;inside+=U(1)<<k;}}\n\
    \            if(ends_[jump_[0][i]]<goal)return {};\n            ++inside;}\n \
    \       return vertical+inside+1;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkybridgeElevatorRoutes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SkybridgeElevatorRoutes.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    #include <bit>\n\nnamespace eez::daily {\nstruct LiftSpan{int building;std::int32_t\
    \ low,high;};\nclass SkybridgeElevatorRoutes{\n    using I=std::int32_t;using\
    \ U=std::uint64_t;using P=std::pair<I,I>;\n    std::vector<std::vector<P>> local_;std::vector<I>\
    \ starts_,upper_,ends_;std::vector<std::vector<int>> jump_;\n    P reach(int a,I\
    \ x)const{const auto& row=local_[a];auto it=std::upper_bound(row.begin(),row.end(),P{x,std::numeric_limits<I>::max()});\n\
    \        if(it!=row.begin()){--it;if(x<=it->second)return *it;}return {x,x};}\n\
    \    std::optional<I> advance(I x)const{auto it=std::upper_bound(starts_.begin(),starts_.end(),x);if(it==starts_.begin())return\
    \ {};\n        I y=upper_[std::size_t(it-starts_.begin()-1)];return y>x?std::optional<I>(y):std::nullopt;}\n\
    public:\n    SkybridgeElevatorRoutes(int n,std::span<const LiftSpan> lifts){using\
    \ namespace transport_detail;check(n>=0);size(lifts.size());local_.resize(n);\n\
    \        for(auto [a,l,r]:lifts){check(a>=0&&a<n&&l<=r);local_[a].emplace_back(l,r);}std::vector<P>ranges;\n\
    \        for(auto& row:local_){std::sort(row.begin(),row.end());std::vector<P>\
    \ v;\n            for(auto [l,r]:row){if(v.empty()||v.back().second<l)v.emplace_back(l,r);else\
    \ v.back().second=std::max(v.back().second,r);}\n            row.swap(v);ranges.insert(ranges.end(),row.begin(),row.end());}\n\
    \        std::sort(ranges.begin(),ranges.end());for(auto [l,r]:ranges){starts_.push_back(l);upper_.push_back(upper_.empty()?r:std::max(upper_.back(),r));ends_.push_back(r);}\n\
    \        std::sort(ends_.begin(),ends_.end());ends_.erase(std::unique(ends_.begin(),ends_.end()),ends_.end());int\
    \ h=size(ends_.size());\n        if(!h)return;\n        jump_.assign(std::bit_width(unsigned(h)),std::vector<int>(h));\n\
    \        for(int i=0;i<h;++i){auto y=advance(ends_[i]);jump_[0][i]=y?int(std::lower_bound(ends_.begin(),ends_.end(),*y)-ends_.begin()):i;}\n\
    \        for(std::size_t k=1;k<jump_.size();++k)for(int i=0;i<h;++i)jump_[k][i]=jump_[k-1][jump_[k-1][i]];\n\
    \    }\n    std::optional<U> travel(int a,I y,int b,I w)const{using namespace\
    \ transport_detail;check(a>=0&&std::size_t(a)<local_.size()&&b>=0&&std::size_t(b)<local_.size());\n\
    \        if(y>w){std::swap(a,b);std::swap(y,w);}U vertical=U(std::int64_t(w)-y);I\
    \ x=reach(a,y).second;\n        if(a==b&&x>=w)return vertical;\n        I goal=reach(b,w).first;if(x>=goal)return\
    \ vertical+1;\n        auto first=advance(x);if(!first)return {};U inside=1;int\
    \ i=int(std::lower_bound(ends_.begin(),ends_.end(),*first)-ends_.begin());\n \
    \       if(ends_[i]<goal){for(int k=int(jump_.size())-1;k>=0;--k){int j=jump_[k][i];if(j!=i&&ends_[j]<goal){i=j;inside+=U(1)<<k;}}\n\
    \            if(ends_[jump_[0][i]]<goal)return {};\n            ++inside;}\n \
    \       return vertical+inside+1;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SkybridgeElevatorRoutes.hpp
  requiredBy:
  - tests/sequence_transport/official2_05.cpp
  - tests/sequence_transport/batch2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SkybridgeElevatorRoutes.hpp
layout: document
title: "\u90E8\u5206\u9AD8\u3055\u533A\u9593\u306E\u5782\u76F4\u79FB\u52D5\u3092\u8A31\
  \u3059\u591A\u5C64\u5B8C\u5168\u30B0\u30E9\u30D5\u6700\u77ED\u8DDD\u96E2\u7167\u4F1A"
---

## 問題

同じ階なら各建物間は1分で移動可能。一部の縦区間だけを階差分の時間で昇降する設備を与え、多数の始終点対に答える。

## API

`SkybridgeElevatorRoutes(buildings,lifts)` を構築し、`travel(a,y,b,w)` で照会する。`LiftSpan{building,low,high}` は閉区間、階は `int32_t`、建物は 0 始まり。行けなければ `nullopt`。

## 計算量

建物数 $N$、設備数 $M$ に対し前処理の時間・空間 $O(N+M\log(M+1))$、照会時間 $O(\log(M+2))$。

## なぜ正しいか

同じ建物内で重なる設備は一つとして使える。低い出発階から直接届く上端を $x$、高い到着階へ直接届く下端を $y$ とする。昇降を単調にしてよいので、$x<y$ なら $x$ を含む全設備で最も高い上端を選ぶ貪欲法が乗り継ぐ設備数を最小化する。最初と最後の建物を使う分を除いた中間設備数を $k$ とすると、同一設備内で完結する場合以外は連絡橋が $k+1$ 回必要。上端から次の上端への写像を二進ダブリングする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SkybridgeElevatorRoutes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<LiftSpan> e{{0,0,3},{1,2,7},{2,6,10}};SkybridgeElevatorRoutes plan(3,e);
    assert(plan.travel(0,0,2,10)==12 && !plan.travel(0,0,1,11));
}
~~~
{% endraw %}

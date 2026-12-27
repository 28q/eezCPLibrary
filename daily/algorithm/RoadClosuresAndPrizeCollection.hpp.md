---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoadClosuresAndPrizeCollection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadClosuresAndPrizeCollection.hpp
  bundledCode: "#line 2 \"daily/algorithm/RoadClosuresAndPrizeCollection.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/RoadClosuresAndPrizeCollection.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/data-structure/SegmentTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t leaves(std::size_t\
    \ n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 6 \"daily/algorithm/RoadClosuresAndPrizeCollection.hpp\"\
    \n#include <array>\n#include <optional>\n#include <numeric>\n#line 10 \"daily/algorithm/RoadClosuresAndPrizeCollection.hpp\"\
    \n\nnamespace eez::daily {\nstruct RoadClosuresAndPrizeCollection {\n    enum\
    \ class Kind{close,collect};struct Event{Kind kind;int id;};struct Prize{std::uint32_t\
    \ value;int station;};\n    static std::vector<std::optional<Prize>> solve(std::span<const\
    \ std::uint32_t> value,std::span<const std::pair<int,int>> edges,std::span<const\
    \ Event> events){\n        using namespace transport_detail;int n=size(value.size()),m=size(edges.size()),q=size(events.size());check(n<=std::numeric_limits<int>::max()/2);\n\
    \        std::vector<char> closed(m);for(auto [u,v]:edges)check(0<=u&&u<n&&0<=v&&v<n);\n\
    \        for(auto [op,id]:events){if(op==Kind::close){check(0<=id&&id<m&&!closed[id]);closed[id]=1;}\n\
    \            else check(op==Kind::collect&&0<=id&&id<n);}\n        std::vector<std::array<int,2>>\
    \ child(n,{-1,-1});std::vector<int> top(n),node(q,-1);\n        std::iota(top.begin(),top.end(),0);UnionFind\
    \ d(n);\n        auto join=[&](int id){auto [u,v]=edges[id];u=d.leader(u);v=d.leader(v);if(u==v)return;\n\
    \            int w=size(child.size());child.push_back({top[u],top[v]});d.merge(u,v);top[d.leader(u)]=w;};\n\
    \        for(int i=0;i<m;++i)if(!closed[i])join(i);\n        for(int i=q;i-->0;){auto\
    \ [op,id]=events[i];if(op==Kind::close)join(id);else node[i]=top[d.leader(id)];}\n\
    \        std::vector<int> lo(child.size()),hi(child.size()),at;\n        for(int\
    \ s=0;s<n;++s)if(d.leader(s)==s){std::vector<std::pair<int,bool>> st{{top[s],false}};\n\
    \            while(!st.empty()){auto [u,exit]=st.back();st.pop_back();if(exit){hi[u]=size(at.size());continue;}\n\
    \                lo[u]=size(at.size());st.emplace_back(u,true);if(u<n)at.push_back(u);\n\
    \                else{st.emplace_back(child[u][1],false);st.emplace_back(child[u][0],false);}\n\
    \            }}\n        using P=std::pair<long long,int>;auto maxp=[](P a,P b){return\
    \ std::max(a,b);};const P none{-1,0};std::vector<P> base;\n        for(int u:at)base.emplace_back(value[u],-u);\n\
    \        SegmentTree<P,decltype(maxp)> tree(std::move(base),none,maxp);std::vector<std::optional<Prize>>\
    \ ans;\n        for(int u:node)if(u>=0){auto [x,k]=tree.fold(lo[u],hi[u]);if(x<0)ans.emplace_back();else{\n\
    \            ans.emplace_back(Prize{static_cast<std::uint32_t>(x),-k});tree.set(lo[-k],none);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadClosuresAndPrizeCollection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RoadClosuresAndPrizeCollection.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include \"../data-structure/SegmentTree.hpp\"\n#include <array>\n#include <optional>\n\
    #include <numeric>\n#include <utility>\n\nnamespace eez::daily {\nstruct RoadClosuresAndPrizeCollection\
    \ {\n    enum class Kind{close,collect};struct Event{Kind kind;int id;};struct\
    \ Prize{std::uint32_t value;int station;};\n    static std::vector<std::optional<Prize>>\
    \ solve(std::span<const std::uint32_t> value,std::span<const std::pair<int,int>>\
    \ edges,std::span<const Event> events){\n        using namespace transport_detail;int\
    \ n=size(value.size()),m=size(edges.size()),q=size(events.size());check(n<=std::numeric_limits<int>::max()/2);\n\
    \        std::vector<char> closed(m);for(auto [u,v]:edges)check(0<=u&&u<n&&0<=v&&v<n);\n\
    \        for(auto [op,id]:events){if(op==Kind::close){check(0<=id&&id<m&&!closed[id]);closed[id]=1;}\n\
    \            else check(op==Kind::collect&&0<=id&&id<n);}\n        std::vector<std::array<int,2>>\
    \ child(n,{-1,-1});std::vector<int> top(n),node(q,-1);\n        std::iota(top.begin(),top.end(),0);UnionFind\
    \ d(n);\n        auto join=[&](int id){auto [u,v]=edges[id];u=d.leader(u);v=d.leader(v);if(u==v)return;\n\
    \            int w=size(child.size());child.push_back({top[u],top[v]});d.merge(u,v);top[d.leader(u)]=w;};\n\
    \        for(int i=0;i<m;++i)if(!closed[i])join(i);\n        for(int i=q;i-->0;){auto\
    \ [op,id]=events[i];if(op==Kind::close)join(id);else node[i]=top[d.leader(id)];}\n\
    \        std::vector<int> lo(child.size()),hi(child.size()),at;\n        for(int\
    \ s=0;s<n;++s)if(d.leader(s)==s){std::vector<std::pair<int,bool>> st{{top[s],false}};\n\
    \            while(!st.empty()){auto [u,exit]=st.back();st.pop_back();if(exit){hi[u]=size(at.size());continue;}\n\
    \                lo[u]=size(at.size());st.emplace_back(u,true);if(u<n)at.push_back(u);\n\
    \                else{st.emplace_back(child[u][1],false);st.emplace_back(child[u][0],false);}\n\
    \            }}\n        using P=std::pair<long long,int>;auto maxp=[](P a,P b){return\
    \ std::max(a,b);};const P none{-1,0};std::vector<P> base;\n        for(int u:at)base.emplace_back(value[u],-u);\n\
    \        SegmentTree<P,decltype(maxp)> tree(std::move(base),none,maxp);std::vector<std::optional<Prize>>\
    \ ans;\n        for(int u:node)if(u>=0){auto [x,k]=tree.fold(lo[u],hi[u]);if(x<0)ans.emplace_back();else{\n\
    \            ans.emplace_back(Prize{static_cast<std::uint32_t>(x),-k});tree.set(lo[-k],none);}}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/RoadClosuresAndPrizeCollection.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoadClosuresAndPrizeCollection.hpp
layout: document
title: "\u9053\u8DEF\u306E\u9589\u9396\u4E2D\u306B\u5230\u9054\u53EF\u80FD\u306A\u6700\
  \u5927\u666F\u54C1\u3092\u4E00\u5EA6\u305A\u3064\u53D6\u308A\u51FA\u3059"
---

## 問題

廃止される道路の列と景品回収を時系列で受け取る。各回収では指定駅から届く未回収の最大価値の景品を得る。

## API

`RoadClosuresAndPrizeCollection::solve(prizes, roads, events)`。`Event{Kind::collect, 駅}` または `{Kind::close, 道路ID}`。各駅に非負価値の景品一個。同価値なら番号の小さい駅を優先。道路の閉鎖は各一本につき一回。回収順に `optional<Prize>` を返す。

## 計算量

イベント数 $Q$ のとき、時間 $O((N+M+Q)\log(N+1))$、空間 $O(N+M+Q)$。

## なぜ正しいか

時間を逆にすれば道路は追加されるだけなので、合流履歴を二分木に記録できる。回収イベントが対象にする成分はそのときの合流木の一節点。DFS 順でその下の駅は連続する。順時間で各区間から最大の景品を求め、一点を使用済みにする。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoadClosuresAndPrizeCollection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=RoadClosuresAndPrizeCollection;
    const std::vector<std::uint32_t> a{3,7}; const std::vector<std::pair<int,int>> e{{0,1}};
    const std::vector<R::Event> q{{R::Kind::collect,0},{R::Kind::close,0},{R::Kind::collect,0}};
    auto z=R::solve(a,e,q);
    assert(z[0]->value==7 && z[1]->value==3);
}
~~~
{% endraw %}

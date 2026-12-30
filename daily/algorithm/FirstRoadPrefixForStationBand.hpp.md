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
  - icon: ':warning:'
    path: daily/data-structure/UnionHistory.hpp
    title: "\u8FBA\u3092\u8FFD\u52A0\u3057\u305F\u5C65\u6B74\u306E\u9023\u7D50\u6210\
      \u5206\u3092\u8ABF\u3079\u308B (UnionHistory)"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRoadPrefixForStationBand.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstRoadPrefixForStationBand.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstRoadPrefixForStationBand.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRoadPrefixForStationBand.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionHistory.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionHistory.hpp.html\n\
    \n#include <bit>\n#line 6 \"daily/data-structure/UnionHistory.hpp\"\n#include\
    \ <optional>\n#line 9 \"daily/data-structure/UnionHistory.hpp\"\n#include <utility>\n\
    #line 11 \"daily/data-structure/UnionHistory.hpp\"\n\nnamespace eez::daily {\n\
    \n// Prefix 0 has no edges. Every attempted union consumes a prefix step.\nclass\
    \ UnionHistory {\n    int n_, attempts_;\n    std::vector<std::vector<int>> up;\n\
    \    std::vector<int> time, sizes, depth, root;\n\n    void check_vertex(int v)\
    \ const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"invalid vertex\"\
    );\n    }\n\npublic:\n    UnionHistory(int n, std::span<const std::pair<int,int>>\
    \ attempts)\n        : n_(n), attempts_(0) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative vertex count\");\n        if (n > std::numeric_limits<int>::max()/2 ||\n\
    \            attempts.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"union history too large\");\n        attempts_\
    \ = int(attempts.size());\n        std::vector<int> parent(n,-1), node(n);\n \
    \       up.emplace_back(n,-1);\n        time.assign(n,0);\n        sizes.assign(n,1);\n\
    \        for (int v=0; v<n; ++v) node[v]=v;\n        auto leader = [&](int v)\
    \ {\n            int r=v;\n            while (parent[r]>=0) r=parent[r];\n   \
    \         while (v!=r) {\n                int p=parent[v]; parent[v]=r; v=p;\n\
    \            }\n            return r;\n        };\n        for (int i=0; i<attempts_;\
    \ ++i) {\n            auto [u,v]=attempts[i];\n            check_vertex(u); check_vertex(v);\n\
    \            int a=leader(u), b=leader(v);\n            if (a==b) continue;\n\
    \            if (parent[a]>parent[b]) std::swap(a,b);\n            const int created=int(time.size());\n\
    \            up[0][node[a]]=up[0][node[b]]=created;\n            up[0].push_back(-1);\n\
    \            time.push_back(i+1);\n            parent[a]+=parent[b];\n       \
    \     parent[b]=a;\n            node[a]=created;\n            sizes.push_back(-parent[a]);\n\
    \        }\n        const int nodes=int(time.size());\n        depth.resize(nodes);\n\
    \        root.resize(nodes);\n        for (int v=nodes; v-- > 0;) {\n        \
    \    int p=up[0][v];\n            root[v]=p<0 ? v : root[p];\n            depth[v]=p<0\
    \ ? 0 : depth[p]+1;\n        }\n        const int levels=std::bit_width(unsigned(nodes));\n\
    \        for (int k=1; k<levels; ++k) {\n            up.emplace_back(nodes,-1);\n\
    \            for (int v=0; v<nodes; ++v) {\n                int p=up[k-1][v];\n\
    \                if (p>=0) up[k][v]=up[k-1][p];\n            }\n        }\n  \
    \  }\n\n    // Opaque ID: two vertices are connected at the same prefix iff equal.\n\
    \    int component(int v, int prefix) const {\n        check_vertex(v);\n    \
    \    if (prefix<0 || prefix>attempts_) throw std::out_of_range(\"invalid prefix\"\
    );\n        for (int k=int(up.size()); k-- > 0;) {\n            int p=up[k][v];\n\
    \            if (p>=0 && time[p]<=prefix) v=p;\n        }\n        return v;\n\
    \    }\n    int component_size(int v, int prefix) const {\n        return sizes[component(v,prefix)];\n\
    \    }\n    std::optional<int> first_connected(int u, int v) const {\n       \
    \ check_vertex(u); check_vertex(v);\n        if (root[u]!=root[v]) return std::nullopt;\n\
    \        if (depth[u]<depth[v]) std::swap(u,v);\n        const unsigned delta=depth[u]-depth[v];\n\
    \        for (int k=int(up.size()); k-- > 0;)\n            if ((delta>>k)&1u)\
    \ u=up[k][u];\n        if (u==v) return time[u];\n        for (int k=int(up.size());\
    \ k-- > 0;)\n            if (up[k][u]!=up[k][v]) {\n                u=up[k][u];\n\
    \                v=up[k][v];\n            }\n        return time[up[0][u]];\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/SegmentTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #line 4 \"daily/data-structure/SegmentTree.hpp\"\n#include <cstddef>\n#line 9\
    \ \"daily/data-structure/SegmentTree.hpp\"\n\nnamespace eez::daily {\nnamespace\
    \ segment_tree_detail {\ninline std::size_t leaves(std::size_t n) {\n    constexpr\
    \ auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max() / 2);\n\
    \    if (n > limit) throw std::length_error(\"segment tree size\");\n    return\
    \ std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S, class Op>\n\
    class SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n    S identity_;\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\n    void pull(I\
    \ k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void check(I l,\
    \ I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"segment\
    \ tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op op)\n\
    \        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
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
    } // namespace eez::daily\n#line 8 \"daily/algorithm/FirstRoadPrefixForStationBand.hpp\"\
    \n\nnamespace eez::daily {\nclass FirstRoadPrefixForStationBand {\n    struct\
    \ Max{long long operator()(long long a,long long b)const{return std::max(a,b);}};\n\
    \    int n;SegmentTree<long long,Max> times;\n    static std::vector<long long>\
    \ adjacent(int n,std::span<const std::pair<int,int>> e){\n        UnionHistory\
    \ h(n,e);std::vector<long long> a;for(int i=1;i<n;++i){\n            auto f=h.first_connected(i-1,i);a.push_back(f?*f:std::numeric_limits<long\
    \ long>::max());}\n        return a;\n    }\npublic:\n    FirstRoadPrefixForStationBand(int\
    \ stations,std::span<const std::pair<int,int>> e):n(stations),times(adjacent(n,e),0,Max{}){}\n\
    \    std::optional<int> first(int l,int r)const{\n        transport_detail::check(0<=l&&l<=r&&r<n);auto\
    \ x=times.fold(l,r);\n        return x==std::numeric_limits<long long>::max()?std::nullopt:std::optional<int>(int(x));\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstRoadPrefixForStationBand.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstRoadPrefixForStationBand.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionHistory.hpp\"\
    \n#include \"../data-structure/SegmentTree.hpp\"\n#include <optional>\n#include\
    \ <utility>\n\nnamespace eez::daily {\nclass FirstRoadPrefixForStationBand {\n\
    \    struct Max{long long operator()(long long a,long long b)const{return std::max(a,b);}};\n\
    \    int n;SegmentTree<long long,Max> times;\n    static std::vector<long long>\
    \ adjacent(int n,std::span<const std::pair<int,int>> e){\n        UnionHistory\
    \ h(n,e);std::vector<long long> a;for(int i=1;i<n;++i){\n            auto f=h.first_connected(i-1,i);a.push_back(f?*f:std::numeric_limits<long\
    \ long>::max());}\n        return a;\n    }\npublic:\n    FirstRoadPrefixForStationBand(int\
    \ stations,std::span<const std::pair<int,int>> e):n(stations),times(adjacent(n,e),0,Max{}){}\n\
    \    std::optional<int> first(int l,int r)const{\n        transport_detail::check(0<=l&&l<=r&&r<n);auto\
    \ x=times.fold(l,r);\n        return x==std::numeric_limits<long long>::max()?std::nullopt:std::optional<int>(int(x));\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionHistory.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FirstRoadPrefixForStationBand.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstRoadPrefixForStationBand.hpp
layout: document
title: "\u8FBA\u306E\u9806\u6B21\u8FFD\u52A0\u3067\u756A\u53F7\u533A\u9593\u306E\u5168\
  \u9802\u70B9\u304C\u9023\u7D50\u3059\u308B\u6700\u65E9\u6642\u523B"
---

## 問題

無向道路が入力順に開通する。各連続駅番号区間について、区間内の全駅が初めて同じ成分に入るまでの開通本数を答える。

## API

`FirstRoadPrefixForStationBand(n, roads)` を構築し、`first(l, r)` で **両端を含む** 0 始まりの駅番号区間を指定する。一駅なら 0、最後まで未連結なら `nullopt`。経路には区間外の駅も利用できる。

## 計算量

構築時間 $O(M\alpha(N)+N\log N)$、構築時空間 $O(N\log N)$、保存空間 $O(N)$、照会 $O(\log N)$。

## なぜ正しいか

区間全体が同じ成分にあることと、区間内のすべての隣接番号対が同じ成分にあることは同値。各隣接対の初回連結時刻を合流履歴から計算する。その区間最大が最も遅い必要開通番号になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FirstRoadPrefixForStationBand.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,2},{1,2}};
    FirstRoadPrefixForStationBand line(4,e);
    assert(line.first(0,2)==2 && !line.first(1,3));
}
~~~
{% endraw %}

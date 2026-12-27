---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/DualSegmentTree.hpp
    title: "\u53CC\u5BFE\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u9806\u5E8F\u4ED8\
      \u304D\u533A\u9593\u4F5C\u7528\u3068\u4E00\u70B9\u53D6\u5F97\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDepthSubtreeCredits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingDepthSubtreeCredits.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingDepthSubtreeCredits.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDepthSubtreeCredits.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 2 \"daily/data-structure/DualSegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DualSegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#line 9 \"daily/data-structure/SegmentTree.hpp\"\
    \n\nnamespace eez::daily {\nnamespace segment_tree_detail {\ninline std::size_t\
    \ leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/DualSegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// Range actions without an\
    \ aggregate; compose(newer, older) means newer after older.\ntemplate<class S,\
    \ class F, class Mapping, class Compose>\nclass DualSegmentTree {\n    using I\
    \ = std::size_t;\n    I base_;\n    std::vector<S> values_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<std::optional<F>>\
    \ tags_;\n\n    void cover(I k, const F& f) {\n        if (tags_[k]) tags_[k]\
    \ = compose_(f, *tags_[k]);\n        else tags_[k] = f;\n    }\n    void push(I\
    \ k) {\n        if (!tags_[k]) return;\n        cover(2 * k, *tags_[k]);\n   \
    \     cover(2 * k + 1, *tags_[k]);\n        tags_[k].reset();\n    }\n    void\
    \ edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b <= l) return;\n\
    \        if (l <= a && b <= r) { cover(k, f); return; }\n        push(k);\n  \
    \      const I m = a + (b - a) / 2;\n        edit(2 * k, a, m, l, r, f);\n   \
    \     edit(2 * k + 1, m, b, l, r, f);\n    }\n\npublic:\n    DualSegmentTree(std::vector<S>\
    \ a, Mapping mapping, Compose compose)\n        : base_(segment_tree_detail::leaves(a.size())),\
    \ values_(std::move(a)),\n          map_(std::move(mapping)), compose_(std::move(compose)),\
    \ tags_(2 * base_) {}\n\n    I size() const noexcept { return values_.size();\
    \ }\n    void apply(I l, I r, const F& f) {\n        if (l > r || r > size())\
    \ throw std::out_of_range(\"dual segment tree range\");\n        if (l != r) edit(1,\
    \ 0, base_, l, r, f);\n    }\n    S get(I i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"dual segment tree index\");\n        S value = values_[i];\n\
    \        for (I k = base_ + i; k; k >>= 1)\n            if (tags_[k]) value =\
    \ map_(*tags_[k], value);\n        return value;\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= size()) throw std::out_of_range(\"dual segment tree index\"\
    );\n        const I k = base_ + i;\n        for (auto depth = std::bit_width(base_)\
    \ - 1; depth; --depth) push(k >> depth);\n        tags_[k].reset();\n        values_[i]\
    \ = std::move(value);\n    }\n};\n\n\ntemplate<class F, class S, class Mapping,\
    \ class Compose>\nauto make_dual_segment_tree(std::vector<S> a, Mapping mapping,\
    \ Compose compose) {\n    return DualSegmentTree<S, F, Mapping, Compose>(std::move(a),\
    \ std::move(mapping), std::move(compose));\n}\n\n} // namespace eez::daily\n#line\
    \ 5 \"daily/algorithm/AlternatingDepthSubtreeCredits.hpp\"\n#include <functional>\n\
    \nnamespace eez::daily {\nclass AlternatingDepthSubtreeCredits {\n    using S=long\
    \ long;transport_detail::Tree t;transport_detail::Preorder po;\n    DualSegmentTree<S,S,std::plus<S>,std::plus<S>>\
    \ delta;std::vector<std::int32_t> base;int updates=0;\n    void valid(int v)const{transport_detail::check(0<=v&&v<t.n);}\n\
    public:\n    AlternatingDepthSubtreeCredits(std::span<const int> p,std::span<const\
    \ std::int32_t> init):t(p),po(t),\n        delta(std::vector<S>(p.size()),std::plus<S>{},std::plus<S>{}),base(init.begin(),init.end()){transport_detail::check(base.size()==p.size());}\n\
    \    void add(int u,std::int32_t x){valid(u);if(updates==std::numeric_limits<int>::max())throw\
    \ std::length_error(\"subtree credit updates\");\n        ++updates;delta.apply(po.first[u],po.past[u],t.depth[u]%2?-S(x):S(x));}\n\
    \    S get(int u)const{valid(u);S x=delta.get(po.first[u]);return base[u]+(t.depth[u]%2?-x:x);}\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingDepthSubtreeCredits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingDepthSubtreeCredits.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include \"../data-structure/DualSegmentTree.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass AlternatingDepthSubtreeCredits\
    \ {\n    using S=long long;transport_detail::Tree t;transport_detail::Preorder\
    \ po;\n    DualSegmentTree<S,S,std::plus<S>,std::plus<S>> delta;std::vector<std::int32_t>\
    \ base;int updates=0;\n    void valid(int v)const{transport_detail::check(0<=v&&v<t.n);}\n\
    public:\n    AlternatingDepthSubtreeCredits(std::span<const int> p,std::span<const\
    \ std::int32_t> init):t(p),po(t),\n        delta(std::vector<S>(p.size()),std::plus<S>{},std::plus<S>{}),base(init.begin(),init.end()){transport_detail::check(base.size()==p.size());}\n\
    \    void add(int u,std::int32_t x){valid(u);if(updates==std::numeric_limits<int>::max())throw\
    \ std::length_error(\"subtree credit updates\");\n        ++updates;delta.apply(po.first[u],po.past[u],t.depth[u]%2?-S(x):S(x));}\n\
    \    S get(int u)const{valid(u);S x=delta.get(po.first[u]);return base[u]+(t.depth[u]%2?-x:x);}\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/DualSegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingDepthSubtreeCredits.hpp
  requiredBy:
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingDepthSubtreeCredits.hpp
layout: document
title: "\u914D\u9001\u6728\u306E\u4E0B\u6D41\u3067\u4E16\u4EE3\u3054\u3068\u306B\u5897\
  \u6E1B\u304C\u53CD\u8EE2\u3059\u308B\u52A0\u7B97"
---

## 問題

木のある駅に与えた増分を下流へ伝え、親子を一段下るたびに増減の符号を逆にする。更新の合間に各駅の現在量を答える。

## API

`AlternatingDepthSubtreeCredits(parent,initial)`、`add(v,x)`、`get(v)`。初期値・増分は符号付き 32 bit、結果は符号付き 64 bit。64 bit の蓄積を保証するため、更新回数は最大 $2^{31}-1$。

## 計算量

構築 $O(N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

## なぜ正しいか

値を $(-1)^{\mathrm{depth}}$ 倍して扱うと、祖先からの交互符号の加算は、部分木全体への一定加算に変わる。DFS 順の連続区間に遅延加算し、照会駅の深さに応じて符号を戻す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingDepthSubtreeCredits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    AlternatingDepthSubtreeCredits net(std::vector<int>{-1,0,1},std::vector<std::int32_t>{2,3,4});
    net.add(0,5); net.add(1,2);
    assert(net.get(0)==7 && net.get(1)==0 && net.get(2)==7);
}
~~~
{% endraw %}

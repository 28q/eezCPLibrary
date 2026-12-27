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
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_21.cpp
    title: tests/sequence_transport/batch2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_21.cpp
    title: tests/sequence_transport/official2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PreorderBandNearestLeaf.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreorderBandNearestLeaf.hpp
  bundledCode: "#line 2 \"daily/algorithm/PreorderBandNearestLeaf.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PreorderBandNearestLeaf.hpp.html\n\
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
    };\n}\n#line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/LazySegmentTree.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\n\n// compose(newer, older) applies\
    \ older first, then newer.\ntemplate<class S, class F, class Op, class Mapping,\
    \ class Compose>\nclass LazySegmentTree {\n    using I = std::size_t;\n    I n_,\
    \ base_;\n    S identity_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Mapping map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<S>\
    \ tree_;\n    std::vector<std::optional<F>> lazy_;\n\n    void pull(I k) { tree_[k]\
    \ = op_(tree_[2 * k], tree_[2 * k + 1]); }\n    void cover(I k, const F& f) {\n\
    \        tree_[k] = map_(f, tree_[k]);\n        if (k < base_) {\n           \
    \ if (lazy_[k]) lazy_[k] = compose_(f, *lazy_[k]);\n            else lazy_[k]\
    \ = f;\n        }\n    }\n    void push(I k) {\n        if (!lazy_[k]) return;\n\
    \        cover(2 * k, *lazy_[k]);\n        cover(2 * k + 1, *lazy_[k]);\n    \
    \    lazy_[k].reset();\n    }\n    void check(I l, I r) const {\n        if (l\
    \ > r || r > n_) throw std::out_of_range(\"lazy segment tree range\");\n    }\n\
    \    void edit(I k, I a, I b, I l, I r, const F& f) {\n        if (r <= a || b\
    \ <= l) return;\n        if (l <= a && b <= r) { cover(k, f); return; }\n    \
    \    push(k);\n        const I m = a + (b - a) / 2;\n        edit(2 * k, a, m,\
    \ l, r, f);\n        edit(2 * k + 1, m, b, l, r, f);\n        pull(k);\n    }\n\
    \    S query(I k, I a, I b, I l, I r) {\n        if (r <= a || b <= l) return\
    \ identity_;\n        if (l <= a && b <= r) return tree_[k];\n        push(k);\n\
    \        const I m = a + (b - a) / 2;\n        S left = query(2 * k, a, m, l,\
    \ r);\n        return op_(left, query(2 * k + 1, m, b, l, r));\n    }\n    I leaf(I\
    \ i) {\n        for (I k = 1, a = 0, b = base_; k < base_;) {\n            push(k);\n\
    \            const I m = a + (b - a) / 2;\n            if (i < m) { k *= 2; b\
    \ = m; }\n            else { k = 2 * k + 1; a = m; }\n        }\n        return\
    \ base_ + i;\n    }\n    template<bool Forward, class Pred>\n    std::optional<I>\
    \ search(I k, I a, I b, I cut, S& acc, const Pred& ok) {\n        if constexpr\
    \ (Forward) { if (b <= cut || a >= n_) return std::nullopt; }\n        else {\
    \ if (a >= cut) return std::nullopt; }\n        if ((Forward && cut <= a && b\
    \ <= n_) || (!Forward && b <= cut)) {\n            S next = Forward ? op_(acc,\
    \ tree_[k]) : op_(tree_[k], acc);\n            if (ok(next)) { acc = std::move(next);\
    \ return std::nullopt; }\n            if (b - a == 1) return Forward ? a : b;\n\
    \        }\n        push(k);\n        const I m = a + (b - a) / 2;\n        if\
    \ constexpr (Forward) {\n            if (auto z = search<true>(2 * k, a, m, cut,\
    \ acc, ok)) return z;\n            return search<true>(2 * k + 1, m, b, cut, acc,\
    \ ok);\n        } else {\n            if (auto z = search<false>(2 * k + 1, m,\
    \ b, cut, acc, ok)) return z;\n            return search<false>(2 * k, a, m, cut,\
    \ acc, ok);\n        }\n    }\n\npublic:\n    LazySegmentTree(I n, S identity,\
    \ Op op, Mapping mapping, Compose compose)\n        : n_(n), base_(segment_tree_detail::leaves(n)),\
    \ identity_(std::move(identity)),\n          op_(std::move(op)), map_(std::move(mapping)),\
    \ compose_(std::move(compose)),\n          tree_(2 * base_, identity_), lazy_(base_)\
    \ {}\n    LazySegmentTree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose)\n        : LazySegmentTree(a.size(), std::move(identity), std::move(op),\n\
    \                          std::move(mapping), std::move(compose)) {\n       \
    \ for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n        for\
    \ (I k = base_; --k;) pull(k);\n    }\n    I size() const noexcept { return n_;\
    \ }\n    S get(I i) {\n        if (i >= n_) throw std::out_of_range(\"lazy segment\
    \ tree index\");\n        return tree_[leaf(i)];\n    }\n    void set(I i, S value)\
    \ {\n        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\"\
    );\n        I k = leaf(i);\n        tree_[k] = std::move(value);\n        while\
    \ (k >>= 1) pull(k);\n    }\n    void apply(I l, I r, const F& f) { check(l, r);\
    \ if (l != r) edit(1, 0, base_, l, r, f); }\n    void apply(I i, const F& f) {\n\
    \        if (i >= n_) throw std::out_of_range(\"lazy segment tree index\");\n\
    \        apply(i, i + 1, f);\n    }\n    S fold(I l, I r) { check(l, r); return\
    \ l == r ? identity_ : query(1, 0, base_, l, r); }\n    S all_fold() const { return\
    \ tree_[1]; }\n    template<class Pred>\n    I max_right(I l, Pred ok) {\n   \
    \     check(l, n_);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    lazy segment tree predicate\");\n        S acc = identity_;\n        return search<true>(1,\
    \ 0, base_, l, acc, ok).value_or(n_);\n    }\n    template<class Pred>\n    I\
    \ min_left(I r, Pred ok) {\n        check(0, r);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"lazy segment tree predicate\");\n        S acc\
    \ = identity_;\n        return search<false>(1, 0, base_, r, acc, ok).value_or(0);\n\
    \    }\n};\n\n\ntemplate<class F, class S, class Op, class Mapping, class Compose>\n\
    auto make_lazy_segment_tree(std::vector<S> a, S identity, Op op, Mapping mapping,\
    \ Compose compose) {\n    return LazySegmentTree<S, F, Op, Mapping, Compose>(std::move(a),\
    \ std::move(identity),\n        std::move(op), std::move(mapping), std::move(compose));\n\
    }\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/PreorderBandNearestLeaf.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nstruct PreorderLeafQuery{int\
    \ station,first,past;};\ninline std::vector<std::optional<std::pair<std::int64_t,int>>>\
    \ preorder_band_nearest_leaf(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ length,const std::vector<PreorderLeafQuery>& queries){\n    using namespace\
    \ transport_detail;Tree t(p);Preorder e(t);check(p.size()==length.size());int\
    \ count=size(queries.size());using I=std::int64_t;using S=std::pair<I,int>;S none{std::numeric_limits<I>::max(),-1};\n\
    \    std::vector<I> depth(t.n);std::vector<S> leaves(t.n,none);for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+length[v];if(t.child[v].empty())leaves[e.first[v]]={depth[v],v};}\n\
    \    auto op=[](S a,S b){return std::min(a,b);};auto map=[](I z,S a){if(a.second>=0)a.first+=z;return\
    \ a;};std::plus<I> compose;\n    LazySegmentTree<S,I,decltype(op),decltype(map),decltype(compose)>\
    \ seg(std::move(leaves),none,op,map,compose);\n    std::vector<std::vector<int>>\
    \ ask(t.n);for(int i=0;i<count;++i){auto[v,l,r]=queries[i];check(v>=0 && v<t.n\
    \ && l>=0 && l<=r && r<=t.n);ask[v].push_back(i);}\n    std::vector<std::optional<S>>\
    \ ans(count);\n    auto move=[&](int v,I d){seg.apply(0,e.first[v],d);seg.apply(e.first[v],e.past[v],-d);seg.apply(e.past[v],t.n,d);};\n\
    \    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();\n\
    \        if(out){if(p[v]>=0)move(v,-I(length[v]));continue;}if(p[v]>=0)move(v,length[v]);\n\
    \        for(int i:ask[v]){auto z=seg.fold(queries[i].first,queries[i].past);if(z.second>=0)ans[i]=z;}\n\
    \        st.emplace_back(v,true);for(int u:t.child[v])st.emplace_back(u,false);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreorderBandNearestLeaf.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PreorderBandNearestLeaf.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include \"../data-structure/LazySegmentTree.hpp\"\
    \n#include <optional>\n#include <functional>\n\nnamespace eez::daily {\nstruct\
    \ PreorderLeafQuery{int station,first,past;};\ninline std::vector<std::optional<std::pair<std::int64_t,int>>>\
    \ preorder_band_nearest_leaf(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ length,const std::vector<PreorderLeafQuery>& queries){\n    using namespace\
    \ transport_detail;Tree t(p);Preorder e(t);check(p.size()==length.size());int\
    \ count=size(queries.size());using I=std::int64_t;using S=std::pair<I,int>;S none{std::numeric_limits<I>::max(),-1};\n\
    \    std::vector<I> depth(t.n);std::vector<S> leaves(t.n,none);for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+length[v];if(t.child[v].empty())leaves[e.first[v]]={depth[v],v};}\n\
    \    auto op=[](S a,S b){return std::min(a,b);};auto map=[](I z,S a){if(a.second>=0)a.first+=z;return\
    \ a;};std::plus<I> compose;\n    LazySegmentTree<S,I,decltype(op),decltype(map),decltype(compose)>\
    \ seg(std::move(leaves),none,op,map,compose);\n    std::vector<std::vector<int>>\
    \ ask(t.n);for(int i=0;i<count;++i){auto[v,l,r]=queries[i];check(v>=0 && v<t.n\
    \ && l>=0 && l<=r && r<=t.n);ask[v].push_back(i);}\n    std::vector<std::optional<S>>\
    \ ans(count);\n    auto move=[&](int v,I d){seg.apply(0,e.first[v],d);seg.apply(e.first[v],e.past[v],-d);seg.apply(e.past[v],t.n,d);};\n\
    \    std::vector<std::pair<int,bool>> st{{t.root,false}};while(!st.empty()){auto[v,out]=st.back();st.pop_back();\n\
    \        if(out){if(p[v]>=0)move(v,-I(length[v]));continue;}if(p[v]>=0)move(v,length[v]);\n\
    \        for(int i:ask[v]){auto z=seg.fold(queries[i].first,queries[i].past);if(z.second>=0)ans[i]=z;}\n\
    \        st.emplace_back(v,true);for(int u:t.child[v])st.emplace_back(u,false);}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PreorderBandNearestLeaf.hpp
  requiredBy:
  - tests/sequence_transport/batch2_21.cpp
  - tests/sequence_transport/official2_21.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PreorderBandNearestLeaf.hpp
layout: document
title: "\u6DF1\u3055\u512A\u5148\u756A\u53F7\u306E\u7BC4\u56F2\u3092\u6307\u5B9A\u3057\
  \u305F\u6700\u5BC4\u308A\u7D42\u7AEF\u99C5"
---

## 問題

重み付き木と駅・範囲の問い合わせに対し、指定駅から深さ優先番号が範囲内の葉までの最短距離を求める。

## API

`preorder_band_nearest_leaf(parent, length, queries)`。`query=(駅, l, r)` の範囲は子の番号昇順の DFS 初訪問順における半開区間 $[l,r)$。葉は子のない駅。根が唯一の駅なら根も葉。

## 計算量

時間 $O((N+Q)\log N)$、空間 $O(N+Q)$。

## なぜ正しいか

現在の駅から全葉までの距離を DFS 番号順に保持する。親から子へ移ると、その子の部分木の葉への距離は辺長だけ減り、それ以外では同じだけ増える。部分木は番号の連続区間なので、区間加算と区間最小で距離と駅を同時に求められる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PreorderBandNearestLeaf.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=preorder_band_nearest_leaf({-1,0,0},{0,2,6},{{1,2,3},{0,0,1}});
    assert(r[0] && r[0]->first==8 && r[0]->second==2 && !r[1]);
}
~~~
{% endraw %}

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
    path: tests/sequence_transport/batch2_25.cpp
    title: tests/sequence_transport/batch2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_25.cpp
    title: tests/sequence_transport/official2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EditableDownwardAndDepotRoads.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableDownwardAndDepotRoads.hpp
  bundledCode: "#line 2 \"daily/algorithm/EditableDownwardAndDepotRoads.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/EditableDownwardAndDepotRoads.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/EditableDownwardAndDepotRoads.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass EditableDownwardAndDepotRoads{\n\
    \    using I=std::int64_t;struct S{I depth,key;};struct Min{S operator()(S a,S\
    \ b) const{return {std::min(a.depth,b.depth),std::min(a.key,b.key)};}};\n    static\
    \ constexpr I inf=std::numeric_limits<I>::max();\n    struct Add{S operator()(I\
    \ d,S a) const{if(a.depth!=inf)a.depth+=d;if(a.key!=inf)a.key+=d;return a;}};\n\
    \    using Seg=LazySegmentTree<S,I,Min,Add,std::plus<I>>;transport_detail::Tree\
    \ tree_;transport_detail::Preorder order_;std::vector<std::uint32_t> down_,back_;Seg\
    \ seg_;\n    void check_node(int v) const{transport_detail::check(v>=0 && v<tree_.n);}\n\
    \    static Seg make(const transport_detail::Tree& t,const transport_detail::Preorder&\
    \ e,const std::vector<int>& p,const std::vector<std::uint32_t>& w,const std::vector<std::uint32_t>&\
    \ b){\n        transport_detail::check(p.size()==w.size() && p.size()==b.size());std::vector<I>\
    \ depth(p.size());std::vector<S> init(p.size());\n        for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+w[v];init[e.first[v]]={depth[v],depth[v]+(p[v]<0?0:b[v])};}return\
    \ Seg(std::move(init),{inf,inf},Min{},Add{},std::plus<I>{});}\npublic:\n    EditableDownwardAndDepotRoads(const\
    \ std::vector<int>& p,std::vector<std::uint32_t> down,std::vector<std::uint32_t>\
    \ back):tree_(p),order_(tree_),down_(std::move(down)),back_(std::move(back)),seg_(make(tree_,order_,p,down_,back_)){}\n\
    \    void set_down(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);seg_.apply(order_.first[v],order_.past[v],I(fee)-down_[v]);down_[v]=fee;}\n\
    \    void set_back(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);I\
    \ depth=seg_.get(order_.first[v]).depth;seg_.set(order_.first[v],{depth,depth+fee});back_[v]=fee;}\n\
    \    std::uint64_t fare(int s,int t){check_node(s);check_node(t);I x=seg_.get(order_.first[s]).depth,y=seg_.get(order_.first[t]).depth;\n\
    \        if(order_.contains(s,t))return static_cast<std::uint64_t>(y-x);\n   \
    \     return static_cast<std::uint64_t>(seg_.fold(order_.first[s],order_.past[s]).key-x)+static_cast<std::uint64_t>(y);}\n\
    };\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableDownwardAndDepotRoads.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EditableDownwardAndDepotRoads.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n#include \"../data-structure/LazySegmentTree.hpp\"\
    \n#include <functional>\n\nnamespace eez::daily {\nclass EditableDownwardAndDepotRoads{\n\
    \    using I=std::int64_t;struct S{I depth,key;};struct Min{S operator()(S a,S\
    \ b) const{return {std::min(a.depth,b.depth),std::min(a.key,b.key)};}};\n    static\
    \ constexpr I inf=std::numeric_limits<I>::max();\n    struct Add{S operator()(I\
    \ d,S a) const{if(a.depth!=inf)a.depth+=d;if(a.key!=inf)a.key+=d;return a;}};\n\
    \    using Seg=LazySegmentTree<S,I,Min,Add,std::plus<I>>;transport_detail::Tree\
    \ tree_;transport_detail::Preorder order_;std::vector<std::uint32_t> down_,back_;Seg\
    \ seg_;\n    void check_node(int v) const{transport_detail::check(v>=0 && v<tree_.n);}\n\
    \    static Seg make(const transport_detail::Tree& t,const transport_detail::Preorder&\
    \ e,const std::vector<int>& p,const std::vector<std::uint32_t>& w,const std::vector<std::uint32_t>&\
    \ b){\n        transport_detail::check(p.size()==w.size() && p.size()==b.size());std::vector<I>\
    \ depth(p.size());std::vector<S> init(p.size());\n        for(int v:t.order){if(p[v]>=0)depth[v]=depth[p[v]]+w[v];init[e.first[v]]={depth[v],depth[v]+(p[v]<0?0:b[v])};}return\
    \ Seg(std::move(init),{inf,inf},Min{},Add{},std::plus<I>{});}\npublic:\n    EditableDownwardAndDepotRoads(const\
    \ std::vector<int>& p,std::vector<std::uint32_t> down,std::vector<std::uint32_t>\
    \ back):tree_(p),order_(tree_),down_(std::move(down)),back_(std::move(back)),seg_(make(tree_,order_,p,down_,back_)){}\n\
    \    void set_down(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);seg_.apply(order_.first[v],order_.past[v],I(fee)-down_[v]);down_[v]=fee;}\n\
    \    void set_back(int v,std::uint32_t fee){check_node(v);transport_detail::check(v!=tree_.root);I\
    \ depth=seg_.get(order_.first[v]).depth;seg_.set(order_.first[v],{depth,depth+fee});back_[v]=fee;}\n\
    \    std::uint64_t fare(int s,int t){check_node(s);check_node(t);I x=seg_.get(order_.first[s]).depth,y=seg_.get(order_.first[t]).depth;\n\
    \        if(order_.contains(s,t))return static_cast<std::uint64_t>(y-x);\n   \
    \     return static_cast<std::uint64_t>(seg_.fold(order_.first[s],order_.past[s]).key-x)+static_cast<std::uint64_t>(y);}\n\
    };\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/EditableDownwardAndDepotRoads.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EditableDownwardAndDepotRoads.hpp
layout: document
title: "\u6728\u306E\u4E0B\u964D\u8FBA\u3068\u5404\u9802\u70B9\u304B\u3089\u6839\u3078\
  \u306E\u8FBA\u306E\u91CD\u307F\u66F4\u65B0\u30FB\u6700\u77ED\u8DEF"
---

## 問題

木の辺は親から子へ一方通行で、各非根駅から根に戻る専用道路もある。運賃の変更と任意二駅間の最短旅費を処理する。

## API

`EditableDownwardAndDepotRoads(parent,down,back)`。親から子への料金は `set_down(child,cost)`、子から根への直通料金は `set_back(child,cost)` で変更する。`fare(s,t)` は 64 bit 非負費用。根自身の料金は無視する。

## 計算量

構築時間・空間 $O(N)$、更新・問い合わせ各 $O(\log N)$。

## なぜ正しいか

下るだけで目的地に着く場合は親からの根距離の差。根に戻る場合は、出発駅 $s$ の子孫 $z$ まで下り、専用路で根へ戻り、目的地まで下れば十分である。$d(z)+back(z)$ の部分木最小値を保持する。親辺の更新は部分木の根距離一括加算、帰還路の更新は一点更新になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EditableDownwardAndDepotRoads.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    EditableDownwardAndDepotRoads q({-1,0,0},{0,3,7},{0,2,4});
    assert(q.fare(1,2)==9);q.set_back(1,1);assert(q.fare(1,2)==8);
}
~~~
{% endraw %}

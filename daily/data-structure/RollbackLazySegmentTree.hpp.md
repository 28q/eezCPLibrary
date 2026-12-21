---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_advanced_range_maps.cpp
    title: tests/daily_advanced_range_maps.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLazySegmentTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackLazySegmentTree.hpp
  bundledCode: "#line 2 \"daily/data-structure/RollbackLazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLazySegmentTree.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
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
    } // namespace eez::daily\n#line 5 \"daily/data-structure/RollbackLazySegmentTree.hpp\"\
    \n#include <optional>\n#line 9 \"daily/data-structure/RollbackLazySegmentTree.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T,class Action,class Op,class Map,class\
    \ Compose>\nclass RollbackLazySegmentTree {\n    using S=std::size_t;\n    using\
    \ Tag=std::optional<Action>;\n    struct Node {T value;Tag pending;};\n    struct\
    \ Change {S p;Node old;};\n    S n_,base_;\n    T id_;\n    [[no_unique_address]]\
    \ Op op_;\n    [[no_unique_address]] Map map_;\n    [[no_unique_address]] Compose\
    \ compose_;\n    std::vector<Node> tree_;\n    std::vector<Change> log_;\n\n \
    \   void check(S l,S r) const {if(l>r||r>n_)throw std::out_of_range(\"RollbackLazySegmentTree\
    \ range\");}\n    Tag join(const Tag& newer,const Tag& older) const {\n      \
    \  return newer&&older ? Tag(compose_(*newer,*older)) : (newer?newer:older);\n\
    \    }\n    void save(S p){log_.push_back({p,tree_[p]});}\n    void cover(S p,S\
    \ len,const Action& f) {\n        auto& a=tree_[p];save(p);\n        a.value=map_(f,a.value,len);\n\
    \        if(len>1)a.pending=join(Tag(f),a.pending);\n    }\n    void push(S p,S\
    \ left,S right) {\n        if(!tree_[p].pending)return;\n        const auto f=*tree_[p].pending;\n\
    \        cover(p*2,left,f);cover(p*2+1,right,f);\n        save(p);tree_[p].pending.reset();\n\
    \    }\n    void pull(S p){save(p);tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);}\n\
    \    void edit(S p,S l,S r,S a,S b,const Action& f){\n        if(r<=a||b<=l)return;\n\
    \        if(a<=l&&r<=b){cover(p,r-l,f);return;}\n        S m=l+(r-l)/2;push(p,m-l,r-m);\n\
    \        edit(p*2,l,m,a,b,f);edit(p*2+1,m,r,a,b,f);pull(p);\n    }\n    void assign(S\
    \ p,S l,S r,S i,const T& value){\n        if(r-l==1){save(p);tree_[p].value=value;return;}\n\
    \        S m=l+(r-l)/2;push(p,m-l,r-m);\n        if(i<m)assign(p*2,l,m,i,value);\n\
    \        else assign(p*2+1,m,r,i,value);\n        pull(p);\n    }\n    T read(S\
    \ p,S l,S r,S a,S b,const Tag& carry) const {\n        if(r<=a||b<=l)return id_;\n\
    \        const auto& x=tree_[p];\n        if(a<=l&&r<=b)return carry?map_(*carry,x.value,r-l):x.value;\n\
    \        auto tag=join(carry,x.pending);\n        S m=l+(r-l)/2;\n        return\
    \ op_(read(p*2,l,m,a,b,tag),read(p*2+1,m,r,a,b,tag));\n    }\n\npublic:\n    using\
    \ Snapshot=S;\n    RollbackLazySegmentTree(const std::vector<T>& a,T id,Op op,Map\
    \ map,Compose compose)\n        :n_(a.size()),base_(segment_tree_detail::leaves(n_)),id_(std::move(id)),\n\
    \         op_(std::move(op)),map_(std::move(map)),compose_(std::move(compose)),tree_(2*base_,Node{id_,std::nullopt}){\n\
    \        for(S i=0;i<n_;++i)tree_[base_+i].value=a[i];\n        for(S p=base_;--p;)tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);\n\
    \    }\n    S size() const{return n_;}\n    Snapshot snapshot() const{return log_.size();}\n\
    \    void rollback(Snapshot s){\n        if(s>log_.size())throw std::out_of_range(\"\
    RollbackLazySegmentTree snapshot\");\n        while(log_.size()>s){\n        \
    \    auto& u=log_.back();tree_[u.p]=std::move(u.old);log_.pop_back();\n      \
    \  }\n    }\n    void discard_history(){std::vector<Change>().swap(log_);}\n \
    \   void apply(S l,S r,const Action& f){check(l,r);if(l<r)edit(1,0,base_,l,r,f);}\n\
    \    void set(S i,const T& value){\n        if(i>=n_)throw std::out_of_range(\"\
    RollbackLazySegmentTree point\");\n        assign(1,0,base_,i,value);\n    }\n\
    \    T fold(S l,S r) const {check(l,r);return l==r?id_:read(1,0,base_,l,r,std::nullopt);}\n\
    \    T all_fold() const {return tree_[1].value;}\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RollbackLazySegmentTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/RollbackLazySegmentTree.hpp.html\n\
    #include \"SegmentTree.hpp\"\n#include <cstddef>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \ntemplate<class T,class Action,class Op,class Map,class Compose>\nclass RollbackLazySegmentTree\
    \ {\n    using S=std::size_t;\n    using Tag=std::optional<Action>;\n    struct\
    \ Node {T value;Tag pending;};\n    struct Change {S p;Node old;};\n    S n_,base_;\n\
    \    T id_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]] Map\
    \ map_;\n    [[no_unique_address]] Compose compose_;\n    std::vector<Node> tree_;\n\
    \    std::vector<Change> log_;\n\n    void check(S l,S r) const {if(l>r||r>n_)throw\
    \ std::out_of_range(\"RollbackLazySegmentTree range\");}\n    Tag join(const Tag&\
    \ newer,const Tag& older) const {\n        return newer&&older ? Tag(compose_(*newer,*older))\
    \ : (newer?newer:older);\n    }\n    void save(S p){log_.push_back({p,tree_[p]});}\n\
    \    void cover(S p,S len,const Action& f) {\n        auto& a=tree_[p];save(p);\n\
    \        a.value=map_(f,a.value,len);\n        if(len>1)a.pending=join(Tag(f),a.pending);\n\
    \    }\n    void push(S p,S left,S right) {\n        if(!tree_[p].pending)return;\n\
    \        const auto f=*tree_[p].pending;\n        cover(p*2,left,f);cover(p*2+1,right,f);\n\
    \        save(p);tree_[p].pending.reset();\n    }\n    void pull(S p){save(p);tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);}\n\
    \    void edit(S p,S l,S r,S a,S b,const Action& f){\n        if(r<=a||b<=l)return;\n\
    \        if(a<=l&&r<=b){cover(p,r-l,f);return;}\n        S m=l+(r-l)/2;push(p,m-l,r-m);\n\
    \        edit(p*2,l,m,a,b,f);edit(p*2+1,m,r,a,b,f);pull(p);\n    }\n    void assign(S\
    \ p,S l,S r,S i,const T& value){\n        if(r-l==1){save(p);tree_[p].value=value;return;}\n\
    \        S m=l+(r-l)/2;push(p,m-l,r-m);\n        if(i<m)assign(p*2,l,m,i,value);\n\
    \        else assign(p*2+1,m,r,i,value);\n        pull(p);\n    }\n    T read(S\
    \ p,S l,S r,S a,S b,const Tag& carry) const {\n        if(r<=a||b<=l)return id_;\n\
    \        const auto& x=tree_[p];\n        if(a<=l&&r<=b)return carry?map_(*carry,x.value,r-l):x.value;\n\
    \        auto tag=join(carry,x.pending);\n        S m=l+(r-l)/2;\n        return\
    \ op_(read(p*2,l,m,a,b,tag),read(p*2+1,m,r,a,b,tag));\n    }\n\npublic:\n    using\
    \ Snapshot=S;\n    RollbackLazySegmentTree(const std::vector<T>& a,T id,Op op,Map\
    \ map,Compose compose)\n        :n_(a.size()),base_(segment_tree_detail::leaves(n_)),id_(std::move(id)),\n\
    \         op_(std::move(op)),map_(std::move(map)),compose_(std::move(compose)),tree_(2*base_,Node{id_,std::nullopt}){\n\
    \        for(S i=0;i<n_;++i)tree_[base_+i].value=a[i];\n        for(S p=base_;--p;)tree_[p].value=op_(tree_[p*2].value,tree_[p*2+1].value);\n\
    \    }\n    S size() const{return n_;}\n    Snapshot snapshot() const{return log_.size();}\n\
    \    void rollback(Snapshot s){\n        if(s>log_.size())throw std::out_of_range(\"\
    RollbackLazySegmentTree snapshot\");\n        while(log_.size()>s){\n        \
    \    auto& u=log_.back();tree_[u.p]=std::move(u.old);log_.pop_back();\n      \
    \  }\n    }\n    void discard_history(){std::vector<Change>().swap(log_);}\n \
    \   void apply(S l,S r,const Action& f){check(l,r);if(l<r)edit(1,0,base_,l,r,f);}\n\
    \    void set(S i,const T& value){\n        if(i>=n_)throw std::out_of_range(\"\
    RollbackLazySegmentTree point\");\n        assign(1,0,base_,i,value);\n    }\n\
    \    T fold(S l,S r) const {check(l,r);return l==r?id_:read(1,0,base_,l,r,std::nullopt);}\n\
    \    T all_fold() const {return tree_[1].value;}\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/RollbackLazySegmentTree.hpp
  requiredBy:
  - tests/daily_advanced_range_maps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/RollbackLazySegmentTree.hpp
layout: document
title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\u306E\u7BC4\u56F2\u66F4\u65B0\
  \u3092\u5DFB\u304D\u623B\u3059"
---

区間作用と点代入の途中で状態を保存する操作が与えられる。その時点に巻き戻した後も、指定区間を順序どおり集約する。

## API

- `RollbackLazySegmentTree(a,id,op,map,compose)`：初期列から構築。 `map(f,x,len)` は長さ `len` の集約値への作用。
- `compose(newer,older)`：古い作用の後に新しい作用を行う合成。結合・写像・合成は `const` からも呼び出せること。長さ付きの適切な作用で、任意の集約 $x,y$ とその長さ $a,b$ について
  `map(f,op(x,y),a+b)` が `op(map(f,x,a),map(f,y,b))` と一致すること。
- `apply(l,r,f)` / `set(i,value)`：半開区間への作用と点代入。
- `fold(l,r)` / `all_fold()`：順序どおりの集約。空区間は単位元、照会は `const` で履歴を増やしません。
  `size()` は列長。
- `snapshot()`：戻り先を取得。`rollback(s)`：その時点以降の変更を逆順に戻す。
- `discard_history()`：現在値を保ったまま古い履歴と領域を破棄する。

スナップショットの値は内部の履歴件数で、版番号ではありません。
呼び出し側で数値を組み立てず、現在の枝で得た `snapshot()` の値だけを使います。
巻き戻しで捨てた枝や `discard_history()` より前の状態は、同じ履歴件数になっても復元できません。

## 計算量

長さ $N$ で構築と木の領域は $O(N)$、更新は償却 $O(\log N)$、照会は $O(\log N)$（$N\ge2$）。
履歴の追加領域は最後の破棄以降に保持した最大の履歴件数 $H$ に対して $O(H)$。
巻き戻しは復元した履歴項目数に比例し、確保容量を解放しません。`discard_history` は現在残っている履歴項目を破棄するため、その項目数を $D$ として $O(D)$。 その件数が $0$ の場合は定数時間。

---
data:
  _extendedDependsOn:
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
    path: tests/daily_version_bits_and_intervals.cpp
    title: tests/daily_version_bits_and_intervals.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/MaxSubarrayTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MaxSubarrayTree.hpp
  bundledCode: "#line 2 \"daily/data-structure/MaxSubarrayTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MaxSubarrayTree.hpp.html\n\
    #line 2 \"daily/data-structure/LazySegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/LazySegmentTree.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 5 \"daily/data-structure/MaxSubarrayTree.hpp\"\
    \n#include <cstdint>\n#line 7 \"daily/data-structure/MaxSubarrayTree.hpp\"\n#include\
    \ <tuple>\n#line 10 \"daily/data-structure/MaxSubarrayTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass MaxSubarrayTree {\n    using S=std::size_t;\n    using\
    \ I=std::int64_t;\n\npublic:\n    struct Interval {I sum;S left,right;};\n\nprivate:\n\
    \    struct Extrema {Interval pref,suf,sub;};\n    struct Data {S size=0;I sum=0;Extrema\
    \ max{},min{};};\n    static Interval shifted(Interval x,S p){x.left+=p;x.right+=p;return\
    \ x;}\n    static Interval choose(Interval a,Interval b,bool max) {\n        if(a.sum!=b.sum)return\
    \ (max ? a.sum>b.sum : a.sum<b.sum)?a:b;\n        return std::tie(a.left,a.right)<std::tie(b.left,b.right)?a:b;\n\
    \    }\n    static Extrema combine(const Data& a,const Data& b,Extrema x,Extrema\
    \ y,bool max){\n        return {choose(x.pref,{a.sum+y.pref.sum,0,a.size+y.pref.right},max),\n\
    \                choose(shifted(y.suf,a.size),{x.suf.sum+b.sum,x.suf.left,a.size+b.size},max),\n\
    \                choose(choose(x.sub,shifted(y.sub,a.size),max),\n           \
    \            {x.suf.sum+y.pref.sum,x.suf.left,a.size+y.pref.right},max)};\n  \
    \  }\n    struct Op {\n        Data operator()(Data a,Data b) const{\n       \
    \     if(!a.size)return b;\n            if(!b.size)return a;\n            return\
    \ {a.size+b.size,a.sum+b.sum,combine(a,b,a.max,b.max,true),combine(a,b,a.min,b.min,false)};\n\
    \        }\n    };\n    struct Map {\n        static Extrema negative(Extrema\
    \ z){z.pref.sum=-z.pref.sum;z.suf.sum=-z.suf.sum;z.sub.sum=-z.sub.sum;return z;}\n\
    \        Data operator()(bool f,Data a) const{\n            if(!a.size||!f)return\
    \ a;\n            return {a.size,-a.sum,negative(a.min),negative(a.max)};\n  \
    \      }\n    };\n    struct Compose {bool operator()(bool newer,bool older) const{return\
    \ newer!=older;}};\n    using Tree=LazySegmentTree<Data,bool,Op,Map,Compose>;\n\
    \    Tree tree_;\n    static Data make(I x){\n        const Interval v{x,0,1};const\
    \ Extrema e{v,v,v};\n        return {1,x,e,e};\n    }\n    static std::vector<Data>\
    \ initial(const std::vector<I>& a){\n        std::vector<Data> out;out.reserve(a.size());\n\
    \        for(I x:a)out.push_back(make(x));\n        return out;\n    }\n\npublic:\n\
    \    struct Result {I total;Interval maximum,minimum;};\n    explicit MaxSubarrayTree(const\
    \ std::vector<I>& a):tree_(initial(a),Data{},Op{},Map{},Compose{}){}\n    S size()\
    \ const{return tree_.size();}\n    void set(S i,I x){tree_.set(i,make(x));}\n\
    \    void negate(S l,S r){tree_.apply(l,r,true);}\n    std::optional<Result> fold(S\
    \ l,S r){\n        auto d=tree_.fold(l,r);\n        if(!d.size)return std::nullopt;\n\
    \        return Result{d.sum,shifted(d.max.sub,l),shifted(d.min.sub,l)};\n   \
    \ }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MaxSubarrayTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/MaxSubarrayTree.hpp.html\n\
    #include \"LazySegmentTree.hpp\"\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <optional>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nclass MaxSubarrayTree {\n    using S=std::size_t;\n    using\
    \ I=std::int64_t;\n\npublic:\n    struct Interval {I sum;S left,right;};\n\nprivate:\n\
    \    struct Extrema {Interval pref,suf,sub;};\n    struct Data {S size=0;I sum=0;Extrema\
    \ max{},min{};};\n    static Interval shifted(Interval x,S p){x.left+=p;x.right+=p;return\
    \ x;}\n    static Interval choose(Interval a,Interval b,bool max) {\n        if(a.sum!=b.sum)return\
    \ (max ? a.sum>b.sum : a.sum<b.sum)?a:b;\n        return std::tie(a.left,a.right)<std::tie(b.left,b.right)?a:b;\n\
    \    }\n    static Extrema combine(const Data& a,const Data& b,Extrema x,Extrema\
    \ y,bool max){\n        return {choose(x.pref,{a.sum+y.pref.sum,0,a.size+y.pref.right},max),\n\
    \                choose(shifted(y.suf,a.size),{x.suf.sum+b.sum,x.suf.left,a.size+b.size},max),\n\
    \                choose(choose(x.sub,shifted(y.sub,a.size),max),\n           \
    \            {x.suf.sum+y.pref.sum,x.suf.left,a.size+y.pref.right},max)};\n  \
    \  }\n    struct Op {\n        Data operator()(Data a,Data b) const{\n       \
    \     if(!a.size)return b;\n            if(!b.size)return a;\n            return\
    \ {a.size+b.size,a.sum+b.sum,combine(a,b,a.max,b.max,true),combine(a,b,a.min,b.min,false)};\n\
    \        }\n    };\n    struct Map {\n        static Extrema negative(Extrema\
    \ z){z.pref.sum=-z.pref.sum;z.suf.sum=-z.suf.sum;z.sub.sum=-z.sub.sum;return z;}\n\
    \        Data operator()(bool f,Data a) const{\n            if(!a.size||!f)return\
    \ a;\n            return {a.size,-a.sum,negative(a.min),negative(a.max)};\n  \
    \      }\n    };\n    struct Compose {bool operator()(bool newer,bool older) const{return\
    \ newer!=older;}};\n    using Tree=LazySegmentTree<Data,bool,Op,Map,Compose>;\n\
    \    Tree tree_;\n    static Data make(I x){\n        const Interval v{x,0,1};const\
    \ Extrema e{v,v,v};\n        return {1,x,e,e};\n    }\n    static std::vector<Data>\
    \ initial(const std::vector<I>& a){\n        std::vector<Data> out;out.reserve(a.size());\n\
    \        for(I x:a)out.push_back(make(x));\n        return out;\n    }\n\npublic:\n\
    \    struct Result {I total;Interval maximum,minimum;};\n    explicit MaxSubarrayTree(const\
    \ std::vector<I>& a):tree_(initial(a),Data{},Op{},Map{},Compose{}){}\n    S size()\
    \ const{return tree_.size();}\n    void set(S i,I x){tree_.set(i,make(x));}\n\
    \    void negate(S l,S r){tree_.apply(l,r,true);}\n    std::optional<Result> fold(S\
    \ l,S r){\n        auto d=tree_.fold(l,r);\n        if(!d.size)return std::nullopt;\n\
    \        return Result{d.sum,shifted(d.max.sub,l),shifted(d.min.sub,l)};\n   \
    \ }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/MaxSubarrayTree.hpp
  requiredBy:
  - tests/daily_version_bits_and_intervals.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/MaxSubarrayTree.hpp
layout: document
title: "\u533A\u9593\u7B26\u53F7\u53CD\u8EE2\u30FB\u533A\u9593\u6700\u5927\uFF0F\u6700\
  \u5C0F\u9023\u7D9A\u90E8\u5206\u914D\u5217\u548C"
---

整数列への点代入・区間の符号反転が与えられる。各照会区間の非空な連続部分列で、和を最大・最小にする範囲を求める。

## API

- `MaxSubarrayTree(a)`：符号付き64ビット整数列から構築する。
- `set(i,x)`：点代入。`negate(l,r)`：$[l,r)$ 内の全値を符号反転。
- `fold(l,r)`：区間和 `total`、非空の最大・最小部分区間 `maximum/minimum` を返す。空区間は `nullopt`。未適用の反転を内部で伝播するため `fold` は非 const。
- `size()`：配列長。空区間への符号反転は何もしない。逆向き・範囲外の区間や点は `std::out_of_range`。
- 部分区間は `{sum,left,right}` を持ち、端点は元の配列上の半開区間。

最大・最小が同値の場合は左端が小さいもの、それも同じなら右端が小さいもの。
返す区間和だけでなく、マージで候補として試す接頭・接尾・跨ぎの和と、遅延適用される符号反転も符号付き64ビットに収まること。
例えば、個々の値が安全でも、反転区間の総和や接頭・接尾和が符号付き64ビットの最小値なら符号反転できない。最終結果が範囲内というだけでは不十分。オーバーフローを検査しない。

## 計算量

構築と領域は $O(N)$。点代入・符号反転・照会は $O(\log N)$（$N\ge2$）。$N\le1$ の有効な操作と、空区間の照会・反転は定数時間。

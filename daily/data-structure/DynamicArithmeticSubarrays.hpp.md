---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_arithmetic_subarrays.cpp
    title: tests/daily_dynamic_arithmetic_subarrays.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicArithmeticSubarrays.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicArithmeticSubarrays.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicArithmeticSubarrays.hpp.html\n\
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
    } // namespace eez::daily\n#line 4 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n#include <optional>\n#include <span>\n#line 13 \"daily/data-structure/DynamicArithmeticSubarrays.hpp\"\
    \n\nnamespace eez::daily {\n\n// Point replacement; count and find the longest\
    \ nonempty arithmetic\n// subarrays wholly contained in a half-open query interval.\n\
    class DynamicArithmeticSubarrays {\npublic:\n    using Value=std::int64_t;\n \
    \   struct Stats {\n        std::uint64_t count=0;\n        std::optional<std::pair<std::size_t,std::size_t>>\
    \ longest;\n        bool operator==(const Stats&) const=default;\n    };\nprivate:\n\
    \    using N=std::uint32_t;\n    struct Difference {\n        std::uint64_t magnitude=0;\n\
    \        bool negative=false;\n        bool operator==(const Difference&) const=default;\n\
    \    };\n    static Difference difference(Value after,Value before) {\n      \
    \  const auto a=std::uint64_t(after),b=std::uint64_t(before);\n        // Magnitude\
    \ can exceed INT64_MAX. Distinct opposite signs must\n        // not collide even\
    \ if their unsigned low words are equal.\n        return after<before?Difference{b-a,true}:Difference{a-b,false};\n\
    \    }\n    struct Summary {\n        Difference first,last;\n        std::uint64_t\
    \ count=0;\n        N len=0,pre=0,suf=0,best=0,pos=0;\n        void consider(N\
    \ length,N start) {\n            if (length>best || (length==best && start<pos))\
    \ { best=length; pos=start; }\n        }\n    };\n    struct Join {\n        Summary\
    \ operator()(const Summary& a,const Summary& b) const {\n            if (!a.len)\
    \ return b;\n            if (!b.len) return a;\n            Summary c{a.first,b.last,a.count+b.count,a.len+b.len,a.pre,b.suf,a.best,a.pos};\n\
    \            c.consider(b.best,a.len+b.pos);\n            if (a.last==b.first)\
    \ {\n                c.count+=std::uint64_t(a.suf)*b.pre;\n                if\
    \ (a.pre==a.len) c.pre+=b.pre;\n                if (b.suf==b.len) c.suf+=a.suf;\n\
    \                c.consider(a.suf+b.pre,a.len-a.suf);\n            }\n       \
    \     return c;\n        }\n    };\n    static Summary leaf(Value a,Value b) {\n\
    \        auto x=difference(b,a);\n        return {x,x,1,1,1,1,1,0};\n    }\n \
    \   static std::vector<Value> initial(std::span<const Value> a) {\n        if\
    \ (a.size()>std::numeric_limits<N>::max()) throw std::length_error(\"arithmetic\
    \ subarray length\");\n        return {a.begin(),a.end()};\n    }\n    static\
    \ std::vector<Summary> make(std::span<const Value> a) {\n        std::vector<Summary>\
    \ d;\n        if (a.size()>1) d.reserve(a.size()-1);\n        for (std::size_t\
    \ i=1;i<a.size();++i) d.push_back(leaf(a[i-1],a[i]));\n        return d;\n   \
    \ }\n    static Stats stats(const Summary& d,std::size_t l,std::size_t size) {\n\
    \        if (!size) return {};\n        auto i=l+d.pos;\n        return {d.count+size,std::pair{i,i+d.best+1}};\n\
    \    }\n    std::vector<Value> values_;\n    SegmentTree<Summary,Join> tree_;\n\
    public:\n    explicit DynamicArithmeticSubarrays(std::span<const Value> a)\n \
    \       :values_(initial(a)),tree_(make(values_),Summary{},Join{}) {}\n    std::size_t\
    \ size() const { return values_.size(); }\n    Value get(std::size_t i) const\
    \ { return values_.at(i); }\n    void set(std::size_t i,Value x) {\n        auto&\
    \ v=values_.at(i);\n        if (v==x) return;\n        v=x;\n        if (i) tree_.set(i-1,leaf(values_[i-1],x));\n\
    \        if (i+1<size()) tree_.set(i,leaf(x,values_[i+1]));\n    }\n    Stats\
    \ all() const { return stats(tree_.all_fold(),0,size()); }\n    Stats query(std::size_t\
    \ l,std::size_t r) const {\n        if (l>r || r>size()) throw std::out_of_range(\"\
    arithmetic subarray range\");\n        if (l==r) return {};\n        return stats(tree_.fold(l,r-1),l,r-l);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicArithmeticSubarrays.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicArithmeticSubarrays.hpp.html\n\
    #include \"SegmentTree.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Point replacement; count and find the longest nonempty arithmetic\n// subarrays\
    \ wholly contained in a half-open query interval.\nclass DynamicArithmeticSubarrays\
    \ {\npublic:\n    using Value=std::int64_t;\n    struct Stats {\n        std::uint64_t\
    \ count=0;\n        std::optional<std::pair<std::size_t,std::size_t>> longest;\n\
    \        bool operator==(const Stats&) const=default;\n    };\nprivate:\n    using\
    \ N=std::uint32_t;\n    struct Difference {\n        std::uint64_t magnitude=0;\n\
    \        bool negative=false;\n        bool operator==(const Difference&) const=default;\n\
    \    };\n    static Difference difference(Value after,Value before) {\n      \
    \  const auto a=std::uint64_t(after),b=std::uint64_t(before);\n        // Magnitude\
    \ can exceed INT64_MAX. Distinct opposite signs must\n        // not collide even\
    \ if their unsigned low words are equal.\n        return after<before?Difference{b-a,true}:Difference{a-b,false};\n\
    \    }\n    struct Summary {\n        Difference first,last;\n        std::uint64_t\
    \ count=0;\n        N len=0,pre=0,suf=0,best=0,pos=0;\n        void consider(N\
    \ length,N start) {\n            if (length>best || (length==best && start<pos))\
    \ { best=length; pos=start; }\n        }\n    };\n    struct Join {\n        Summary\
    \ operator()(const Summary& a,const Summary& b) const {\n            if (!a.len)\
    \ return b;\n            if (!b.len) return a;\n            Summary c{a.first,b.last,a.count+b.count,a.len+b.len,a.pre,b.suf,a.best,a.pos};\n\
    \            c.consider(b.best,a.len+b.pos);\n            if (a.last==b.first)\
    \ {\n                c.count+=std::uint64_t(a.suf)*b.pre;\n                if\
    \ (a.pre==a.len) c.pre+=b.pre;\n                if (b.suf==b.len) c.suf+=a.suf;\n\
    \                c.consider(a.suf+b.pre,a.len-a.suf);\n            }\n       \
    \     return c;\n        }\n    };\n    static Summary leaf(Value a,Value b) {\n\
    \        auto x=difference(b,a);\n        return {x,x,1,1,1,1,1,0};\n    }\n \
    \   static std::vector<Value> initial(std::span<const Value> a) {\n        if\
    \ (a.size()>std::numeric_limits<N>::max()) throw std::length_error(\"arithmetic\
    \ subarray length\");\n        return {a.begin(),a.end()};\n    }\n    static\
    \ std::vector<Summary> make(std::span<const Value> a) {\n        std::vector<Summary>\
    \ d;\n        if (a.size()>1) d.reserve(a.size()-1);\n        for (std::size_t\
    \ i=1;i<a.size();++i) d.push_back(leaf(a[i-1],a[i]));\n        return d;\n   \
    \ }\n    static Stats stats(const Summary& d,std::size_t l,std::size_t size) {\n\
    \        if (!size) return {};\n        auto i=l+d.pos;\n        return {d.count+size,std::pair{i,i+d.best+1}};\n\
    \    }\n    std::vector<Value> values_;\n    SegmentTree<Summary,Join> tree_;\n\
    public:\n    explicit DynamicArithmeticSubarrays(std::span<const Value> a)\n \
    \       :values_(initial(a)),tree_(make(values_),Summary{},Join{}) {}\n    std::size_t\
    \ size() const { return values_.size(); }\n    Value get(std::size_t i) const\
    \ { return values_.at(i); }\n    void set(std::size_t i,Value x) {\n        auto&\
    \ v=values_.at(i);\n        if (v==x) return;\n        v=x;\n        if (i) tree_.set(i-1,leaf(values_[i-1],x));\n\
    \        if (i+1<size()) tree_.set(i,leaf(x,values_[i+1]));\n    }\n    Stats\
    \ all() const { return stats(tree_.all_fold(),0,size()); }\n    Stats query(std::size_t\
    \ l,std::size_t r) const {\n        if (l>r || r>size()) throw std::out_of_range(\"\
    arithmetic subarray range\");\n        if (l==r) return {};\n        return stats(tree_.fold(l,r-1),l,r-l);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/DynamicArithmeticSubarrays.hpp
  requiredBy:
  - tests/daily_dynamic_arithmetic_subarrays.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicArithmeticSubarrays.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u3042\u308A\u306E\u7B49\u5DEE\u90E8\u5206\u914D\u5217\u306E\
  \u500B\u6570\u3068\u6700\u9577\u533A\u9593"
---

整数列に点代入と区間照会が与えられる。
各照会の範囲 $[l,r)$ に完全に含まれる非空の等差部分配列の個数と、
最長の等差部分配列の端点を求める。

## API

- `DynamicArithmeticSubarrays(a)`：符号付き 64 ビット整数列から構築する。
- `set(i,x)`、`get(i)`：位置の値を変更・取得する。get は値をコピーして返す。いずれも範囲外の位置は std::out_of_range。
- `query(l,r)`、`all()`：指定区間または全体について `{count,longest}` を返す。
- `size()`：配列の長さ。

`longest` は $0$ 始まりの、元の配列上の半開区間。照会区間の左端を基準にした相対位置ではない。長さが同じなら左端が小さいものを返す。
範囲内の空区間と空配列の all() は `{0,nullopt}`。逆順または範囲外の照会は std::out_of_range。長さ $1,2$ の部分配列も等差とみなす。
差が符号付き 64 ビットに収まらない場合も、符号と絶対値を分けて正確に比較する。
配列長は $2^{32}-1$ 以下（超過は `std::length_error`）。個数は `uint64_t`、端点は `size_t`。

区間全体が等差かを調べるだけではなく、その区間内の任意の連続切り出しを数える。
[ABC369 C](https://atcoder.jp/contests/abc369/tasks/abc369_c) は更新なしで全体の個数だけを求める場合。

## 計算量

$N$ 要素で構築・領域 $O(N)$、点代入と区間照会 $O(\log N)$（$N\le1$ では定数時間）。
同じ値の再代入、空・1 要素の照会、全体集計、点の取得は定数時間。
長さ $2$ 以上の等差部分配列は隣接差が等しいランに対応するため、
隣接差のセグメント木を持ち、点代入では二つ以下の差を更新する。

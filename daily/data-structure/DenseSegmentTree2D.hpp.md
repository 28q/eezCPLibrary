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
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DenseSegmentTree2D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DenseSegmentTree2D.hpp
  bundledCode: "#line 2 \"daily/data-structure/DenseSegmentTree2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DenseSegmentTree2D.hpp.html\n\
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
    } // namespace eez::daily\n#line 8 \"daily/data-structure/DenseSegmentTree2D.hpp\"\
    \n\nnamespace eez::daily {\n\ntemplate<class T,class Op>\nclass DenseSegmentTree2D\
    \ {\n    using S=std::size_t;\n    S h_,w_,ybase_,xbase_,stride_;\n    T id_;\n\
    \    [[no_unique_address]] Op op_;\n    std::vector<T> a_;\n\n    S i(S y,S x)\
    \ const { return y*stride_+x; }\n    T row(S y,S l,S r) const {\n        T acc=id_;\n\
    \        for(l+=xbase_,r+=xbase_;l<r;l>>=1,r>>=1){\n            if(l&1)acc=op_(acc,a_[i(y,l++)]);\n\
    \            if(r&1)acc=op_(acc,a_[i(y,--r)]);\n        }\n        return acc;\n\
    \    }\n    void check(S y,S x) const {\n        if(y>=h_||x>=w_)throw std::out_of_range(\"\
    DenseSegmentTree2D point\");\n    }\n\npublic:\n    DenseSegmentTree2D(S h,S w,T\
    \ identity,Op op)\n        :h_(h),w_(w),ybase_(segment_tree_detail::leaves(h)),xbase_(segment_tree_detail::leaves(w)),\n\
    \         stride_(xbase_*2),id_(std::move(identity)),op_(std::move(op)) {\n  \
    \      if(h_&&w_){\n            if(ybase_*2>a_.max_size()/stride_)throw std::length_error(\"\
    DenseSegmentTree2D grid\");\n            a_.assign(ybase_*2*stride_,id_);\n  \
    \      }\n    }\n    DenseSegmentTree2D(const std::vector<std::vector<T>>& grid,T\
    \ identity,Op op)\n        :DenseSegmentTree2D(grid.size(),grid.empty()?0:grid.front().size(),std::move(identity),std::move(op)){\n\
    \        for(const auto& row:grid)if(row.size()!=w_)throw std::invalid_argument(\"\
    DenseSegmentTree2D ragged grid\");\n        if(a_.empty())return;\n        for(S\
    \ y=0;y<h_;++y){\n            for(S x=0;x<w_;++x)a_[i(y+ybase_,x+xbase_)]=grid[y][x];\n\
    \            for(S x=xbase_;--x;)a_[i(y+ybase_,x)]=op_(a_[i(y+ybase_,2*x)],a_[i(y+ybase_,2*x+1)]);\n\
    \        }\n        for(S y=ybase_;--y;)for(S x=1;x<stride_;++x)\n           \
    \ a_[i(y,x)]=op_(a_[i(2*y,x)],a_[i(2*y+1,x)]);\n    }\n    S height() const{return\
    \ h_;}\n    S width() const{return w_;}\n    T get(S y,S x) const{check(y,x);return\
    \ a_[i(y+ybase_,x+xbase_)];}\n    void set(S y,S x,const T& value) {\n       \
    \ check(y,x);y+=ybase_;x+=xbase_;\n        a_[i(y,x)]=value;\n        for(S k=x;k>>=1;)a_[i(y,k)]=op_(a_[i(y,2*k)],a_[i(y,2*k+1)]);\n\
    \        while(y>>=1)for(S k=x;k;k>>=1)a_[i(y,k)]=op_(a_[i(2*y,k)],a_[i(2*y+1,k)]);\n\
    \    }\n    T fold(S y0,S x0,S y1,S x1) const {\n        if(y0>y1||x0>x1||y1>h_||x1>w_)throw\
    \ std::out_of_range(\"DenseSegmentTree2D range\");\n        if(y0==y1||x0==x1)return\
    \ id_;\n        T acc=id_;\n        for(y0+=ybase_,y1+=ybase_;y0<y1;y0>>=1,y1>>=1){\n\
    \            if(y0&1)acc=op_(acc,row(y0++,x0,x1));\n            if(y1&1)acc=op_(acc,row(--y1,x0,x1));\n\
    \        }\n        return acc;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DenseSegmentTree2D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DenseSegmentTree2D.hpp.html\n\
    #include \"SegmentTree.hpp\"\n#include <cstddef>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T,class\
    \ Op>\nclass DenseSegmentTree2D {\n    using S=std::size_t;\n    S h_,w_,ybase_,xbase_,stride_;\n\
    \    T id_;\n    [[no_unique_address]] Op op_;\n    std::vector<T> a_;\n\n   \
    \ S i(S y,S x) const { return y*stride_+x; }\n    T row(S y,S l,S r) const {\n\
    \        T acc=id_;\n        for(l+=xbase_,r+=xbase_;l<r;l>>=1,r>>=1){\n     \
    \       if(l&1)acc=op_(acc,a_[i(y,l++)]);\n            if(r&1)acc=op_(acc,a_[i(y,--r)]);\n\
    \        }\n        return acc;\n    }\n    void check(S y,S x) const {\n    \
    \    if(y>=h_||x>=w_)throw std::out_of_range(\"DenseSegmentTree2D point\");\n\
    \    }\n\npublic:\n    DenseSegmentTree2D(S h,S w,T identity,Op op)\n        :h_(h),w_(w),ybase_(segment_tree_detail::leaves(h)),xbase_(segment_tree_detail::leaves(w)),\n\
    \         stride_(xbase_*2),id_(std::move(identity)),op_(std::move(op)) {\n  \
    \      if(h_&&w_){\n            if(ybase_*2>a_.max_size()/stride_)throw std::length_error(\"\
    DenseSegmentTree2D grid\");\n            a_.assign(ybase_*2*stride_,id_);\n  \
    \      }\n    }\n    DenseSegmentTree2D(const std::vector<std::vector<T>>& grid,T\
    \ identity,Op op)\n        :DenseSegmentTree2D(grid.size(),grid.empty()?0:grid.front().size(),std::move(identity),std::move(op)){\n\
    \        for(const auto& row:grid)if(row.size()!=w_)throw std::invalid_argument(\"\
    DenseSegmentTree2D ragged grid\");\n        if(a_.empty())return;\n        for(S\
    \ y=0;y<h_;++y){\n            for(S x=0;x<w_;++x)a_[i(y+ybase_,x+xbase_)]=grid[y][x];\n\
    \            for(S x=xbase_;--x;)a_[i(y+ybase_,x)]=op_(a_[i(y+ybase_,2*x)],a_[i(y+ybase_,2*x+1)]);\n\
    \        }\n        for(S y=ybase_;--y;)for(S x=1;x<stride_;++x)\n           \
    \ a_[i(y,x)]=op_(a_[i(2*y,x)],a_[i(2*y+1,x)]);\n    }\n    S height() const{return\
    \ h_;}\n    S width() const{return w_;}\n    T get(S y,S x) const{check(y,x);return\
    \ a_[i(y+ybase_,x+xbase_)];}\n    void set(S y,S x,const T& value) {\n       \
    \ check(y,x);y+=ybase_;x+=xbase_;\n        a_[i(y,x)]=value;\n        for(S k=x;k>>=1;)a_[i(y,k)]=op_(a_[i(y,2*k)],a_[i(y,2*k+1)]);\n\
    \        while(y>>=1)for(S k=x;k;k>>=1)a_[i(y,k)]=op_(a_[i(2*y,k)],a_[i(2*y+1,k)]);\n\
    \    }\n    T fold(S y0,S x0,S y1,S x1) const {\n        if(y0>y1||x0>x1||y1>h_||x1>w_)throw\
    \ std::out_of_range(\"DenseSegmentTree2D range\");\n        if(y0==y1||x0==x1)return\
    \ id_;\n        T acc=id_;\n        for(y0+=ybase_,y1+=ybase_;y0<y1;y0>>=1,y1>>=1){\n\
    \            if(y0&1)acc=op_(acc,row(y0++,x0,x1));\n            if(y1&1)acc=op_(acc,row(--y1,x0,x1));\n\
    \        }\n        return acc;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/DenseSegmentTree2D.hpp
  requiredBy:
  - tests/daily_advanced_range_maps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DenseSegmentTree2D.hpp
layout: document
title: "\u70B9\u4EE3\u5165\u4ED8\u304D\u306E\u5BC6\u306A\u9577\u65B9\u5F62\u96C6\u7D04"
---

縦 $H$・横 $W$ の格子への点代入と長方形照会に対し、指定長方形の最小値などを求める。

## API

- `DenseSegmentTree2D(grid,identity,op)` または `DenseSegmentTree2D(H,W,identity,op)`：入力格子、または全点が単位元の格子から構築。`height()` と `width()` は行数・列数。
- `set(y,x,v)` / `get(y,x)`：点の代入と取得。添字は $0$ 始まり。
- `fold(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ を集約。空領域の値は単位元。

行長が異なれば `std::invalid_argument`。空の入力行列は $0\times0$ ですが、寸法を直接指定すれば $0\times W$ も作れます。
逆順・範囲外の端点は、空領域でも `std::out_of_range`。
演算は結合的・可換で、両側単位元があり、`const` で呼び出せること。最小・最大・GCDなど、逆元のない演算にも使える。
点加算と和だけならメモリ定数の小さい2次元 Fenwick 木も選べる。

## 計算量

縦横が正なら、構築と領域は $O(HW)$。一方が $0$ の格子では集約表を確保しません。
幅 $0$ の行列を渡す場合は、行長の検査に $O(H)$ 時間を使います。
更新・照会は $O(\log H\log W)$、点取得は $O(1)$。長さ1の軸ではその因子を1とし、空領域の照会は定数時間。

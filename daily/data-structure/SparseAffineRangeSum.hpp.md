---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_temporal_rank_ranges.cpp
    title: tests/daily_temporal_rank_ranges.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SparseAffineRangeSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseAffineRangeSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/SparseAffineRangeSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseAffineRangeSum.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// The implicit array starts with a single uniform value.\ntemplate<class\
    \ T>\nclass SparseAffineRangeSum {\n    using I=std::uint32_t;\n    using U=std::uint64_t;\n\
    \    struct Affine {T a,b;};\n    using Tag=std::optional<Affine>;\n    struct\
    \ Node {T sum,fill;Tag lazy;I left=0,right=0;};\n    U n_;\n    T initial_;\n\
    \    std::vector<Node> nodes_;\n\n    static Affine compose(const Affine& newer,const\
    \ Affine& older){\n        return {newer.a*older.a,newer.a*older.b+newer.b};\n\
    \    }\n    static Tag join(const Tag& newer,const Tag& older){\n        return\
    \ newer&&older ? Tag(compose(*newer,*older)) : (newer?newer:older);\n    }\n \
    \   static T map(const Affine& f,const T& v,U len){return f.a*v+f.b*T(len);}\n\
    \    static T point(const Affine& f,const T& v){return f.a*v+f.b;}\n    I make(U\
    \ len,const T& fill){\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"SparseAffineRangeSum nodes\");\n        nodes_.push_back({fill*T(len),fill,std::nullopt});return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    void cover(I p,U len,const Affine&\
    \ f){\n        auto& a=nodes_[p];\n        a.sum=map(f,a.sum,len);\n        if(a.left||a.right)a.lazy=join(Tag(f),a.lazy);\n\
    \        else a.fill=point(f,a.fill);\n    }\n    void push(I p,U left,U right){\n\
    \        auto& a=nodes_[p];\n        if(!a.lazy)return;\n        const auto f=*a.lazy;\n\
    \        if(a.left)cover(a.left,left,f);\n        if(a.right)cover(a.right,right,f);\n\
    \        a.fill=point(f,a.fill);a.lazy.reset();\n    }\n    I update(I p,U l,U\
    \ r,U a,U b,const Affine& f,const T& fill){\n        if(r<=a||b<=l)return p;\n\
    \        if(!p)p=make(r-l,fill);\n        if(a<=l&&r<=b){cover(p,r-l,f);return\
    \ p;}\n        const U m=l+(r-l)/2;\n        push(p,m-l,r-m);\n        T child_fill=nodes_[p].fill;\n\
    \        I x=update(nodes_[p].left,l,m,a,b,f,child_fill);\n        I y=update(nodes_[p].right,m,r,a,b,f,child_fill);\n\
    \        auto& q=nodes_[p];q.left=x;q.right=y;\n        q.sum=(x?nodes_[x].sum:child_fill*T(m-l))+(y?nodes_[y].sum:child_fill*T(r-m));\n\
    \        return p;\n    }\n    T read(I p,U l,U r,U a,U b,const Tag& carry,const\
    \ T& fill) const {\n        if(r<=a||b<=l)return T{};\n        if(!p||(!nodes_[p].left&&!nodes_[p].right)){\n\
    \            const auto& x=p?nodes_[p].fill:fill;\n            return (carry?point(*carry,x):x)*T((r<b?r:b)-(l>a?l:a));\n\
    \        }\n        const auto& x=nodes_[p];\n        if(a<=l&&r<=b)return carry?map(*carry,x.sum,r-l):x.sum;\n\
    \        auto c=join(carry,x.lazy);\n        U m=l+(r-l)/2;\n        return read(x.left,l,m,a,b,c,x.fill)+read(x.right,m,r,a,b,c,x.fill);\n\
    \    }\n    void check(U l,U r)const{if(l>r||r>n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ range\");}\n    I root_=0;\n\npublic:\n    explicit SparseAffineRangeSum(U n,T\
    \ initial=T{}):n_(n),initial_(std::move(initial)){\n        nodes_.push_back({T{},initial_,std::nullopt});\n\
    \    }\n    U size()const{return n_;}\n    std::size_t allocated_nodes()const{return\
    \ nodes_.size()-1;}\n    void apply(U l,U r,const T& a,const T& b){\n        check(l,r);if(l<r)root_=update(root_,0,n_,l,r,{a,b},initial_);\n\
    \    }\n    T sum(U l,U r)const{\n        check(l,r);\n        return l==r?T{}:read(root_,0,n_,l,r,std::nullopt,initial_);\n\
    \    }\n    T get(U i)const{\n        if(i>=n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ point\");\n        return sum(i,i+1);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseAffineRangeSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SparseAffineRangeSum.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// The implicit array starts with a single uniform value.\ntemplate<class\
    \ T>\nclass SparseAffineRangeSum {\n    using I=std::uint32_t;\n    using U=std::uint64_t;\n\
    \    struct Affine {T a,b;};\n    using Tag=std::optional<Affine>;\n    struct\
    \ Node {T sum,fill;Tag lazy;I left=0,right=0;};\n    U n_;\n    T initial_;\n\
    \    std::vector<Node> nodes_;\n\n    static Affine compose(const Affine& newer,const\
    \ Affine& older){\n        return {newer.a*older.a,newer.a*older.b+newer.b};\n\
    \    }\n    static Tag join(const Tag& newer,const Tag& older){\n        return\
    \ newer&&older ? Tag(compose(*newer,*older)) : (newer?newer:older);\n    }\n \
    \   static T map(const Affine& f,const T& v,U len){return f.a*v+f.b*T(len);}\n\
    \    static T point(const Affine& f,const T& v){return f.a*v+f.b;}\n    I make(U\
    \ len,const T& fill){\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"SparseAffineRangeSum nodes\");\n        nodes_.push_back({fill*T(len),fill,std::nullopt});return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    void cover(I p,U len,const Affine&\
    \ f){\n        auto& a=nodes_[p];\n        a.sum=map(f,a.sum,len);\n        if(a.left||a.right)a.lazy=join(Tag(f),a.lazy);\n\
    \        else a.fill=point(f,a.fill);\n    }\n    void push(I p,U left,U right){\n\
    \        auto& a=nodes_[p];\n        if(!a.lazy)return;\n        const auto f=*a.lazy;\n\
    \        if(a.left)cover(a.left,left,f);\n        if(a.right)cover(a.right,right,f);\n\
    \        a.fill=point(f,a.fill);a.lazy.reset();\n    }\n    I update(I p,U l,U\
    \ r,U a,U b,const Affine& f,const T& fill){\n        if(r<=a||b<=l)return p;\n\
    \        if(!p)p=make(r-l,fill);\n        if(a<=l&&r<=b){cover(p,r-l,f);return\
    \ p;}\n        const U m=l+(r-l)/2;\n        push(p,m-l,r-m);\n        T child_fill=nodes_[p].fill;\n\
    \        I x=update(nodes_[p].left,l,m,a,b,f,child_fill);\n        I y=update(nodes_[p].right,m,r,a,b,f,child_fill);\n\
    \        auto& q=nodes_[p];q.left=x;q.right=y;\n        q.sum=(x?nodes_[x].sum:child_fill*T(m-l))+(y?nodes_[y].sum:child_fill*T(r-m));\n\
    \        return p;\n    }\n    T read(I p,U l,U r,U a,U b,const Tag& carry,const\
    \ T& fill) const {\n        if(r<=a||b<=l)return T{};\n        if(!p||(!nodes_[p].left&&!nodes_[p].right)){\n\
    \            const auto& x=p?nodes_[p].fill:fill;\n            return (carry?point(*carry,x):x)*T((r<b?r:b)-(l>a?l:a));\n\
    \        }\n        const auto& x=nodes_[p];\n        if(a<=l&&r<=b)return carry?map(*carry,x.sum,r-l):x.sum;\n\
    \        auto c=join(carry,x.lazy);\n        U m=l+(r-l)/2;\n        return read(x.left,l,m,a,b,c,x.fill)+read(x.right,m,r,a,b,c,x.fill);\n\
    \    }\n    void check(U l,U r)const{if(l>r||r>n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ range\");}\n    I root_=0;\n\npublic:\n    explicit SparseAffineRangeSum(U n,T\
    \ initial=T{}):n_(n),initial_(std::move(initial)){\n        nodes_.push_back({T{},initial_,std::nullopt});\n\
    \    }\n    U size()const{return n_;}\n    std::size_t allocated_nodes()const{return\
    \ nodes_.size()-1;}\n    void apply(U l,U r,const T& a,const T& b){\n        check(l,r);if(l<r)root_=update(root_,0,n_,l,r,{a,b},initial_);\n\
    \    }\n    T sum(U l,U r)const{\n        check(l,r);\n        return l==r?T{}:read(root_,0,n_,l,r,std::nullopt,initial_);\n\
    \    }\n    T get(U i)const{\n        if(i>=n_)throw std::out_of_range(\"SparseAffineRangeSum\
    \ point\");\n        return sum(i,i+1);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SparseAffineRangeSum.hpp
  requiredBy:
  - tests/daily_temporal_rank_ranges.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-daily-sparse-affine-range-sum.test.cpp
documentation_of: daily/data-structure/SparseAffineRangeSum.hpp
layout: document
title: "\u5DE8\u5927\u306A\u914D\u5217\u3078\u306E\u533A\u9593\u30A2\u30D5\u30A3\u30F3\
  \u5199\u50CF\u3068\u533A\u9593\u548C"
---

全要素が同じ環の値で初期化された巨大な列に対し、指定区間の各要素を同じアフィン写像で置換し、区間和を求める。

## API

たとえば長さ $10^9$ のゼロ列に、区間代入・加算・定数倍を混在させる。

- `SparseAffineRangeSum<T>(n,initial)`：長さ $N$ の一様な初期配列。既定値は 0。
- `apply(l,r,a,b)`：各値 $x$ を $ax+b$ に置換。代入・加算・定数倍はそれぞれ $(0,b)$、$(1,b)$、$(a,0)$。`sum(l,r)` / `get(i)`：区間和・点値。
- `size()` は長さ。`allocated_nodes()` は実際に作成した木のノード数（初期値は $0$）。照会で増えません。
  広い区間の一括代入をしても以前のノードを解放する機能はありません。

添字と長さは `uint64_t`、区間は $0$ 始まりの半開区間。$T$ は長さを変換できる可換環で、`T{}` は加法単位元。
長さを値型に写した積やアフィン合成など、中間値も型で表せること。
区間・点の範囲外は `std::out_of_range`。空区間は更新なし、和は `T{}`。内部ノード ID は 32 ビットで、作成数がその上限を超えると `std::length_error`。

## 計算量

値操作を定数時間、$L=1+\log(N+1)$ とする。構築は $O(1)$、更新は償却 $O(L)$、照会は最悪 $O(L)$。
空区間の操作や、まだノードを作っていない状態での照会は $O(1)$。非空の更新 $Q$ 回で領域 $O(QL)$。$Q=0$ のときは定数領域。

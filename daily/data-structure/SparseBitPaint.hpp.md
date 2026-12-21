---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/data-structure/SparseBitPaint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseBitPaint.hpp
  bundledCode: "#line 2 \"daily/data-structure/SparseBitPaint.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SparseBitPaint.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SparseBitPaint\
    \ {\n    using U=std::uint64_t;\n    using S=std::size_t;\n    struct Node { S\
    \ a=0,b=0; U ones=0; bool flipped=false; };\n    U n_;\n    S root_=0;\n    std::vector<Node>\
    \ nodes_{2};\n    std::vector<S> free_;\n\n    S reserve(Node node) {\n      \
    \  if(free_.empty()){nodes_.push_back(node);return nodes_.size()-1;}\n       \
    \ S p=free_.back();free_.pop_back();nodes_[p]=node;return p;\n    }\n    void\
    \ destroy(S p) {\n        if(p<2)return;\n        destroy(nodes_[p].a);destroy(nodes_[p].b);free_.push_back(p);\n\
    \    }\n    S invert(S p,U len) {\n        if(p<2)return 1-p;\n        nodes_[p].ones=len-nodes_[p].ones;\n\
    \        nodes_[p].flipped=!nodes_[p].flipped;\n        return p;\n    }\n   \
    \ U ones(S p,U len) const { return p==0 ? 0 : p==1 ? len : nodes_[p].ones; }\n\
    \    enum class Op { zero, one, flip };\n    S edit(S p,U l,U r,U a,U b,Op op)\
    \ {\n        if(b<=l||r<=a)return p;\n        if(a<=l&&r<=b){\n            if(op==Op::flip)return\
    \ invert(p,r-l);\n            destroy(p);return op==Op::one;\n        }\n    \
    \    const U m=l+(r-l)/2;\n        S x=p<2?p:nodes_[p].a,y=p<2?p:nodes_[p].b;\n\
    \        if(p>=2&&nodes_[p].flipped){x=invert(x,m-l);y=invert(y,r-m);}\n     \
    \   x=edit(x,l,m,a,b,op);y=edit(y,m,r,a,b,op);\n        if(x==y&&x<2){if(p>=2)free_.push_back(p);return\
    \ x;}\n        Node next{x,y,ones(x,m-l)+ones(y,r-m),false};\n        if(p<2)return\
    \ reserve(next);\n        nodes_[p]=next;return p;\n    }\n    U count(S p,U l,U\
    \ r,U a,U b,bool invert_flag) const {\n        if(b<=l||r<=a)return 0;\n     \
    \   if(p<2)return (bool(p)!=invert_flag) ? (b<r?b:r)-(a>l?a:l) : 0;\n        if(a<=l&&r<=b)return\
    \ invert_flag?r-l-nodes_[p].ones:nodes_[p].ones;\n        U m=l+(r-l)/2;bool f=invert_flag!=nodes_[p].flipped;\n\
    \        return count(nodes_[p].a,l,m,a,b,f)+count(nodes_[p].b,m,r,a,b,f);\n \
    \   }\n    U select(S p,U l,U r,U k,bool bit,bool invert_flag) const {\n     \
    \   if(p<2)return l+k;\n        U m=l+(r-l)/2;\n        bool f=invert_flag!=nodes_[p].flipped;\n\
    \        const U left=ones(nodes_[p].a,m-l);\n        const U good=(bit!=f)?left:m-l-left;\n\
    \        if(k<good)return select(nodes_[p].a,l,m,k,bit,f);\n        return select(nodes_[p].b,m,r,k-good,bit,f);\n\
    \    }\n    void check(U l,U r) const { if(l>r||r>n_)throw std::out_of_range(\"\
    SparseBitPaint range\"); }\n\npublic:\n    explicit SparseBitPaint(U n,bool initially=false):n_(n),root_(initially){}\n\
    \    U size() const { return n_; }\n    void assign(U l,U r,bool bit) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,bit?Op::one:Op::zero);}\n\
    \    void flip(U l,U r) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,Op::flip);}\n\
    \    U count(U l,U r,bool bit=true) const {\n        check(l,r);\n        if(l==r)return\
    \ 0;\n        const U x=count(root_,0,n_,l,r,false);\n        return bit?x:r-l-x;\n\
    \    }\n    U rank(U r,bool bit=true) const {return count(0,r,bit);}\n    std::optional<U>\
    \ select(U k,bool bit=true) const {\n        const U all=ones(root_,n_);\n   \
    \     if(k>=(bit?all:n_-all))return std::nullopt;\n        return select(root_,0,n_,k,bit,false);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/SparseBitPaint.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/SparseBitPaint.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SparseBitPaint\
    \ {\n    using U=std::uint64_t;\n    using S=std::size_t;\n    struct Node { S\
    \ a=0,b=0; U ones=0; bool flipped=false; };\n    U n_;\n    S root_=0;\n    std::vector<Node>\
    \ nodes_{2};\n    std::vector<S> free_;\n\n    S reserve(Node node) {\n      \
    \  if(free_.empty()){nodes_.push_back(node);return nodes_.size()-1;}\n       \
    \ S p=free_.back();free_.pop_back();nodes_[p]=node;return p;\n    }\n    void\
    \ destroy(S p) {\n        if(p<2)return;\n        destroy(nodes_[p].a);destroy(nodes_[p].b);free_.push_back(p);\n\
    \    }\n    S invert(S p,U len) {\n        if(p<2)return 1-p;\n        nodes_[p].ones=len-nodes_[p].ones;\n\
    \        nodes_[p].flipped=!nodes_[p].flipped;\n        return p;\n    }\n   \
    \ U ones(S p,U len) const { return p==0 ? 0 : p==1 ? len : nodes_[p].ones; }\n\
    \    enum class Op { zero, one, flip };\n    S edit(S p,U l,U r,U a,U b,Op op)\
    \ {\n        if(b<=l||r<=a)return p;\n        if(a<=l&&r<=b){\n            if(op==Op::flip)return\
    \ invert(p,r-l);\n            destroy(p);return op==Op::one;\n        }\n    \
    \    const U m=l+(r-l)/2;\n        S x=p<2?p:nodes_[p].a,y=p<2?p:nodes_[p].b;\n\
    \        if(p>=2&&nodes_[p].flipped){x=invert(x,m-l);y=invert(y,r-m);}\n     \
    \   x=edit(x,l,m,a,b,op);y=edit(y,m,r,a,b,op);\n        if(x==y&&x<2){if(p>=2)free_.push_back(p);return\
    \ x;}\n        Node next{x,y,ones(x,m-l)+ones(y,r-m),false};\n        if(p<2)return\
    \ reserve(next);\n        nodes_[p]=next;return p;\n    }\n    U count(S p,U l,U\
    \ r,U a,U b,bool invert_flag) const {\n        if(b<=l||r<=a)return 0;\n     \
    \   if(p<2)return (bool(p)!=invert_flag) ? (b<r?b:r)-(a>l?a:l) : 0;\n        if(a<=l&&r<=b)return\
    \ invert_flag?r-l-nodes_[p].ones:nodes_[p].ones;\n        U m=l+(r-l)/2;bool f=invert_flag!=nodes_[p].flipped;\n\
    \        return count(nodes_[p].a,l,m,a,b,f)+count(nodes_[p].b,m,r,a,b,f);\n \
    \   }\n    U select(S p,U l,U r,U k,bool bit,bool invert_flag) const {\n     \
    \   if(p<2)return l+k;\n        U m=l+(r-l)/2;\n        bool f=invert_flag!=nodes_[p].flipped;\n\
    \        const U left=ones(nodes_[p].a,m-l);\n        const U good=(bit!=f)?left:m-l-left;\n\
    \        if(k<good)return select(nodes_[p].a,l,m,k,bit,f);\n        return select(nodes_[p].b,m,r,k-good,bit,f);\n\
    \    }\n    void check(U l,U r) const { if(l>r||r>n_)throw std::out_of_range(\"\
    SparseBitPaint range\"); }\n\npublic:\n    explicit SparseBitPaint(U n,bool initially=false):n_(n),root_(initially){}\n\
    \    U size() const { return n_; }\n    void assign(U l,U r,bool bit) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,bit?Op::one:Op::zero);}\n\
    \    void flip(U l,U r) {check(l,r);if(l<r)root_=edit(root_,0,n_,l,r,Op::flip);}\n\
    \    U count(U l,U r,bool bit=true) const {\n        check(l,r);\n        if(l==r)return\
    \ 0;\n        const U x=count(root_,0,n_,l,r,false);\n        return bit?x:r-l-x;\n\
    \    }\n    U rank(U r,bool bit=true) const {return count(0,r,bit);}\n    std::optional<U>\
    \ select(U k,bool bit=true) const {\n        const U all=ones(root_,n_);\n   \
    \     if(k>=(bit?all:n_-all))return std::nullopt;\n        return select(root_,0,n_,k,bit,false);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/SparseBitPaint.hpp
  requiredBy:
  - tests/daily_advanced_range_maps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/SparseBitPaint.hpp
layout: document
title: "\u5E83\u3044\u5EA7\u6A19\u306E\u533A\u9593\u5857\u308A\u66FF\u3048\u30FB\u53CD\
  \u8EE2\u30FB\u9806\u4F4D"
---

長さ $N$ のビット列に対し、区間の塗り替えや反転を行った後で、区間に含まれる 0 または 1 の個数と、列全体で指定順位に当たる位置を求める。

## API

- `SparseBitPaint(n,initially)`：長さ $N$ の一様な列。既定値は 0。添字・個数には `uint64_t` を使う。長さは `UINT64_MAX` まで指定でき、そのとき最大の有効な添字は `UINT64_MAX - 1`。`size()` は長さ。
- `assign(l,r,bit)` / `flip(l,r)`：$[l,r)$ の塗り替え・反転。
- `count(l,r,bit)` / `rank(r,bit)`：指定ビットの区間・前半の個数。既定は 1 の個数。
- `select(k,bit)`：列全体から指定ビットだけを数えた、0 始まりで $k$ 番目の位置。存在しなければ `std::nullopt`。

空区間は更新なし・個数 0。全体が一様なら任意の個数・順位の照会は定数時間。区間が逆順または範囲外なら `std::out_of_range`。$N=0$ なら順位照会は常に `std::nullopt`。
一様な部分は子を持たず、塗りつぶしで不要になったノード枠は内部で回収・再利用する。
一様に戻しただけでは、確保済みのメモリは返却しない。

## 計算量

照会は $O(\log(N+2))$。更新も操作列全体で償却 $O(\log(N+2))$。
一度の塗りつぶしで大量のノードを回収することがあるので、単発の最悪時間は回収数に比例して追加される。確保したノード枠数を $P$ として保持領域は $O(P)$、再帰スタックは最大 $O(\log(N+2))$。

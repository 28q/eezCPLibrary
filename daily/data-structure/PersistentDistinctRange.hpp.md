---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_advanced_range_maps.cpp
    title: tests/daily_advanced_range_maps.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp
    title: verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentDistinctRange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentDistinctRange.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentDistinctRange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentDistinctRange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentDistinctRange {\n    using S=std::size_t;\n\
    \    using I=std::uint32_t;\n    struct Node { I left=0,right=0,total=0; };\n\
    \    std::vector<Node> nodes_{Node{}};\n    std::vector<I> roots_{0};\n    S n_;\n\
    \n    I write(I p,S l,S r,S i,bool add) {\n        Node a=nodes_[p];\n       \
    \ if(r-l==1)a.total=add;\n        else {\n            S m=l+(r-l)/2;\n       \
    \     if(i<m)a.left=write(a.left,l,m,i,add);\n            else a.right=write(a.right,m,r,i,add);\n\
    \            a.total=nodes_[a.left].total+nodes_[a.right].total;\n        }\n\
    \        if(!a.total)return 0;\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange node index\");\n        nodes_.push_back(a);return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    I suffix(I p,S l,S r,S cut) const\
    \ {\n        if(!p||r<=cut)return 0;\n        if(cut<=l)return nodes_[p].total;\n\
    \        S m=l+(r-l)/2;\n        return suffix(nodes_[p].left,l,m,cut)+suffix(nodes_[p].right,m,r,cut);\n\
    \    }\n\npublic:\n    template<class Seq,class Less=std::less<>>\n    explicit\
    \ PersistentDistinctRange(const Seq& a,Less less={}):n_(a.size()) {\n        if(n_>=std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange size\");\n        std::vector<S>\
    \ order(n_),old(n_,n_);\n        std::iota(order.begin(),order.end(),S(0));\n\
    \        std::sort(order.begin(),order.end(),[&](S i,S j){\n            if(less(a[i],a[j]))return\
    \ true;\n            if(less(a[j],a[i]))return false;\n            return i<j;\n\
    \        });\n        for(S k=1;k<n_;++k){\n            S i=order[k-1],j=order[k];\n\
    \            if(!less(a[i],a[j]))old[j]=i;\n        }\n        roots_.reserve(n_+1);\n\
    \        for(S i=0;i<n_;++i){\n            I p=roots_.back();\n            if(old[i]!=n_)p=write(p,0,n_,old[i],false);\n\
    \            roots_.push_back(write(p,0,n_,i,true));\n        }\n    }\n    S\
    \ size() const { return n_; }\n    S count(S l,S r) const {\n        if(l>r||r>n_)throw\
    \ std::out_of_range(\"PersistentDistinctRange range\");\n        return l==r ?\
    \ 0 : suffix(roots_[r],0,n_,l);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentDistinctRange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentDistinctRange.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass PersistentDistinctRange {\n    using S=std::size_t;\n\
    \    using I=std::uint32_t;\n    struct Node { I left=0,right=0,total=0; };\n\
    \    std::vector<Node> nodes_{Node{}};\n    std::vector<I> roots_{0};\n    S n_;\n\
    \n    I write(I p,S l,S r,S i,bool add) {\n        Node a=nodes_[p];\n       \
    \ if(r-l==1)a.total=add;\n        else {\n            S m=l+(r-l)/2;\n       \
    \     if(i<m)a.left=write(a.left,l,m,i,add);\n            else a.right=write(a.right,m,r,i,add);\n\
    \            a.total=nodes_[a.left].total+nodes_[a.right].total;\n        }\n\
    \        if(!a.total)return 0;\n        if(nodes_.size()>std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange node index\");\n        nodes_.push_back(a);return\
    \ static_cast<I>(nodes_.size()-1);\n    }\n    I suffix(I p,S l,S r,S cut) const\
    \ {\n        if(!p||r<=cut)return 0;\n        if(cut<=l)return nodes_[p].total;\n\
    \        S m=l+(r-l)/2;\n        return suffix(nodes_[p].left,l,m,cut)+suffix(nodes_[p].right,m,r,cut);\n\
    \    }\n\npublic:\n    template<class Seq,class Less=std::less<>>\n    explicit\
    \ PersistentDistinctRange(const Seq& a,Less less={}):n_(a.size()) {\n        if(n_>=std::numeric_limits<I>::max())throw\
    \ std::length_error(\"PersistentDistinctRange size\");\n        std::vector<S>\
    \ order(n_),old(n_,n_);\n        std::iota(order.begin(),order.end(),S(0));\n\
    \        std::sort(order.begin(),order.end(),[&](S i,S j){\n            if(less(a[i],a[j]))return\
    \ true;\n            if(less(a[j],a[i]))return false;\n            return i<j;\n\
    \        });\n        for(S k=1;k<n_;++k){\n            S i=order[k-1],j=order[k];\n\
    \            if(!less(a[i],a[j]))old[j]=i;\n        }\n        roots_.reserve(n_+1);\n\
    \        for(S i=0;i<n_;++i){\n            I p=roots_.back();\n            if(old[i]!=n_)p=write(p,0,n_,old[i],false);\n\
    \            roots_.push_back(write(p,0,n_,i,true));\n        }\n    }\n    S\
    \ size() const { return n_; }\n    S count(S l,S r) const {\n        if(l>r||r>n_)throw\
    \ std::out_of_range(\"PersistentDistinctRange range\");\n        return l==r ?\
    \ 0 : suffix(roots_[r],0,n_,l);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentDistinctRange.hpp
  requiredBy:
  - tests/daily_advanced_range_maps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-online-persistent-distinct.test.cpp
documentation_of: daily/data-structure/PersistentDistinctRange.hpp
layout: document
title: "\u7167\u4F1A\u3092\u5148\u8AAD\u307F\u3057\u306A\u3044\u9759\u7684\u533A\u9593\
  \u306E\u7A2E\u985E\u6570"
---

固定数列と、到着順に与えられる区間に対し、各半開区間に現れる異なる値の個数を求める。

## API

- `PersistentDistinctRange(a,less)`：添字で読める入力列を前計算します。比較は狭義弱順序で、比較上同値な値は同じ種類。
- `count(l,r)`：$[l,r)$ に含まれる異なる値の個数。空区間は $0$、逆順・範囲外の端点は `std::out_of_range`。空列なら `count(0,0)` だけが有効。
- `size()`：配列の長さ。

前処理後に元の数列は参照しません。値の更新はできませんが、照会する区間は構築時に決めなくても構いません。
例えば「直前の答えで次の区間を復号する」形式でも使える。

## 計算量

長さ $N\ge 2$ として、構築と領域は $O(N\log N)$、非空区間の照会は $O(\log N)$。空区間の照会は定数時間です。列長が `UINT32_MAX` 以上、または内部ノードの番号が `uint32_t` を超えると `std::length_error`。

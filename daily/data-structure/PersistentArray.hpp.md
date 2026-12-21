---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_distinct_modulo_snapshots.cpp
    title: tests/daily_distinct_modulo_snapshots.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentArray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentArray.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentArray.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentArray.hpp.html\n\
    #include <cstdint>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// Immutable array; copying a\
    \ handle does not copy elements.\ntemplate<class T>\nclass PersistentArray {\n\
    public:\n    using Index=std::uint64_t;\nprivate:\n    struct Node;\n    using\
    \ Ptr=std::shared_ptr<const Node>;\n    struct Node {\n        std::optional<T>\
    \ uniform;\n        Ptr left,right;\n        explicit Node(const T& x):uniform(x)\
    \ {}\n        Node(Ptr a,Ptr b):left(std::move(a)),right(std::move(b)) {}\n  \
    \  };\n    Index n_;\n    Ptr root_;\n    PersistentArray(Index n,Ptr root):n_(n),root_(std::move(root))\
    \ {}\n    static const Ptr& child(const Ptr& p,bool right) {\n        return p->uniform\
    \ ? p : (right?p->right:p->left);\n    }\n    static Ptr overlay(const Ptr& dst,const\
    \ Ptr& src,Index a,Index b,Index l,Index r) {\n        if (dst==src || r<=a ||\
    \ b<=l) return dst;\n        if (l<=a && b<=r) return src;\n        auto m=a+(b-a)/2;\n\
    \        auto x=overlay(child(dst,false),child(src,false),a,m,l,r);\n        auto\
    \ y=overlay(child(dst,true),child(src,true),m,b,l,r);\n        if (x==y && x->uniform)\
    \ return x;\n        return std::make_shared<Node>(std::move(x),std::move(y));\n\
    \    }\n    template<class Emit>\n    static void diff(const Ptr& p,const Ptr&\
    \ q,Index a,Index b,Index l,Index r,Emit& emit) {\n        if (p==q || r<=a ||\
    \ b<=l) return;\n        if (p->uniform && q->uniform) {\n            if (!(*p->uniform==*q->uniform))\
    \ emit(l>a?l:a,r<b?r:b);\n            return;\n        }\n        auto m=a+(b-a)/2;\n\
    \        diff(child(p,false),child(q,false),a,m,l,r,emit);\n        diff(child(p,true),child(q,true),m,b,l,r,emit);\n\
    \    }\n    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw\
    \ std::out_of_range(\"PersistentArray range\");\n    }\npublic:\n    PersistentArray(Index\
    \ n,const T& initial):PersistentArray(n,std::make_shared<Node>(initial)) {}\n\
    \    Index size() const { return n_; }\n    // Returned by value: it can outlive\
    \ this version.\n    T get(Index i) const {\n        if (i>=n_) throw std::out_of_range(\"\
    PersistentArray index\");\n        Index a=0,b=n_;\n        auto* p=&root_;\n\
    \        while (!(*p)->uniform) {\n            auto m=a+(b-a)/2;\n           \
    \ if (i<m) { p=&(*p)->left; b=m; }\n            else { p=&(*p)->right; a=m; }\n\
    \        }\n        return *(*p)->uniform;\n    }\n    PersistentArray fill(Index\
    \ l,Index r,const T& value) const {\n        check(l,r);\n        if (l==r) return\
    \ *this;\n        return PersistentArray(n_,overlay(root_,std::make_shared<Node>(value),0,n_,l,r));\n\
    \    }\n    PersistentArray set(Index i,const T& value) const {\n        if (i>=n_)\
    \ throw std::out_of_range(\"PersistentArray index\");\n        return fill(i,i+1,value);\n\
    \    }\n    PersistentArray copy(Index l,Index r,const PersistentArray& source)\
    \ const {\n        check(l,r);\n        if (n_!=source.n_) throw std::invalid_argument(\"\
    PersistentArray length\");\n        if (l==r) return *this;\n        return PersistentArray(n_,overlay(root_,source.root_,0,n_,l,r));\n\
    \    }\n    // Emits disjoint increasing (not necessarily maximal) differing ranges.\n\
    \    template<class Emit>\n    void differences(Index l,Index r,const PersistentArray&\
    \ other,Emit emit) const {\n        check(l,r);\n        if (n_!=other.n_) throw\
    \ std::invalid_argument(\"PersistentArray length\");\n        if (l<r) diff(root_,other.root_,0,n_,l,r,emit);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentArray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentArray.hpp.html\n\
    #include <cstdint>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// Immutable array; copying a\
    \ handle does not copy elements.\ntemplate<class T>\nclass PersistentArray {\n\
    public:\n    using Index=std::uint64_t;\nprivate:\n    struct Node;\n    using\
    \ Ptr=std::shared_ptr<const Node>;\n    struct Node {\n        std::optional<T>\
    \ uniform;\n        Ptr left,right;\n        explicit Node(const T& x):uniform(x)\
    \ {}\n        Node(Ptr a,Ptr b):left(std::move(a)),right(std::move(b)) {}\n  \
    \  };\n    Index n_;\n    Ptr root_;\n    PersistentArray(Index n,Ptr root):n_(n),root_(std::move(root))\
    \ {}\n    static const Ptr& child(const Ptr& p,bool right) {\n        return p->uniform\
    \ ? p : (right?p->right:p->left);\n    }\n    static Ptr overlay(const Ptr& dst,const\
    \ Ptr& src,Index a,Index b,Index l,Index r) {\n        if (dst==src || r<=a ||\
    \ b<=l) return dst;\n        if (l<=a && b<=r) return src;\n        auto m=a+(b-a)/2;\n\
    \        auto x=overlay(child(dst,false),child(src,false),a,m,l,r);\n        auto\
    \ y=overlay(child(dst,true),child(src,true),m,b,l,r);\n        if (x==y && x->uniform)\
    \ return x;\n        return std::make_shared<Node>(std::move(x),std::move(y));\n\
    \    }\n    template<class Emit>\n    static void diff(const Ptr& p,const Ptr&\
    \ q,Index a,Index b,Index l,Index r,Emit& emit) {\n        if (p==q || r<=a ||\
    \ b<=l) return;\n        if (p->uniform && q->uniform) {\n            if (!(*p->uniform==*q->uniform))\
    \ emit(l>a?l:a,r<b?r:b);\n            return;\n        }\n        auto m=a+(b-a)/2;\n\
    \        diff(child(p,false),child(q,false),a,m,l,r,emit);\n        diff(child(p,true),child(q,true),m,b,l,r,emit);\n\
    \    }\n    void check(Index l,Index r) const {\n        if (l>r || r>n_) throw\
    \ std::out_of_range(\"PersistentArray range\");\n    }\npublic:\n    PersistentArray(Index\
    \ n,const T& initial):PersistentArray(n,std::make_shared<Node>(initial)) {}\n\
    \    Index size() const { return n_; }\n    // Returned by value: it can outlive\
    \ this version.\n    T get(Index i) const {\n        if (i>=n_) throw std::out_of_range(\"\
    PersistentArray index\");\n        Index a=0,b=n_;\n        auto* p=&root_;\n\
    \        while (!(*p)->uniform) {\n            auto m=a+(b-a)/2;\n           \
    \ if (i<m) { p=&(*p)->left; b=m; }\n            else { p=&(*p)->right; a=m; }\n\
    \        }\n        return *(*p)->uniform;\n    }\n    PersistentArray fill(Index\
    \ l,Index r,const T& value) const {\n        check(l,r);\n        if (l==r) return\
    \ *this;\n        return PersistentArray(n_,overlay(root_,std::make_shared<Node>(value),0,n_,l,r));\n\
    \    }\n    PersistentArray set(Index i,const T& value) const {\n        if (i>=n_)\
    \ throw std::out_of_range(\"PersistentArray index\");\n        return fill(i,i+1,value);\n\
    \    }\n    PersistentArray copy(Index l,Index r,const PersistentArray& source)\
    \ const {\n        check(l,r);\n        if (n_!=source.n_) throw std::invalid_argument(\"\
    PersistentArray length\");\n        if (l==r) return *this;\n        return PersistentArray(n_,overlay(root_,source.root_,0,n_,l,r));\n\
    \    }\n    // Emits disjoint increasing (not necessarily maximal) differing ranges.\n\
    \    template<class Emit>\n    void differences(Index l,Index r,const PersistentArray&\
    \ other,Emit emit) const {\n        check(l,r);\n        if (n_!=other.n_) throw\
    \ std::invalid_argument(\"PersistentArray length\");\n        if (l<r) diff(root_,other.root_,0,n_,l,r,emit);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentArray.hpp
  requiredBy:
  - tests/daily_distinct_modulo_snapshots.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/PersistentArray.hpp
layout: document
title: "\u7248\u7BA1\u7406\u30FB\u533A\u9593\u30B3\u30D4\u30FC\u304C\u3067\u304D\u308B\
  \u6C38\u7D9A\u914D\u5217"
---

初期値がすべて等しい長さ $N$ の配列と、
過去の版からの点代入・区間代入・同じ添字範囲のコピーが与えられる。
任意の版の要素、または二つの版で値が異なる区間を求める。

## API

- `PersistentArray<T>(n, initial)`：全体が `initial` の版を作る。
- `get(i)`：要素を値で返します。`size()` は長さ。
- `set(i,x)`、`fill(l,r,x)`：値を変更した新しい版を返す。元の版は変わらない。
- `copy(l,r,source)`：`source` の $[l,r)$ を同じ位置にコピーした新しい版を返します。別の添字への移動や長さの変更はできません。
- `differences(l,r,other,emit)`：値が異なる位置を、互いに素な半開区間にして左から `emit(begin,end)` に渡す。隣接する区間を一つにまとめる保証はない。

添字は `std::uint64_t`。長さ $0$ に対応し、空の版では端点 $(0,0)$ の操作だけが有効です。範囲外や逆順の端点は `std::out_of_range`。
`copy` と `differences` では、空区間でも版の長さが同じでなければ `std::invalid_argument`。
値はコピー可能とし、`differences` を使う場合のみ等値比較が必要です。
領域がほぼ同じ二つのスナップショットから変更箇所を抜き出す場合に使える。

## 計算量

$N$ に比例する初期化は不要。初期版の構築・版オブジェクトのコピー構築は $O(1)$。ただし、代入で古い版を上書きすると、その版だけが持っていたノードの解放が別途発生し得ます。
各要素取得・変更・区間コピーは $O(\log N)$ 時間（$N\le1$ では定数時間）、
変更と区間コピーは同じ上界の追加ノードを使う（値の操作は定数時間とする）。
参照を共有している部分木を比較せずに飛ばすが、差分列挙は共有されていない部分を調べるので最悪 $O(N)$。
参照のなくなったノードの解放費用は総作成数に償却される。

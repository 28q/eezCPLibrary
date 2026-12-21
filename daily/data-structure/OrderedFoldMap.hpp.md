---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_advanced_range_maps.cpp
    title: tests/daily_advanced_range_maps.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp
    title: verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/OrderedFoldMap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OrderedFoldMap.hpp
  bundledCode: "#line 2 \"daily/data-structure/OrderedFoldMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/OrderedFoldMap.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <memory>\n\
    #include <optional>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key,class T,class Op,class Less=std::less<Key>>\nclass OrderedFoldMap {\n  \
    \  using S=std::size_t;\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n\
    \    struct Node{\n        Key key;\n        T value,fold;\n        std::uint64_t\
    \ priority;\n        S size=1;\n        Ptr left,right;\n        Node(Key k,T\
    \ v,std::uint64_t p):key(std::move(k)),value(std::move(v)),fold(value),priority(p){}\n\
    \    };\n    Ptr root_;\n    T id_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Less less_;\n    std::uint64_t seed_;\n\n    std::uint64_t priority(){\n   \
    \     auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    static S count(const Ptr& p){return p?p->size:0;}\n    const T& fold(const\
    \ Ptr& p) const{return p?p->fold:id_;}\n    void pull(Node& p){\n        p.size=1+count(p.left)+count(p.right);\n\
    \        p.fold=op_(op_(fold(p.left),p.value),fold(p.right));\n    }\n    template<bool\
    \ Left>\n    void rotate(Ptr& p){\n        auto& side=Left?p->left:p->right;\n\
    \        auto q=std::move(side);\n        auto& other=Left?q->right:q->left;\n\
    \        side=std::move(other);\n        pull(*p);\n        other=std::move(p);pull(*q);p=std::move(q);\n\
    \    }\n    void edit(Ptr& p,Key& key,T& value){\n        if(!p){p=std::make_unique<Node>(std::move(key),std::move(value),priority());return;}\n\
    \        if(less_(key,p->key)){edit(p->left,key,value);if(p->left->priority<p->priority)rotate<true>(p);}\n\
    \        else if(less_(p->key,key)){edit(p->right,key,value);if(p->right->priority<p->priority)rotate<false>(p);}\n\
    \        else p->value=std::move(value);\n        pull(*p);\n    }\n    Ptr join(Ptr\
    \ a,Ptr b) {\n        if(!a)return b;\n        if(!b)return a;\n        if(a->priority<b->priority){a->right=join(std::move(a->right),std::move(b));pull(*a);return\
    \ a;}\n        b->left=join(std::move(a),std::move(b->left));pull(*b);return b;\n\
    \    }\n    bool erase(Ptr& p,const Key& key){\n        if(!p)return false;\n\
    \        bool erased;\n        if(less_(key,p->key))erased=erase(p->left,key);\n\
    \        else if(less_(p->key,key))erased=erase(p->right,key);\n        else{p=join(std::move(p->left),std::move(p->right));return\
    \ true;}\n        if(erased)pull(*p);\n        return erased;\n    }\n    T before(const\
    \ Ptr& p,const Key& key) const {\n        if(!p)return id_;\n        if(!less_(p->key,key))return\
    \ before(p->left,key);\n        return op_(op_(fold(p->left),p->value),before(p->right,key));\n\
    \    }\n    T from(const Ptr& p,const Key& key) const {\n        if(!p)return\
    \ id_;\n        if(less_(p->key,key))return from(p->right,key);\n        return\
    \ op_(from(p->left,key),op_(p->value,fold(p->right)));\n    }\n\npublic:\n   \
    \ explicit OrderedFoldMap(T id,Op op,Less less={},std::uint64_t seed=0x5576c9538f712eabULL)\n\
    \        :id_(std::move(id)),op_(std::move(op)),less_(std::move(less)),seed_(seed){}\n\
    \    void set(Key key,T value){edit(root_,key,value);}\n    bool erase(const Key&\
    \ key){return erase(root_,key);}\n    const T* find(const Key& key) const {\n\
    \        const Node* p=root_.get();\n        while(p) {\n            if(less_(key,p->key))p=p->left.get();\n\
    \            else if(less_(p->key,key))p=p->right.get();\n            else return\
    \ &p->value;\n        }\n        return nullptr;\n    }\n    S size() const {return\
    \ count(root_);}\n    S order_of_key(const Key& key) const {\n        S seen=0;const\
    \ Node* p=root_.get();\n        while(p) {\n            if(less_(p->key,key)){seen+=1+count(p->left);p=p->right.get();}\n\
    \            else p=p->left.get();\n        }\n        return seen;\n    }\n \
    \   std::optional<std::pair<Key,T>> kth(S i) const {\n        auto p=root_.get();\n\
    \        while(p){\n            S left=count(p->left);\n            if(i==left)return\
    \ std::pair<Key,T>{p->key,p->value};\n            if(i<left)p=p->left.get();\n\
    \            else{i-=left+1;p=p->right.get();}\n        }\n        return std::nullopt;\n\
    \    }\n    T range_fold(const Key& lo,const Key& hi) const {\n        if(!less_(lo,hi))return\
    \ id_;\n        auto p=root_.get();\n        while(p){\n            if(less_(p->key,lo))p=p->right.get();\n\
    \            else if(!less_(p->key,hi))p=p->left.get();\n            else return\
    \ op_(from(p->left,lo),op_(p->value,before(p->right,hi)));\n        }\n      \
    \  return id_;\n    }\n    T all_fold() const {return fold(root_);}\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OrderedFoldMap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/OrderedFoldMap.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <memory>\n\
    #include <optional>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Key,class T,class Op,class Less=std::less<Key>>\nclass OrderedFoldMap {\n  \
    \  using S=std::size_t;\n    struct Node;\n    using Ptr=std::unique_ptr<Node>;\n\
    \    struct Node{\n        Key key;\n        T value,fold;\n        std::uint64_t\
    \ priority;\n        S size=1;\n        Ptr left,right;\n        Node(Key k,T\
    \ v,std::uint64_t p):key(std::move(k)),value(std::move(v)),fold(value),priority(p){}\n\
    \    };\n    Ptr root_;\n    T id_;\n    [[no_unique_address]] Op op_;\n    [[no_unique_address]]\
    \ Less less_;\n    std::uint64_t seed_;\n\n    std::uint64_t priority(){\n   \
    \     auto x=(seed_+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    static S count(const Ptr& p){return p?p->size:0;}\n    const T& fold(const\
    \ Ptr& p) const{return p?p->fold:id_;}\n    void pull(Node& p){\n        p.size=1+count(p.left)+count(p.right);\n\
    \        p.fold=op_(op_(fold(p.left),p.value),fold(p.right));\n    }\n    template<bool\
    \ Left>\n    void rotate(Ptr& p){\n        auto& side=Left?p->left:p->right;\n\
    \        auto q=std::move(side);\n        auto& other=Left?q->right:q->left;\n\
    \        side=std::move(other);\n        pull(*p);\n        other=std::move(p);pull(*q);p=std::move(q);\n\
    \    }\n    void edit(Ptr& p,Key& key,T& value){\n        if(!p){p=std::make_unique<Node>(std::move(key),std::move(value),priority());return;}\n\
    \        if(less_(key,p->key)){edit(p->left,key,value);if(p->left->priority<p->priority)rotate<true>(p);}\n\
    \        else if(less_(p->key,key)){edit(p->right,key,value);if(p->right->priority<p->priority)rotate<false>(p);}\n\
    \        else p->value=std::move(value);\n        pull(*p);\n    }\n    Ptr join(Ptr\
    \ a,Ptr b) {\n        if(!a)return b;\n        if(!b)return a;\n        if(a->priority<b->priority){a->right=join(std::move(a->right),std::move(b));pull(*a);return\
    \ a;}\n        b->left=join(std::move(a),std::move(b->left));pull(*b);return b;\n\
    \    }\n    bool erase(Ptr& p,const Key& key){\n        if(!p)return false;\n\
    \        bool erased;\n        if(less_(key,p->key))erased=erase(p->left,key);\n\
    \        else if(less_(p->key,key))erased=erase(p->right,key);\n        else{p=join(std::move(p->left),std::move(p->right));return\
    \ true;}\n        if(erased)pull(*p);\n        return erased;\n    }\n    T before(const\
    \ Ptr& p,const Key& key) const {\n        if(!p)return id_;\n        if(!less_(p->key,key))return\
    \ before(p->left,key);\n        return op_(op_(fold(p->left),p->value),before(p->right,key));\n\
    \    }\n    T from(const Ptr& p,const Key& key) const {\n        if(!p)return\
    \ id_;\n        if(less_(p->key,key))return from(p->right,key);\n        return\
    \ op_(from(p->left,key),op_(p->value,fold(p->right)));\n    }\n\npublic:\n   \
    \ explicit OrderedFoldMap(T id,Op op,Less less={},std::uint64_t seed=0x5576c9538f712eabULL)\n\
    \        :id_(std::move(id)),op_(std::move(op)),less_(std::move(less)),seed_(seed){}\n\
    \    void set(Key key,T value){edit(root_,key,value);}\n    bool erase(const Key&\
    \ key){return erase(root_,key);}\n    const T* find(const Key& key) const {\n\
    \        const Node* p=root_.get();\n        while(p) {\n            if(less_(key,p->key))p=p->left.get();\n\
    \            else if(less_(p->key,key))p=p->right.get();\n            else return\
    \ &p->value;\n        }\n        return nullptr;\n    }\n    S size() const {return\
    \ count(root_);}\n    S order_of_key(const Key& key) const {\n        S seen=0;const\
    \ Node* p=root_.get();\n        while(p) {\n            if(less_(p->key,key)){seen+=1+count(p->left);p=p->right.get();}\n\
    \            else p=p->left.get();\n        }\n        return seen;\n    }\n \
    \   std::optional<std::pair<Key,T>> kth(S i) const {\n        auto p=root_.get();\n\
    \        while(p){\n            S left=count(p->left);\n            if(i==left)return\
    \ std::pair<Key,T>{p->key,p->value};\n            if(i<left)p=p->left.get();\n\
    \            else{i-=left+1;p=p->right.get();}\n        }\n        return std::nullopt;\n\
    \    }\n    T range_fold(const Key& lo,const Key& hi) const {\n        if(!less_(lo,hi))return\
    \ id_;\n        auto p=root_.get();\n        while(p){\n            if(less_(p->key,lo))p=p->right.get();\n\
    \            else if(!less_(p->key,hi))p=p->left.get();\n            else return\
    \ op_(from(p->left,lo),op_(p->value,before(p->right,hi)));\n        }\n      \
    \  return id_;\n    }\n    T all_fold() const {return fold(root_);}\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/OrderedFoldMap.hpp
  requiredBy:
  - tests/daily_advanced_range_maps.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-ordered-map-composition.test.cpp
documentation_of: daily/data-structure/OrderedFoldMap.hpp
layout: document
title: "\u672A\u767B\u9332\u30AD\u30FC\u3067\u4F5C\u308B\u9806\u5E8F\u4ED8\u304D\u533A\
  \u9593\u7A4D\u30DE\u30C3\u30D7"
---

比較可能なキーへの値代入・削除が与えられる。指定キー範囲の値をキー順で集約し、指定順位のキーと値を求める。

## API

- `OrderedFoldMap<Key,T,Op,Less>(identity,op,less,seed)`：空のマップを作る。キーの事前登録は不要。
- `set(key,value)` / `erase(key)` / `find(key)`：代入、削除、点の検索。不在なら検索結果は `nullptr`。見つかれば格納値への `const T*`。後の再代入はこの値を上書きするので、スナップショットとして使うならコピーする。
  `erase` は削除できた場合だけ `true`。該当要素を消した後に検索ポインタを使わない。
- `range_fold(lo,hi)`：比較順の $[lo,hi)$ に含まれる値を順番どおり集約。空集合や、比較順で下端が上端に先行しない場合は単位元。`all_fold()`：全体の集約値をコピーして返す。`size()` はキーの種類数。
- `order_of_key(key)`：比較順で厳密に前の要素数。`kth(i)`：$0$ 始まりの順位の `pair`。なければ `std::nullopt`。

キーは狭義弱順序、集約は結合的で両側単位元があること。例えばアフィン写像の順番どおりの合成を扱える。
比較上同値のキーへの再代入は値だけを変更する。順位照会はそのキーを最初に挿入したときの表現を返す。削除して登録し直せば新しい表現になる。
例えば降順比較なら区間端も降順で渡す。固定 seed を操作列が狙って選ぶ場合に均衡は保証しない。

## 計算量

要素数 $N$ で更新・区間照会・順位照会は期待 $O(\log N)$（$N\le1$ では定数時間）、全体集約と要素数取得は $O(1)$、領域は $O(N)$。木が偏ったときは探索・更新・区間照会の最悪時間が $O(N)$。
各比較、値のコピー、集約演算の費用を定数とした場合。

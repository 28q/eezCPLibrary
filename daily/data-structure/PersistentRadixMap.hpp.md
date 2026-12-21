---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_key_versions_and_stabbing.cpp
    title: tests/daily_key_versions_and_stabbing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRadixMap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRadixMap.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentRadixMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRadixMap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <deque>\n#include <functional>\n#include <limits>\n\
    #include <memory>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\n// Branching snapshots of an unregistered unsigned-key\
    \ map. Patricia\n// paths are compressed; internal nodes carry only key metadata.\n\
    template<std::unsigned_integral Key,class T>\nrequires (!std::same_as<Key,bool>\
    \ && std::numeric_limits<Key>::digits<=64)\nclass PersistentRadixMap {\n    using\
    \ Id=std::uint32_t;\n    struct Node { Key key,bit; Id first,second,count; };\n\
    \    struct Arena {\n        std::deque<Node> nodes;\n        std::deque<T> values;\n\
    \        Node get(Id i) const { return nodes[i-1]; }\n        Id size(Id i) const\
    \ { return i?get(i).count:0; }\n        Id add(Node p) {\n            if (nodes.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"radix map nodes\");\n            nodes.push_back(p);\n\
    \            return static_cast<Id>(nodes.size());\n        }\n        Id leaf(Key\
    \ key,const T& value) {\n            if (values.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"radix map values\");\n            const auto i=static_cast<Id>(values.size());\n\
    \            values.push_back(value);\n            return add({key,0,i,0,1});\n\
    \        }\n        Id branch(Key bit,Id a,Id b) {\n            if (!a || !b)\
    \ return a?a:b;\n            return add({get(a).key,bit,a,b,static_cast<Id>(size(a)+size(b))});\n\
    \        }\n    };\n    std::shared_ptr<Arena> arena_;\n    Id root_=0;\n\n  \
    \  PersistentRadixMap(std::shared_ptr<Arena> a,Id p):arena_(std::move(a)),root_(p)\
    \ {}\n    static Key differing_bit(Key a,Key b) { return std::bit_floor(static_cast<Key>(a^b));\
    \ }\n    Id insert(Id p,Id v,Key x) const {\n        if (!p) return v;\n     \
    \   const auto n=arena_->get(p);\n        const auto bit=differing_bit(n.key,x);\n\
    \        if (!n.bit && !bit) return v;\n        if (bit>n.bit)\n            return\
    \ (x&bit)?arena_->branch(bit,p,v):arena_->branch(bit,v,p);\n        if (x&n.bit)\
    \ return arena_->branch(n.bit,n.first,insert(n.second,v,x));\n        return arena_->branch(n.bit,insert(n.first,v,x),n.second);\n\
    \    }\n    Id remove(Id p,Key x) const {\n        if (!p) return 0;\n       \
    \ const auto n=arena_->get(p);\n        if (!n.bit) return n.key==x?0:p;\n   \
    \     if (differing_bit(n.key,x)>n.bit) return p;\n        if (x&n.bit) {\n  \
    \          const auto t=remove(n.second,x);\n            return t==n.second?p:arena_->branch(n.bit,n.first,t);\n\
    \        }\n        const auto t=remove(n.first,x);\n        return t==n.first?p:arena_->branch(n.bit,t,n.second);\n\
    \    }\n    Id find(Key x) const {\n        auto p=root_;\n        while (p) {\n\
    \            const auto n=arena_->get(p);\n            if (!n.bit) return n.key==x?p:0;\n\
    \            if (differing_bit(n.key,x)>n.bit) return 0;\n            p=(x&n.bit)?n.second:n.first;\n\
    \        }\n        return 0;\n    }\n    template<class Emit>\n    static void\
    \ one_side(const Arena& a,Id p,bool before,Emit& emit) {\n        if (!p) return;\n\
    \        const auto n=a.get(p);\n        if (n.bit) {\n            one_side(a,n.first,before,emit);\n\
    \            one_side(a,n.second,before,emit);\n        } else {\n           \
    \ const std::optional<T> v(a.values[n.first]),empty;\n            if (before)\
    \ emit(n.key,v,empty);\n            else emit(n.key,empty,v);\n        }\n   \
    \ }\n    template<class Emit,class Equal>\n    static void diff(const Arena& a,Id\
    \ i,const Arena& b,Id j,Emit& emit,Equal& eq) {\n        if (&a==&b && i==j) return;\n\
    \        if (!i) { one_side(b,j,false,emit); return; }\n        if (!j) { one_side(a,i,true,emit);\
    \ return; }\n        const auto x=a.get(i),y=b.get(j);\n        if (differing_bit(x.key,y.key)>std::max(x.bit,y.bit))\
    \ {\n            if (x.key<y.key) { one_side(a,i,true,emit); one_side(b,j,false,emit);\
    \ }\n            else { one_side(b,j,false,emit); one_side(a,i,true,emit); }\n\
    \        } else if (x.bit>y.bit) {\n            if (y.key&x.bit) { one_side(a,x.first,true,emit);\
    \ diff(a,x.second,b,j,emit,eq); }\n            else { diff(a,x.first,b,j,emit,eq);\
    \ one_side(a,x.second,true,emit); }\n        } else if (y.bit>x.bit) {\n     \
    \       if (x.key&y.bit) { one_side(b,y.first,false,emit); diff(a,i,b,y.second,emit,eq);\
    \ }\n            else { diff(a,i,b,y.first,emit,eq); one_side(b,y.second,false,emit);\
    \ }\n        } else if (x.bit) {\n            diff(a,x.first,b,y.first,emit,eq);\n\
    \            diff(a,x.second,b,y.second,emit,eq);\n        } else {\n        \
    \    const std::optional<T> u(a.values[x.first]),v(b.values[y.first]);\n     \
    \       if (!eq(*u,*v)) emit(x.key,u,v);\n        }\n    }\npublic:\n    struct\
    \ Entry { Key key; T value; };\n    PersistentRadixMap():arena_(std::make_shared<Arena>())\
    \ {}\n    std::uint32_t size() const { return arena_->size(root_); }\n    bool\
    \ empty() const { return !root_; }\n    std::size_t allocated_nodes() const {\
    \ return arena_->nodes.size(); }\n    std::size_t allocated_values() const { return\
    \ arena_->values.size(); }\n    bool contains(Key x) const { return find(x)!=0;\
    \ }\n    std::optional<T> get(Key x) const {\n        const auto p=find(x);\n\
    \        return p?std::optional<T>(arena_->values[arena_->get(p).first]):std::nullopt;\n\
    \    }\n    PersistentRadixMap set(Key x,const T& value) const {\n        return\
    \ PersistentRadixMap(arena_,insert(root_,arena_->leaf(x,value),x));\n    }\n \
    \   PersistentRadixMap erase(Key x) const { return PersistentRadixMap(arena_,remove(root_,x));\
    \ }\n    std::uint32_t order_of_key(Key x) const {\n        auto p=root_;\n  \
    \      Id count=0;\n        while (p) {\n            const auto n=arena_->get(p);\n\
    \            if (x<=n.key) break;\n            if (!n.bit || differing_bit(x,n.key)>n.bit)\
    \ return count+n.count;\n            if (x&n.bit) { count+=arena_->size(n.first);\
    \ p=n.second; }\n            else p=n.first;\n        }\n        return count;\n\
    \    }\n    std::optional<Entry> kth(std::uint32_t k) const {\n        if (k>=size())\
    \ return std::nullopt;\n        auto p=root_;\n        for (;;) {\n          \
    \  const auto n=arena_->get(p);\n            if (!n.bit) return Entry{n.key,arena_->values[n.first]};\n\
    \            const auto a=arena_->size(n.first);\n            if (k<a) p=n.first;\n\
    \            else { k-=a; p=n.second; }\n        }\n    }\n    template<class\
    \ Emit,class Equal=std::equal_to<T>>\n    void differences(const PersistentRadixMap&\
    \ other,Emit emit,Equal eq=Equal{}) const {\n        // Hold both arenas alive\
    \ for the entire traversal, even if the\n        // callback updates an external\
    \ handle to the old versions.\n        const auto a=arena_,b=other.arena_;\n \
    \       diff(*a,root_,*b,other.root_,emit,eq);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRadixMap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRadixMap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <deque>\n#include <functional>\n#include <limits>\n\
    #include <memory>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\n// Branching snapshots of an unregistered unsigned-key\
    \ map. Patricia\n// paths are compressed; internal nodes carry only key metadata.\n\
    template<std::unsigned_integral Key,class T>\nrequires (!std::same_as<Key,bool>\
    \ && std::numeric_limits<Key>::digits<=64)\nclass PersistentRadixMap {\n    using\
    \ Id=std::uint32_t;\n    struct Node { Key key,bit; Id first,second,count; };\n\
    \    struct Arena {\n        std::deque<Node> nodes;\n        std::deque<T> values;\n\
    \        Node get(Id i) const { return nodes[i-1]; }\n        Id size(Id i) const\
    \ { return i?get(i).count:0; }\n        Id add(Node p) {\n            if (nodes.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"radix map nodes\");\n            nodes.push_back(p);\n\
    \            return static_cast<Id>(nodes.size());\n        }\n        Id leaf(Key\
    \ key,const T& value) {\n            if (values.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"radix map values\");\n            const auto i=static_cast<Id>(values.size());\n\
    \            values.push_back(value);\n            return add({key,0,i,0,1});\n\
    \        }\n        Id branch(Key bit,Id a,Id b) {\n            if (!a || !b)\
    \ return a?a:b;\n            return add({get(a).key,bit,a,b,static_cast<Id>(size(a)+size(b))});\n\
    \        }\n    };\n    std::shared_ptr<Arena> arena_;\n    Id root_=0;\n\n  \
    \  PersistentRadixMap(std::shared_ptr<Arena> a,Id p):arena_(std::move(a)),root_(p)\
    \ {}\n    static Key differing_bit(Key a,Key b) { return std::bit_floor(static_cast<Key>(a^b));\
    \ }\n    Id insert(Id p,Id v,Key x) const {\n        if (!p) return v;\n     \
    \   const auto n=arena_->get(p);\n        const auto bit=differing_bit(n.key,x);\n\
    \        if (!n.bit && !bit) return v;\n        if (bit>n.bit)\n            return\
    \ (x&bit)?arena_->branch(bit,p,v):arena_->branch(bit,v,p);\n        if (x&n.bit)\
    \ return arena_->branch(n.bit,n.first,insert(n.second,v,x));\n        return arena_->branch(n.bit,insert(n.first,v,x),n.second);\n\
    \    }\n    Id remove(Id p,Key x) const {\n        if (!p) return 0;\n       \
    \ const auto n=arena_->get(p);\n        if (!n.bit) return n.key==x?0:p;\n   \
    \     if (differing_bit(n.key,x)>n.bit) return p;\n        if (x&n.bit) {\n  \
    \          const auto t=remove(n.second,x);\n            return t==n.second?p:arena_->branch(n.bit,n.first,t);\n\
    \        }\n        const auto t=remove(n.first,x);\n        return t==n.first?p:arena_->branch(n.bit,t,n.second);\n\
    \    }\n    Id find(Key x) const {\n        auto p=root_;\n        while (p) {\n\
    \            const auto n=arena_->get(p);\n            if (!n.bit) return n.key==x?p:0;\n\
    \            if (differing_bit(n.key,x)>n.bit) return 0;\n            p=(x&n.bit)?n.second:n.first;\n\
    \        }\n        return 0;\n    }\n    template<class Emit>\n    static void\
    \ one_side(const Arena& a,Id p,bool before,Emit& emit) {\n        if (!p) return;\n\
    \        const auto n=a.get(p);\n        if (n.bit) {\n            one_side(a,n.first,before,emit);\n\
    \            one_side(a,n.second,before,emit);\n        } else {\n           \
    \ const std::optional<T> v(a.values[n.first]),empty;\n            if (before)\
    \ emit(n.key,v,empty);\n            else emit(n.key,empty,v);\n        }\n   \
    \ }\n    template<class Emit,class Equal>\n    static void diff(const Arena& a,Id\
    \ i,const Arena& b,Id j,Emit& emit,Equal& eq) {\n        if (&a==&b && i==j) return;\n\
    \        if (!i) { one_side(b,j,false,emit); return; }\n        if (!j) { one_side(a,i,true,emit);\
    \ return; }\n        const auto x=a.get(i),y=b.get(j);\n        if (differing_bit(x.key,y.key)>std::max(x.bit,y.bit))\
    \ {\n            if (x.key<y.key) { one_side(a,i,true,emit); one_side(b,j,false,emit);\
    \ }\n            else { one_side(b,j,false,emit); one_side(a,i,true,emit); }\n\
    \        } else if (x.bit>y.bit) {\n            if (y.key&x.bit) { one_side(a,x.first,true,emit);\
    \ diff(a,x.second,b,j,emit,eq); }\n            else { diff(a,x.first,b,j,emit,eq);\
    \ one_side(a,x.second,true,emit); }\n        } else if (y.bit>x.bit) {\n     \
    \       if (x.key&y.bit) { one_side(b,y.first,false,emit); diff(a,i,b,y.second,emit,eq);\
    \ }\n            else { diff(a,i,b,y.first,emit,eq); one_side(b,y.second,false,emit);\
    \ }\n        } else if (x.bit) {\n            diff(a,x.first,b,y.first,emit,eq);\n\
    \            diff(a,x.second,b,y.second,emit,eq);\n        } else {\n        \
    \    const std::optional<T> u(a.values[x.first]),v(b.values[y.first]);\n     \
    \       if (!eq(*u,*v)) emit(x.key,u,v);\n        }\n    }\npublic:\n    struct\
    \ Entry { Key key; T value; };\n    PersistentRadixMap():arena_(std::make_shared<Arena>())\
    \ {}\n    std::uint32_t size() const { return arena_->size(root_); }\n    bool\
    \ empty() const { return !root_; }\n    std::size_t allocated_nodes() const {\
    \ return arena_->nodes.size(); }\n    std::size_t allocated_values() const { return\
    \ arena_->values.size(); }\n    bool contains(Key x) const { return find(x)!=0;\
    \ }\n    std::optional<T> get(Key x) const {\n        const auto p=find(x);\n\
    \        return p?std::optional<T>(arena_->values[arena_->get(p).first]):std::nullopt;\n\
    \    }\n    PersistentRadixMap set(Key x,const T& value) const {\n        return\
    \ PersistentRadixMap(arena_,insert(root_,arena_->leaf(x,value),x));\n    }\n \
    \   PersistentRadixMap erase(Key x) const { return PersistentRadixMap(arena_,remove(root_,x));\
    \ }\n    std::uint32_t order_of_key(Key x) const {\n        auto p=root_;\n  \
    \      Id count=0;\n        while (p) {\n            const auto n=arena_->get(p);\n\
    \            if (x<=n.key) break;\n            if (!n.bit || differing_bit(x,n.key)>n.bit)\
    \ return count+n.count;\n            if (x&n.bit) { count+=arena_->size(n.first);\
    \ p=n.second; }\n            else p=n.first;\n        }\n        return count;\n\
    \    }\n    std::optional<Entry> kth(std::uint32_t k) const {\n        if (k>=size())\
    \ return std::nullopt;\n        auto p=root_;\n        for (;;) {\n          \
    \  const auto n=arena_->get(p);\n            if (!n.bit) return Entry{n.key,arena_->values[n.first]};\n\
    \            const auto a=arena_->size(n.first);\n            if (k<a) p=n.first;\n\
    \            else { k-=a; p=n.second; }\n        }\n    }\n    template<class\
    \ Emit,class Equal=std::equal_to<T>>\n    void differences(const PersistentRadixMap&\
    \ other,Emit emit,Equal eq=Equal{}) const {\n        // Hold both arenas alive\
    \ for the entire traversal, even if the\n        // callback updates an external\
    \ handle to the old versions.\n        const auto a=arena_,b=other.arena_;\n \
    \       diff(*a,root_,*b,other.root_,emit,eq);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentRadixMap.hpp
  requiredBy:
  - tests/daily_key_versions_and_stabbing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/PersistentRadixMap.hpp
layout: document
title: "\u4EFB\u610F\u306E\u6574\u6570\u30AD\u30FC\u3092\u6301\u3064\u6C38\u7D9A\u9023\
  \u60F3\u914D\u5217"
---

符号なし整数キーに対して値を代入・削除する操作が与えられる。
過去の任意の版を基に新しい版を作り、各版の検索や二つの版の差分を求める。

## API

- `PersistentRadixMap<Key,T>()`：空の版を作る。キーは bool を除く 64 ビット以下の符号なし整数型で、事前登録は不要。
- `set(key,value)`、`erase(key)`：変更した新しい版を返す。元の版は変更されない。未登録キーの削除は変更なし。
- `get(key)`、`contains(key)`：値（なければ `nullopt`）、または登録の有無。
- `size()`、`empty()`、`order_of_key(key)`、`kth(k)`：キー数、空判定、指定キー未満のキー数、小さい方から $0$ 始まりの `{key,value}` の optional。順位がキー数以上なら nullopt。値を変えるハンドルではなく、値のコピーを返す。
- `differences(other,emit,equal)`：値が異なるキーをキー昇順で `emit(key,before,after)` に渡す。before はこの版、after は other。登録のない側は `nullopt`。両方に登録されている値だけを equal で比較する。`equal` の既定値は `std::equal_to<T>`。emit に渡す `before`、`after` は一時的な `const std::optional<T>&` なので、後から使うならコピーする。emit の返り値は停止条件に使わない。
- `allocated_nodes()`、`allocated_values()`：その版と同じアリーナに累積されたノード・値の数。

値はコピー可能とする。差分比較を使う場合のみ値の等値判定が必要。
別アリーナの版も比較できる。同じアリーナへの並行した変更には非対応。
一つのアリーナでノード・値ともに $2^{32}-1$ 件が上限。個数超過は `std::length_error`。
共有アリーナは最後の版がなくなるまで、使わなくなった版の記録も保持する。版を捨てたりキーを削除しても allocated_nodes・allocated_values は減らない。
同値への set も新しい値を格納する。元の版の検索結果は変わらないが、共有アリーナの割当数は増える。

## 計算量

キーのビット幅を $W$ とする。検索・順位・更新は $O(W)$、
各更新の追加ノードは $O(W)$、新しい値は高々一つ。版のハンドルのコピーとサイズ取得は $O(1)$。
圧縮した二分トライで版の差分をたどり、共有ノードを飛ばす。
キー数が各 $N,M$ の二版の差分列挙は最悪 $O(N+M)$。同じアリーナで根も同じ版同士なら定数時間で終わる。コールバックの費用は別。値のコピーと比較は定数時間とする。

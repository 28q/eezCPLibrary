---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/persistent_range_fold.cpp
    title: tests/persistent_range_fold.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRangeFold.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentRangeFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeFold.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Fixed-size persistent lazy segment tree. Apply(action,value,length)\
    \ acts\n// on an aggregate; Compose(newer,older) represents newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass PersistentRangeFold\
    \ {\npublic:\n    using Version=std::size_t;\n\nprivate:\n    using Tag=std::optional<Action>;\n\
    \    struct Node { T value; Tag tag; int left,right; };\n    int n;\n    T id;\n\
    \    [[no_unique_address]] Combine combine;\n    [[no_unique_address]] Map map;\n\
    \    [[no_unique_address]] Compose compose;\n    std::vector<Node> arena;\n  \
    \  std::vector<int> roots;\n\n    static int checked_size(std::size_t size) {\n\
    \        if(size>std::size_t(std::numeric_limits<int>::max()/2))\n           \
    \ throw std::length_error(\"persistent range too large\");\n        return int(size);\n\
    \    }\n    int save(Node node) {\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"persistent node index overflow\");\n  \
    \      int i=int(arena.size());\n        arena.push_back(std::move(node));\n \
    \       return i;\n    }\n    Version version(int root) {\n        roots.push_back(root);\n\
    \        return roots.size()-1;\n    }\n    void check_range(int l,int r) const\
    \ {\n        if(l<0 || l>r || r>n) throw std::out_of_range(\"invalid persistent\
    \ range\");\n    }\n    Tag joined(const Tag& newer,const Tag& older) const {\n\
    \        if(newer && older) return compose(*newer,*older);\n        return newer?newer:older;\n\
    \    }\n    int pull(int a,int b) {\n        return save({combine(arena[a].value,arena[b].value),std::nullopt,a,b});\n\
    \    }\n    int build(std::span<const T> initial,int l,int r) {\n        if(r-l==1)\
    \ return save({initial[l],std::nullopt,-1,-1});\n        int m=l+(r-l)/2;\n  \
    \      int a=build(initial,l,m),b=build(initial,m,r);\n        return pull(a,b);\n\
    \    }\n    // A stored aggregate includes its own tag, but not the external carry.\n\
    \    int materialize(int i,int len,const Tag& carry) {\n        if(!carry) return\
    \ i;\n        Node x=arena[i];\n        x.value=map(*carry,x.value,len);\n   \
    \     if(len>1) x.tag=joined(carry,x.tag);\n        return save(std::move(x));\n\
    \    }\n    int update(int i,int l,int r,int ql,int qr,const Tag& action,const\
    \ Tag& carry) {\n        if(qr<=l || r<=ql) return materialize(i,r-l,carry);\n\
    \        if(ql<=l && r<=qr) return materialize(i,r-l,joined(action,carry));\n\
    \        const auto c=joined(carry,arena[i].tag);\n        const int a=arena[i].left,b=arena[i].right,m=l+(r-l)/2;\n\
    \        int x=update(a,l,m,ql,qr,action,c),y=update(b,m,r,ql,qr,action,c);\n\
    \        return pull(x,y);\n    }\n    int copy_range(int dst,int src,int l,int\
    \ r,int ql,int qr,const Tag& to,const Tag& from) {\n        if(qr<=l || r<=ql)\
    \ return materialize(dst,r-l,to);\n        if(ql<=l && r<=qr) return materialize(src,r-l,from);\n\
    \        const auto dc=joined(to,arena[dst].tag),sc=joined(from,arena[src].tag);\n\
    \        const int dl=arena[dst].left,dr=arena[dst].right;\n        const int\
    \ sl=arena[src].left,sr=arena[src].right,m=l+(r-l)/2;\n        int x=copy_range(dl,sl,l,m,ql,qr,dc,sc);\n\
    \        int y=copy_range(dr,sr,m,r,ql,qr,dc,sc);\n        return pull(x,y);\n\
    \    }\n    T read(int i,int l,int r,int ql,int qr,const Tag& carry) const {\n\
    \        if(qr<=l || r<=ql) return id;\n        const Node& x=arena[i]; // read\
    \ never grows the arena\n        if(ql<=l && r<=qr) return carry?map(*carry,x.value,r-l):x.value;\n\
    \        const auto c=joined(carry,x.tag);\n        int m=l+(r-l)/2;\n       \
    \ return combine(read(x.left,l,m,ql,qr,c),read(x.right,m,r,ql,qr,c));\n    }\n\
    \npublic:\n    PersistentRangeFold(std::span<const T> initial,T identity,\n  \
    \                      Combine combine_op,Map mapping,Compose composition)\n \
    \       : n(checked_size(initial.size())),id(std::move(identity)),\n         \
    \ combine(std::move(combine_op)),map(std::move(mapping)),compose(std::move(composition))\
    \ {\n        if(n) arena.reserve(2*std::size_t(n)-1);\n        roots.push_back(n?build(initial,0,n):-1);\n\
    \    }\n    static constexpr Version initial_version() { return 0; }\n    int\
    \ size() const { return n; }\n    std::size_t storage_nodes() const { return arena.size();\
    \ }\n\n    Version apply(Version base,int l,int r,const Action& action) {\n  \
    \      check_range(l,r);\n        const int v=roots.at(base);\n        return\
    \ version(l==r?v:update(v,0,n,l,r,Tag(action),std::nullopt));\n    }\n    Version\
    \ splice(Version dst,Version src,int l,int r) {\n        check_range(l,r);\n \
    \       const int d=roots.at(dst),s=roots.at(src);\n        return version(l==r\
    \ || d==s?d:copy_range(d,s,0,n,l,r,std::nullopt,std::nullopt));\n    }\n    T\
    \ fold(Version v,int l,int r) const {\n        check_range(l,r);\n        const\
    \ int root=roots.at(v);\n        return l==r?id:read(root,0,n,l,r,std::nullopt);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentRangeFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRangeFold.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Fixed-size persistent lazy segment tree. Apply(action,value,length)\
    \ acts\n// on an aggregate; Compose(newer,older) represents newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass PersistentRangeFold\
    \ {\npublic:\n    using Version=std::size_t;\n\nprivate:\n    using Tag=std::optional<Action>;\n\
    \    struct Node { T value; Tag tag; int left,right; };\n    int n;\n    T id;\n\
    \    [[no_unique_address]] Combine combine;\n    [[no_unique_address]] Map map;\n\
    \    [[no_unique_address]] Compose compose;\n    std::vector<Node> arena;\n  \
    \  std::vector<int> roots;\n\n    static int checked_size(std::size_t size) {\n\
    \        if(size>std::size_t(std::numeric_limits<int>::max()/2))\n           \
    \ throw std::length_error(\"persistent range too large\");\n        return int(size);\n\
    \    }\n    int save(Node node) {\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"persistent node index overflow\");\n  \
    \      int i=int(arena.size());\n        arena.push_back(std::move(node));\n \
    \       return i;\n    }\n    Version version(int root) {\n        roots.push_back(root);\n\
    \        return roots.size()-1;\n    }\n    void check_range(int l,int r) const\
    \ {\n        if(l<0 || l>r || r>n) throw std::out_of_range(\"invalid persistent\
    \ range\");\n    }\n    Tag joined(const Tag& newer,const Tag& older) const {\n\
    \        if(newer && older) return compose(*newer,*older);\n        return newer?newer:older;\n\
    \    }\n    int pull(int a,int b) {\n        return save({combine(arena[a].value,arena[b].value),std::nullopt,a,b});\n\
    \    }\n    int build(std::span<const T> initial,int l,int r) {\n        if(r-l==1)\
    \ return save({initial[l],std::nullopt,-1,-1});\n        int m=l+(r-l)/2;\n  \
    \      int a=build(initial,l,m),b=build(initial,m,r);\n        return pull(a,b);\n\
    \    }\n    // A stored aggregate includes its own tag, but not the external carry.\n\
    \    int materialize(int i,int len,const Tag& carry) {\n        if(!carry) return\
    \ i;\n        Node x=arena[i];\n        x.value=map(*carry,x.value,len);\n   \
    \     if(len>1) x.tag=joined(carry,x.tag);\n        return save(std::move(x));\n\
    \    }\n    int update(int i,int l,int r,int ql,int qr,const Tag& action,const\
    \ Tag& carry) {\n        if(qr<=l || r<=ql) return materialize(i,r-l,carry);\n\
    \        if(ql<=l && r<=qr) return materialize(i,r-l,joined(action,carry));\n\
    \        const auto c=joined(carry,arena[i].tag);\n        const int a=arena[i].left,b=arena[i].right,m=l+(r-l)/2;\n\
    \        int x=update(a,l,m,ql,qr,action,c),y=update(b,m,r,ql,qr,action,c);\n\
    \        return pull(x,y);\n    }\n    int copy_range(int dst,int src,int l,int\
    \ r,int ql,int qr,const Tag& to,const Tag& from) {\n        if(qr<=l || r<=ql)\
    \ return materialize(dst,r-l,to);\n        if(ql<=l && r<=qr) return materialize(src,r-l,from);\n\
    \        const auto dc=joined(to,arena[dst].tag),sc=joined(from,arena[src].tag);\n\
    \        const int dl=arena[dst].left,dr=arena[dst].right;\n        const int\
    \ sl=arena[src].left,sr=arena[src].right,m=l+(r-l)/2;\n        int x=copy_range(dl,sl,l,m,ql,qr,dc,sc);\n\
    \        int y=copy_range(dr,sr,m,r,ql,qr,dc,sc);\n        return pull(x,y);\n\
    \    }\n    T read(int i,int l,int r,int ql,int qr,const Tag& carry) const {\n\
    \        if(qr<=l || r<=ql) return id;\n        const Node& x=arena[i]; // read\
    \ never grows the arena\n        if(ql<=l && r<=qr) return carry?map(*carry,x.value,r-l):x.value;\n\
    \        const auto c=joined(carry,x.tag);\n        int m=l+(r-l)/2;\n       \
    \ return combine(read(x.left,l,m,ql,qr,c),read(x.right,m,r,ql,qr,c));\n    }\n\
    \npublic:\n    PersistentRangeFold(std::span<const T> initial,T identity,\n  \
    \                      Combine combine_op,Map mapping,Compose composition)\n \
    \       : n(checked_size(initial.size())),id(std::move(identity)),\n         \
    \ combine(std::move(combine_op)),map(std::move(mapping)),compose(std::move(composition))\
    \ {\n        if(n) arena.reserve(2*std::size_t(n)-1);\n        roots.push_back(n?build(initial,0,n):-1);\n\
    \    }\n    static constexpr Version initial_version() { return 0; }\n    int\
    \ size() const { return n; }\n    std::size_t storage_nodes() const { return arena.size();\
    \ }\n\n    Version apply(Version base,int l,int r,const Action& action) {\n  \
    \      check_range(l,r);\n        const int v=roots.at(base);\n        return\
    \ version(l==r?v:update(v,0,n,l,r,Tag(action),std::nullopt));\n    }\n    Version\
    \ splice(Version dst,Version src,int l,int r) {\n        check_range(l,r);\n \
    \       const int d=roots.at(dst),s=roots.at(src);\n        return version(l==r\
    \ || d==s?d:copy_range(d,s,0,n,l,r,std::nullopt,std::nullopt));\n    }\n    T\
    \ fold(Version v,int l,int r) const {\n        check_range(l,r);\n        const\
    \ int root=roots.at(v);\n        return l==r?id:read(root,0,n,l,r,std::nullopt);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentRangeFold.hpp
  requiredBy:
  - tests/persistent_range_fold.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-persistent-range-affine-range-sum.test.cpp
documentation_of: daily/data-structure/PersistentRangeFold.hpp
layout: document
title: "\u533A\u9593\u4F5C\u7528\u30FB\u5C65\u6B74\u9593\u30B3\u30D4\u30FC\u30FB\u9806\
  \u5E8F\u4ED8\u304D\u96C6\u7D04 (PersistentRangeFold)"
---

固定長の列と、過去版への区間作用・版の間の同位置コピーに対して、新しい版を作り、指定版で区間の値を左から順に集約する。
行列積などの非可換な演算も使えます。

```cpp
#include "daily/data-structure/PersistentRangeFold.hpp"
#include <functional>

int main() {
    const std::vector<int> a{1, 2, 3};
    auto assign = [](int x, int, int length) { return x * length; };
    auto newer = [](int x, int) { return x; };
    eez::daily::PersistentRangeFold<int, int, std::plus<int>,
                                    decltype(assign), decltype(newer)>
        t(a, 0, std::plus<int>{}, assign, newer);
    auto v = t.apply(0, 0, 2, 5);           // [5, 5, 3]
    auto w = t.splice(v, 0, 1, 2);           // [5, 2, 3]
    return t.fold(w, 0, 3) != 10 || t.fold(v, 0, 3) != 13;
}
```

## API

型名は `eez::daily::PersistentRangeFold<T, Action, Combine, Map, Compose>`。
コンストラクターに `(initial, identity, combine, map, compose)` を渡します。
`initial` は `std::span<const T>`、`identity` は集約の単位元です。
`combine(lhs,rhs)` は左から右へ結合し、
`map(action, aggregate, length)` は長さを渡して集約に作用させます。
`compose(newer,older)` は古い作用の後に新しい作用を適用する合成です。
作用は、左右の部分集約への作用とその結合に分配でき、合成どおりに作用する必要があります。
作用型の等値比較や単位元は渡す必要がありません。集約の照会が `const` なので、三つの演算オブジェクトも `const` から呼び出せる必要があります。

- `initial_version()`: 初期版の ID（0）。
- `apply(version,l,r,action)`: 半開区間 `[l,r)` へ作用を適用した新しい版。
- `splice(dst,src,l,r)`: dst の `[l,r)` を src の同じ添字の値で
  置き換えた新しい版。移動や添字のずらしは行いません。
- `fold(version,l,r) const`: 指定版の半開区間を左から右に集約します。
  空区間なら単位元を返します。新しい版や木のノードは作りません。
- `size() const`: 固定の列長。 `storage_nodes() const`: 木のノード総数。

空区間の更新・コピーも新しい版 ID を返しますが、木を変更しません。同じ根を持つ二つの版の間でコピーした場合も同様です。
版 ID は単なる番号なので、元のインスタンスで使うこと。別のインスタンスに同じ番号の版があっても、取り違えは検出しません。
範囲外の添字、逆向きの区間、存在しない版番号は `std::out_of_range`。初期列長が `INT_MAX / 2` を超えるか、内部のノード番号を使い切ると `std::length_error`。

例えば区間に `a[i] ← b*a[i]+c` を適用して総和を管理する場合、
作用の型を `(b,c)` とし、 `map` は
`b*aggregate+c*length` とします。新しい `(bn,cn)` と古い
`(bo,co)` の合成は `(bn*bo,bn*co+cn)` です。

経路コピーによる永続化と遅延作用の合成を使います。
各ノードの集約にはそのノードの遅延作用がすでに含まれ、
未適用の祖先側の作用だけを再帰に引き継ぎます。
コピーでは移植元と移植先の遅延作用を別々に管理します。
初期化 $O(N)$、照会は $O(\log N)$、更新・コピーは確保を含めて償却 $O(\log N)$（$N\le1$ は定数）。
更新・コピーは経路上で $O(\log N)$ ノードを新設し、各版の管理に別途 $O(1)$ を使います。
C++20・SIMD 不要です。
参考: [Driscoll et al., Making Data Structures Persistent](https://www.cs.cmu.edu/~sleator/papers/making-data-structures-persistent.pdf)。

---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/persistent_fold_deque.cpp
    title: tests/persistent_fold_deque.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp
    title: verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentFoldDeque.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentFoldDeque.hpp
  bundledCode: "#line 2 \"daily/data-structure/PersistentFoldDeque.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentFoldDeque.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Fully persistent deque over\
    \ a (possibly noncommutative) monoid.\n// Version 0 is empty. Every update appends\
    \ a new version.\ntemplate<class T,class Op>\nclass PersistentFoldDeque {\n  \
    \  struct Node {\n        int parent,jump,depth;\n        T value,up,down; //\
    \ both jump aggregates exclude the jump endpoint\n    };\n    struct Version {\
    \ int first,last,size; };\n    T id;\n    [[no_unique_address]] Op op;\n    std::vector<Node>\
    \ nodes;\n    std::vector<Version> versions;\n    static constexpr int max_size=std::numeric_limits<int>::max()/2;\n\
    \n    int new_node(int p,const T& x) {\n        if (nodes.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque nodes\");\n        const int v=int(nodes.size()),q=nodes[p].jump,r=nodes[q].jump;\n\
    \        const int depth=nodes[p].depth+1;\n        if (nodes[p].depth-nodes[q].depth==nodes[q].depth-nodes[r].depth)\
    \ {\n            T up=op(op(x,nodes[p].up),nodes[q].up);\n            T down=op(op(nodes[q].down,nodes[p].down),x);\n\
    \            nodes.push_back({p,r,depth,x,std::move(up),std::move(down)});\n \
    \       } else {\n            nodes.push_back({p,p,depth,x,x,x});\n        }\n\
    \        return v;\n    }\n    int save(Version v) {\n        if (versions.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque versions\");\n        const int i=int(versions.size());\n\
    \        versions.push_back(v);\n        return i;\n    }\n    int climb(int v,int\
    \ target_depth) const {\n        while (nodes[v].depth!=target_depth) {\n    \
    \        int j=nodes[v].jump;\n            v=nodes[j].depth>=target_depth ? j\
    \ : nodes[v].parent;\n        }\n        return v;\n    }\n    int lca(int a,int\
    \ b) const {\n        if (nodes[a].depth>nodes[b].depth) a=climb(a,nodes[b].depth);\n\
    \        else if (nodes[b].depth>nodes[a].depth) b=climb(b,nodes[a].depth);\n\
    \        while (a!=b) {\n            int ja=nodes[a].jump,jb=nodes[b].jump;\n\
    \            if (ja!=jb) { a=ja; b=jb; }\n            else { a=nodes[a].parent;\
    \ b=nodes[b].parent; }\n        }\n        return a;\n    }\n    int node_at(Version\
    \ v,int i) const {\n        if (i<0 || i>=v.size) throw std::out_of_range(\"deque\
    \ index\");\n        int w=lca(v.first,v.last);\n        const int left=nodes[v.first].depth-nodes[w].depth;\n\
    \        if (i<=left) return climb(v.first,nodes[v.first].depth-i);\n        return\
    \ climb(v.last,nodes[v.last].depth-(v.size-1-i));\n    }\n    // Walk from v toward\
    \ ancestor a. Exclude a from the aggregate.\n    T fold_to(int v,int a,bool reverse)\
    \ const {\n        T acc=id;\n        while (v!=a) {\n            const auto&\
    \ x=nodes[v];\n            if (nodes[x.jump].depth>=nodes[a].depth) {\n      \
    \          acc=reverse ? op(x.down,acc) : op(acc,x.up);\n                v=x.jump;\n\
    \            } else {\n                acc=reverse ? op(x.value,acc) : op(acc,x.value);\n\
    \                v=x.parent;\n            }\n        }\n        return acc;\n\
    \    }\n\npublic:\n    explicit PersistentFoldDeque(T identity,Op multiply,std::size_t\
    \ reserve_updates=0)\n        : id(std::move(identity)),op(std::move(multiply))\
    \ {\n        if (reserve_updates>=std::size_t(max_size)) throw std::length_error(\"\
    deque reserve\");\n        nodes.reserve(reserve_updates+1);\n        versions.reserve(reserve_updates+1);\n\
    \        nodes.push_back({0,0,0,id,id,id});\n        versions.push_back({0,0,0});\n\
    \    }\n    int size(int version) const { return versions.at(version).size; }\n\
    \    bool empty(int version) const { return size(version)==0; }\n\n    int push_front(int\
    \ version,const T& x) {\n        auto v=versions.at(version);\n        const int\
    \ a=new_node(v.first,x);\n        return save({a,v.size?v.last:a,v.size+1});\n\
    \    }\n    int push_back(int version,const T& x) {\n        auto v=versions.at(version);\n\
    \        const int b=new_node(v.last,x);\n        return save({v.size?v.first:b,b,v.size+1});\n\
    \    }\n    int pop_front(int version) {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({node_at(v,1),v.last,v.size-1});\n    }\n \
    \   int pop_back(int version) {\n        auto v=versions.at(version);\n      \
    \  if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({v.first,node_at(v,v.size-2),v.size-1});\n\
    \    }\n    int reverse(int version) {\n        auto v=versions.at(version);\n\
    \        return save({v.last,v.first,v.size});\n    }\n\n    T at(int version,int\
    \ i) const { return nodes[node_at(versions.at(version),i)].value; }\n    T front(int\
    \ version) const {\n        auto v=versions.at(version);\n        if (!v.size)\
    \ throw std::out_of_range(\"front empty deque\");\n        return nodes[v.first].value;\n\
    \    }\n    T back(int version) const {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"back empty deque\");\n       \
    \ return nodes[v.last].value;\n    }\n    T fold(int version) const {\n      \
    \  auto v=versions.at(version);\n        if (!v.size) return id;\n        int\
    \ w=lca(v.first,v.last);\n        return op(op(fold_to(v.first,w,false),nodes[w].value),fold_to(v.last,w,true));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentFoldDeque.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentFoldDeque.hpp.html\n\
    \n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Fully persistent deque over\
    \ a (possibly noncommutative) monoid.\n// Version 0 is empty. Every update appends\
    \ a new version.\ntemplate<class T,class Op>\nclass PersistentFoldDeque {\n  \
    \  struct Node {\n        int parent,jump,depth;\n        T value,up,down; //\
    \ both jump aggregates exclude the jump endpoint\n    };\n    struct Version {\
    \ int first,last,size; };\n    T id;\n    [[no_unique_address]] Op op;\n    std::vector<Node>\
    \ nodes;\n    std::vector<Version> versions;\n    static constexpr int max_size=std::numeric_limits<int>::max()/2;\n\
    \n    int new_node(int p,const T& x) {\n        if (nodes.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque nodes\");\n        const int v=int(nodes.size()),q=nodes[p].jump,r=nodes[q].jump;\n\
    \        const int depth=nodes[p].depth+1;\n        if (nodes[p].depth-nodes[q].depth==nodes[q].depth-nodes[r].depth)\
    \ {\n            T up=op(op(x,nodes[p].up),nodes[q].up);\n            T down=op(op(nodes[q].down,nodes[p].down),x);\n\
    \            nodes.push_back({p,r,depth,x,std::move(up),std::move(down)});\n \
    \       } else {\n            nodes.push_back({p,p,depth,x,x,x});\n        }\n\
    \        return v;\n    }\n    int save(Version v) {\n        if (versions.size()>=std::size_t(max_size))\
    \ throw std::length_error(\"deque versions\");\n        const int i=int(versions.size());\n\
    \        versions.push_back(v);\n        return i;\n    }\n    int climb(int v,int\
    \ target_depth) const {\n        while (nodes[v].depth!=target_depth) {\n    \
    \        int j=nodes[v].jump;\n            v=nodes[j].depth>=target_depth ? j\
    \ : nodes[v].parent;\n        }\n        return v;\n    }\n    int lca(int a,int\
    \ b) const {\n        if (nodes[a].depth>nodes[b].depth) a=climb(a,nodes[b].depth);\n\
    \        else if (nodes[b].depth>nodes[a].depth) b=climb(b,nodes[a].depth);\n\
    \        while (a!=b) {\n            int ja=nodes[a].jump,jb=nodes[b].jump;\n\
    \            if (ja!=jb) { a=ja; b=jb; }\n            else { a=nodes[a].parent;\
    \ b=nodes[b].parent; }\n        }\n        return a;\n    }\n    int node_at(Version\
    \ v,int i) const {\n        if (i<0 || i>=v.size) throw std::out_of_range(\"deque\
    \ index\");\n        int w=lca(v.first,v.last);\n        const int left=nodes[v.first].depth-nodes[w].depth;\n\
    \        if (i<=left) return climb(v.first,nodes[v.first].depth-i);\n        return\
    \ climb(v.last,nodes[v.last].depth-(v.size-1-i));\n    }\n    // Walk from v toward\
    \ ancestor a. Exclude a from the aggregate.\n    T fold_to(int v,int a,bool reverse)\
    \ const {\n        T acc=id;\n        while (v!=a) {\n            const auto&\
    \ x=nodes[v];\n            if (nodes[x.jump].depth>=nodes[a].depth) {\n      \
    \          acc=reverse ? op(x.down,acc) : op(acc,x.up);\n                v=x.jump;\n\
    \            } else {\n                acc=reverse ? op(x.value,acc) : op(acc,x.value);\n\
    \                v=x.parent;\n            }\n        }\n        return acc;\n\
    \    }\n\npublic:\n    explicit PersistentFoldDeque(T identity,Op multiply,std::size_t\
    \ reserve_updates=0)\n        : id(std::move(identity)),op(std::move(multiply))\
    \ {\n        if (reserve_updates>=std::size_t(max_size)) throw std::length_error(\"\
    deque reserve\");\n        nodes.reserve(reserve_updates+1);\n        versions.reserve(reserve_updates+1);\n\
    \        nodes.push_back({0,0,0,id,id,id});\n        versions.push_back({0,0,0});\n\
    \    }\n    int size(int version) const { return versions.at(version).size; }\n\
    \    bool empty(int version) const { return size(version)==0; }\n\n    int push_front(int\
    \ version,const T& x) {\n        auto v=versions.at(version);\n        const int\
    \ a=new_node(v.first,x);\n        return save({a,v.size?v.last:a,v.size+1});\n\
    \    }\n    int push_back(int version,const T& x) {\n        auto v=versions.at(version);\n\
    \        const int b=new_node(v.last,x);\n        return save({v.size?v.first:b,b,v.size+1});\n\
    \    }\n    int pop_front(int version) {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({node_at(v,1),v.last,v.size-1});\n    }\n \
    \   int pop_back(int version) {\n        auto v=versions.at(version);\n      \
    \  if (!v.size) throw std::out_of_range(\"pop empty deque\");\n        return\
    \ v.size==1 ? save({0,0,0}) : save({v.first,node_at(v,v.size-2),v.size-1});\n\
    \    }\n    int reverse(int version) {\n        auto v=versions.at(version);\n\
    \        return save({v.last,v.first,v.size});\n    }\n\n    T at(int version,int\
    \ i) const { return nodes[node_at(versions.at(version),i)].value; }\n    T front(int\
    \ version) const {\n        auto v=versions.at(version);\n        if (!v.size)\
    \ throw std::out_of_range(\"front empty deque\");\n        return nodes[v.first].value;\n\
    \    }\n    T back(int version) const {\n        auto v=versions.at(version);\n\
    \        if (!v.size) throw std::out_of_range(\"back empty deque\");\n       \
    \ return nodes[v.last].value;\n    }\n    T fold(int version) const {\n      \
    \  auto v=versions.at(version);\n        if (!v.size) return id;\n        int\
    \ w=lca(v.first,v.last);\n        return op(op(fold_to(v.first,w,false),nodes[w].value),fold_to(v.last,w,true));\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PersistentFoldDeque.hpp
  requiredBy:
  - tests/persistent_fold_deque.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-persistent-queue.test.cpp
documentation_of: daily/data-structure/PersistentFoldDeque.hpp
layout: document
title: "\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04\u304C\u3067\u304D\u308B\u5B8C\u5168\u6C38\
  \u7D9A deque (PersistentFoldDeque)"
---

両端キューの任意の過去版への追加・削除・反転に対して、新しい版を作り、指定した版の前から後ろへの集約を求める。
行列積などの非可換な演算も扱えます。

```cpp
#include "daily/data-structure/PersistentFoldDeque.hpp"
#include <string>

int main() {
    eez::daily::PersistentFoldDeque d(
        std::string{}, [](const std::string& a, const std::string& b) { return a + b; });
    int one = d.push_back(0, "b");
    int two = d.push_front(one, "a");
    int reversed = d.reverse(two);
    return d.fold(one) != "b" || d.fold(two) != "ab" || d.fold(reversed) != "ba";
}
```

## API

型名は `eez::daily::PersistentFoldDeque<T, Op>` です。
コンストラクター `(identity, op, reserve_updates=0)` に
モノイドの両側単位元と結合的な演算を渡す。`reserve_updates` は容量予約で、版や要素は作らない。要素はコピー可能で、演算オブジェクトは `const` からも呼び出せること。
バージョン $0$ は空で、整数のバージョン ID は同じインスタンス内だけで使います。
整数 ID 自体は所有元を記録しないため、別インスタンスの有効な同番号の ID と区別できない。

- `push_front(version, x)` / `push_back(version, x)`:
  指定バージョンの前 / 後に x を置いた新バージョンの ID。
- `pop_front(version)` / `pop_back(version)`:
  指定バージョンの前 / 後の要素を取り除いた新バージョンの ID。
- `reverse(version)`：前後を反転した新バージョンの ID。空の版でも新しい ID を発行します。
- `size(version)` / `empty(version)`: 要素数 / 空かどうか。
- `at(version, i)` / `front(version)` / `back(version)`:
  0 始まりの i 番目 / 前端 / 後端の要素を値として返します。
- `fold(version)`: 前から後ろの順に集約した値。空なら単位元です。

元のバージョンは更新で変化しません。
不正なバージョン ID・要素位置や、空のバージョンへの削除・端点アクセスは `std::out_of_range`。
内部の節点数・版数にはそれぞれ `INT_MAX/2`（初期のダミー節点・初期版を含む）の上限があり、追加や予約の上限超過は `std::length_error`。

各バージョンを、追加専用の木の 2 頂点間のパスで表します。
各ノードは親に加え、長さ 1, 3, 7, ... の祖先ジャンプを一つ持ちます。
ジャンプごとに両方向の集約を保持し、共通祖先を経由してパスを集約します。

push と reverse は確保のため償却 O(1) です。
pop・at・fold は $O(\log P)$（$P$ はこれまでの push 回数。$P\le1$ なら定数時間）で、
pop にはバージョン追加の償却 O(1) が別にかかります。
size・empty・front・back は O(1) です。
これらは T のコピーと演算の費用を除いた計算量です。
初期化は $O(1)$（型の処理と予約の生メモリ確保を除く）。領域は $O(P+V+R)$（$V$ は初期版を含む版数、$R$ は予約した更新数）。

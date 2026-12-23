---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_pancake_prefix_rearrangement.cpp
    title: tests/daily_pancake_prefix_rearrangement.cpp
  - icon: ':warning:'
    path: tests/dynamic_sequence_fold.cpp
    title: tests/dynamic_sequence_fold.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSequenceFold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSequenceFold.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicSequenceFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSequenceFold.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Implicit treap with ordered aggregates. Map(action,aggregate,length)\n\
    // distributes over concatenation; Compose(newer,older) is newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass DynamicSequenceFold\
    \ {\n    struct Node {\n        T value,forward,backward;\n        std::optional<Action>\
    \ lazy;\n        std::uint64_t priority;\n        int left=0,right=0,size=1;\n\
    \        bool flip=false;\n    };\n    T id;\n    [[no_unique_address]] Combine\
    \ combine;\n    [[no_unique_address]] Map map;\n    [[no_unique_address]] Compose\
    \ compose;\n    std::uint64_t state;\n    std::vector<Node> arena;\n    std::vector<int>\
    \ free;\n    int root=0;\n\n    std::uint64_t priority() {\n        std::uint64_t\
    \ x=(state+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    int make_node(const T& value) {\n        Node x{value,value,value,std::nullopt,priority()};\n\
    \        if(!free.empty()) {\n            const int i=free.back();\n         \
    \   free.pop_back();\n            arena[i]=std::move(x);\n            return i;\n\
    \        }\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sequence treap indices exhausted\");\n\
    \        int i=int(arena.size());\n        arena.push_back(std::move(x));\n  \
    \      return i;\n    }\n    void pull(int i) {\n        auto& x=arena[i];\n \
    \       const auto& a=arena[x.left];\n        const auto& b=arena[x.right];\n\
    \        x.size=1+a.size+b.size;\n        x.forward=combine(combine(a.forward,x.value),b.forward);\n\
    \        x.backward=combine(combine(b.backward,x.value),a.backward);\n    }\n\
    \    void flip(int i) {\n        if(!i) return;\n        auto& x=arena[i];\n \
    \       std::swap(x.left,x.right);\n        std::swap(x.forward,x.backward);\n\
    \        x.flip=!x.flip;\n    }\n    void mark(int i,const Action& a) {\n    \
    \    if(!i) return;\n        auto& x=arena[i];\n        x.value=map(a,x.value,1);\n\
    \        x.forward=map(a,x.forward,x.size);\n        x.backward=map(a,x.backward,x.size);\n\
    \        if(x.left || x.right) {\n            if(x.lazy) x.lazy=compose(a,*x.lazy);\n\
    \            else x.lazy=a;\n        }\n    }\n    void push(int i) {\n      \
    \  auto& x=arena[i];\n        if(x.flip) {\n            flip(x.left); flip(x.right);\n\
    \            x.flip=false;\n        }\n        if(x.lazy) {\n            mark(x.left,*x.lazy);\
    \ mark(x.right,*x.lazy);\n            x.lazy.reset();\n        }\n    }\n    std::pair<int,int>\
    \ split(int i,int k) {\n        if(k==0) return {0,i};\n        if(k==arena[i].size)\
    \ return {i,0};\n        push(i);\n        auto& x=arena[i];\n        const int\
    \ l=arena[x.left].size;\n        if(k<=l) {\n            auto [a,b]=split(x.left,k);\n\
    \            x.left=b; pull(i);\n            return {a,i};\n        }\n      \
    \  auto [a,b]=split(x.right,k-l-1);\n        x.right=a; pull(i);\n        return\
    \ {i,b};\n    }\n    int merge(int a,int b) {\n        if(!a || !b) return a?a:b;\n\
    \        if(arena[a].priority>arena[b].priority) {\n            push(a); arena[a].right=merge(arena[a].right,b);\
    \ pull(a);\n            return a;\n        }\n        push(b); arena[b].left=merge(a,arena[b].left);\
    \ pull(b);\n        return b;\n    }\n    void check(int l,int r) const {\n  \
    \      if(l<0 || l>r || r>size()) throw std::out_of_range(\"invalid sequence range\"\
    );\n    }\n\npublic:\n    DynamicSequenceFold(std::span<const T> initial,T identity,Combine\
    \ combine_op,\n                        Map mapping,Compose composition,std::uint64_t\
    \ seed=0xc3495ef6748fea33ULL)\n        : id(std::move(identity)),combine(std::move(combine_op)),map(std::move(mapping)),\n\
    \          compose(std::move(composition)),state(seed) {\n        if(initial.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"initial sequence too large\");\n      \
    \  arena.reserve(initial.size()+1);\n        arena.push_back({id,id,id,std::nullopt,0,0,0,0,false});\n\
    \        std::vector<int> stack;\n        for(const T& v:initial) {\n        \
    \    int i=make_node(v),last=0;\n            while(!stack.empty() && arena[stack.back()].priority<arena[i].priority)\
    \ {\n                last=stack.back(); stack.pop_back();\n            }\n   \
    \         arena[i].left=last;\n            if(!stack.empty()) arena[stack.back()].right=i;\n\
    \            stack.push_back(i);\n        }\n        if(stack.empty()) return;\n\
    \        root=stack.front();\n        stack.assign(1,root);\n        for(std::size_t\
    \ i=0;i<stack.size();++i) {\n            const auto& x=arena[stack[i]];\n    \
    \        if(x.left) stack.push_back(x.left);\n            if(x.right) stack.push_back(x.right);\n\
    \        }\n        for(auto tail=stack.rbegin();tail!=stack.rend();++tail) pull(*tail);\n\
    \    }\n\n    int size() const { return arena[root].size; }\n    std::size_t storage_nodes()\
    \ const { return arena.size()-1; }\n\n    void insert(int k,const T& value) {\n\
    \        check(k,k);\n        int node=make_node(value);\n        auto [a,b]=split(root,k);\n\
    \        root=merge(merge(a,node),b);\n    }\n    T erase(int k) {\n        if(k<0\
    \ || k>=size()) throw std::out_of_range(\"sequence index\");\n        auto [a,rest]=split(root,k);\n\
    \        auto [mid,b]=split(rest,1);\n        T value=arena[mid].value;\n    \
    \    free.push_back(mid);\n        root=merge(a,b);\n        return value;\n \
    \   }\n\n    void reverse(int l,int r) {\n        check(l,r);\n        if(l==r)\
    \ return;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        flip(mid);\n        root=merge(merge(a,mid),b);\n    }\n    void apply(int\
    \ l,int r,const Action& action) {\n        check(l,r);\n        if(l==r) return;\n\
    \        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        mark(mid,action);\n        root=merge(merge(a,mid),b);\n    }\n    T\
    \ fold(int l,int r,bool reversed=false) {\n        check(l,r);\n        if(l==r)\
    \ return id;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        T answer=reversed?arena[mid].backward:arena[mid].forward;\n        root=merge(merge(a,mid),b);\n\
    \        return answer;\n    }\n    // k is indexed in the sequence after removing\
    \ [l,r).\n    void move(int l,int r,int k) {\n        check(l,r);\n        if(k<0\
    \ || k>size()-(r-l)) throw std::out_of_range(\"sequence move destination\");\n\
    \        if(l==r || k==l) return;\n        auto [a,rest]=split(root,l);\n    \
    \    auto [mid,b]=split(rest,r-l);\n        auto [head,tail]=split(merge(a,b),k);\n\
    \        root=merge(merge(head,mid),tail);\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSequenceFold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSequenceFold.hpp.html\n\
    \n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Implicit treap with ordered aggregates. Map(action,aggregate,length)\n\
    // distributes over concatenation; Compose(newer,older) is newer after older.\n\
    template<class T,class Action,class Combine,class Map,class Compose>\nclass DynamicSequenceFold\
    \ {\n    struct Node {\n        T value,forward,backward;\n        std::optional<Action>\
    \ lazy;\n        std::uint64_t priority;\n        int left=0,right=0,size=1;\n\
    \        bool flip=false;\n    };\n    T id;\n    [[no_unique_address]] Combine\
    \ combine;\n    [[no_unique_address]] Map map;\n    [[no_unique_address]] Compose\
    \ compose;\n    std::uint64_t state;\n    std::vector<Node> arena;\n    std::vector<int>\
    \ free;\n    int root=0;\n\n    std::uint64_t priority() {\n        std::uint64_t\
    \ x=(state+=0x9e3779b97f4a7c15ULL);\n        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x=(x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n   \
    \ }\n    int make_node(const T& value) {\n        Node x{value,value,value,std::nullopt,priority()};\n\
    \        if(!free.empty()) {\n            const int i=free.back();\n         \
    \   free.pop_back();\n            arena[i]=std::move(x);\n            return i;\n\
    \        }\n        if(arena.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"sequence treap indices exhausted\");\n\
    \        int i=int(arena.size());\n        arena.push_back(std::move(x));\n  \
    \      return i;\n    }\n    void pull(int i) {\n        auto& x=arena[i];\n \
    \       const auto& a=arena[x.left];\n        const auto& b=arena[x.right];\n\
    \        x.size=1+a.size+b.size;\n        x.forward=combine(combine(a.forward,x.value),b.forward);\n\
    \        x.backward=combine(combine(b.backward,x.value),a.backward);\n    }\n\
    \    void flip(int i) {\n        if(!i) return;\n        auto& x=arena[i];\n \
    \       std::swap(x.left,x.right);\n        std::swap(x.forward,x.backward);\n\
    \        x.flip=!x.flip;\n    }\n    void mark(int i,const Action& a) {\n    \
    \    if(!i) return;\n        auto& x=arena[i];\n        x.value=map(a,x.value,1);\n\
    \        x.forward=map(a,x.forward,x.size);\n        x.backward=map(a,x.backward,x.size);\n\
    \        if(x.left || x.right) {\n            if(x.lazy) x.lazy=compose(a,*x.lazy);\n\
    \            else x.lazy=a;\n        }\n    }\n    void push(int i) {\n      \
    \  auto& x=arena[i];\n        if(x.flip) {\n            flip(x.left); flip(x.right);\n\
    \            x.flip=false;\n        }\n        if(x.lazy) {\n            mark(x.left,*x.lazy);\
    \ mark(x.right,*x.lazy);\n            x.lazy.reset();\n        }\n    }\n    std::pair<int,int>\
    \ split(int i,int k) {\n        if(k==0) return {0,i};\n        if(k==arena[i].size)\
    \ return {i,0};\n        push(i);\n        auto& x=arena[i];\n        const int\
    \ l=arena[x.left].size;\n        if(k<=l) {\n            auto [a,b]=split(x.left,k);\n\
    \            x.left=b; pull(i);\n            return {a,i};\n        }\n      \
    \  auto [a,b]=split(x.right,k-l-1);\n        x.right=a; pull(i);\n        return\
    \ {i,b};\n    }\n    int merge(int a,int b) {\n        if(!a || !b) return a?a:b;\n\
    \        if(arena[a].priority>arena[b].priority) {\n            push(a); arena[a].right=merge(arena[a].right,b);\
    \ pull(a);\n            return a;\n        }\n        push(b); arena[b].left=merge(a,arena[b].left);\
    \ pull(b);\n        return b;\n    }\n    void check(int l,int r) const {\n  \
    \      if(l<0 || l>r || r>size()) throw std::out_of_range(\"invalid sequence range\"\
    );\n    }\n\npublic:\n    DynamicSequenceFold(std::span<const T> initial,T identity,Combine\
    \ combine_op,\n                        Map mapping,Compose composition,std::uint64_t\
    \ seed=0xc3495ef6748fea33ULL)\n        : id(std::move(identity)),combine(std::move(combine_op)),map(std::move(mapping)),\n\
    \          compose(std::move(composition)),state(seed) {\n        if(initial.size()>=std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"initial sequence too large\");\n      \
    \  arena.reserve(initial.size()+1);\n        arena.push_back({id,id,id,std::nullopt,0,0,0,0,false});\n\
    \        std::vector<int> stack;\n        for(const T& v:initial) {\n        \
    \    int i=make_node(v),last=0;\n            while(!stack.empty() && arena[stack.back()].priority<arena[i].priority)\
    \ {\n                last=stack.back(); stack.pop_back();\n            }\n   \
    \         arena[i].left=last;\n            if(!stack.empty()) arena[stack.back()].right=i;\n\
    \            stack.push_back(i);\n        }\n        if(stack.empty()) return;\n\
    \        root=stack.front();\n        stack.assign(1,root);\n        for(std::size_t\
    \ i=0;i<stack.size();++i) {\n            const auto& x=arena[stack[i]];\n    \
    \        if(x.left) stack.push_back(x.left);\n            if(x.right) stack.push_back(x.right);\n\
    \        }\n        for(auto tail=stack.rbegin();tail!=stack.rend();++tail) pull(*tail);\n\
    \    }\n\n    int size() const { return arena[root].size; }\n    std::size_t storage_nodes()\
    \ const { return arena.size()-1; }\n\n    void insert(int k,const T& value) {\n\
    \        check(k,k);\n        int node=make_node(value);\n        auto [a,b]=split(root,k);\n\
    \        root=merge(merge(a,node),b);\n    }\n    T erase(int k) {\n        if(k<0\
    \ || k>=size()) throw std::out_of_range(\"sequence index\");\n        auto [a,rest]=split(root,k);\n\
    \        auto [mid,b]=split(rest,1);\n        T value=arena[mid].value;\n    \
    \    free.push_back(mid);\n        root=merge(a,b);\n        return value;\n \
    \   }\n\n    void reverse(int l,int r) {\n        check(l,r);\n        if(l==r)\
    \ return;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        flip(mid);\n        root=merge(merge(a,mid),b);\n    }\n    void apply(int\
    \ l,int r,const Action& action) {\n        check(l,r);\n        if(l==r) return;\n\
    \        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        mark(mid,action);\n        root=merge(merge(a,mid),b);\n    }\n    T\
    \ fold(int l,int r,bool reversed=false) {\n        check(l,r);\n        if(l==r)\
    \ return id;\n        auto [a,rest]=split(root,l);\n        auto [mid,b]=split(rest,r-l);\n\
    \        T answer=reversed?arena[mid].backward:arena[mid].forward;\n        root=merge(merge(a,mid),b);\n\
    \        return answer;\n    }\n    // k is indexed in the sequence after removing\
    \ [l,r).\n    void move(int l,int r,int k) {\n        check(l,r);\n        if(k<0\
    \ || k>size()-(r-l)) throw std::out_of_range(\"sequence move destination\");\n\
    \        if(l==r || k==l) return;\n        auto [a,rest]=split(root,l);\n    \
    \    auto [mid,b]=split(rest,r-l);\n        auto [head,tail]=split(merge(a,b),k);\n\
    \        root=merge(merge(head,mid),tail);\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicSequenceFold.hpp
  requiredBy:
  - tests/daily_pancake_prefix_rearrangement.cpp
  - tests/dynamic_sequence_fold.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-dynamic-sequence-range-affine-range-sum.test.cpp
documentation_of: daily/data-structure/DynamicSequenceFold.hpp
layout: document
title: "\u9577\u3055\u304C\u5909\u308F\u308B\u5217\u306E\u533A\u9593\u96C6\u7D04\u30FB\
  \u4F5C\u7528\u30FB\u53CD\u8EE2 (DynamicSequenceFold)"
---

挿入・削除、区間反転、一様な作用、区間移動を受ける列に対し、指定区間の順方向または逆方向の集約値を求める。
前向きと後ろ向きの集約を持つため、関数合成などの非可換な演算にも使えます。

```cpp
#include "daily/data-structure/DynamicSequenceFold.hpp"
#include <string>

int main() {
    const std::vector<std::string> a{"a", "b", "c", "d", "e"};
    auto join = [](const std::string& x, const std::string& y) { return x + y; };
    auto assign = [](char x, const std::string&, int n) { return std::string(n, x); };
    auto newer = [](char x, char) { return x; };
    eez::daily::DynamicSequenceFold<std::string, char, decltype(join),
                                    decltype(assign), decltype(newer)>
        t(a, "", join, assign, newer);
    t.move(1, 3, 2); // adbce
    return t.fold(0, 5) != "adbce" || t.fold(0, 5, true) != "ecbda";
}
```

## API

型名は `eez::daily::DynamicSequenceFold<T, Action, Combine, Map, Compose>`。
コンストラクター引数から Action 型は推論されないため、例のようにテンプレート引数を明示する。
コンストラクターに `(initial, identity, combine, map, compose, seed)` を渡します
（seed は省略可能）。initial は `std::span<const T>`、
identity は集約の単位元です。 `combine(lhs,rhs)` は左から右への結合、
`map(action,aggregate,length)` は同じ作用を全要素へ適用した後の集約を返します。
`compose(newer,older)` は古い作用の後に新しい作用を適用する合成です。
作用は各要素に同じように適用し、列の連結と反転の双方に両立させる。
区間内の位置で作用が変わる等差加算などは、この作用インターフェースでは表せない。

- `insert(k,x)`: 位置 k の直前に x を挿入。末尾への挿入もできます。
- `erase(k)`: 位置 k の要素を削除し、その値を返します。
- `reverse(l,r)` / `apply(l,r,action)`: 半開区間の反転 / 作用を適用。
- `fold(l,r,reversed=false)`: 半開区間を左から右へ集約します。
  reversed が真なら右から左へ集約する。空区間は単位元。要素列は変えないが、内部の木を分割・再結合するため `const` メンバーではない。
- `move(l,r,k)`: 半開区間 `[l,r)` を切り取り、残った列の位置 k に挿入します。
  元の列での k ではなく、切り取り後の列長以下の挿入位置。末尾を許す。例えば `abcde` に `move(1,3,2)`
  を適用すると、残り `ade` の 2 番目の位置の直前に `bc` が入り、
  `adbce` になります。
- `size() const` / `storage_nodes() const`: 現在の列長 / 再利用枠も含むノード数。

位置は 0 始まりです。範囲外や逆向きの区間は `std::out_of_range`。空区間の作用・反転は何もしない。
`move` は空区間でも切り取り後の挿入位置を検査する。
公開操作は同じ列を更新し、過去の版や別の列との結合は扱わない。添字と列長は `int`。同時要素数が `INT_MAX - 1` を超える構築・挿入は `std::length_error`。

暗黙 Treap を使い、初期構築は O(N)、各操作は独立な優先度のモデルで
期待 $O(\log N)$ 個のノードを処理する（$N\le1$ なら定数個）（挿入・削除での配列確保は償却）。
集約値や作用のコピー・合成・適用コストが定数でなければ、その費用を別に数える。
最悪時間を保証しません。既定の seed は固定で、
優先度列に合わせて操作が選ばれる場合は、既定 seed に依存しない値を指定してください。
削除したノードの枠は再利用し、領域は最大同時要素数に比例します。
参考: [Seidel–Aragon, Randomized Search Trees](https://faculty.washington.edu/aragon/pubs/rst96.pdf)。

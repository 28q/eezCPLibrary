---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/path_action_forest.cpp
    title: tests/path_action_forest.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-add-path-sum.test.cpp
    title: verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-add-path-sum.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp
    title: verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/PathActionForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/PathActionForest.hpp
  bundledCode: "#line 2 \"fast/tree/PathActionForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/PathActionForest.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Link-cut\
    \ forest. Both endpoints are included. A tag's position 0 is always\n// the first\
    \ vertex u of the exposed u -> v path, even after arbitrary reroots.\ntemplate<class\
    \ Ops>\nclass PathActionForest {\npublic:\n    using T = typename Ops::value_type;\n\
    \    using Tag = typename Ops::tag_type;\n\nprivate:\n    struct Node {\n    \
    \    int parent = -1, child[2] = {-1,-1}, count = 1;\n        int first,last;\n\
    \        bool flip = false;\n        T value,forward,backward;\n        std::optional<Tag>\
    \ lazy;\n        Node(int id, const T& x) : first(id), last(id), value(x), forward(x),\
    \ backward(x) {}\n    };\n    std::vector<Node> t_;\n    std::vector<int> stack_;\n\
    \    Ops op_;\n\n    void check(int x) const {\n        if (x < 0 || x >= size())\
    \ throw std::out_of_range(\"PathActionForest vertex\");\n    }\n    int count(int\
    \ x) const { return x < 0 ? 0 : t_[x].count; }\n    bool root(int x) const {\n\
    \        int p = t_[x].parent;\n        return p < 0 || (t_[p].child[0] != x &&\
    \ t_[p].child[1] != x);\n    }\n    void pull(int x) {\n        Node& v = t_[x];\n\
    \        int l = v.child[0], r = v.child[1];\n        v.count = 1+count(l)+count(r);\n\
    \        v.first = l < 0 ? x : t_[l].first;\n        v.last = r < 0 ? x : t_[r].last;\n\
    \        v.forward = v.backward = v.value;\n        if (l >= 0) {\n          \
    \  v.forward = op_.combine(t_[l].forward,v.forward);\n            v.backward =\
    \ op_.combine(v.backward,t_[l].backward);\n        }\n        if (r >= 0) {\n\
    \            v.forward = op_.combine(v.forward,t_[r].forward);\n            v.backward\
    \ = op_.combine(t_[r].backward,v.backward);\n        }\n    }\n    void reverse(int\
    \ x) {\n        Node& v = t_[x];\n        if (v.count == 1) return;\n        std::swap(v.child[0],v.child[1]);\n\
    \        std::swap(v.first,v.last);\n        std::swap(v.forward,v.backward);\n\
    \        if (v.lazy) v.lazy = op_.reversed(*v.lazy,v.count);\n        v.flip =\
    \ !v.flip;\n    }\n    void stamp(int x, const Tag& tag) {\n        Node& v =\
    \ t_[x];\n        if (v.count == 1) {\n            v.value = v.forward = v.backward\
    \ = op_.apply(tag,v.value,1);\n            return;\n        }\n        v.forward\
    \ = op_.apply(tag,v.forward,v.count);\n        v.backward = op_.apply(op_.reversed(tag,v.count),v.backward,v.count);\n\
    \        v.value = op_.apply(op_.shifted(tag,count(v.child[0])),v.value,1);\n\
    \        if (v.lazy) v.lazy = op_.compose(tag,*v.lazy);\n        else v.lazy =\
    \ tag;\n    }\n    void push(int x) {\n        Node& v = t_[x];\n        int l\
    \ = v.child[0], r = v.child[1];\n        if (v.flip) {\n            if (l >= 0)\
    \ reverse(l);\n            if (r >= 0) reverse(r);\n            v.flip = false;\n\
    \        }\n        if (v.lazy) {\n            if (l >= 0) stamp(l,*v.lazy);\n\
    \            if (r >= 0) stamp(r,op_.shifted(*v.lazy,count(l)+1));\n         \
    \   v.lazy.reset();\n        }\n    }\n    void rotate(int x) {\n        int y\
    \ = t_[x].parent, z = t_[y].parent, d = t_[y].child[1] == x;\n        if (!root(y))\
    \ t_[z].child[t_[z].child[1] == y] = x;\n        t_[x].parent = z;\n        int\
    \ b = t_[x].child[1-d];\n        t_[y].child[d] = b;\n        if (b >= 0) t_[b].parent\
    \ = y;\n        t_[x].child[1-d] = y;\n        t_[y].parent = x;\n        pull(y);\n\
    \        pull(x);\n    }\n    void splay(int x) {\n        stack_.clear();\n \
    \       for (int p=x;; p=t_[p].parent) {\n            stack_.push_back(p);\n \
    \           if (root(p)) break;\n        }\n        while (!stack_.empty()) {\n\
    \            push(stack_.back());\n            stack_.pop_back();\n        }\n\
    \        while (!root(x)) {\n            int y = t_[x].parent;\n            if\
    \ (!root(y)) {\n                int z = t_[y].parent;\n                rotate((t_[z].child[1]==y)\
    \ == (t_[y].child[1]==x) ? y : x);\n            }\n            rotate(x);\n  \
    \      }\n    }\n    void access(int x) {\n        int last = -1;\n        for\
    \ (int y=x; y>=0; y=t_[y].parent) {\n            splay(y);\n            // The\
    \ detached suffix keeps y as its path parent.\n            t_[y].child[1] = last;\n\
    \            pull(y);\n            last = y;\n        }\n        splay(x);\n \
    \   }\n    bool expose(int u, int v) {\n        check(u);\n        check(v);\n\
    \        access(u);\n        reverse(u);\n        access(v);\n        return t_[v].first\
    \ == u;\n    }\n    void path(int u, int v) {\n        if (!expose(u,v)) throw\
    \ std::invalid_argument(\"PathActionForest disconnected\");\n    }\n\npublic:\n\
    \    PathActionForest(std::vector<T> values, Ops op) : op_(std::move(op)) {\n\
    \        if (values.size() > INT_MAX) throw std::length_error(\"PathActionForest\
    \ size\");\n        t_.reserve(values.size());\n        stack_.reserve(values.size());\n\
    \        for (int i=0; i<int(values.size()); ++i) t_.emplace_back(i,values[i]);\n\
    \    }\n    int size() const { return int(t_.size()); }\n    bool connected(int\
    \ u, int v) { return expose(u,v); }\n    bool link(int u, int v) {\n        if\
    \ (expose(u,v)) return false;\n        t_[u].parent = v;\n        return true;\n\
    \    }\n    bool cut(int u, int v) {\n        if (!expose(u,v) || t_[v].count\
    \ != 2) return false;\n        t_[v].child[0] = -1;\n        t_[u].parent = -1;\n\
    \        pull(v);\n        return true;\n    }\n    void set(int v, const T& value)\
    \ {\n        check(v);\n        access(v);\n        t_[v].value = value;\n   \
    \     pull(v);\n    }\n    T get(int v) {\n        check(v);\n        access(v);\n\
    \        return t_[v].value;\n    }\n    int length(int u, int v) { path(u,v);\
    \ return t_[v].count; }\n    T fold(int u, int v) { path(u,v); return t_[v].forward;\
    \ }\n    void apply(int u, int v, const Tag& tag) { path(u,v); stamp(v,tag); }\n\
    \    int kth(int u, int v, int k) {\n        path(u,v);\n        if (k < 0 ||\
    \ k >= t_[v].count) throw std::out_of_range(\"PathActionForest rank\");\n    \
    \    for (int x=v;;) {\n            push(x);\n            int m = count(t_[x].child[0]);\n\
    \            if (k == m) {\n                splay(x);\n                return\
    \ x;\n            }\n            x = t_[x].child[k>m];\n            if (k > m)\
    \ k -= m+1;\n        }\n    }\n    // pred(identity()) must hold and true prefixes\
    \ must form an initial interval.\n    template<class Predicate>\n    int first_failure(int\
    \ u, int v, Predicate pred) {\n        path(u,v);\n        T prefix = op_.identity();\n\
    \        if (!pred(prefix)) throw std::invalid_argument(\"PathActionForest predicate\"\
    );\n        if (pred(t_[v].forward)) return -1;\n        for (int x=v;;) {\n \
    \           push(x);\n            int l = t_[x].child[0];\n            if (l >=\
    \ 0) {\n                auto y = op_.combine(prefix,t_[l].forward);\n        \
    \        if (!pred(y)) {\n                    x = l;\n                    continue;\n\
    \                }\n                prefix = std::move(y);\n            }\n  \
    \          prefix = op_.combine(prefix,t_[x].value);\n            if (!pred(prefix))\
    \ {\n                splay(x);\n                return x;\n            }\n   \
    \         x = t_[x].child[1];\n            if (x < 0) throw std::invalid_argument(\"\
    PathActionForest predicate\");\n        }\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/PathActionForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/PathActionForest.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Link-cut\
    \ forest. Both endpoints are included. A tag's position 0 is always\n// the first\
    \ vertex u of the exposed u -> v path, even after arbitrary reroots.\ntemplate<class\
    \ Ops>\nclass PathActionForest {\npublic:\n    using T = typename Ops::value_type;\n\
    \    using Tag = typename Ops::tag_type;\n\nprivate:\n    struct Node {\n    \
    \    int parent = -1, child[2] = {-1,-1}, count = 1;\n        int first,last;\n\
    \        bool flip = false;\n        T value,forward,backward;\n        std::optional<Tag>\
    \ lazy;\n        Node(int id, const T& x) : first(id), last(id), value(x), forward(x),\
    \ backward(x) {}\n    };\n    std::vector<Node> t_;\n    std::vector<int> stack_;\n\
    \    Ops op_;\n\n    void check(int x) const {\n        if (x < 0 || x >= size())\
    \ throw std::out_of_range(\"PathActionForest vertex\");\n    }\n    int count(int\
    \ x) const { return x < 0 ? 0 : t_[x].count; }\n    bool root(int x) const {\n\
    \        int p = t_[x].parent;\n        return p < 0 || (t_[p].child[0] != x &&\
    \ t_[p].child[1] != x);\n    }\n    void pull(int x) {\n        Node& v = t_[x];\n\
    \        int l = v.child[0], r = v.child[1];\n        v.count = 1+count(l)+count(r);\n\
    \        v.first = l < 0 ? x : t_[l].first;\n        v.last = r < 0 ? x : t_[r].last;\n\
    \        v.forward = v.backward = v.value;\n        if (l >= 0) {\n          \
    \  v.forward = op_.combine(t_[l].forward,v.forward);\n            v.backward =\
    \ op_.combine(v.backward,t_[l].backward);\n        }\n        if (r >= 0) {\n\
    \            v.forward = op_.combine(v.forward,t_[r].forward);\n            v.backward\
    \ = op_.combine(t_[r].backward,v.backward);\n        }\n    }\n    void reverse(int\
    \ x) {\n        Node& v = t_[x];\n        if (v.count == 1) return;\n        std::swap(v.child[0],v.child[1]);\n\
    \        std::swap(v.first,v.last);\n        std::swap(v.forward,v.backward);\n\
    \        if (v.lazy) v.lazy = op_.reversed(*v.lazy,v.count);\n        v.flip =\
    \ !v.flip;\n    }\n    void stamp(int x, const Tag& tag) {\n        Node& v =\
    \ t_[x];\n        if (v.count == 1) {\n            v.value = v.forward = v.backward\
    \ = op_.apply(tag,v.value,1);\n            return;\n        }\n        v.forward\
    \ = op_.apply(tag,v.forward,v.count);\n        v.backward = op_.apply(op_.reversed(tag,v.count),v.backward,v.count);\n\
    \        v.value = op_.apply(op_.shifted(tag,count(v.child[0])),v.value,1);\n\
    \        if (v.lazy) v.lazy = op_.compose(tag,*v.lazy);\n        else v.lazy =\
    \ tag;\n    }\n    void push(int x) {\n        Node& v = t_[x];\n        int l\
    \ = v.child[0], r = v.child[1];\n        if (v.flip) {\n            if (l >= 0)\
    \ reverse(l);\n            if (r >= 0) reverse(r);\n            v.flip = false;\n\
    \        }\n        if (v.lazy) {\n            if (l >= 0) stamp(l,*v.lazy);\n\
    \            if (r >= 0) stamp(r,op_.shifted(*v.lazy,count(l)+1));\n         \
    \   v.lazy.reset();\n        }\n    }\n    void rotate(int x) {\n        int y\
    \ = t_[x].parent, z = t_[y].parent, d = t_[y].child[1] == x;\n        if (!root(y))\
    \ t_[z].child[t_[z].child[1] == y] = x;\n        t_[x].parent = z;\n        int\
    \ b = t_[x].child[1-d];\n        t_[y].child[d] = b;\n        if (b >= 0) t_[b].parent\
    \ = y;\n        t_[x].child[1-d] = y;\n        t_[y].parent = x;\n        pull(y);\n\
    \        pull(x);\n    }\n    void splay(int x) {\n        stack_.clear();\n \
    \       for (int p=x;; p=t_[p].parent) {\n            stack_.push_back(p);\n \
    \           if (root(p)) break;\n        }\n        while (!stack_.empty()) {\n\
    \            push(stack_.back());\n            stack_.pop_back();\n        }\n\
    \        while (!root(x)) {\n            int y = t_[x].parent;\n            if\
    \ (!root(y)) {\n                int z = t_[y].parent;\n                rotate((t_[z].child[1]==y)\
    \ == (t_[y].child[1]==x) ? y : x);\n            }\n            rotate(x);\n  \
    \      }\n    }\n    void access(int x) {\n        int last = -1;\n        for\
    \ (int y=x; y>=0; y=t_[y].parent) {\n            splay(y);\n            // The\
    \ detached suffix keeps y as its path parent.\n            t_[y].child[1] = last;\n\
    \            pull(y);\n            last = y;\n        }\n        splay(x);\n \
    \   }\n    bool expose(int u, int v) {\n        check(u);\n        check(v);\n\
    \        access(u);\n        reverse(u);\n        access(v);\n        return t_[v].first\
    \ == u;\n    }\n    void path(int u, int v) {\n        if (!expose(u,v)) throw\
    \ std::invalid_argument(\"PathActionForest disconnected\");\n    }\n\npublic:\n\
    \    PathActionForest(std::vector<T> values, Ops op) : op_(std::move(op)) {\n\
    \        if (values.size() > INT_MAX) throw std::length_error(\"PathActionForest\
    \ size\");\n        t_.reserve(values.size());\n        stack_.reserve(values.size());\n\
    \        for (int i=0; i<int(values.size()); ++i) t_.emplace_back(i,values[i]);\n\
    \    }\n    int size() const { return int(t_.size()); }\n    bool connected(int\
    \ u, int v) { return expose(u,v); }\n    bool link(int u, int v) {\n        if\
    \ (expose(u,v)) return false;\n        t_[u].parent = v;\n        return true;\n\
    \    }\n    bool cut(int u, int v) {\n        if (!expose(u,v) || t_[v].count\
    \ != 2) return false;\n        t_[v].child[0] = -1;\n        t_[u].parent = -1;\n\
    \        pull(v);\n        return true;\n    }\n    void set(int v, const T& value)\
    \ {\n        check(v);\n        access(v);\n        t_[v].value = value;\n   \
    \     pull(v);\n    }\n    T get(int v) {\n        check(v);\n        access(v);\n\
    \        return t_[v].value;\n    }\n    int length(int u, int v) { path(u,v);\
    \ return t_[v].count; }\n    T fold(int u, int v) { path(u,v); return t_[v].forward;\
    \ }\n    void apply(int u, int v, const Tag& tag) { path(u,v); stamp(v,tag); }\n\
    \    int kth(int u, int v, int k) {\n        path(u,v);\n        if (k < 0 ||\
    \ k >= t_[v].count) throw std::out_of_range(\"PathActionForest rank\");\n    \
    \    for (int x=v;;) {\n            push(x);\n            int m = count(t_[x].child[0]);\n\
    \            if (k == m) {\n                splay(x);\n                return\
    \ x;\n            }\n            x = t_[x].child[k>m];\n            if (k > m)\
    \ k -= m+1;\n        }\n    }\n    // pred(identity()) must hold and true prefixes\
    \ must form an initial interval.\n    template<class Predicate>\n    int first_failure(int\
    \ u, int v, Predicate pred) {\n        path(u,v);\n        T prefix = op_.identity();\n\
    \        if (!pred(prefix)) throw std::invalid_argument(\"PathActionForest predicate\"\
    );\n        if (pred(t_[v].forward)) return -1;\n        for (int x=v;;) {\n \
    \           push(x);\n            int l = t_[x].child[0];\n            if (l >=\
    \ 0) {\n                auto y = op_.combine(prefix,t_[l].forward);\n        \
    \        if (!pred(y)) {\n                    x = l;\n                    continue;\n\
    \                }\n                prefix = std::move(y);\n            }\n  \
    \          prefix = op_.combine(prefix,t_[x].value);\n            if (!pred(prefix))\
    \ {\n                splay(x);\n                return x;\n            }\n   \
    \         x = t_[x].child[1];\n            if (x < 0) throw std::invalid_argument(\"\
    PathActionForest predicate\");\n        }\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/tree/PathActionForest.hpp
  requiredBy:
  - tests/path_action_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-add-path-sum.test.cpp
  - verify/verify-yosupo-tree/yosupo-dynamic-tree-vertex-set-path-composite.test.cpp
documentation_of: fast/tree/PathActionForest.hpp
layout: document
title: "\u52D5\u7684\u68EE\u306E\u30D1\u30B9\u3078\u306E\u4F4D\u7F6E\u4F9D\u5B58\u4F5C\
  \u7528\u30FB\u9806\u5E8F\u4ED8\u304D\u96C6\u7D04"
---

辺を張る・切る操作をしながら、順序付きパスの集約と一括更新を行う。更新を「始点から $$i$$ 番目の頂点に $$a+bi$$ を足す」のように位置依存にできる。パスの向きも指定する。[森の部分木一括作用と集約](https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html) が扱う成分・辺で区切られた側全体ではなく、ここでは二頂点間のパスだけを対象とする。

## API

`eez::fast::PathActionForest<Ops> forest(values,ops)`。頂点 ID は配列順で固定、初期状態は各頂点が孤立する森。

- `size()`, `connected(u,v)`: 頂点数と連結性。
- `link(u,v)`: 違う成分なら辺を追加して true。同じ成分なら変更せず false。
- `cut(u,v)`: 実際にその無向辺があれば切って true。非隣接・非連結・同一頂点なら false。
- `set(v,value)`, `get(v)`: 単点代入・取得。
- `length(u,v)`, `fold(u,v)`: 両端を含むパスの頂点数と、$$u$$ から $$v$$ の順での集約。非可換な結合も可能。
- `apply(u,v,tag)`: 頂点 $$u$$ の位置を 0 とする一括作用。辺の編集後も値は頂点に残る。
- `kth(u,v,k)`: パス上の 0-index $$k$$ 番目の頂点 ID。
- `first_failure(u,v,pred)`: 空を含む各パス接頭辞の集約を `pred` で判定し、最初に false になったとき追加した頂点の ID を返す。全体が true なら −1。空は true で、true の接頭辞長が先頭から連続する必要がある。例えば非負の累計が予算を初めて超える頂点。

頂点数が `INT_MAX` を超えると `std::length_error`。範囲外の頂点・順位は `std::out_of_range`、パスを要求した二点が非連結なら `std::invalid_argument`。不正な述語（空で false など）は `std::invalid_argument` の場合があるが、単調性を全検証はしない。参照操作も内部の補助木を変更する。

## 作用の契約

`Ops::value_type` と `Ops::tag_type` はコピー・代入可能な値型とする。`identity()` と `combine(a,b)` は順序付きモノイド。`apply(t,agg,n)` は位置 0〜$$n-1$$ の列へタグを作用させた後の集約を返す。元の個々の要素を参照せず、集約と長さから求められる必要がある。`Ops` と述語は途中で例外を投げず、同じ森林を再入操作しないこと。オーバーフローしないことは呼び出し側の責任。

- `shifted(t,k)` の位置 $$i$$ は、元のタグの位置 $$k+i$$ に等しい。シフトの繰り返しは変位の和に対応する。
- `reversed(t,n)` の位置 $$i$$ は元の位置 $$n-1-i$$ に等しい。二回反転する、または反転して切り出す操作も対応する座標変換と同じ結果を返す。
- 長さ $$n,m$$ の列を合成して作用させるのは、左に元タグ、右に `shifted(t,n)` を作用してから順に結合するのと等しい。逆順集約では同じ列に `reversed(t,n+m)` を作用させる。
- `compose(newer,older)` は古いタグを先、新しいタグを後に適用する。位置ごとの合成なのでシフト・反転と交換可能。

```cpp
#include "fast/tree/PathActionForest.hpp"
#include <cassert>
struct SumProgression {
    using value_type = long long;
    struct tag_type { long long a,b; };
    long long identity() const { return 0; }
    long long combine(long long a,long long b) const { return a+b; }
    long long apply(tag_type t,long long x,int n) const {
        return x+t.a*n+t.b*(1LL*n*(n-1)/2);
    }
    tag_type shifted(tag_type t,int k) const { return {t.a+t.b*k,t.b}; }
    tag_type reversed(tag_type t,int n) const { return {t.a+t.b*(n-1),-t.b}; }
    tag_type compose(tag_type a,tag_type b) const { return {a.a+b.a,a.b+b.b}; }
};
int main() {
    eez::fast::PathActionForest<SumProgression> f({2,3,5}, {});
    f.link(0,1);
    f.link(1,2);
    f.apply(2,0,{1,2}); // 2→1→0 に +1,+3,+5
    assert(f.fold(0,2)==19 && f.get(0)==7 && f.kth(2,0,2)==0);
    assert(f.first_failure(0,2,[](long long s){ return s<=8; })==1);
}
```

## 仕組みと計算量

Link-cut tree の補助 splay は選好パスの頂点順を保持する。始点を根にして終点を expose すると、ちょうど指定方向のパスが補助木に現れる。順・逆の集約を両方保存し、反転では子と二つの集約を交換し保留タグを座標反転する。タグを伝播するとき、右の子には左部分木長＋1 だけシフトしたタグを使う。頂点自身は左部分木長の位置に対応する。回転や選好辺変更の前に保留処理を下ろすので、切った部分や後から結んだ部分へ過去のタグが漏れない。

$$n$$ の構築・記憶量は $$O(n)$$。各操作はモノイド・タグ・述語が定数時間なら償却 $$O(\log n)$$。順位と接頭辞探索は descend した点を splay するため同じ上界。単一の操作では最悪 $$O(n)$$ で、worst-case logarithmic ではない。根からの push は反復的なスタックを使い、深いパスでも再帰はない。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行の中央値。mod 998244353 で $$x_i\gets a x_i+b+di$$ を作用させ、逆向きも照合。20 万頂点の背骨＋枝で 5,000 回、うち 1,250 回の付け替えでは本実装 73.8 ms、明示パス走査 630 ms（構築を除く）。1 万頂点では 23.0 ms 対 33.7 ms。

20 万頂点のチェーンで 20 万回、5 回に 1 回切断・再接続して円順を回転させる入力では本実装 1.58 秒、回転を添字だけで扱う専用遅延セグ木 0.675 秒。固定チェーンでは 1.45 秒 対 0.696 秒。比較側はパス長と順位を添字から定数時間で求められる。12 頂点・2 万回の回転では本実装 11.7 ms、走査 1.19 ms で小規模は直接法が有利。5,000 頂点・5,000 回では 18.5 ms 対 72.9 ms。両方向の作用・集約を毎回照合し、長いチェーンでは順位も定期的に確認した。

Library Checker の [Dynamic Tree Vertex Add Path Sum](https://judge.yosupo.jp/problem/dynamic_tree_vertex_add_path_sum) 15 ケースと [Dynamic Tree Vertex Set Path Composite](https://judge.yosupo.jp/problem/dynamic_tree_vertex_set_path_composite) 23 ケースをローカル照合。前者は単点加算、後者は非可換な順序付き合成を検証する。位置依存のパス作用や順位・接頭辞探索は、独立した BFS 経路のテストで検証する。

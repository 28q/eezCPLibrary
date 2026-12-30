---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: fast/graph/DynamicComponents.hpp
    title: "\u5B8C\u5168\u52D5\u7684\u9023\u7D50\u6027\u30FB\u9023\u7D50\u6210\u5206\
      \u306E\u4E00\u62EC\u66F4\u65B0\u3068\u96C6\u7D04"
  - icon: ':warning:'
    path: tests/dynamic_components.cpp
    title: tests/dynamic_components.cpp
  - icon: ':warning:'
    path: tests/tour_forest.cpp
    title: tests/tour_forest.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp
    title: verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp
    title: verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/TourForest.hpp
  bundledCode: "#line 2 \"fast/tree/TourForest.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Cyclic Euler tours with one value token per vertex\
    \ and two unweighted\n// delimiters per edge. Only vertex tokens count towards\
    \ lazy actions.\n// Algebra: commutative monoid; compose(newer,older) applies\
    \ older first.\ntemplate<class Algebra>\nclass TourForest {\npublic:\n    using\
    \ value_type = typename Algebra::value_type;\n    using action_type = typename\
    \ Algebra::action_type;\nprivate:\n    using T = value_type;\n    using F = action_type;\n\
    \    struct Node {\n        int child[2], up, count;\n        T value,sum;\n \
    \       std::optional<F> lazy;\n    };\n    int n_ = 0;\n    Algebra ops_;\n \
    \   std::vector<Node> a_;\n    std::vector<int> path_, spare_;\n    std::map<std::pair<int,int>,int>\
    \ edge_;\n\n    void check(int v) const {\n        if (v < 0 || v >= n_) throw\
    \ std::out_of_range(\"vertex\");\n    }\n    void pull(int x) {\n        auto&\
    \ v = a_[x];\n        const auto& l = a_[v.child[0]];\n        const auto& r =\
    \ a_[v.child[1]];\n        v.count = l.count+r.count+(x <= n_);\n        v.sum\
    \ = ops_.combine(ops_.combine(l.sum,v.value),r.sum);\n    }\n    void cover(int\
    \ x,const F& f) {\n        auto& v = a_[x];\n        if (!v.count) return;\n \
    \       v.sum = ops_.apply(f,v.sum,v.count);\n        if (x <= n_) v.value = ops_.apply(f,v.value,1);\n\
    \        if (v.lazy) v.lazy = ops_.compose(f,*v.lazy);\n        else v.lazy =\
    \ f;\n    }\n    void push(int x) {\n        auto& v = a_[x];\n        if (!v.lazy)\
    \ return;\n        cover(v.child[0],*v.lazy);\n        cover(v.child[1],*v.lazy);\n\
    \        v.lazy.reset();\n    }\n    void attach(int p,int dir,int x) {\n    \
    \    a_[p].child[dir] = x;\n        if (x) a_[x].up = p;\n    }\n    void rotate(int\
    \ x) {\n        int p = a_[x].up, g = a_[p].up;\n        int d = a_[p].child[1]\
    \ == x;\n        if (g) attach(g,a_[g].child[1] == p,x);\n        else a_[x].up\
    \ = 0;\n        attach(p,d,a_[x].child[1-d]);\n        attach(x,1-d,p);\n    \
    \    pull(p);\n        pull(x);\n    }\n    void splay(int x) {\n        path_.clear();\n\
    \        for (int p = x; p; p = a_[p].up) path_.push_back(p);\n        for (auto\
    \ i = path_.rbegin(); i != path_.rend(); ++i) push(*i);\n        while (int p\
    \ = a_[x].up) {\n            if (int g = a_[p].up) {\n                bool zigzig\
    \ = (a_[g].child[1] == p) == (a_[p].child[1] == x);\n                rotate(zigzig\
    \ ? p : x);\n            }\n            rotate(x);\n        }\n    }\n    int\
    \ detach(int x,int d) {\n        int y = std::exchange(a_[x].child[d],0);\n  \
    \      if (y) a_[y].up = 0;\n        pull(x);\n        return y;\n    }\n    //\
    \ Rotate a cyclic sequence to start at x. No reversal is needed.\n    int start_at(int\
    \ x) {\n        splay(x);\n        int prefix = detach(x,0);\n        if (!prefix)\
    \ return x;\n        while (a_[x].child[1]) x = a_[x].child[1];\n        splay(x);\n\
    \        attach(x,1,prefix);\n        pull(x);\n        return x;\n    }\n   \
    \ // Rotate to p->v; the entire v-side (and the inbound delimiter)\n    // is\
    \ now exactly the left subtree of v->p.\n    int expose(int v,int p) {\n     \
    \   check(v); check(p);\n        auto it = edge_.find(std::minmax(v,p));\n   \
    \     if (it == edge_.end()) return 0;\n        int t = it->second;\n        start_at(t+(p\
    \ > v));\n        int out = t+(v > p);\n        splay(out);\n        return out;\n\
    \    }\n\npublic:\n    TourForest(const std::vector<T>& values,Algebra ops): ops_(std::move(ops))\
    \ {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()-1)/3)\n\
    \            throw std::length_error(\"too many vertices\");\n        n_ = int(values.size());\n\
    \        T e = ops_.identity();\n        a_.assign(3*n_+1,Node{{0,0},0,0,e,e,std::nullopt});\n\
    \        path_.reserve(3*n_);\n        spare_.reserve(n_);\n        for (int i\
    \ = 1; i <= n_; ++i) {\n            a_[i].count = 1;\n            a_[i].value\
    \ = a_[i].sum = values[i-1];\n            spare_.push_back(n_+2*i-1);\n      \
    \  }\n    }\n\n    bool connected(int u,int v) {\n        check(u); check(v);\n\
    \        if (u == v) return true;\n        splay(u+1);\n        splay(v+1);\n\
    \        return a_[u+1].up != 0;\n    }\n    bool link(int u,int v) {\n      \
    \  if (connected(u,v)) return false;\n        int t = spare_.back();\n       \
    \ edge_.emplace(std::minmax(u,v),t);\n        spare_.pop_back();\n        int\
    \ a = t+(u > v), b = t+(v > u);\n        int x = start_at(u+1), y = start_at(v+1);\n\
    \        // tour(u), u->v, tour(v), v->u\n        attach(a,0,x);\n        attach(a,1,y);\n\
    \        pull(a);\n        attach(b,0,a);\n        pull(b);\n        return true;\n\
    \    }\n    bool cut(int u,int v) {\n        int out = expose(u,v);\n        if\
    \ (!out) return false;\n        int t = out-(u > v);\n        int in = t+(v >\
    \ u);\n        detach(out,0);\n        detach(out,1);\n        splay(in); // first\
    \ token in the detached prefix\n        detach(in,1);\n        a_[in] = a_[out]\
    \ = a_[0];\n        edge_.erase(std::minmax(u,v));\n        spare_.push_back(t);\n\
    \        return true;\n    }\n    void set(int v,const T& x) {\n        check(v);\
    \ splay(v+1);\n        a_[v+1].value = x;\n        pull(v+1);\n    }\n    T get(int\
    \ v) {\n        check(v); splay(v+1);\n        return a_[v+1].value;\n    }\n\
    \    int component_size(int v) {\n        check(v); splay(v+1);\n        return\
    \ a_[v+1].count;\n    }\n    T fold(int v) {\n        check(v); splay(v+1);\n\
    \        return a_[v+1].sum;\n    }\n    void apply(int v,const F& f) {\n    \
    \    check(v); splay(v+1);\n        cover(v+1,f);\n    }\n    int side_size(int\
    \ v,int p) {\n        int x = expose(v,p);\n        return x ? a_[a_[x].child[0]].count\
    \ : 0;\n    }\n    std::optional<T> fold_side(int v,int p) {\n        int x =\
    \ expose(v,p);\n        if (!x) return std::nullopt;\n        return a_[a_[x].child[0]].sum;\n\
    \    }\n    bool apply_side(int v,int p,const F& f) {\n        int x = expose(v,p);\n\
    \        if (!x) return false;\n        cover(a_[x].child[0],f);\n        pull(x);\n\
    \        return true;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/TourForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/TourForest.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\n\
    namespace eez::fast {\n\n// Cyclic Euler tours with one value token per vertex\
    \ and two unweighted\n// delimiters per edge. Only vertex tokens count towards\
    \ lazy actions.\n// Algebra: commutative monoid; compose(newer,older) applies\
    \ older first.\ntemplate<class Algebra>\nclass TourForest {\npublic:\n    using\
    \ value_type = typename Algebra::value_type;\n    using action_type = typename\
    \ Algebra::action_type;\nprivate:\n    using T = value_type;\n    using F = action_type;\n\
    \    struct Node {\n        int child[2], up, count;\n        T value,sum;\n \
    \       std::optional<F> lazy;\n    };\n    int n_ = 0;\n    Algebra ops_;\n \
    \   std::vector<Node> a_;\n    std::vector<int> path_, spare_;\n    std::map<std::pair<int,int>,int>\
    \ edge_;\n\n    void check(int v) const {\n        if (v < 0 || v >= n_) throw\
    \ std::out_of_range(\"vertex\");\n    }\n    void pull(int x) {\n        auto&\
    \ v = a_[x];\n        const auto& l = a_[v.child[0]];\n        const auto& r =\
    \ a_[v.child[1]];\n        v.count = l.count+r.count+(x <= n_);\n        v.sum\
    \ = ops_.combine(ops_.combine(l.sum,v.value),r.sum);\n    }\n    void cover(int\
    \ x,const F& f) {\n        auto& v = a_[x];\n        if (!v.count) return;\n \
    \       v.sum = ops_.apply(f,v.sum,v.count);\n        if (x <= n_) v.value = ops_.apply(f,v.value,1);\n\
    \        if (v.lazy) v.lazy = ops_.compose(f,*v.lazy);\n        else v.lazy =\
    \ f;\n    }\n    void push(int x) {\n        auto& v = a_[x];\n        if (!v.lazy)\
    \ return;\n        cover(v.child[0],*v.lazy);\n        cover(v.child[1],*v.lazy);\n\
    \        v.lazy.reset();\n    }\n    void attach(int p,int dir,int x) {\n    \
    \    a_[p].child[dir] = x;\n        if (x) a_[x].up = p;\n    }\n    void rotate(int\
    \ x) {\n        int p = a_[x].up, g = a_[p].up;\n        int d = a_[p].child[1]\
    \ == x;\n        if (g) attach(g,a_[g].child[1] == p,x);\n        else a_[x].up\
    \ = 0;\n        attach(p,d,a_[x].child[1-d]);\n        attach(x,1-d,p);\n    \
    \    pull(p);\n        pull(x);\n    }\n    void splay(int x) {\n        path_.clear();\n\
    \        for (int p = x; p; p = a_[p].up) path_.push_back(p);\n        for (auto\
    \ i = path_.rbegin(); i != path_.rend(); ++i) push(*i);\n        while (int p\
    \ = a_[x].up) {\n            if (int g = a_[p].up) {\n                bool zigzig\
    \ = (a_[g].child[1] == p) == (a_[p].child[1] == x);\n                rotate(zigzig\
    \ ? p : x);\n            }\n            rotate(x);\n        }\n    }\n    int\
    \ detach(int x,int d) {\n        int y = std::exchange(a_[x].child[d],0);\n  \
    \      if (y) a_[y].up = 0;\n        pull(x);\n        return y;\n    }\n    //\
    \ Rotate a cyclic sequence to start at x. No reversal is needed.\n    int start_at(int\
    \ x) {\n        splay(x);\n        int prefix = detach(x,0);\n        if (!prefix)\
    \ return x;\n        while (a_[x].child[1]) x = a_[x].child[1];\n        splay(x);\n\
    \        attach(x,1,prefix);\n        pull(x);\n        return x;\n    }\n   \
    \ // Rotate to p->v; the entire v-side (and the inbound delimiter)\n    // is\
    \ now exactly the left subtree of v->p.\n    int expose(int v,int p) {\n     \
    \   check(v); check(p);\n        auto it = edge_.find(std::minmax(v,p));\n   \
    \     if (it == edge_.end()) return 0;\n        int t = it->second;\n        start_at(t+(p\
    \ > v));\n        int out = t+(v > p);\n        splay(out);\n        return out;\n\
    \    }\n\npublic:\n    TourForest(const std::vector<T>& values,Algebra ops): ops_(std::move(ops))\
    \ {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()-1)/3)\n\
    \            throw std::length_error(\"too many vertices\");\n        n_ = int(values.size());\n\
    \        T e = ops_.identity();\n        a_.assign(3*n_+1,Node{{0,0},0,0,e,e,std::nullopt});\n\
    \        path_.reserve(3*n_);\n        spare_.reserve(n_);\n        for (int i\
    \ = 1; i <= n_; ++i) {\n            a_[i].count = 1;\n            a_[i].value\
    \ = a_[i].sum = values[i-1];\n            spare_.push_back(n_+2*i-1);\n      \
    \  }\n    }\n\n    bool connected(int u,int v) {\n        check(u); check(v);\n\
    \        if (u == v) return true;\n        splay(u+1);\n        splay(v+1);\n\
    \        return a_[u+1].up != 0;\n    }\n    bool link(int u,int v) {\n      \
    \  if (connected(u,v)) return false;\n        int t = spare_.back();\n       \
    \ edge_.emplace(std::minmax(u,v),t);\n        spare_.pop_back();\n        int\
    \ a = t+(u > v), b = t+(v > u);\n        int x = start_at(u+1), y = start_at(v+1);\n\
    \        // tour(u), u->v, tour(v), v->u\n        attach(a,0,x);\n        attach(a,1,y);\n\
    \        pull(a);\n        attach(b,0,a);\n        pull(b);\n        return true;\n\
    \    }\n    bool cut(int u,int v) {\n        int out = expose(u,v);\n        if\
    \ (!out) return false;\n        int t = out-(u > v);\n        int in = t+(v >\
    \ u);\n        detach(out,0);\n        detach(out,1);\n        splay(in); // first\
    \ token in the detached prefix\n        detach(in,1);\n        a_[in] = a_[out]\
    \ = a_[0];\n        edge_.erase(std::minmax(u,v));\n        spare_.push_back(t);\n\
    \        return true;\n    }\n    void set(int v,const T& x) {\n        check(v);\
    \ splay(v+1);\n        a_[v+1].value = x;\n        pull(v+1);\n    }\n    T get(int\
    \ v) {\n        check(v); splay(v+1);\n        return a_[v+1].value;\n    }\n\
    \    int component_size(int v) {\n        check(v); splay(v+1);\n        return\
    \ a_[v+1].count;\n    }\n    T fold(int v) {\n        check(v); splay(v+1);\n\
    \        return a_[v+1].sum;\n    }\n    void apply(int v,const F& f) {\n    \
    \    check(v); splay(v+1);\n        cover(v+1,f);\n    }\n    int side_size(int\
    \ v,int p) {\n        int x = expose(v,p);\n        return x ? a_[a_[x].child[0]].count\
    \ : 0;\n    }\n    std::optional<T> fold_side(int v,int p) {\n        int x =\
    \ expose(v,p);\n        if (!x) return std::nullopt;\n        return a_[a_[x].child[0]].sum;\n\
    \    }\n    bool apply_side(int v,int p,const F& f) {\n        int x = expose(v,p);\n\
    \        if (!x) return false;\n        cover(a_[x].child[0],f);\n        pull(x);\n\
    \        return true;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/tree/TourForest.hpp
  requiredBy:
  - fast/graph/DynamicComponents.hpp
  - tests/dynamic_components.cpp
  - tests/tour_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-dynamic-graph-online-components.test.cpp
  - verify/verify-yosupo-tree/yosupo-dynamic-tree-subtree-add-subtree-sum.test.cpp
documentation_of: fast/tree/TourForest.hpp
layout: document
title: "\u52D5\u7684\u68EE\u306E\u8FBA\u3067\u5206\u96E2\u3057\u305F\u7247\u5074\u3078\
  \u306E\u4E00\u62EC\u66F4\u65B0\u30FB\u96C6\u7D04"
---

頂点に値を持つ無向の森で、辺の接続・切断を行いながら、
連結成分全体、または指定した1辺の片側の頂点を一括更新・集約する。
片側を指定するときは、根を固定する代わりに親方向を引数で渡す。
部分木の頂点に対する可換な集約であり、パス上の順序付き集約ではない。

固定された木で足りるなら、[Heavy–Light 分解](https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html) や
DFS順の遅延セグメント木がより単純な場合がある。
[FactorForest](https://28q.github.io/eezCPLibrary/fast/tree/FactorForest.hpp.html) は単項・二項因子を持つ状態割り当ての総和のための構造。
こちらは頂点ごとに1値を持ち、辺に因子を置かない代わりに頂点への一括作用を扱う。

## API

`#include "fast/tree/TourForest.hpp"`、型は `eez::fast::TourForest<Algebra>`。

- `TourForest(const std::vector<value_type>& values, Algebra ops)`:
  頂点番号は初期配列の0始まり。初期状態は全頂点が孤立し、頂点数は固定。
- `connected(u,v)`: 同じ連結成分か。
- `link(u,v)`: 別成分なら辺を追加して `true`。
  既に同一成分（自己辺・重複辺を含む）なら `false`。
- `cut(u,v)`: 直接の辺があれば削除して `true`。なければ `false`。
- `set(v,x)` / `get(v)`: 頂点値の上書き / 現在値。
- `component_size(v)` / `fold(v)` / `apply(v,f)`:
  `v` の連結成分の頂点数 / 集約値 / 一括作用。
- `side_size(v,p)` / `fold_side(v,p)` / `apply_side(v,p,f)`:
  **辺 `{v,p}` を仮に取り除いたときの `v` 側**の頂点数 / 集約値 / 一括作用。
  実際に辺を削除しない。直接の辺がなければそれぞれ `0` / `std::nullopt` /
  `false`。辺があるときの `apply_side` は `true`。
  引数を逆にすると反対側になる。

頂点番号が範囲外なら `std::out_of_range`。空の森も構築できる。
`(INT_MAX-1)/3` を超える頂点数は `std::length_error`。
照会も補助木を並べ替えるため非 `const`。

### Algebra

`value_type` と `action_type`、可換モノイドの `identity()`、
`combine(lhs,rhs)`、作用の `apply(tag,aggregate,count)`、
`compose(newer,older)` を用意する。
作用は `older`、次に `newer` の順で合成する。
同じ作用を部分集合にかけてから結合しても、結合後に合計頂点数で作用させても
結果が同じで、空集合には影響しないこと。辺の区切りは頂点数に含まれない。
値・タグのコピー・移動・代入やポリシーの演算は操作中に例外を投げないこと。
整数演算では合成や集約の中間値も含め、オーバーフローしないこと。

```cpp
#include "fast/tree/TourForest.hpp"
#include <cassert>

struct Add {
    using value_type = long long;
    using action_type = long long;
    long long identity() const { return 0; }
    long long combine(long long a,long long b) const { return a+b; }
    long long apply(long long d,long long sum,int n) const { return sum+d*n; }
    long long compose(long long newer,long long older) const { return newer+older; }
};
int main() {
    eez::fast::TourForest<Add> f({1,2,3,4},Add{});
    assert(f.link(0,1) && f.link(1,2));
    assert(f.apply_side(1,0,10)); // 頂点1と2だけを更新。
    assert(f.fold_side(1,0) == 25 && f.fold_side(0,1) == 1);
    assert(f.cut(1,0) && f.link(2,3));
    assert(f.fold(1) == 29 && f.fold(0) == 1);
}
```

## 仕組みと計算量

各成分を巡回 Euler ツアーとして表す。各頂点の値トークンは1個だけ、
各無向辺の区切りトークンは両方向に1個ずつ持つ。
辺側を露出するには、入る区切り `p->v` で巡回列を始め、
出る区切り `v->p` を splay 木の根にする。
その左部分木は `v` 側の全頂点と値を持たない入る区切りを含む。
成分の接続・切断も、列の回転・分割・連結で実装する。

splay の前に経路上の遅延を押し下げてから回転や付け替えを行うので、
接続前の一括作用が新たに入ってきた成分にかかることはない。
集約するのは頂点値だけで、区切りの値は常に単位元。
頂点IDは変わらず、切断された辺の区切りトークンは再利用する。

初期化 `O(n)`、領域 `O(n)`。各操作は定数回の splay と列の分割・連結、
必要に応じた `std::map` の辺検索・更新で `O(log n)` 償却時間。
splay の償却評価に、各分割・連結のポテンシャル変化を加えても同じ上界。
単一操作では最悪で `O(n)` ノードを訪問することがある。
再帰走査や全体の再構築は行わず、splay の経路は予約済みの `O(n)` 補助領域で
反復的に辿って遅延を押し下げるため、深い木でも再帰スタックを消費しない。

## 実測

Linux・GCC 14.2・C++20・`-O3 -mno-avx -mno-avx2`、3シードの中央値。
符号付き64ビットの和を用い、係数が `−1, 0, 1` のアフィン作用を
成分全体や辺の片側にかけ、点操作・集約も混ぜた。
動的ケースは背骨となる鎖に葉を持ち、約10%の操作で葉を切断し、
単独の間に作用をかけた後、ランダムな背骨頂点へ再接続する。

| 入力 | 操作数 | 本実装・操作時間 | 比較 |
| --- | ---: | ---: | --- |
| 動的100頂点 | 10,000 | 5.44 ms | 独立BFS 8.35 ms、結果一致 |
| 動的2,500頂点 | 15,000 | 18.6 ms | 独立BFS 279 ms、結果一致 |
| 固定の鎖20万頂点 | 20万 | 1.09 s | 鎖を区間として扱う専用遅延セグメント木 55.6 ms、結果一致 |
| 動的20万頂点 | 20万 | 1.40 s（約58 MiB） | 各シード16頂点を20時点で独立照合 |

最後の構築は初期辺の接続を含め約0.436 s。大規模な動的例の照合は
抽出した点値のみで、全集約の再計算ではない。
鎖のように部分木が簡単な固定区間なら専用構造が速い。

Library Checker の `dynamic_tree_subtree_add_subtree_sum` の公式生成18ケースを
ローカルで公式チェッカーと照合した。一般のアフィン作用や成分操作は
別途独立BFSで確認した。オンライン提出は行っていない。

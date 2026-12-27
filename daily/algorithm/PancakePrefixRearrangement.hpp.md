---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/LinkCutPathFold.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u304C\u3067\u304D\u308B\u68EE\
      \u306E\u30D1\u30B9\u96C6\u7D04 (LinkCutPathFold)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/pancake_prefix_rearrangement.cpp
    title: benchmarks/pancake_prefix_rearrangement.cpp
  - icon: ':warning:'
    path: tests/daily_pancake_prefix_rearrangement.cpp
    title: tests/daily_pancake_prefix_rearrangement.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PancakePrefixRearrangement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PancakePrefixRearrangement.hpp
  bundledCode: "#line 2 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PancakePrefixRearrangement.hpp.html\n\
    #line 2 \"daily/tree/LinkCutPathFold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/LinkCutPathFold.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// The represented graph is an undirected forest.\
    \ Op combines the left word\n// with the right word and is associative with the\
    \ supplied identity.\ntemplate<class T,class Op>\nclass LinkCutPathFold {\n  \
    \  struct Node {\n        T value,forward,backward;\n        int child[2]{},parent\
    \ = 0,size = 1;\n        bool reversed = false;\n    };\n    Op op;\n    std::vector<Node>\
    \ node;\n    std::vector<int> stack;\n\n    int id(int v) const {\n        if\
    \ (v < 0 || static_cast<std::size_t>(v) >= node.size()-1)\n            throw std::out_of_range(\"\
    link-cut vertex\");\n        return v+1;\n    }\n    bool aux_root(int x) const\
    \ {\n        const int p = node[x].parent;\n        return !p || (node[p].child[0]\
    \ != x && node[p].child[1] != x);\n    }\n    void pull(int x) {\n        auto&\
    \ v = node[x];\n        const auto& l = node[v.child[0]];\n        const auto&\
    \ r = node[v.child[1]];\n        v.size = 1+l.size+r.size;\n        v.forward\
    \ = op(op(l.forward,v.value),r.forward);\n        v.backward = op(op(r.backward,v.value),l.backward);\n\
    \    }\n    void flip(int x) {\n        if (!x) return;\n        auto& v = node[x];\n\
    \        std::swap(v.child[0],v.child[1]);\n        std::swap(v.forward,v.backward);\n\
    \        v.reversed = !v.reversed;\n    }\n    void push(int x) {\n        auto&\
    \ v = node[x];\n        if (v.reversed) {\n            flip(v.child[0]); flip(v.child[1]);\n\
    \            v.reversed = false;\n        }\n    }\n    void rotate(int x) {\n\
    \        const int p = node[x].parent,g = node[p].parent,d = node[p].child[1]\
    \ == x;\n        const int b = node[x].child[1-d];\n        if (!aux_root(p))\
    \ node[g].child[node[g].child[1] == p] = x;\n        node[x].parent = g;\n   \
    \     node[x].child[1-d] = p; node[p].parent = x;\n        node[p].child[d] =\
    \ b;\n        if (b) node[b].parent = p;\n        pull(p); pull(x);\n    }\n \
    \   void splay(int x) {\n        stack.clear(); stack.push_back(x);\n        for\
    \ (int u = x; !aux_root(u);) { u = node[u].parent; stack.push_back(u); }\n   \
    \     for (auto i = stack.rbegin(); i != stack.rend(); ++i) push(*i);\n      \
    \  while (!aux_root(x)) {\n            const int p = node[x].parent,g = node[p].parent;\n\
    \            if (!aux_root(p)) {\n                const bool zigzig = (node[p].child[1]\
    \ == x) == (node[g].child[1] == p);\n                rotate(zigzig ? p : x);\n\
    \            }\n            rotate(x);\n        }\n    }\n    void access(int\
    \ x) {\n        int last = 0;\n        for (int y = x; y; y = node[y].parent)\
    \ {\n            splay(y);\n            node[y].child[1] = last;\n           \
    \ if (last) node[last].parent = y;\n            pull(y); last = y;\n        }\n\
    \        splay(x);\n    }\n    void make_root(int x) { access(x); flip(x); }\n\
    \    int find_root(int x) {\n        access(x);\n        while (node[x].child[0])\
    \ {\n            push(x);\n            x = node[x].child[0];\n        }\n    \
    \    splay(x);\n        return x;\n    }\n    bool expose(int x,int y) {\n   \
    \     make_root(x);\n        if (find_root(y) != x) return false;\n        access(y);\n\
    \        return true;\n    }\n    int select(int x,int k) {\n        for (;;)\
    \ {\n            push(x);\n            const int l = node[x].child[0],m = node[l].size;\n\
    \            if (k < m) x = l;\n            else if (k > m) { k -= m+1; x = node[x].child[1];\
    \ }\n            else { splay(x); return x; }\n        }\n    }\n\npublic:\n \
    \   LinkCutPathFold(std::span<const T> values,T identity,Op combine) : op(std::move(combine))\
    \ {\n        if (values.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"link-cut forest size\");\n        node.reserve(values.size()+1);\n\
    \        node.push_back({identity,identity,identity,{},0,0,false});\n        for\
    \ (const auto& x : values) node.push_back({x,x,x});\n    }\n    int size() const\
    \ { return static_cast<int>(node.size()-1); }\n    bool connected(int u,int v)\
    \ {\n        const int x = id(u),y = id(v);\n        return x == y || find_root(x)\
    \ == find_root(y);\n    }\n    bool link(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\n\
    \        if (find_root(y) == x) return false;\n        node[x].parent = y;\n \
    \       return true;\n    }\n    bool cut(int u,int v) {\n        const int x\
    \ = id(u),y = id(v);\n        if (x == y) return false;\n        make_root(x);\
    \ access(y);\n        if (node[y].child[0] != x || node[x].child[1]) return false;\n\
    \        node[y].child[0] = 0; node[x].parent = 0;\n        pull(y);\n       \
    \ return true;\n    }\n    void set(int v,T x) {\n        const int u = id(v);\n\
    \        access(u);\n        node[u].value = std::move(x);\n        pull(u);\n\
    \    }\n    std::optional<T> fold(int u,int v) {\n        const int x = id(u),y\
    \ = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return node[y].forward;\n\
    \    }\n    std::optional<int> path_size(int u,int v) {\n        const int x =\
    \ id(u),y = id(v);\n        if (!expose(x,y)) return std::nullopt;\n        return\
    \ node[y].size;\n    }\n    std::optional<int> kth_on_path(int u,int v,int k)\
    \ {\n        const int x = id(u),y = id(v);\n        if (k < 0 || !expose(x,y)\
    \ || k >= node[y].size) return std::nullopt;\n        return select(y,k)-1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 6 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\
    \n#include <functional>\n#line 8 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\
    \n#include <map>\n#include <numeric>\n#line 13 \"daily/algorithm/PancakePrefixRearrangement.hpp\"\
    \n\nnamespace eez::daily {\nnamespace pancake_prefix_detail {\n// 'target' is\
    \ a permutation of original occurrence IDs; length fits in int.\ninline std::vector<int>\
    \ direct(const std::vector<int>& target) {\n    const int n = static_cast<int>(target.size());\n\
    \    std::vector<int> cur(n), ops;\n    std::iota(cur.begin(),cur.end(),0);\n\
    \    for (int m = n; m > 1; --m) {\n        const int x = target[m - 1];\n   \
    \     if (cur[m - 1] == x) continue;\n        const auto pos = std::find(cur.begin(),cur.begin()\
    \ + m,x);\n        if (pos != cur.begin()) {\n            ops.push_back(static_cast<int>(pos\
    \ - cur.begin()) + 1);\n            std::reverse(cur.begin(),pos + 1);\n     \
    \   }\n        ops.push_back(m);\n        std::reverse(cur.begin(),cur.begin()\
    \ + m);\n    }\n    return ops;\n}\n\ninline std::vector<int> path(const std::vector<int>&\
    \ target) {\n    const int n = static_cast<int>(target.size());\n    if (n < 2)\
    \ return {};\n    // The monoid values are unused; path_size / kth_on_path carry\
    \ the geometry.\n    auto nothing = [](unsigned char, unsigned char) { return\
    \ static_cast<unsigned char>(0); };\n    LinkCutPathFold<unsigned char,decltype(nothing)>\
    \ tree(std::vector<unsigned char>(n),0,nothing);\n    for (int i = 1; i < n; ++i)\
    \ tree.link(i-1,i);\n    int head = 0, tail = n-1;\n    std::vector<int> ops;\n\
    \    for (int m=n; m>1; --m) {\n        const int x = target[m-1];\n        if\
    \ (x == tail) { tail = *tree.kth_on_path(tail,head,1); continue; }\n        if\
    \ (x == head) {\n            const int next = *tree.kth_on_path(head,tail,1);\n\
    \            ops.push_back(m); head = tail; tail = next;\n            continue;\n\
    \        }\n        // U x V  -->  x rev(U) V  -->  rev(V) U x.\n        const\
    \ int left = *tree.kth_on_path(x,head,1);\n        const int right = *tree.kth_on_path(x,tail,1);\n\
    \        ops.push_back(*tree.path_size(head,x));\n        ops.push_back(m);\n\
    \        tree.cut(x,right); tree.link(head,right);\n        head = tail; tail\
    \ = left; // x is no longer on the active path.\n    }\n    return ops;\n}\n}\
    \ // namespace pancake_prefix_detail\n\n// Each returned k reverses [0,k). Equal\
    \ values under comp are interchangeable.\n// This is a constructive bound, not\
    \ a minimum-distance algorithm.\ntemplate<class Seq, class Compare = std::less<>>\n\
    std::optional<std::vector<int>> pancake_prefix_rearrangement(\n        const Seq&\
    \ p, const Seq& q, Compare comp = {}) {\n    if (p.size() != q.size()) return\
    \ std::nullopt;\n    std::size_t m = p.size();\n    auto equal = [&](const auto&\
    \ x,const auto& y) { return !comp(x,y) && !comp(y,x); };\n    while (m && equal(p[m-1],q[m-1]))\
    \ --m;\n    if (!m) return std::vector<int>{};\n    if (m > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"pancake prefix length exceeds int\");\n   \
    \ // If one prefix flip suffices, the first and last mismatches must be mirrors.\n\
    \    std::size_t a=0;\n    while (equal(p[a],q[a])) ++a; // m-1 is known to differ.\n\
    \    if (a <= p.size()-m && a <= static_cast<std::size_t>(std::numeric_limits<int>::max())-m)\
    \ {\n        const auto k=a+m;\n        bool reversed=true;\n        for (std::size_t\
    \ i=0;i<k && reversed;++i) reversed=equal(p[k-1-i],q[i]);\n        if (reversed)\
    \ return std::vector<int>{static_cast<int>(k)};\n    }\n    std::map<typename\
    \ Seq::value_type,std::vector<int>,Compare> occurrence(comp);\n    for (int i=static_cast<int>(m);\
    \ i-- > 0;) occurrence[p[i]].push_back(i);\n    std::vector<int> target;\n   \
    \ target.reserve(m);\n    for (std::size_t i=0;i<m;++i) {\n        auto it = occurrence.find(q[i]);\n\
    \        if (it == occurrence.end() || it->second.empty()) return std::nullopt;\n\
    \        target.push_back(it->second.back()); it->second.pop_back();\n    }\n\
    \    if (m <= 4096) return pancake_prefix_detail::direct(target);\n    return\
    \ pancake_prefix_detail::path(target);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PancakePrefixRearrangement.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PancakePrefixRearrangement.hpp.html\n\
    #include \"../tree/LinkCutPathFold.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <functional>\n#include <limits>\n#include <map>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace pancake_prefix_detail {\n// 'target' is a permutation of original\
    \ occurrence IDs; length fits in int.\ninline std::vector<int> direct(const std::vector<int>&\
    \ target) {\n    const int n = static_cast<int>(target.size());\n    std::vector<int>\
    \ cur(n), ops;\n    std::iota(cur.begin(),cur.end(),0);\n    for (int m = n; m\
    \ > 1; --m) {\n        const int x = target[m - 1];\n        if (cur[m - 1] ==\
    \ x) continue;\n        const auto pos = std::find(cur.begin(),cur.begin() + m,x);\n\
    \        if (pos != cur.begin()) {\n            ops.push_back(static_cast<int>(pos\
    \ - cur.begin()) + 1);\n            std::reverse(cur.begin(),pos + 1);\n     \
    \   }\n        ops.push_back(m);\n        std::reverse(cur.begin(),cur.begin()\
    \ + m);\n    }\n    return ops;\n}\n\ninline std::vector<int> path(const std::vector<int>&\
    \ target) {\n    const int n = static_cast<int>(target.size());\n    if (n < 2)\
    \ return {};\n    // The monoid values are unused; path_size / kth_on_path carry\
    \ the geometry.\n    auto nothing = [](unsigned char, unsigned char) { return\
    \ static_cast<unsigned char>(0); };\n    LinkCutPathFold<unsigned char,decltype(nothing)>\
    \ tree(std::vector<unsigned char>(n),0,nothing);\n    for (int i = 1; i < n; ++i)\
    \ tree.link(i-1,i);\n    int head = 0, tail = n-1;\n    std::vector<int> ops;\n\
    \    for (int m=n; m>1; --m) {\n        const int x = target[m-1];\n        if\
    \ (x == tail) { tail = *tree.kth_on_path(tail,head,1); continue; }\n        if\
    \ (x == head) {\n            const int next = *tree.kth_on_path(head,tail,1);\n\
    \            ops.push_back(m); head = tail; tail = next;\n            continue;\n\
    \        }\n        // U x V  -->  x rev(U) V  -->  rev(V) U x.\n        const\
    \ int left = *tree.kth_on_path(x,head,1);\n        const int right = *tree.kth_on_path(x,tail,1);\n\
    \        ops.push_back(*tree.path_size(head,x));\n        ops.push_back(m);\n\
    \        tree.cut(x,right); tree.link(head,right);\n        head = tail; tail\
    \ = left; // x is no longer on the active path.\n    }\n    return ops;\n}\n}\
    \ // namespace pancake_prefix_detail\n\n// Each returned k reverses [0,k). Equal\
    \ values under comp are interchangeable.\n// This is a constructive bound, not\
    \ a minimum-distance algorithm.\ntemplate<class Seq, class Compare = std::less<>>\n\
    std::optional<std::vector<int>> pancake_prefix_rearrangement(\n        const Seq&\
    \ p, const Seq& q, Compare comp = {}) {\n    if (p.size() != q.size()) return\
    \ std::nullopt;\n    std::size_t m = p.size();\n    auto equal = [&](const auto&\
    \ x,const auto& y) { return !comp(x,y) && !comp(y,x); };\n    while (m && equal(p[m-1],q[m-1]))\
    \ --m;\n    if (!m) return std::vector<int>{};\n    if (m > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"pancake prefix length exceeds int\");\n   \
    \ // If one prefix flip suffices, the first and last mismatches must be mirrors.\n\
    \    std::size_t a=0;\n    while (equal(p[a],q[a])) ++a; // m-1 is known to differ.\n\
    \    if (a <= p.size()-m && a <= static_cast<std::size_t>(std::numeric_limits<int>::max())-m)\
    \ {\n        const auto k=a+m;\n        bool reversed=true;\n        for (std::size_t\
    \ i=0;i<k && reversed;++i) reversed=equal(p[k-1-i],q[i]);\n        if (reversed)\
    \ return std::vector<int>{static_cast<int>(k)};\n    }\n    std::map<typename\
    \ Seq::value_type,std::vector<int>,Compare> occurrence(comp);\n    for (int i=static_cast<int>(m);\
    \ i-- > 0;) occurrence[p[i]].push_back(i);\n    std::vector<int> target;\n   \
    \ target.reserve(m);\n    for (std::size_t i=0;i<m;++i) {\n        auto it = occurrence.find(q[i]);\n\
    \        if (it == occurrence.end() || it->second.empty()) return std::nullopt;\n\
    \        target.push_back(it->second.back()); it->second.pop_back();\n    }\n\
    \    if (m <= 4096) return pancake_prefix_detail::direct(target);\n    return\
    \ pancake_prefix_detail::path(target);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/tree/LinkCutPathFold.hpp
  isVerificationFile: false
  path: daily/algorithm/PancakePrefixRearrangement.hpp
  requiredBy:
  - benchmarks/pancake_prefix_rearrangement.cpp
  - tests/daily_pancake_prefix_rearrangement.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PancakePrefixRearrangement.hpp
layout: document
title: "\u63A5\u982D\u8F9E\u306E\u53CD\u8EE2\u3060\u3051\u3067 2 \u5217\u3092\u4E00\
  \u81F4\u3055\u305B\u308B\u624B\u9806"
---

列 $P,Q$ が与えられる。毎回、現在の $P$ の先頭 $k$ 要素を**逆順にする**。
最終的に $Q$ に一致させる接頭辞長の列を一つ求める。任意に添字を選ぶ操作でも、ビットを反転する操作でもない。

両列の各値の個数が等しければ可能。$N\ge2$ なら **高々 $2N-3$ 回**で構成するが、一般に最短ではない。
例えば $(0,1,2,3)\to(0,1,3,2)$ では本手順は $3,4,3,2$ の 4 回。$4,2,4$ の 3 回でも達成できる。

## API

`eez::daily::pancake_prefix_rearrangement(p,q[,comp])` は `optional<vector<int>>` を返す。
各長さ $k$ は $2\le k\le N$ で、順に $[0,k)$ を反転する。長さか多重集合が違えば `nullopt`、すでに等しければ空の操作列。
入力は同じ型の列（`vector<int>`、`string` など）で、`size()`・添字アクセス・コピー可能な `value_type` が必要。

省略時の比較器は `std::less<>`。厳密弱順序の比較器を渡せば、そのキーで同値な要素を区別せず照合する。
レコード全体を一致させるには、区別したいすべての項目を比較に含める。
末尾の一致部分を除いた長さが `INT_MAX` を超えれば `length_error`。

```cpp
#include "daily/algorithm/PancakePrefixRearrangement.hpp"
#include <algorithm>
#include <cassert>
#include <string>

int main() {
    std::string p = "abac", q = "aabc";
    auto ops = eez::daily::pancake_prefix_rearrangement(p, q);
    assert(ops);
    for (int k : *ops) std::reverse(p.begin(), p.begin() + k);
    assert(p == q);
}
```

## 構成

可能なら 0 回または 1 回の解を先に返す。1 回で変わる場合、最初と最後の不一致位置 $a,b$（0 始まり）は反転の中心に関して対称なので、候補は長さ $a+b+1$ だけ。候補が `int` で表せるときに実際に照合する。

それ以外では、一致した接尾辞を固定し、残りで同じ値の出現に左から同じ番号を振る。次に確定すべき右端の出現を $x$ とする。

1. $x$ が現在の末尾なら操作不要。
2. そうでなければ $x$ までの接頭辞を反転し、$x$ を先頭に置く。すでに先頭ならこの操作を省く。
3. 未確定部分の全体を反転して $x$ を末尾に置き、その位置を確定する。

未確定長が 2 の段階は高々 1 回、それより前は各段階高々 2 回なので、回数の上界を得る。

## 計算量と実装の選択

未確定部分の初期長を $M$ とする。0 回・1 回の照合は $O(N)$。一般の構成は $O(N+M\log M)$ 時間、$O(M)$ 領域（対数は 1 以上）。
この時間は手順の**生成**に対するもの。使用例のように毎回 `std::reverse` して再生する実装は合計 $O(N^2)$ になり得る。

- 短い列（$M\le4096$）は、元の出現番号を並べた配列上で直接探索・反転する。この部分自体は $O(M^2)$ だが固定のしきい値を超えて使わない。
- 長い列では [LinkCutPathFold](../tree/LinkCutPathFold.hpp.html) を使い、現在の列を両端つきの一本道として管理する。内部の $x$ の前後を $U,V$ と書くと、2 回の反転で $UxV$ は $\mathrm{rev}(V)Ux$ になる。$x$ の直後の辺を切り、$V$ の先頭を $U$ の先頭につなげば、$x$ を除く残りのパスを作れる。$x$ の位置・隣点はパス照会で得られ、各段階は償却 $O(\log M)$。無作為化は使わない。

参考実測（x86-64、GCC 14.2 `-O2 -mno-avx -mno-avx2`、ランダム順列 3 回の中央値、単位 ms）。同じ出現番号の順列から同じ手順を生成した値で、値の対応付けと手順の再生は含まない。

| $M$ | 直接法 | パス法 |
|---:|---:|---:|
| 4,096 | 8.1 | 12.0 |
| 8,192 | 30.0 | 26.0 |
| 65,536 | 2,411 | 258 |
| 200,000 | 未計測 | 743 |

しきい値はこの条件での目安。短い反転ばかりの入力などでは差が変わる。再現用は [ベンチマーク](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/pancake_prefix_rearrangement.cpp)。

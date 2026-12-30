---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/power_rope.cpp
    title: tests/power_rope.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp
    title: verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-range-set-range-composite.test.cpp
    title: verify/verify-yosupo-ds/yosupo-range-set-range-composite.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/PowerRope.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/PowerRope.hpp
  bundledCode: "#line 2 \"fast/data-structure/PowerRope.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/PowerRope.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Immutable compressed words. M::op(a,b) means a followed by b.\n// Every\
    \ copy owns its root; the DAG can share both equal and reversed words.\ntemplate<class\
    \ M>\nclass PowerRope {\n    using U = std::uint64_t;\n    using T = typename\
    \ M::T;\n    static constexpr U limit = std::numeric_limits<U>::max();\n    struct\
    \ Node;\n    struct Ref {\n        std::shared_ptr<const Node> ptr;\n        bool\
    \ rev = false;\n        U size() const { return ptr ? ptr->n : 0; }\n        int\
    \ height() const { return ptr ? ptr->h : 0; }\n        const T& value() const\
    \ {\n            return rev && ptr->h != 1 ? ptr->back : ptr->front;\n       \
    \ }\n        const T& backward() const {\n            return rev || ptr->h ==\
    \ 1 ? ptr->front : ptr->back;\n        }\n        Ref flip() const { return {ptr,!rev};\
    \ }\n        Ref left() const { return rev ? Ref{ptr->b,!ptr->rb} : Ref{ptr->a,ptr->ra};\
    \ }\n        Ref right() const { return rev ? Ref{ptr->a,!ptr->ra} : Ref{ptr->b,ptr->rb};\
    \ }\n    };\n    struct Node {\n        std::shared_ptr<const Node> a, b;\n  \
    \      U n;\n        int h;\n        bool ra = false, rb = false;\n        //\
    \ Leaf back stores one symbol; its front stores the entire run.\n        T front,\
    \ back;\n        Node(const T& x, U length) : n(length), h(1), front(power(x,n)),\
    \ back(x) {}\n        Node(const Ref& x, const Ref& y)\n            : a(x.ptr),\
    \ b(y.ptr), n(x.size()+y.size()), h(1+std::max(x.height(),y.height())),\n    \
    \          ra(x.rev), rb(y.rev),\n              front(M::op(x.value(),y.value())),\
    \ back(M::op(y.backward(),x.backward())) {}\n    };\n    Ref root_;\n    explicit\
    \ PowerRope(Ref root) : root_(std::move(root)) {}\n\n    static T power(T x, U\
    \ count) {\n        if (count == 1) return x;\n        T ans = M::id();\n    \
    \    while (count) {\n            if (count & 1) ans = M::op(ans,x);\n       \
    \     count >>= 1;\n            if (count) x = M::op(x,x);\n        }\n      \
    \  return ans;\n    }\n    static Ref leaf(const T& x, U n) {\n        if (!n)\
    \ return {};\n        return {std::make_shared<Node>(x,n)};\n    }\n    static\
    \ Ref branch(const Ref& x, const Ref& y) {\n        return {std::make_shared<Node>(x,y)};\n\
    \    }\n    static Ref build(const std::vector<T>& v, U l, U r) {\n        if\
    \ (r == l) return {};\n        if (r-l == 1) return leaf(v[l],1);\n        U mid\
    \ = l + (r-l)/2;\n        return branch(build(v,l,mid),build(v,mid,r));\n    }\n\
    \n    // Inputs nonempty; the recursive join changed the taller spine by <=1.\n\
    \    static Ref balance(const Ref& x, const Ref& y) {\n        if (x.height()\
    \ > y.height()+1) {\n            Ref a = x.left(), b = x.right();\n          \
    \  if (a.height() >= b.height()) return branch(a,branch(b,y));\n            return\
    \ branch(branch(a,b.left()),branch(b.right(),y));\n        }\n        if (y.height()\
    \ > x.height()+1) {\n            Ref a = y.left(), b = y.right();\n          \
    \  if (b.height() >= a.height()) return branch(branch(x,a),b);\n            return\
    \ branch(branch(x,a.left()),branch(a.right(),b));\n        }\n        return branch(x,y);\n\
    \    }\n    static Ref join(const Ref& x, const Ref& y) {\n        if (!x.ptr)\
    \ return y;\n        if (!y.ptr) return x;\n        if (x.height() > y.height()+1)\
    \ return balance(x.left(),join(x.right(),y));\n        if (y.height() > x.height()+1)\
    \ return balance(join(x,y.left()),y.right());\n        return branch(x,y);\n \
    \   }\n\n    static Ref cut(const Ref& x, U l, U r) {\n        if (l == r) return\
    \ {};\n        if (!l && r == x.size()) return x;\n        if (x.height() == 1)\
    \ return leaf(x.ptr->back, r-l);\n        Ref a = x.left(), b = x.right();\n \
    \       U k = a.size();\n        if (r <= k) return cut(a,l,r);\n        if (l\
    \ >= k) return cut(b,l-k,r-k);\n        return join(cut(a,l,k),cut(b,0,r-k));\n\
    \    }\n    // Single descent through the common prefix of the two boundary paths.\n\
    \    static Ref splice(const Ref& x, U l, U r, const Ref& word) {\n        if\
    \ (!l && r == x.size()) return word;\n        if (!l && !r) return join(word,x);\n\
    \        if (l == x.size()) return join(x,word);\n        if (x.height() == 1)\n\
    \            return join(join(leaf(x.ptr->back,l),word),leaf(x.ptr->back,x.size()-r));\n\
    \        Ref a = x.left(), b = x.right();\n        U k = a.size();\n        if\
    \ (r <= k) return join(splice(a,l,r,word),b);\n        if (l >= k) return join(a,splice(b,l-k,r-k,word));\n\
    \        return join(join(cut(a,0,l),word),cut(b,r-k,b.size()));\n    }\n\n  \
    \  // Borrow the nodes for reads: no reference counting on the search path.\n\
    \    static T product(const Node* x, bool rev, U l, U r) {\n        if (l == r)\
    \ return M::id();\n        if (!l && r == x->n) return rev && x->h != 1 ? x->back\
    \ : x->front;\n        if (x->h == 1) return power(x->back,r-l);\n        const\
    \ Node* a = (rev ? x->b : x->a).get();\n        const Node* b = (rev ? x->a :\
    \ x->b).get();\n        bool ra = rev ? !x->rb : x->ra, rb = rev ? !x->ra : x->rb;\n\
    \        U k = a->n;\n        if (r <= k) return product(a,ra,l,r);\n        if\
    \ (l >= k) return product(b,rb,l-k,r-k);\n        return M::op(product(a,ra,l,k),product(b,rb,0,r-k));\n\
    \    }\n    void check(U l, U r) const {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"PowerRope: interval\");\n    }\npublic:\n    PowerRope()\
    \ = default;\n    explicit PowerRope(const std::vector<T>& v) : root_(build(v,0,v.size()))\
    \ {}\n    static PowerRope run(const T& x, U count) { return PowerRope(leaf(x,count));\
    \ }\n    U size() const { return root_.size(); }\n    T fold(U l, U r) const {\n\
    \        check(l,r);\n        return product(root_.ptr.get(),root_.rev,l,r);\n\
    \    }\n    PowerRope reversed() const { return PowerRope(root_.flip()); }\n \
    \   PowerRope concat(const PowerRope& other) const {\n        if (other.size()\
    \ > limit - size()) throw std::length_error(\"PowerRope: concat\");\n        return\
    \ PowerRope(join(root_,other.root_));\n    }\n    PowerRope slice(U l, U r) const\
    \ {\n        check(l,r);\n        return PowerRope(cut(root_,l,r));\n    }\n \
    \   PowerRope repeat(U count) const {\n        if (!count || !size()) return {};\n\
    \        if (count > limit / size()) throw std::length_error(\"PowerRope: repeat\"\
    );\n        if (root_.height() == 1) return run(root_.ptr->back,count*size());\n\
    \        Ref a = root_, ans;\n        while (count) {\n            if (count &\
    \ 1) ans = join(ans,a);\n            count >>= 1;\n            if (count) a =\
    \ branch(a,a);\n        }\n        return PowerRope(std::move(ans));\n    }\n\
    \    // Replace the half-open interval, allowing the result to change length.\n\
    \    PowerRope replace(U l, U r, const PowerRope& other) const {\n        check(l,r);\n\
    \        if (other.size() > limit - (size()-(r-l)))\n            throw std::length_error(\"\
    PowerRope: replace\");\n        return PowerRope(splice(root_,l,r,other.root_));\n\
    \    }\n    PowerRope assign(U l, U r, const T& x) const {\n        check(l,r);\n\
    \        return replace(l,r,run(x,r-l));\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/PowerRope.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/PowerRope.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Immutable compressed words. M::op(a,b) means a followed by b.\n// Every\
    \ copy owns its root; the DAG can share both equal and reversed words.\ntemplate<class\
    \ M>\nclass PowerRope {\n    using U = std::uint64_t;\n    using T = typename\
    \ M::T;\n    static constexpr U limit = std::numeric_limits<U>::max();\n    struct\
    \ Node;\n    struct Ref {\n        std::shared_ptr<const Node> ptr;\n        bool\
    \ rev = false;\n        U size() const { return ptr ? ptr->n : 0; }\n        int\
    \ height() const { return ptr ? ptr->h : 0; }\n        const T& value() const\
    \ {\n            return rev && ptr->h != 1 ? ptr->back : ptr->front;\n       \
    \ }\n        const T& backward() const {\n            return rev || ptr->h ==\
    \ 1 ? ptr->front : ptr->back;\n        }\n        Ref flip() const { return {ptr,!rev};\
    \ }\n        Ref left() const { return rev ? Ref{ptr->b,!ptr->rb} : Ref{ptr->a,ptr->ra};\
    \ }\n        Ref right() const { return rev ? Ref{ptr->a,!ptr->ra} : Ref{ptr->b,ptr->rb};\
    \ }\n    };\n    struct Node {\n        std::shared_ptr<const Node> a, b;\n  \
    \      U n;\n        int h;\n        bool ra = false, rb = false;\n        //\
    \ Leaf back stores one symbol; its front stores the entire run.\n        T front,\
    \ back;\n        Node(const T& x, U length) : n(length), h(1), front(power(x,n)),\
    \ back(x) {}\n        Node(const Ref& x, const Ref& y)\n            : a(x.ptr),\
    \ b(y.ptr), n(x.size()+y.size()), h(1+std::max(x.height(),y.height())),\n    \
    \          ra(x.rev), rb(y.rev),\n              front(M::op(x.value(),y.value())),\
    \ back(M::op(y.backward(),x.backward())) {}\n    };\n    Ref root_;\n    explicit\
    \ PowerRope(Ref root) : root_(std::move(root)) {}\n\n    static T power(T x, U\
    \ count) {\n        if (count == 1) return x;\n        T ans = M::id();\n    \
    \    while (count) {\n            if (count & 1) ans = M::op(ans,x);\n       \
    \     count >>= 1;\n            if (count) x = M::op(x,x);\n        }\n      \
    \  return ans;\n    }\n    static Ref leaf(const T& x, U n) {\n        if (!n)\
    \ return {};\n        return {std::make_shared<Node>(x,n)};\n    }\n    static\
    \ Ref branch(const Ref& x, const Ref& y) {\n        return {std::make_shared<Node>(x,y)};\n\
    \    }\n    static Ref build(const std::vector<T>& v, U l, U r) {\n        if\
    \ (r == l) return {};\n        if (r-l == 1) return leaf(v[l],1);\n        U mid\
    \ = l + (r-l)/2;\n        return branch(build(v,l,mid),build(v,mid,r));\n    }\n\
    \n    // Inputs nonempty; the recursive join changed the taller spine by <=1.\n\
    \    static Ref balance(const Ref& x, const Ref& y) {\n        if (x.height()\
    \ > y.height()+1) {\n            Ref a = x.left(), b = x.right();\n          \
    \  if (a.height() >= b.height()) return branch(a,branch(b,y));\n            return\
    \ branch(branch(a,b.left()),branch(b.right(),y));\n        }\n        if (y.height()\
    \ > x.height()+1) {\n            Ref a = y.left(), b = y.right();\n          \
    \  if (b.height() >= a.height()) return branch(branch(x,a),b);\n            return\
    \ branch(branch(x,a.left()),branch(a.right(),b));\n        }\n        return branch(x,y);\n\
    \    }\n    static Ref join(const Ref& x, const Ref& y) {\n        if (!x.ptr)\
    \ return y;\n        if (!y.ptr) return x;\n        if (x.height() > y.height()+1)\
    \ return balance(x.left(),join(x.right(),y));\n        if (y.height() > x.height()+1)\
    \ return balance(join(x,y.left()),y.right());\n        return branch(x,y);\n \
    \   }\n\n    static Ref cut(const Ref& x, U l, U r) {\n        if (l == r) return\
    \ {};\n        if (!l && r == x.size()) return x;\n        if (x.height() == 1)\
    \ return leaf(x.ptr->back, r-l);\n        Ref a = x.left(), b = x.right();\n \
    \       U k = a.size();\n        if (r <= k) return cut(a,l,r);\n        if (l\
    \ >= k) return cut(b,l-k,r-k);\n        return join(cut(a,l,k),cut(b,0,r-k));\n\
    \    }\n    // Single descent through the common prefix of the two boundary paths.\n\
    \    static Ref splice(const Ref& x, U l, U r, const Ref& word) {\n        if\
    \ (!l && r == x.size()) return word;\n        if (!l && !r) return join(word,x);\n\
    \        if (l == x.size()) return join(x,word);\n        if (x.height() == 1)\n\
    \            return join(join(leaf(x.ptr->back,l),word),leaf(x.ptr->back,x.size()-r));\n\
    \        Ref a = x.left(), b = x.right();\n        U k = a.size();\n        if\
    \ (r <= k) return join(splice(a,l,r,word),b);\n        if (l >= k) return join(a,splice(b,l-k,r-k,word));\n\
    \        return join(join(cut(a,0,l),word),cut(b,r-k,b.size()));\n    }\n\n  \
    \  // Borrow the nodes for reads: no reference counting on the search path.\n\
    \    static T product(const Node* x, bool rev, U l, U r) {\n        if (l == r)\
    \ return M::id();\n        if (!l && r == x->n) return rev && x->h != 1 ? x->back\
    \ : x->front;\n        if (x->h == 1) return power(x->back,r-l);\n        const\
    \ Node* a = (rev ? x->b : x->a).get();\n        const Node* b = (rev ? x->a :\
    \ x->b).get();\n        bool ra = rev ? !x->rb : x->ra, rb = rev ? !x->ra : x->rb;\n\
    \        U k = a->n;\n        if (r <= k) return product(a,ra,l,r);\n        if\
    \ (l >= k) return product(b,rb,l-k,r-k);\n        return M::op(product(a,ra,l,k),product(b,rb,0,r-k));\n\
    \    }\n    void check(U l, U r) const {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"PowerRope: interval\");\n    }\npublic:\n    PowerRope()\
    \ = default;\n    explicit PowerRope(const std::vector<T>& v) : root_(build(v,0,v.size()))\
    \ {}\n    static PowerRope run(const T& x, U count) { return PowerRope(leaf(x,count));\
    \ }\n    U size() const { return root_.size(); }\n    T fold(U l, U r) const {\n\
    \        check(l,r);\n        return product(root_.ptr.get(),root_.rev,l,r);\n\
    \    }\n    PowerRope reversed() const { return PowerRope(root_.flip()); }\n \
    \   PowerRope concat(const PowerRope& other) const {\n        if (other.size()\
    \ > limit - size()) throw std::length_error(\"PowerRope: concat\");\n        return\
    \ PowerRope(join(root_,other.root_));\n    }\n    PowerRope slice(U l, U r) const\
    \ {\n        check(l,r);\n        return PowerRope(cut(root_,l,r));\n    }\n \
    \   PowerRope repeat(U count) const {\n        if (!count || !size()) return {};\n\
    \        if (count > limit / size()) throw std::length_error(\"PowerRope: repeat\"\
    );\n        if (root_.height() == 1) return run(root_.ptr->back,count*size());\n\
    \        Ref a = root_, ans;\n        while (count) {\n            if (count &\
    \ 1) ans = join(ans,a);\n            count >>= 1;\n            if (count) a =\
    \ branch(a,a);\n        }\n        return PowerRope(std::move(ans));\n    }\n\
    \    // Replace the half-open interval, allowing the result to change length.\n\
    \    PowerRope replace(U l, U r, const PowerRope& other) const {\n        check(l,r);\n\
    \        if (other.size() > limit - (size()-(r-l)))\n            throw std::length_error(\"\
    PowerRope: replace\");\n        return PowerRope(splice(root_,l,r,other.root_));\n\
    \    }\n    PowerRope assign(U l, U r, const T& x) const {\n        check(l,r);\n\
    \        return replace(l,r,run(x,r-l));\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/PowerRope.hpp
  requiredBy:
  - tests/power_rope.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-range-set-range-composite.test.cpp
  - verify/verify-yosupo-ds/yosupo-point-set-range-composite-large-array.test.cpp
documentation_of: fast/data-structure/PowerRope.hpp
layout: document
title: "\u6C38\u7D9A\u5217\u306E\u9023\u7D50\u30FB\u53CD\u5FA9\u5727\u7E2E\u30FB\u533A\
  \u9593\u53CD\u8EE2\u30FB\u533A\u9593\u7A4D"
---

run や assign は同じ要素の反復を葉 1 個で表し、任意の列の反復も共有したまま保持する。vector からの構築や concat では、隣り合う同じ要素を自動でまとめない（要素の等値比較は不要）。読み出し専用の列を値として返すので、切り貼り・反転・代入後も古い版をそのまま参照できる。

## API

`eez::fast::PowerRope<M>`。 `M::T` はコピー可能、`M::id()` は単位元、`M::op(a,b)` は $a$ の後ろに $b$ を並べた集約。結合則と単位元の法則が必要で、可換性・既定構築・等値比較は不要。型が有限精度なら中間値も正確に表すか、剰余演算を使う。

- 既定構築は空。 `PowerRope(const std::vector<T>& v)` は明示入力から構築、`static run(x,k)` は $k$ 個の $x$。
- `size()`、`fold(l,r)` は長さ・順序付き積、空区間の積は単位元。
- `concat(other)`、`slice(l,r)`、`reversed()`、`repeat(k)` は連結・切り出し・反転・ $k$ 回反復した別の列。
- `replace(l,r,other)` は別の列で置換し、結果の長さが変わってよい。 `assign(l,r,x)` は対象と同じ長さの定数列で置換する。
- 長さ・位置は 0 始まりの `std::uint64_t`、区間は半開。 `UINT64_MAX` 長まで表現できる。区間違反は `std::out_of_range`、連結・反復・置換の長さ超過は演算前に検査し `std::length_error`。割当て失敗は `std::bad_alloc` などを伝播し、既存の列は変更されない。

```cpp
#include "fast/data-structure/PowerRope.hpp"
#include <cassert>

struct Sum {
    using T = unsigned long long;
    static T id() { return 0; }
    static T op(T a,T b) { return a+b; }
};
int main() {
    using Rope = eez::fast::PowerRope<Sum>;
    const auto text = Rope({1,2,3}).repeat(1000000000);
    auto changed = text.assign(0, 2, 7).slice(0,9).reversed();
    assert(text.fold(0,3) == 6 && changed.fold(6,9) == 17);
}
```

## 原理・計算量

AVL 木の内部ノードには順向きと逆向きの積、run の葉には要素と二乗法で得た全体の積を保存する。参照側の反転ビットだけで向きを反転し、閲覧時に子の順序とビットを読み替える。結合は高さ差の分だけ長い側の背骨を進んで回転し、変更ノードだけを新しく作る。区間では左右の境界だけをたどり、完全に含む部分は保存済みの積または参照を使う。葉の途中で切る場合だけ必要な長さの冪を計算する。反復は同じ参照を左右に持つノードで倍化する。

高さ $h=O(\log N)$（$N$ は展開長）。構築は入力個数に線形、連結は高さ差に比例（最悪 $O(h)$）、反転・ルートコピーは $O(1)$。区間積は $O(h+\log N)$、切り出し・置換・代入は保守的に $O(h^2+\log N)$、反復は保守的に $O((h+\log k)\log k)$。演算回数の評価であり、 `M::T` の保存・コピーや演算の費用は別。メモリは全ての生存版から到達できる**異なる**ノード数に比例し、各ノードは集約値 2 個を持つ。ノード数の保守的な上限は初期入力のサイズと各構築・変更操作の作業時間の上界の合計。最後の参照を破棄すると、共有参照のカウント更新を含め新たに到達不能になったノード数に比例して解放するため、破棄は定数時間とは限らない。固定長の区間への一般作用や版間コピーを使うなら PersistentRangeFold、可変長・反転・反復を重視するならこちら。

## 検証・計測

Library Checker の Range Set Range Composite と Point Set Range Composite (Large Array) をそれぞれローカルで 23 件・25 件検証した。両アダプタは最新版だけ保つ固定長の特殊化で、永続性、任意長置換や反復は、独立な 247,000 操作の履歴を直接展開して照合し、さらに `UINT64_MAX` の全長・末尾・拒否条件を照合した。オンライン提出はない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。初期値一様で広い区間代入と区間和 20 万操作は 67.5 ms、専用遅延セグメント木 117 ms。一方、圧縮しにくい 10 万要素の点更新と区間和 10 万操作は前処理 7.65 ms＋操作 111 ms、フラットな専用木は構築込み 10.5 ms。16 要素なら直接配列も速い。分岐する 9,000 履歴（長さ 1,500）は約 11.9 ms 対、全ベクトルコピー 84.0 ms、索引単体のピークは約 11.4 MiB。

別の系列として、約 $10^{18}$ 要素の周期列の 10,000 版は変更約 97 ms＋過去版の読み出し約 18 ms、ピーク約 98 MiB。同じ系列の旧実装は 117 ms＋28 ms、約 113 MiB。1 回だけの上書きを仮定できるこの照合専用の式は読み出し約 3.8 ms で、一般の永続編集用データ構造とは用途が異なる。

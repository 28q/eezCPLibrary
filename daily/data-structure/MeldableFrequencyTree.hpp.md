---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_meldable_frequency_tree.cpp
    title: tests/daily_meldable_frequency_tree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableFrequencyTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MeldableFrequencyTree.hpp
  bundledCode: "#line 2 \"daily/data-structure/MeldableFrequencyTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableFrequencyTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\n// Sparse segment tree. All bags involved in a meld\
    \ must have the same domain.\nclass MeldableFrequencyTree {\npublic:\n    using\
    \ Count = std::uint64_t;\n    using Key = std::uint64_t;\n    struct Mode { Key\
    \ key; Count count; };\n\nprivate:\n    struct Node {\n        std::unique_ptr<Node>\
    \ left, right;\n        Count mass = 0, peak = 0;\n    };\n    using Ptr = std::unique_ptr<Node>;\n\
    \    Key max_key_;\n    Ptr root_;\n    static constexpr Count cap = std::numeric_limits<Count>::max();\n\
    \n    static Count mass(const Ptr& p) { return p ? p->mass : 0; }\n    static\
    \ Count peak(const Ptr& p) { return p ? p->peak : 0; }\n    static void pull(Ptr&\
    \ p) {\n        p->mass = mass(p->left) + mass(p->right);\n        p->peak = std::max(peak(p->left),peak(p->right));\n\
    \        if (!p->mass) p.reset();\n    }\n    static void assign(Ptr& p, Key l,\
    \ Key r, Key k, Count v) {\n        if (!p) {\n            if (!v) return;\n \
    \           auto next = std::make_unique<Node>();\n            if (l == r) next->mass\
    \ = next->peak = v;\n            else {\n                const auto m = std::midpoint(l,r);\n\
    \                if (k <= m) assign(next->left,l,m,k,v);\n                else\
    \ assign(next->right,m+1,r,k,v);\n                pull(next);\n            }\n\
    \            p = std::move(next);\n        } else if (l == r) {\n            if\
    \ (v) p->mass = p->peak = v;\n            else p.reset();\n        } else {\n\
    \            const auto m = std::midpoint(l,r);\n            if (k <= m) assign(p->left,l,m,k,v);\n\
    \            else assign(p->right,m+1,r,k,v);\n            pull(p);\n        }\n\
    \    }\n    static void meld(Ptr& a, Ptr& b) {\n        if (!a) { a = std::move(b);\
    \ return; }\n        if (!b) return;\n        if (!a->left && !a->right) {\n \
    \           a->mass += b->mass;\n            a->peak = a->mass;\n        } else\
    \ {\n            meld(a->left,b->left);\n            meld(a->right,b->right);\n\
    \            pull(a);\n        }\n        b.reset();\n    }\n    static Ptr split(Ptr&\
    \ p, Count first) {\n        if (!first) return std::move(p);\n        if (first\
    \ == mass(p)) return {};\n        auto upper = std::make_unique<Node>();\n   \
    \     if (!p->left && !p->right) {\n            upper->mass = upper->peak = p->mass-first;\n\
    \            p->mass = p->peak = first;\n        } else {\n            const auto\
    \ left = mass(p->left);\n            if (first < left) {\n                upper->left\
    \ = split(p->left,first);\n                upper->right = std::move(p->right);\n\
    \            } else upper->right = split(p->right,first-left);\n            pull(p);\n\
    \            pull(upper);\n        }\n        return upper;\n    }\n\npublic:\n\
    \    explicit MeldableFrequencyTree(Key max_key = std::numeric_limits<Key>::max())\n\
    \        : max_key_(max_key) {}\n    Key max_key() const { return max_key_; }\n\
    \    Count size() const { return mass(root_); }\n\n    Count count(Key x) const\
    \ { return x > max_key_ ? 0 : count_leq(x)-count_lt(x); }\n    Count count_leq(Key\
    \ x) const {\n        Key l = 0, r = max_key_;\n        Count ans = 0;\n     \
    \   const auto* p = root_.get();\n        while (p) {\n            if (x >= r)\
    \ return ans+p->mass;\n            const auto m = std::midpoint(l,r);\n      \
    \      if (x <= m) { p = p->left.get(); r = m; }\n            else { ans += mass(p->left);\
    \ p = p->right.get(); l = m+1; }\n        }\n        return ans;\n    }\n    Count\
    \ count_lt(Key x) const { return x ? count_leq(x-1) : 0; }\n    Count count_range(Key\
    \ l, Key r) const { return l <= r ? count_leq(r)-count_lt(l) : 0; }\n\n    std::optional<Key>\
    \ kth(Count k) const {\n        if (k >= size()) return std::nullopt;\n      \
    \  Key l = 0, r = max_key_;\n        const auto* p = root_.get();\n        while\
    \ (l < r) {\n            const auto m = std::midpoint(l,r), left = mass(p->left);\n\
    \            if (k < left) { p = p->left.get(); r = m; }\n            else { k\
    \ -= left; p = p->right.get(); l = m+1; }\n        }\n        return l;\n    }\n\
    \    std::optional<Mode> mode() const {\n        if (!root_) return std::nullopt;\n\
    \        Key l = 0, r = max_key_;\n        const auto* p = root_.get();\n    \
    \    while (l < r) {\n            const auto m = std::midpoint(l,r);\n       \
    \     if (peak(p->left) >= peak(p->right)) { p = p->left.get(); r = m; }\n   \
    \         else { p = p->right.get(); l = m+1; }\n        }\n        return Mode{l,p->mass};\n\
    \    }\n    bool set(Key x, Count v) {\n        if (x > max_key_) throw std::out_of_range(\"\
    frequency tree key\");\n        if (v > cap-(size()-count(x))) return false;\n\
    \        assign(root_,0,max_key_,x,v);\n        return true;\n    }\n\n    bool\
    \ merge(MeldableFrequencyTree& other) {\n        if (this == &other || max_key_\
    \ != other.max_key_) return false;\n        if (other.size() > cap-size()) return\
    \ false;\n        meld(root_,other.root_);\n        return true;\n    }\n    MeldableFrequencyTree\
    \ split_off(Count first) {\n        if (first > size()) throw std::out_of_range(\"\
    frequency tree rank\");\n        MeldableFrequencyTree result(max_key_);\n   \
    \     result.root_ = split(root_,first);\n        return result;\n    }\n    MeldableFrequencyTree\
    \ split_at(Key x) { return split_off(count_lt(x)); }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/MeldableFrequencyTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/MeldableFrequencyTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <numeric>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\n// Sparse segment tree. All bags involved in a meld\
    \ must have the same domain.\nclass MeldableFrequencyTree {\npublic:\n    using\
    \ Count = std::uint64_t;\n    using Key = std::uint64_t;\n    struct Mode { Key\
    \ key; Count count; };\n\nprivate:\n    struct Node {\n        std::unique_ptr<Node>\
    \ left, right;\n        Count mass = 0, peak = 0;\n    };\n    using Ptr = std::unique_ptr<Node>;\n\
    \    Key max_key_;\n    Ptr root_;\n    static constexpr Count cap = std::numeric_limits<Count>::max();\n\
    \n    static Count mass(const Ptr& p) { return p ? p->mass : 0; }\n    static\
    \ Count peak(const Ptr& p) { return p ? p->peak : 0; }\n    static void pull(Ptr&\
    \ p) {\n        p->mass = mass(p->left) + mass(p->right);\n        p->peak = std::max(peak(p->left),peak(p->right));\n\
    \        if (!p->mass) p.reset();\n    }\n    static void assign(Ptr& p, Key l,\
    \ Key r, Key k, Count v) {\n        if (!p) {\n            if (!v) return;\n \
    \           auto next = std::make_unique<Node>();\n            if (l == r) next->mass\
    \ = next->peak = v;\n            else {\n                const auto m = std::midpoint(l,r);\n\
    \                if (k <= m) assign(next->left,l,m,k,v);\n                else\
    \ assign(next->right,m+1,r,k,v);\n                pull(next);\n            }\n\
    \            p = std::move(next);\n        } else if (l == r) {\n            if\
    \ (v) p->mass = p->peak = v;\n            else p.reset();\n        } else {\n\
    \            const auto m = std::midpoint(l,r);\n            if (k <= m) assign(p->left,l,m,k,v);\n\
    \            else assign(p->right,m+1,r,k,v);\n            pull(p);\n        }\n\
    \    }\n    static void meld(Ptr& a, Ptr& b) {\n        if (!a) { a = std::move(b);\
    \ return; }\n        if (!b) return;\n        if (!a->left && !a->right) {\n \
    \           a->mass += b->mass;\n            a->peak = a->mass;\n        } else\
    \ {\n            meld(a->left,b->left);\n            meld(a->right,b->right);\n\
    \            pull(a);\n        }\n        b.reset();\n    }\n    static Ptr split(Ptr&\
    \ p, Count first) {\n        if (!first) return std::move(p);\n        if (first\
    \ == mass(p)) return {};\n        auto upper = std::make_unique<Node>();\n   \
    \     if (!p->left && !p->right) {\n            upper->mass = upper->peak = p->mass-first;\n\
    \            p->mass = p->peak = first;\n        } else {\n            const auto\
    \ left = mass(p->left);\n            if (first < left) {\n                upper->left\
    \ = split(p->left,first);\n                upper->right = std::move(p->right);\n\
    \            } else upper->right = split(p->right,first-left);\n            pull(p);\n\
    \            pull(upper);\n        }\n        return upper;\n    }\n\npublic:\n\
    \    explicit MeldableFrequencyTree(Key max_key = std::numeric_limits<Key>::max())\n\
    \        : max_key_(max_key) {}\n    Key max_key() const { return max_key_; }\n\
    \    Count size() const { return mass(root_); }\n\n    Count count(Key x) const\
    \ { return x > max_key_ ? 0 : count_leq(x)-count_lt(x); }\n    Count count_leq(Key\
    \ x) const {\n        Key l = 0, r = max_key_;\n        Count ans = 0;\n     \
    \   const auto* p = root_.get();\n        while (p) {\n            if (x >= r)\
    \ return ans+p->mass;\n            const auto m = std::midpoint(l,r);\n      \
    \      if (x <= m) { p = p->left.get(); r = m; }\n            else { ans += mass(p->left);\
    \ p = p->right.get(); l = m+1; }\n        }\n        return ans;\n    }\n    Count\
    \ count_lt(Key x) const { return x ? count_leq(x-1) : 0; }\n    Count count_range(Key\
    \ l, Key r) const { return l <= r ? count_leq(r)-count_lt(l) : 0; }\n\n    std::optional<Key>\
    \ kth(Count k) const {\n        if (k >= size()) return std::nullopt;\n      \
    \  Key l = 0, r = max_key_;\n        const auto* p = root_.get();\n        while\
    \ (l < r) {\n            const auto m = std::midpoint(l,r), left = mass(p->left);\n\
    \            if (k < left) { p = p->left.get(); r = m; }\n            else { k\
    \ -= left; p = p->right.get(); l = m+1; }\n        }\n        return l;\n    }\n\
    \    std::optional<Mode> mode() const {\n        if (!root_) return std::nullopt;\n\
    \        Key l = 0, r = max_key_;\n        const auto* p = root_.get();\n    \
    \    while (l < r) {\n            const auto m = std::midpoint(l,r);\n       \
    \     if (peak(p->left) >= peak(p->right)) { p = p->left.get(); r = m; }\n   \
    \         else { p = p->right.get(); l = m+1; }\n        }\n        return Mode{l,p->mass};\n\
    \    }\n    bool set(Key x, Count v) {\n        if (x > max_key_) throw std::out_of_range(\"\
    frequency tree key\");\n        if (v > cap-(size()-count(x))) return false;\n\
    \        assign(root_,0,max_key_,x,v);\n        return true;\n    }\n\n    bool\
    \ merge(MeldableFrequencyTree& other) {\n        if (this == &other || max_key_\
    \ != other.max_key_) return false;\n        if (other.size() > cap-size()) return\
    \ false;\n        meld(root_,other.root_);\n        return true;\n    }\n    MeldableFrequencyTree\
    \ split_off(Count first) {\n        if (first > size()) throw std::out_of_range(\"\
    frequency tree rank\");\n        MeldableFrequencyTree result(max_key_);\n   \
    \     result.root_ = split(root_,first);\n        return result;\n    }\n    MeldableFrequencyTree\
    \ split_at(Key x) { return split_off(count_lt(x)); }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/MeldableFrequencyTree.hpp
  requiredBy:
  - tests/daily_meldable_frequency_tree.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/MeldableFrequencyTree.hpp
layout: document
title: "\u30DE\u30FC\u30B8\u3068\u5206\u5272\u304C\u3067\u304D\u308B\u758E\u306A\u591A\
  \u91CD\u96C6\u5408"
---

共通の座標範囲 $[0,M]$ 上に、複数の多重集合が与えられる。
要素の個数を変更し、二つの集合の合併や、値・順位による分割を行う。

各操作後に、指定区間内の個数、昇順の第 $k$ 要素、最頻値を求められる。

## API

- `MeldableFrequencyTree(max_key)`：空集合を作る。既定の座標範囲は `uint64_t` 全域。
- `set(x,count)`：値 $x$ の個数を置換する。個数 $0$ は削除。合計が型に収まらなければ変更せず `false`。
- `size()`：重複を含む総個数。 `max_key()`：座標範囲の上端。
- `count(x)`、`count_lt(x)`、`count_leq(x)`：値 $x$ と同じ、未満、以下の個数。
- `count_range(l,r)`：閉区間 $[l,r]$ の個数。 $l>r$ なら $0$。
- `kth(k)`：昇順の $0$ 始まり第 $k$ 要素。存在しなければ `nullopt`。
- `mode()`：最頻値と頻度。複数あれば値が最小のもの。空集合なら `nullopt`。
- `merge(other)`：もう一方の多重集合を取り込み、 `other` を空にする。自己マージ・座標範囲不一致・総個数のオーバーフロー時は両方を変更せず `false`。
- `split_off(k)`：小さい方から $k$ 個を残し、残りを新しい多重集合として返す。同じ値を境目で分割できる。
- `split_at(x)`： $x$ 未満を残し、 $x$ 以上を新しい多重集合として返す。

木は独立した所有権を持ち、コピーは不可、ムーブは可能。
範囲外のキーへの代入、総個数を超える順位での分割は `std::out_of_range`。一方、`count(x)` は範囲外の上側で $0$ を返し、`count_lt` と `count_leq` はその場合も範囲内の全個数を数えます。`split_at(x)` で上端より大きい閾値を指定すると、元の集合を保ったまま空集合を返します。
`merge` はコピーを行わないので、例えば木 DP の子部分木で集めた値の多重集合を親へ取り込める。

## 計算量

$H=1+\lceil\log_2(M+1)\rceil$ とする。点更新、個数・順位・最頻値の照会、分割は $O(H)$。
空集合の構築と総個数の取得は $O(1)$。異なる値が $D$ 個ある集合の領域は $O(DH)$（空なら定数）。

マージは二つの疎セグメント木に共通して存在する節点数を $C$ として $O(C)$。 その件数が $0$ の場合は定数時間。
一方にしかない部分木はそのまま移すため、マージ中の節点の新規確保はない。
分割や点更新で確保した節点が、それ以降のマージで吸収されるので、追加なしで連続マージする総時間は、初期の総節点数とマージ回数の和で抑えられる。
キーが事前に分かるなら座標圧縮した範囲を渡すと、節点数と木の深さを減らせる。

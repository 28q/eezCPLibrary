---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_closest_value_pair.cpp
    title: tests/daily_dynamic_closest_value_pair.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicClosestValuePair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicClosestValuePair.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicClosestValuePair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicClosestValuePair.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nclass DynamicClosestValuePair {\n    using U = std::uint64_t;\npublic:\n\
    \    struct Pair {\n        U cost, first, second;\n    };\n    struct Result\
    \ {\n        U count = 0;\n        std::optional<Pair> xor_pair, difference_pair;\n\
    \    };\n\n    DynamicClosestValuePair() = default;\n    DynamicClosestValuePair(DynamicClosestValuePair&&)\
    \ = default;\n    DynamicClosestValuePair& operator=(DynamicClosestValuePair&&)\
    \ = default;\n\n    U size() const { return root_ ? root_->sum.result.count :\
    \ 0; }\n    U count(U key) const {\n        const auto* p = root_.get();\n   \
    \     while (p && p->key != key) p = (key < p->key ? p->left : p->right).get();\n\
    \        return p ? p->frequency : 0;\n    }\n\n    void insert(U key, U frequency\
    \ = 1) {\n        if (!frequency) return;\n        if (frequency > std::numeric_limits<U>::max()\
    \ - size())\n            throw std::overflow_error(\"DynamicClosestValuePair count\"\
    );\n        insert_impl(root_, key, frequency);\n    }\n\n    bool erase(U key,\
    \ U frequency = 1) {\n        if (!frequency) return true;\n        return erase_impl(root_,\
    \ key, frequency);\n    }\n\n    Result all() const { return root_ ? root_->sum.result\
    \ : Result{}; }\n    Result query(U low, U high) const {\n        if (low > high)\
    \ return {};\n        return fold(root_.get(), low, high).result;\n    }\n\nprivate:\n\
    \    struct Summary {\n        Result result;\n        U low = 0, high = 0;\n\
    \    };\n\n    static Summary one(U key, U frequency) {\n        Summary out;\n\
    \        out.low = out.high = key;\n        out.result.count = frequency;\n  \
    \      if (frequency >= 2) out.result.xor_pair = out.result.difference_pair =\
    \ Pair{0, key, key};\n        return out;\n    }\n\n    static void relax(std::optional<Pair>&\
    \ out, const Pair& p) {\n        if (!out || p.cost < out->cost || (p.cost ==\
    \ out->cost &&\n            (p.first < out->first || (p.first == out->first &&\
    \ p.second < out->second)))) out = p;\n    }\n\n    static Summary join(Summary\
    \ left, const Summary& right) {\n        if (!left.result.count) return right;\n\
    \        if (!right.result.count) return left;\n        // The optimal pair uses\
    \ two adjacent values in sorted multiset order.\n        relax(left.result.xor_pair,\
    \ {left.high ^ right.low, left.high, right.low});\n        relax(left.result.difference_pair,\
    \ {right.low - left.high, left.high, right.low});\n        if (right.result.xor_pair)\
    \ relax(left.result.xor_pair, *right.result.xor_pair);\n        if (right.result.difference_pair)\
    \ relax(left.result.difference_pair, *right.result.difference_pair);\n       \
    \ left.high = right.high;\n        left.result.count += right.result.count;\n\
    \        return left;\n    }\n\n    struct Node {\n        Node(U k, U f) : key(k),\
    \ frequency(f), sum(one(k, f)) {}\n        U key, frequency;\n        int height\
    \ = 1;\n        Summary sum;\n        std::unique_ptr<Node> left, right;\n   \
    \ };\n    using Ptr = std::unique_ptr<Node>;\n    Ptr root_;\n\n    static int\
    \ height(const Ptr& p) { return p ? p->height : 0; }\n    static void pull(Node&\
    \ p) {\n        p.height = 1 + std::max(height(p.left), height(p.right));\n  \
    \      auto current = one(p.key, p.frequency);\n        if (p.left) current =\
    \ join(p.left->sum, current);\n        if (p.right) current = join(current, p.right->sum);\n\
    \        p.sum = current;\n    }\n    static void rotate_left(Ptr& p) {\n    \
    \    auto q = std::move(p->right);\n        p->right = std::move(q->left);\n \
    \       pull(*p);\n        q->left = std::move(p);\n        pull(*q);\n      \
    \  p = std::move(q);\n    }\n    static void rotate_right(Ptr& p) {\n        auto\
    \ q = std::move(p->left);\n        p->left = std::move(q->right);\n        pull(*p);\n\
    \        q->right = std::move(p);\n        pull(*q);\n        p = std::move(q);\n\
    \    }\n    static void balance(Ptr& p) {\n        pull(*p);\n        const int\
    \ delta = height(p->left) - height(p->right);\n        if (delta > 1) {\n    \
    \        if (height(p->left->right) > height(p->left->left)) rotate_left(p->left);\n\
    \            rotate_right(p);\n        } else if (delta < -1) {\n            if\
    \ (height(p->right->left) > height(p->right->right)) rotate_right(p->right);\n\
    \            rotate_left(p);\n        }\n    }\n\n    static void insert_impl(Ptr&\
    \ p, U key, U frequency) {\n        if (!p) {\n            p = std::make_unique<Node>(key,\
    \ frequency);\n            return;\n        }\n        if (key == p->key) p->frequency\
    \ += frequency;\n        else insert_impl(key < p->key ? p->left : p->right, key,\
    \ frequency);\n        balance(p);\n    }\n\n    static std::pair<U,U> take_min(Ptr&\
    \ p) {\n        if (!p->left) {\n            const auto answer = std::pair{p->key,\
    \ p->frequency};\n            auto rest = std::move(p->right);\n            p\
    \ = std::move(rest);\n            return answer;\n        }\n        const auto\
    \ answer = take_min(p->left);\n        balance(p);\n        return answer;\n \
    \   }\n    static bool erase_impl(Ptr& p, U key, U frequency) {\n        if (!p)\
    \ return false;\n        if (key != p->key) {\n            if (!erase_impl(key\
    \ < p->key ? p->left : p->right, key, frequency)) return false;\n        } else\
    \ {\n            if (frequency > p->frequency) return false;\n            if (frequency\
    \ < p->frequency) p->frequency -= frequency;\n            else if (p->left &&\
    \ p->right) {\n                const auto next = take_min(p->right);\n       \
    \         p->key = next.first;\n                p->frequency = next.second;\n\
    \            } else {\n                auto only = std::move(p->left ? p->left\
    \ : p->right);\n                p = std::move(only);\n                return true;\n\
    \            }\n        }\n        balance(p);\n        return true;\n    }\n\n\
    \    static Summary fold(const Node* p, U low, U high) {\n        if (!p || high\
    \ < p->sum.low || p->sum.high < low) return {};\n        if (low <= p->sum.low\
    \ && p->sum.high <= high) return p->sum;\n        auto result = fold(p->left.get(),\
    \ low, high);\n        if (low <= p->key && p->key <= high) result = join(result,\
    \ one(p->key, p->frequency));\n        return join(result, fold(p->right.get(),\
    \ low, high));\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicClosestValuePair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicClosestValuePair.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nclass DynamicClosestValuePair {\n    using U = std::uint64_t;\npublic:\n\
    \    struct Pair {\n        U cost, first, second;\n    };\n    struct Result\
    \ {\n        U count = 0;\n        std::optional<Pair> xor_pair, difference_pair;\n\
    \    };\n\n    DynamicClosestValuePair() = default;\n    DynamicClosestValuePair(DynamicClosestValuePair&&)\
    \ = default;\n    DynamicClosestValuePair& operator=(DynamicClosestValuePair&&)\
    \ = default;\n\n    U size() const { return root_ ? root_->sum.result.count :\
    \ 0; }\n    U count(U key) const {\n        const auto* p = root_.get();\n   \
    \     while (p && p->key != key) p = (key < p->key ? p->left : p->right).get();\n\
    \        return p ? p->frequency : 0;\n    }\n\n    void insert(U key, U frequency\
    \ = 1) {\n        if (!frequency) return;\n        if (frequency > std::numeric_limits<U>::max()\
    \ - size())\n            throw std::overflow_error(\"DynamicClosestValuePair count\"\
    );\n        insert_impl(root_, key, frequency);\n    }\n\n    bool erase(U key,\
    \ U frequency = 1) {\n        if (!frequency) return true;\n        return erase_impl(root_,\
    \ key, frequency);\n    }\n\n    Result all() const { return root_ ? root_->sum.result\
    \ : Result{}; }\n    Result query(U low, U high) const {\n        if (low > high)\
    \ return {};\n        return fold(root_.get(), low, high).result;\n    }\n\nprivate:\n\
    \    struct Summary {\n        Result result;\n        U low = 0, high = 0;\n\
    \    };\n\n    static Summary one(U key, U frequency) {\n        Summary out;\n\
    \        out.low = out.high = key;\n        out.result.count = frequency;\n  \
    \      if (frequency >= 2) out.result.xor_pair = out.result.difference_pair =\
    \ Pair{0, key, key};\n        return out;\n    }\n\n    static void relax(std::optional<Pair>&\
    \ out, const Pair& p) {\n        if (!out || p.cost < out->cost || (p.cost ==\
    \ out->cost &&\n            (p.first < out->first || (p.first == out->first &&\
    \ p.second < out->second)))) out = p;\n    }\n\n    static Summary join(Summary\
    \ left, const Summary& right) {\n        if (!left.result.count) return right;\n\
    \        if (!right.result.count) return left;\n        // The optimal pair uses\
    \ two adjacent values in sorted multiset order.\n        relax(left.result.xor_pair,\
    \ {left.high ^ right.low, left.high, right.low});\n        relax(left.result.difference_pair,\
    \ {right.low - left.high, left.high, right.low});\n        if (right.result.xor_pair)\
    \ relax(left.result.xor_pair, *right.result.xor_pair);\n        if (right.result.difference_pair)\
    \ relax(left.result.difference_pair, *right.result.difference_pair);\n       \
    \ left.high = right.high;\n        left.result.count += right.result.count;\n\
    \        return left;\n    }\n\n    struct Node {\n        Node(U k, U f) : key(k),\
    \ frequency(f), sum(one(k, f)) {}\n        U key, frequency;\n        int height\
    \ = 1;\n        Summary sum;\n        std::unique_ptr<Node> left, right;\n   \
    \ };\n    using Ptr = std::unique_ptr<Node>;\n    Ptr root_;\n\n    static int\
    \ height(const Ptr& p) { return p ? p->height : 0; }\n    static void pull(Node&\
    \ p) {\n        p.height = 1 + std::max(height(p.left), height(p.right));\n  \
    \      auto current = one(p.key, p.frequency);\n        if (p.left) current =\
    \ join(p.left->sum, current);\n        if (p.right) current = join(current, p.right->sum);\n\
    \        p.sum = current;\n    }\n    static void rotate_left(Ptr& p) {\n    \
    \    auto q = std::move(p->right);\n        p->right = std::move(q->left);\n \
    \       pull(*p);\n        q->left = std::move(p);\n        pull(*q);\n      \
    \  p = std::move(q);\n    }\n    static void rotate_right(Ptr& p) {\n        auto\
    \ q = std::move(p->left);\n        p->left = std::move(q->right);\n        pull(*p);\n\
    \        q->right = std::move(p);\n        pull(*q);\n        p = std::move(q);\n\
    \    }\n    static void balance(Ptr& p) {\n        pull(*p);\n        const int\
    \ delta = height(p->left) - height(p->right);\n        if (delta > 1) {\n    \
    \        if (height(p->left->right) > height(p->left->left)) rotate_left(p->left);\n\
    \            rotate_right(p);\n        } else if (delta < -1) {\n            if\
    \ (height(p->right->left) > height(p->right->right)) rotate_right(p->right);\n\
    \            rotate_left(p);\n        }\n    }\n\n    static void insert_impl(Ptr&\
    \ p, U key, U frequency) {\n        if (!p) {\n            p = std::make_unique<Node>(key,\
    \ frequency);\n            return;\n        }\n        if (key == p->key) p->frequency\
    \ += frequency;\n        else insert_impl(key < p->key ? p->left : p->right, key,\
    \ frequency);\n        balance(p);\n    }\n\n    static std::pair<U,U> take_min(Ptr&\
    \ p) {\n        if (!p->left) {\n            const auto answer = std::pair{p->key,\
    \ p->frequency};\n            auto rest = std::move(p->right);\n            p\
    \ = std::move(rest);\n            return answer;\n        }\n        const auto\
    \ answer = take_min(p->left);\n        balance(p);\n        return answer;\n \
    \   }\n    static bool erase_impl(Ptr& p, U key, U frequency) {\n        if (!p)\
    \ return false;\n        if (key != p->key) {\n            if (!erase_impl(key\
    \ < p->key ? p->left : p->right, key, frequency)) return false;\n        } else\
    \ {\n            if (frequency > p->frequency) return false;\n            if (frequency\
    \ < p->frequency) p->frequency -= frequency;\n            else if (p->left &&\
    \ p->right) {\n                const auto next = take_min(p->right);\n       \
    \         p->key = next.first;\n                p->frequency = next.second;\n\
    \            } else {\n                auto only = std::move(p->left ? p->left\
    \ : p->right);\n                p = std::move(only);\n                return true;\n\
    \            }\n        }\n        balance(p);\n        return true;\n    }\n\n\
    \    static Summary fold(const Node* p, U low, U high) {\n        if (!p || high\
    \ < p->sum.low || p->sum.high < low) return {};\n        if (low <= p->sum.low\
    \ && p->sum.high <= high) return p->sum;\n        auto result = fold(p->left.get(),\
    \ low, high);\n        if (low <= p->key && p->key <= high) result = join(result,\
    \ one(p->key, p->frequency));\n        return join(result, fold(p->right.get(),\
    \ low, high));\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicClosestValuePair.hpp
  requiredBy:
  - tests/daily_dynamic_closest_value_pair.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicClosestValuePair.hpp
layout: document
title: "\u591A\u91CD\u96C6\u5408\u306E\u6700\u5C0F XOR \u30DA\u30A2\u30FB\u6700\u5C0F\
  \u5DEE\u30DA\u30A2"
---

非負整数の多重集合と、要素の追加・削除が与えられる。
全体、または閉じた値域に含まれる要素から異なる二つの出現を選び、
XOR の最小値と差の絶対値の最小値を、それぞれ達成する値の組とともに求める。

同じ値の二つの出現を選んでもよい。同値の出現に識別子は付けない。
値の集合を指定する照会であり、元の列の添字区間は扱わない。

## API

- `DynamicClosestValuePair()`：空の多重集合。
- `insert(x,f=1)`：値 $x$ を $f$ 個追加する。総数が `uint64_t` に収まらないときは `overflow_error` を送出し、変更しない。
- `erase(x,f=1)`：値 $x$ を $f$ 個削除する。個数が足りなければ多重集合を変えず `false`。
- `count(x)`、 `size()`：値 $x$ の個数・全体の要素数。
- `all()`：全体の `Result`。 `query(lo,hi)`：閉値域 $[\mathrm{lo},\mathrm{hi}]$ の `Result`。上下逆なら空。
- `Result::count` は対象範囲の要素数。 `xor_pair` と `difference_pair` は最小コストの組。
- 組の `cost` は XOR または絶対差。 `first <= second` の順で値を返す。
  最小値が同じ組が複数ある場合は値の組を辞書順最小にする。二つの出現がなければ `nullopt`。

値・出現数・コストは全て `uint64_t`。構築前の値登録は不要。

## 計算量

現在の異なる値の個数を $D$ とする。
追加、削除、値の個数照会、値域照会は最悪 $O(\log D)$。$D\le1$ では定数時間。
全体照会と総数の取得は $O(1)$、領域 $O(D)$。

ソート順で隣り合う二値だけを候補にする。差の場合、中間に値があればより小さい差が存在する。
XOR の場合、両端が異なる最上位ビットに注目すると、中間の値は両端のどちらかと
そこまでの上位ビットを共有する。その側との XOR は両端の XOR より小さい。
同値が二つ以上なら、その値同士でコストは $0$。

AVL 木の各部分木では、両端値と最良の組を保持する。
連続する値領域を結合するときは、境界をまたぐ一組を追加候補にする。

## Verify

[AtCoder ABC308 G - Minimum Xor Pair Query](https://atcoder.jp/contests/abc308/tasks/abc308_g)
は全体の最小 XOR だけを照会する場合にあたる。

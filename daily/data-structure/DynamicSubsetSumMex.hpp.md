---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_subset_sum_mex.cpp
    title: tests/daily_dynamic_subset_sum_mex.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubsetSumMex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubsetSumMex.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicSubsetSumMex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubsetSumMex.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// Multiset of positive items:\
    \ first unachievable subset sum, dynamically.\nclass DynamicSubsetSumMex {\npublic:\n\
    \    using UInt=std::uint64_t;\n    struct Frontier {\n        std::optional<UInt>\
    \ mex;\n        std::optional<UInt> blocking_key;\n        bool operator==(const\
    \ Frontier&) const=default;\n    };\nprivate:\n    static constexpr UInt cap=std::numeric_limits<UInt>::max();\n\
    \    struct Summary {\n        UInt need=0,sum=0;\n        bool overflow=false;\n\
    \    };\n    static Summary combine(Summary a,Summary b) {\n        // A saturated\
    \ sum already meets every possible uint64 requirement.\n        const auto need=std::max(a.need,b.need-std::min(a.sum,b.need));\n\
    \        const bool over=a.overflow || b.overflow || b.sum>cap-a.sum;\n      \
    \  return {need,over?cap:a.sum+b.sum,over};\n    }\n    struct Node;\n    using\
    \ Ptr=std::unique_ptr<Node>;\n    struct Node {\n        UInt key,bit,count;\n\
    \        Summary info{};\n        std::size_t distinct=1;\n        Ptr left,right;\n\
    \        Node(UInt k,UInt n):key(k),bit(0),count(n) { pull(); }\n        Node(UInt\
    \ b,Ptr l,Ptr r):key(0),bit(b),count(0),left(std::move(l)),right(std::move(r))\
    \ { pull(); }\n        void pull() {\n            if (!bit) {\n              \
    \  const bool over=count>cap/key;\n                info={key,over?cap:count*key,over};\n\
    \            } else {\n                key=left->key;\n                distinct=left->distinct+right->distinct;\n\
    \                info=combine(left->info,right->info);\n            }\n      \
    \  }\n    };\n    Ptr root_;\n\n    static void write(Ptr& p,UInt key,UInt count)\
    \ {\n        if (!p) {\n            if (count) p=std::make_unique<Node>(key,count);\n\
    \            return;\n        }\n        const auto bit=std::bit_floor(p->key^key);\n\
    \        if (bit>p->bit) {\n            if (!count) return;\n            auto\
    \ leaf=std::make_unique<Node>(key,count);\n            if (key&bit) p=std::make_unique<Node>(bit,std::move(p),std::move(leaf));\n\
    \            else p=std::make_unique<Node>(bit,std::move(leaf),std::move(p));\n\
    \        } else if (!p->bit) {\n            if (!count) p.reset();\n         \
    \   else { p->count=count; p->pull(); }\n        } else {\n            write((key&p->bit)?p->right:p->left,key,count);\n\
    \            if (!p->left || !p->right) {\n                auto child=std::move(p->left?p->left:p->right);\n\
    \                p=std::move(child);\n            } else p->pull();\n        }\n\
    \    }\n    static void walk(const Ptr& p,Frontier& out) {\n        if (!p ||\
    \ !out.mex || out.blocking_key) return;\n        const auto m=*out.mex;\n    \
    \    if (m>=p->info.need) {\n            if (p->info.overflow || p->info.sum>cap-m)\
    \ out.mex.reset();\n            else out.mex=m+p->info.sum;\n        } else if\
    \ (!p->bit) out.blocking_key=p->key;\n        else { walk(p->left,out); walk(p->right,out);\
    \ }\n    }\n    static void check(UInt key) {\n        if (!key) throw std::invalid_argument(\"\
    subset sum mex requires positive items\");\n    }\npublic:\n    std::size_t distinct()\
    \ const { return root_?root_->distinct:0; }\n    UInt count(UInt key) const {\n\
    \        const auto* p=root_.get();\n        while(p) {\n            if (!p->bit)\
    \ return p->key==key?p->count:0;\n            if (std::bit_floor(p->key^key)>p->bit)\
    \ return 0;\n            p=(key&p->bit)?p->right.get():p->left.get();\n      \
    \  }\n        return 0;\n    }\n    void set_count(UInt key,UInt amount) { check(key);\
    \ write(root_,key,amount); }\n    void insert(UInt key,UInt amount=1) {\n    \
    \    check(key);\n        const auto old=count(key);\n        if (amount>cap-old)\
    \ throw std::overflow_error(\"subset sum multiplicity\");\n        write(root_,key,old+amount);\n\
    \    }\n    bool erase(UInt key,UInt amount=1) {\n        check(key);\n      \
    \  const auto old=count(key);\n        if (old<amount) return false;\n       \
    \ write(root_,key,old-amount);\n        return true;\n    }\n    // An input seed\
    \ s is the guaranteed initial sum set [0,s).\n    // Overflowing the uint64 domain\
    \ yields an empty mex, never a wrapped one.\n    Frontier frontier(UInt seed=1)\
    \ const {\n        if (!seed) throw std::invalid_argument(\"subset sum mex seed\"\
    );\n        Frontier out{seed,std::nullopt};\n        walk(root_,out);\n     \
    \   return out;\n    }\n    std::optional<UInt> mex(UInt seed=1) const { return\
    \ frontier(seed).mex; }\n    UInt minimum_seed() const { return root_?root_->info.need:1;\
    \ }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicSubsetSumMex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicSubsetSumMex.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <memory>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n\nnamespace eez::daily {\n\n// Multiset of positive items:\
    \ first unachievable subset sum, dynamically.\nclass DynamicSubsetSumMex {\npublic:\n\
    \    using UInt=std::uint64_t;\n    struct Frontier {\n        std::optional<UInt>\
    \ mex;\n        std::optional<UInt> blocking_key;\n        bool operator==(const\
    \ Frontier&) const=default;\n    };\nprivate:\n    static constexpr UInt cap=std::numeric_limits<UInt>::max();\n\
    \    struct Summary {\n        UInt need=0,sum=0;\n        bool overflow=false;\n\
    \    };\n    static Summary combine(Summary a,Summary b) {\n        // A saturated\
    \ sum already meets every possible uint64 requirement.\n        const auto need=std::max(a.need,b.need-std::min(a.sum,b.need));\n\
    \        const bool over=a.overflow || b.overflow || b.sum>cap-a.sum;\n      \
    \  return {need,over?cap:a.sum+b.sum,over};\n    }\n    struct Node;\n    using\
    \ Ptr=std::unique_ptr<Node>;\n    struct Node {\n        UInt key,bit,count;\n\
    \        Summary info{};\n        std::size_t distinct=1;\n        Ptr left,right;\n\
    \        Node(UInt k,UInt n):key(k),bit(0),count(n) { pull(); }\n        Node(UInt\
    \ b,Ptr l,Ptr r):key(0),bit(b),count(0),left(std::move(l)),right(std::move(r))\
    \ { pull(); }\n        void pull() {\n            if (!bit) {\n              \
    \  const bool over=count>cap/key;\n                info={key,over?cap:count*key,over};\n\
    \            } else {\n                key=left->key;\n                distinct=left->distinct+right->distinct;\n\
    \                info=combine(left->info,right->info);\n            }\n      \
    \  }\n    };\n    Ptr root_;\n\n    static void write(Ptr& p,UInt key,UInt count)\
    \ {\n        if (!p) {\n            if (count) p=std::make_unique<Node>(key,count);\n\
    \            return;\n        }\n        const auto bit=std::bit_floor(p->key^key);\n\
    \        if (bit>p->bit) {\n            if (!count) return;\n            auto\
    \ leaf=std::make_unique<Node>(key,count);\n            if (key&bit) p=std::make_unique<Node>(bit,std::move(p),std::move(leaf));\n\
    \            else p=std::make_unique<Node>(bit,std::move(leaf),std::move(p));\n\
    \        } else if (!p->bit) {\n            if (!count) p.reset();\n         \
    \   else { p->count=count; p->pull(); }\n        } else {\n            write((key&p->bit)?p->right:p->left,key,count);\n\
    \            if (!p->left || !p->right) {\n                auto child=std::move(p->left?p->left:p->right);\n\
    \                p=std::move(child);\n            } else p->pull();\n        }\n\
    \    }\n    static void walk(const Ptr& p,Frontier& out) {\n        if (!p ||\
    \ !out.mex || out.blocking_key) return;\n        const auto m=*out.mex;\n    \
    \    if (m>=p->info.need) {\n            if (p->info.overflow || p->info.sum>cap-m)\
    \ out.mex.reset();\n            else out.mex=m+p->info.sum;\n        } else if\
    \ (!p->bit) out.blocking_key=p->key;\n        else { walk(p->left,out); walk(p->right,out);\
    \ }\n    }\n    static void check(UInt key) {\n        if (!key) throw std::invalid_argument(\"\
    subset sum mex requires positive items\");\n    }\npublic:\n    std::size_t distinct()\
    \ const { return root_?root_->distinct:0; }\n    UInt count(UInt key) const {\n\
    \        const auto* p=root_.get();\n        while(p) {\n            if (!p->bit)\
    \ return p->key==key?p->count:0;\n            if (std::bit_floor(p->key^key)>p->bit)\
    \ return 0;\n            p=(key&p->bit)?p->right.get():p->left.get();\n      \
    \  }\n        return 0;\n    }\n    void set_count(UInt key,UInt amount) { check(key);\
    \ write(root_,key,amount); }\n    void insert(UInt key,UInt amount=1) {\n    \
    \    check(key);\n        const auto old=count(key);\n        if (amount>cap-old)\
    \ throw std::overflow_error(\"subset sum multiplicity\");\n        write(root_,key,old+amount);\n\
    \    }\n    bool erase(UInt key,UInt amount=1) {\n        check(key);\n      \
    \  const auto old=count(key);\n        if (old<amount) return false;\n       \
    \ write(root_,key,old-amount);\n        return true;\n    }\n    // An input seed\
    \ s is the guaranteed initial sum set [0,s).\n    // Overflowing the uint64 domain\
    \ yields an empty mex, never a wrapped one.\n    Frontier frontier(UInt seed=1)\
    \ const {\n        if (!seed) throw std::invalid_argument(\"subset sum mex seed\"\
    );\n        Frontier out{seed,std::nullopt};\n        walk(root_,out);\n     \
    \   return out;\n    }\n    std::optional<UInt> mex(UInt seed=1) const { return\
    \ frontier(seed).mex; }\n    UInt minimum_seed() const { return root_?root_->info.need:1;\
    \ }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicSubsetSumMex.hpp
  requiredBy:
  - tests/daily_dynamic_subset_sum_mex.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicSubsetSumMex.hpp
layout: document
title: "\u52D5\u7684\u306A\u6B63\u6574\u6570\u591A\u91CD\u96C6\u5408\u306E\u90E8\u5206\
  \u548C MEX"
---

正整数の多重集合への追加・削除が与えられる。
各照会時点で、各出現を高々一回ずつ選んで作れる部分和のうち、作れない最小の正整数を求める。

## API

- `DynamicSubsetSumMex()`：空の多重集合を作る。
- `insert(x,count=1)`、`erase(x,count=1)`：値 $x$ の出現をまとめて追加・削除する。削除数が現在数を超える場合は変更せず `false`。
- `set_count(x,count)`、`count(x)`、`distinct()`：値の出現数を指定・参照し、異なる値の個数を取得する。
- `mex(seed=1)`：多重集合の部分和に、あらかじめ使える $[0,\mathrm{seed})$ の値を一つ加えたときの最小欠損値。既定では空集合の和 $0$ のみを使える。
- `frontier(seed=1)`：最小欠損値と、小さい順に処理したとき最初に連続した到達範囲を広げられなかった値 `blocking_key`。全出現を処理できれば後者は `nullopt`。
- `minimum_seed()`：すべての出現を途切れずに取り込むのに必要な最小の正の `seed`。この seed での最小欠損値が型内に収まることまでは保証しない。

キー、出現数、`seed` は符号なし 64 ビット。更新するキーと `seed` は正で、0 を渡すと `std::invalid_argument`。参照だけの `count(0)` は 0。
数学上の最小欠損値が型の上限を超えるとき、`frontier()` の mex と blocking_key はともに `nullopt`。
最小欠損値が上限ちょうどなら有効。空の多重集合では mex(seed)=seed、minimum_seed()=1。
各キーの出現数が `uint64_t` の範囲を超える追加は `std::overflow_error`。
総和そのものは上限を超えても保持できる。あり得る部分和の個数を数えるものではない。

小さい順に値 $x$ を見たとき、現在 $[0,m)$ が連続して作れ、$x\le m$ なら $[0,m+x)$ に広がる。
$x>m$ なら $m$ は以降の値でも作れない。

## 計算量

キーのビット幅 $W$、異なる値の個数 $D$（変更では操作前後の最大）に対し、変更・出現数照会・最小欠損値の照会は $O(\min(W,D))$。$D=0$ では定数時間。圧縮トライでは成功した部分木を要約で飛ばし、最初の停止点への経路だけを深くたどる。
領域は $O(D)$、`minimum_seed` と `distinct` は $O(1)$。
圧縮二分トライの各部分木に、全要素を処理するための必要初期値と総和を保存する。
必要初期値と総和を $(a,s)$、$(b,t)$ とする二つの並びを連結すると、
新しい要約は $(\max(a,\max(0,b-s)),s+t)$。
総和が型を超える場合も、必要初期値と桁あふれの有無は正確に保持する。

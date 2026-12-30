---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/weighted_slope_trick.cpp
    title: tests/weighted_slope_trick.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/WeightedSlopeTrick.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedSlopeTrick.hpp
  bundledCode: "#line 2 \"daily/optimization/WeightedSlopeTrick.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedSlopeTrick.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\nclass WeightedSlopeTrick {\npublic:\n    using Coord\
    \ = long long;\n    using Mass = long long;\n    using Wide = __int128_t;\nprivate:\n\
    \    struct Node;\n    using Tree = std::unique_ptr<Node>;\n    struct Node {\n\
    \        Wide x, lo, hi, sum, lazy=0;\n        Mass mass, weight;\n        std::uint64_t\
    \ priority;\n        Tree l,r;\n        Node(Wide key,Mass w,std::uint64_t p)\n\
    \            : x(key),lo(key),hi(key),sum(key*w),mass(w),weight(w),priority(p)\
    \ {}\n    };\n    Tree left,right;\n    Wide best=0;\n    Mass used=0;\n    std::mt19937_64\
    \ rng;\n\n    static Mass mass(const Tree& t) { return t?t->mass:0; }\n    static\
    \ Wide sum(const Tree& t) { return t?t->sum:0; }\n    static void shift_tree(Tree&\
    \ t,Wide d) {\n        if (!t) return;\n        t->x+=d; t->lo+=d; t->hi+=d;\n\
    \        t->sum+=d*t->mass; t->lazy+=d;\n    }\n    static void push(Node* n)\
    \ {\n        shift_tree(n->l,n->lazy); shift_tree(n->r,n->lazy);\n        n->lazy=0;\n\
    \    }\n    static void pull(Tree& t) {\n        t->mass=t->weight+mass(t->l)+mass(t->r);\n\
    \        t->sum=t->x*t->weight+sum(t->l)+sum(t->r);\n        t->lo=t->l?t->l->lo:t->x;\n\
    \        t->hi=t->r?t->r->hi:t->x;\n    }\n    static Tree merge(Tree a,Tree b)\
    \ {\n        if (!a) return b;\n        if (!b) return a;\n        if (a->priority>b->priority)\
    \ {\n            push(a.get()); a->r=merge(std::move(a->r),std::move(b)); pull(a);\n\
    \            return a;\n        }\n        push(b.get()); b->l=merge(std::move(a),std::move(b->l));\
    \ pull(b);\n        return b;\n    }\n    void put(Tree& t,Wide x,Mass w) {\n\
    \        if (!w) return;\n        if (!t) { t=std::make_unique<Node>(x,w,rng());\
    \ return; }\n        push(t.get());\n        if (x==t->x) t->weight+=w;\n    \
    \    else if (x<t->x) {\n            put(t->l,x,w);\n            if (t->l->priority>t->priority)\
    \ {\n                auto p=std::move(t->l);\n                t->l=std::move(p->r);\
    \ pull(t);\n                p->r=std::move(t); t=std::move(p);\n            }\n\
    \        } else {\n            put(t->r,x,w);\n            if (t->r->priority>t->priority)\
    \ {\n                auto p=std::move(t->r);\n                t->r=std::move(p->l);\
    \ pull(t);\n                p->l=std::move(t); t=std::move(p);\n            }\n\
    \        }\n        pull(t);\n    }\n    static std::pair<Tree,Tree> split_key(Tree\
    \ t,Wide x,bool inclusive) {\n        if (!t) return {};\n        push(t.get());\n\
    \        if (t->x<x || (inclusive && t->x==x)) {\n            auto [a,b]=split_key(std::move(t->r),x,inclusive);\n\
    \            t->r=std::move(a); pull(t);\n            return {std::move(t),std::move(b)};\n\
    \        }\n        auto [a,b]=split_key(std::move(t->l),x,inclusive);\n     \
    \   t->l=std::move(b); pull(t);\n        return {std::move(a),std::move(t)};\n\
    \    }\n    // Cut after the first k copies by mass. The boundary key may be split.\n\
    \    std::pair<Tree,Tree> split(Tree t,Mass k) {\n        if (k==0) return {nullptr,std::move(t)};\n\
    \        if (k==mass(t)) return {std::move(t),nullptr};\n        Node* p=t.get();\n\
    \        for (;;) {\n            push(p);\n            const Wide x=p->x;\n  \
    \          const Mass l=mass(p->l), w=p->weight;\n            if (k<l) p=p->l.get();\n\
    \            else if (k>l+w) { k-=l+w; p=p->r.get(); }\n            else {\n \
    \               if (k==l) return split_key(std::move(t),x,false);\n          \
    \      if (k==l+w) return split_key(std::move(t),x,true);\n                auto\
    \ [a,rest]=split_key(std::move(t),x,false);\n                auto [old,b]=split_key(std::move(rest),x,true);\n\
    \                auto first=std::make_unique<Node>(x,k-l,rng());\n           \
    \     auto last=std::make_unique<Node>(x,w-(k-l),rng());\n                return\
    \ {merge(std::move(a),std::move(first)),\n                        merge(std::move(last),std::move(b))};\n\
    \            }\n        }\n    }\n    using Aggregate=std::pair<Mass,Wide>;\n\
    \    static Aggregate prefix(const Tree& t,Wide x,bool inclusive,Wide offset=0)\
    \ {\n        if (!t) return {0,0};\n        const Wide key=t->x+offset, child_offset=offset+t->lazy;\n\
    \        if (key>x || (!inclusive && key==x))\n            return prefix(t->l,x,inclusive,child_offset);\n\
    \        auto [m,s]=prefix(t->r,x,inclusive,child_offset);\n        const Mass\
    \ lm=mass(t->l);\n        return {m+lm+t->weight,s+(sum(t->l)+child_offset*lm)+key*t->weight};\n\
    \    }\n    Tree join(Tree a,Tree b) {\n        if (!a || !b || a->hi<b->lo) return\
    \ merge(std::move(a),std::move(b));\n        const Wide x=a->hi; // equality at\
    \ the boundary\n        const Mass before=prefix(a,x,false).first, first=prefix(b,x,true).first;\n\
    \        auto [al,ar]=split(std::move(a),before);\n        auto [bl,br]=split(std::move(b),first);\n\
    \        ar->weight+=bl->weight;\n        ar->priority=rng(); pull(ar);\n    \
    \    return merge(merge(std::move(al),std::move(ar)),std::move(br));\n    }\n\
    \    void reserve_mass(Mass w,Mass times) {\n        if (w<0) throw std::invalid_argument(\"\
    negative hinge mass\");\n        if (w>(std::numeric_limits<Mass>::max()-used)/times)\n\
    \            throw std::overflow_error(\"cumulative hinge mass\");\n        used+=w*times;\n\
    \    }\n    void add_left_impl(Coord a,Mass w) {\n        const Mass taken=std::min(w,prefix(right,a,false).first);\n\
    \        auto [moved,remain]=split(std::move(right),taken);\n        best+=Wide(a)*taken-sum(moved);\n\
    \        right=std::move(remain);\n        left=join(std::move(left),std::move(moved));\n\
    \        put(left,a,w-taken); put(right,a,taken);\n    }\n    void add_right_impl(Coord\
    \ a,Mass w) {\n        const Mass taken=std::min(w,mass(left)-prefix(left,a,true).first);\n\
    \        const Mass kept=mass(left)-taken;\n        auto [remain,moved]=split(std::move(left),kept);\n\
    \        best+=sum(moved)-Wide(a)*taken;\n        left=std::move(remain);\n  \
    \      right=join(std::move(moved),std::move(right));\n        put(right,a,w-taken);\
    \ put(left,a,taken);\n    }\n    static void check_shift(const Tree& t,Coord dx)\
    \ {\n        if (t && (t->lo+dx<std::numeric_limits<Coord>::min() ||\n       \
    \           t->hi+dx>std::numeric_limits<Coord>::max()))\n            throw std::overflow_error(\"\
    breakpoint coordinate\");\n    }\npublic:\n    explicit WeightedSlopeTrick(std::uint64_t\
    \ seed=std::random_device{}()) : rng(seed) {}\n    void add_left(Coord a,Mass\
    \ w=1) { reserve_mass(w,1); add_left_impl(a,w); }\n    void add_right(Coord a,Mass\
    \ w=1) { reserve_mass(w,1); add_right_impl(a,w); }\n    void add_abs(Coord a,Mass\
    \ w=1) {\n        reserve_mass(w,2); add_left_impl(a,w); add_right_impl(a,w);\n\
    \    }\n    // f_new(x)=min f(y) on [x-hi,x-lo].\n    void shift(Coord lo,Coord\
    \ hi) {\n        if (lo>hi) throw std::invalid_argument(\"inverted shift\");\n\
    \        check_shift(left,lo); check_shift(right,hi);\n        shift_tree(left,lo);\
    \ shift_tree(right,hi);\n    }\n    void clear_left() { left.reset(); }\n    void\
    \ clear_right() { right.reset(); }\n    Wide minimum() const { return best; }\n\
    \    std::pair<std::optional<Coord>,std::optional<Coord>> minimizers() const {\n\
    \        std::optional<Coord> lo,hi;\n        if (left) lo=Coord(left->hi);\n\
    \        if (right) hi=Coord(right->lo);\n        return {lo,hi};\n    }\n   \
    \ Wide evaluate(Coord x) const {\n        auto [ml,sl]=prefix(left,x,true);\n\
    \        auto [mr,sr]=prefix(right,x,false);\n        const Wide a=(sum(left)-sl)-Wide(x)*(mass(left)-ml),\
    \ b=Wide(x)*mr-sr;\n        Wide value;\n        if (__builtin_add_overflow(best,a,&value)\
    \ ||\n            __builtin_add_overflow(value,b,&value))\n            throw std::overflow_error(\"\
    evaluated slope trick value\");\n        return value;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedSlopeTrick.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/WeightedSlopeTrick.hpp.html\n\
    \n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <memory>\n\
    #include <optional>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\nclass WeightedSlopeTrick {\npublic:\n    using Coord\
    \ = long long;\n    using Mass = long long;\n    using Wide = __int128_t;\nprivate:\n\
    \    struct Node;\n    using Tree = std::unique_ptr<Node>;\n    struct Node {\n\
    \        Wide x, lo, hi, sum, lazy=0;\n        Mass mass, weight;\n        std::uint64_t\
    \ priority;\n        Tree l,r;\n        Node(Wide key,Mass w,std::uint64_t p)\n\
    \            : x(key),lo(key),hi(key),sum(key*w),mass(w),weight(w),priority(p)\
    \ {}\n    };\n    Tree left,right;\n    Wide best=0;\n    Mass used=0;\n    std::mt19937_64\
    \ rng;\n\n    static Mass mass(const Tree& t) { return t?t->mass:0; }\n    static\
    \ Wide sum(const Tree& t) { return t?t->sum:0; }\n    static void shift_tree(Tree&\
    \ t,Wide d) {\n        if (!t) return;\n        t->x+=d; t->lo+=d; t->hi+=d;\n\
    \        t->sum+=d*t->mass; t->lazy+=d;\n    }\n    static void push(Node* n)\
    \ {\n        shift_tree(n->l,n->lazy); shift_tree(n->r,n->lazy);\n        n->lazy=0;\n\
    \    }\n    static void pull(Tree& t) {\n        t->mass=t->weight+mass(t->l)+mass(t->r);\n\
    \        t->sum=t->x*t->weight+sum(t->l)+sum(t->r);\n        t->lo=t->l?t->l->lo:t->x;\n\
    \        t->hi=t->r?t->r->hi:t->x;\n    }\n    static Tree merge(Tree a,Tree b)\
    \ {\n        if (!a) return b;\n        if (!b) return a;\n        if (a->priority>b->priority)\
    \ {\n            push(a.get()); a->r=merge(std::move(a->r),std::move(b)); pull(a);\n\
    \            return a;\n        }\n        push(b.get()); b->l=merge(std::move(a),std::move(b->l));\
    \ pull(b);\n        return b;\n    }\n    void put(Tree& t,Wide x,Mass w) {\n\
    \        if (!w) return;\n        if (!t) { t=std::make_unique<Node>(x,w,rng());\
    \ return; }\n        push(t.get());\n        if (x==t->x) t->weight+=w;\n    \
    \    else if (x<t->x) {\n            put(t->l,x,w);\n            if (t->l->priority>t->priority)\
    \ {\n                auto p=std::move(t->l);\n                t->l=std::move(p->r);\
    \ pull(t);\n                p->r=std::move(t); t=std::move(p);\n            }\n\
    \        } else {\n            put(t->r,x,w);\n            if (t->r->priority>t->priority)\
    \ {\n                auto p=std::move(t->r);\n                t->r=std::move(p->l);\
    \ pull(t);\n                p->l=std::move(t); t=std::move(p);\n            }\n\
    \        }\n        pull(t);\n    }\n    static std::pair<Tree,Tree> split_key(Tree\
    \ t,Wide x,bool inclusive) {\n        if (!t) return {};\n        push(t.get());\n\
    \        if (t->x<x || (inclusive && t->x==x)) {\n            auto [a,b]=split_key(std::move(t->r),x,inclusive);\n\
    \            t->r=std::move(a); pull(t);\n            return {std::move(t),std::move(b)};\n\
    \        }\n        auto [a,b]=split_key(std::move(t->l),x,inclusive);\n     \
    \   t->l=std::move(b); pull(t);\n        return {std::move(a),std::move(t)};\n\
    \    }\n    // Cut after the first k copies by mass. The boundary key may be split.\n\
    \    std::pair<Tree,Tree> split(Tree t,Mass k) {\n        if (k==0) return {nullptr,std::move(t)};\n\
    \        if (k==mass(t)) return {std::move(t),nullptr};\n        Node* p=t.get();\n\
    \        for (;;) {\n            push(p);\n            const Wide x=p->x;\n  \
    \          const Mass l=mass(p->l), w=p->weight;\n            if (k<l) p=p->l.get();\n\
    \            else if (k>l+w) { k-=l+w; p=p->r.get(); }\n            else {\n \
    \               if (k==l) return split_key(std::move(t),x,false);\n          \
    \      if (k==l+w) return split_key(std::move(t),x,true);\n                auto\
    \ [a,rest]=split_key(std::move(t),x,false);\n                auto [old,b]=split_key(std::move(rest),x,true);\n\
    \                auto first=std::make_unique<Node>(x,k-l,rng());\n           \
    \     auto last=std::make_unique<Node>(x,w-(k-l),rng());\n                return\
    \ {merge(std::move(a),std::move(first)),\n                        merge(std::move(last),std::move(b))};\n\
    \            }\n        }\n    }\n    using Aggregate=std::pair<Mass,Wide>;\n\
    \    static Aggregate prefix(const Tree& t,Wide x,bool inclusive,Wide offset=0)\
    \ {\n        if (!t) return {0,0};\n        const Wide key=t->x+offset, child_offset=offset+t->lazy;\n\
    \        if (key>x || (!inclusive && key==x))\n            return prefix(t->l,x,inclusive,child_offset);\n\
    \        auto [m,s]=prefix(t->r,x,inclusive,child_offset);\n        const Mass\
    \ lm=mass(t->l);\n        return {m+lm+t->weight,s+(sum(t->l)+child_offset*lm)+key*t->weight};\n\
    \    }\n    Tree join(Tree a,Tree b) {\n        if (!a || !b || a->hi<b->lo) return\
    \ merge(std::move(a),std::move(b));\n        const Wide x=a->hi; // equality at\
    \ the boundary\n        const Mass before=prefix(a,x,false).first, first=prefix(b,x,true).first;\n\
    \        auto [al,ar]=split(std::move(a),before);\n        auto [bl,br]=split(std::move(b),first);\n\
    \        ar->weight+=bl->weight;\n        ar->priority=rng(); pull(ar);\n    \
    \    return merge(merge(std::move(al),std::move(ar)),std::move(br));\n    }\n\
    \    void reserve_mass(Mass w,Mass times) {\n        if (w<0) throw std::invalid_argument(\"\
    negative hinge mass\");\n        if (w>(std::numeric_limits<Mass>::max()-used)/times)\n\
    \            throw std::overflow_error(\"cumulative hinge mass\");\n        used+=w*times;\n\
    \    }\n    void add_left_impl(Coord a,Mass w) {\n        const Mass taken=std::min(w,prefix(right,a,false).first);\n\
    \        auto [moved,remain]=split(std::move(right),taken);\n        best+=Wide(a)*taken-sum(moved);\n\
    \        right=std::move(remain);\n        left=join(std::move(left),std::move(moved));\n\
    \        put(left,a,w-taken); put(right,a,taken);\n    }\n    void add_right_impl(Coord\
    \ a,Mass w) {\n        const Mass taken=std::min(w,mass(left)-prefix(left,a,true).first);\n\
    \        const Mass kept=mass(left)-taken;\n        auto [remain,moved]=split(std::move(left),kept);\n\
    \        best+=sum(moved)-Wide(a)*taken;\n        left=std::move(remain);\n  \
    \      right=join(std::move(moved),std::move(right));\n        put(right,a,w-taken);\
    \ put(left,a,taken);\n    }\n    static void check_shift(const Tree& t,Coord dx)\
    \ {\n        if (t && (t->lo+dx<std::numeric_limits<Coord>::min() ||\n       \
    \           t->hi+dx>std::numeric_limits<Coord>::max()))\n            throw std::overflow_error(\"\
    breakpoint coordinate\");\n    }\npublic:\n    explicit WeightedSlopeTrick(std::uint64_t\
    \ seed=std::random_device{}()) : rng(seed) {}\n    void add_left(Coord a,Mass\
    \ w=1) { reserve_mass(w,1); add_left_impl(a,w); }\n    void add_right(Coord a,Mass\
    \ w=1) { reserve_mass(w,1); add_right_impl(a,w); }\n    void add_abs(Coord a,Mass\
    \ w=1) {\n        reserve_mass(w,2); add_left_impl(a,w); add_right_impl(a,w);\n\
    \    }\n    // f_new(x)=min f(y) on [x-hi,x-lo].\n    void shift(Coord lo,Coord\
    \ hi) {\n        if (lo>hi) throw std::invalid_argument(\"inverted shift\");\n\
    \        check_shift(left,lo); check_shift(right,hi);\n        shift_tree(left,lo);\
    \ shift_tree(right,hi);\n    }\n    void clear_left() { left.reset(); }\n    void\
    \ clear_right() { right.reset(); }\n    Wide minimum() const { return best; }\n\
    \    std::pair<std::optional<Coord>,std::optional<Coord>> minimizers() const {\n\
    \        std::optional<Coord> lo,hi;\n        if (left) lo=Coord(left->hi);\n\
    \        if (right) hi=Coord(right->lo);\n        return {lo,hi};\n    }\n   \
    \ Wide evaluate(Coord x) const {\n        auto [ml,sl]=prefix(left,x,true);\n\
    \        auto [mr,sr]=prefix(right,x,false);\n        const Wide a=(sum(left)-sl)-Wide(x)*(mass(left)-ml),\
    \ b=Wide(x)*mr-sr;\n        Wide value;\n        if (__builtin_add_overflow(best,a,&value)\
    \ ||\n            __builtin_add_overflow(value,b,&value))\n            throw std::overflow_error(\"\
    evaluated slope trick value\");\n        return value;\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/WeightedSlopeTrick.hpp
  requiredBy:
  - tests/weighted_slope_trick.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/WeightedSlopeTrick.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D Slope Trick\uFF08\u533A\u5206\u7DDA\u5F62\u51F8\u95A2\
  \u6570\u306E\u66F4\u65B0\u30FB\u6700\u5C0F\u5024\uFF09"
---

## 問題

折れ曲がりの追加や区間最小化を繰り返す区分線形凸関数に対して、最小値、最小点の区間、指定座標での値を求める。重みの回数だけ折れ曲がりを追加する必要はない。

```cpp
#include "daily/optimization/WeightedSlopeTrick.hpp"

int main() {
    eez::daily::WeightedSlopeTrick f(37);
    f.add_abs(0, 2);
    f.add_abs(3, 2);
    auto [l, r] = f.minimizers(); // 両端を含めて [0, 3]
    if (l != 0 || r != 3 || f.minimum() != 6) return 1;
    f.shift(-2, 1);
    return f.evaluate(-2) != 6 || f.evaluate(4) != 6 || f.evaluate(5) != 10;
}
```

## API

型名は `eez::daily::WeightedSlopeTrick` です。初期状態はどの点でも 0 です。
座標と重みは `long long`、関数の値を返す `Wide` は符号付き 128 bit 整数です。
GCC / Clang の C++20 と 128 bit 整数拡張を使います。SIMD は不要です。
コピーはできませんがムーブできます。

- `add_left(a, w=1)`: `w * max(a-x, 0)` を加えます。
- `add_right(a, w=1)`: `w * max(x-a, 0)` を加えます。
- `add_abs(a, w=1)`: `w * abs(x-a)` を加えます。
- `shift(lo, hi)`: 各 x の値を、閉区間 `[x-hi, x-lo]` 内での変更前の
  最小値に置き換えます。 `lo <= hi` が必要です。
- `clear_left()` / `clear_right()`: 各 x の値をそれぞれ
  `y >= x` / `y <= x` での変更前の最小値に置き換えます。
- `minimum() const`: 関数全体の最小値。
- `minimizers() const`: 最小値をとる閉区間の両端点。
  無限に続く側は `std::nullopt` です。
- `evaluate(x) const`: 指定した座標での関数の値。状態は変わりません。

重みは非負です。全履歴で足した重みの合計は `LLONG_MAX` 以下が必要です。
`add_abs` は左右に足すため 2w と数え、`clear_left/right` でも使用量は戻りません。
負の重み、または `shift(lo,hi)` の `lo>hi` は `std::invalid_argument`。累積重みの上限超過、折れ点が座標の表現範囲から出る移動、128 bit に収まらない評価結果では `std::overflow_error`。

左右の折れ点を各座標の重みの合計として集約したランダム化二分探索木で保持します。
左向きの項を追加すると、右側で a より小さい折れ点から必要量だけ切り出して
左側へ移し、重みと座標の加重和から最小値の増分を求めます。
左右の相異なる折れ点の総数を $B$ とする。$B\ge2$ で領域 $O(B)$、項の追加・評価は期待 $O(\log B)$。小さい場合は定数で、移動・最小値・最小点区間は常に $O(1)$。
片側の消去時間は、消去した相異なる折れ点数に比例します。
コンストラクターで固定 seed を指定できます。

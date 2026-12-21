---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_bounded_counter_transition_index.cpp
    title: tests/daily_bounded_counter_transition_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/BoundedCounterTransitionIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BoundedCounterTransitionIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/BoundedCounterTransitionIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/BoundedCounterTransitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BoundedCounterTransitionIndex {\npublic:\n \
    \   using Value = std::int64_t;\n    struct Bounds {\n        Value lo,hi;\n \
    \       bool contains(Value v) const { return lo <= v && v <= hi; }\n        friend\
    \ bool operator==(const Bounds&,const Bounds&) = default;\n    };\n    struct\
    \ Step {\n        Bounds delta;\n        Bounds before{0,std::numeric_limits<Value>::max()};\n\
    \        Bounds after{0,std::numeric_limits<Value>::max()};\n    };\n    class\
    \ Relation {\n        friend BoundedCounterTransitionIndex;\n        Bounds from_{1,0},to_{1,0},delta_{1,0};\n\
    \        Relation(Bounds f,Bounds t,Bounds d) : from_(f),to_(t),delta_(d) {}\n\
    \n    public:\n        Relation() = default;\n        bool empty() const { return\
    \ from_.lo > from_.hi; }\n        std::optional<Bounds> inputs() const { if (empty())\
    \ return std::nullopt; return from_; }\n        std::optional<Bounds> outputs()\
    \ const { if (empty()) return std::nullopt; return to_; }\n        std::optional<Bounds>\
    \ deltas() const { if (empty()) return std::nullopt; return delta_; }\n      \
    \  bool reachable(Value x,Value y) const {\n            return from_.contains(x)\
    \ && to_.contains(y) && delta_.contains(y-x);\n        }\n        std::optional<Bounds>\
    \ forward(Value x) const {\n            if (!from_.contains(x)) return std::nullopt;\n\
    \            return Bounds{std::max(to_.lo,x+delta_.lo),std::min(to_.hi,x+delta_.hi)};\n\
    \        }\n        std::optional<Bounds> inverse(Value y) const {\n         \
    \   if (!to_.contains(y)) return std::nullopt;\n            return Bounds{std::max(from_.lo,y-delta_.hi),std::min(from_.hi,y-delta_.lo)};\n\
    \        }\n    };\n\nprivate:\n    std::size_t n_,base_ = 1;\n    Value cap_;\n\
    \    std::vector<Relation> tree_;\n\n    static bool empty(Bounds b) { return\
    \ b.lo > b.hi; }\n    static Bounds intersect(Bounds a,Bounds b) {\n        return\
    \ {std::max(a.lo,b.lo),std::min(a.hi,b.hi)};\n    }\n    static Relation normalize(Bounds\
    \ a,Bounds b,Bounds d) {\n        if (empty(a) || empty(b)) return {};\n     \
    \   d = intersect(d,{b.lo-a.hi,b.hi-a.lo});\n        if (empty(d)) return {};\n\
    \        return Relation(intersect(a,{b.lo-d.hi,b.hi-d.lo}),\n               \
    \         intersect(b,{a.lo+d.lo,a.hi+d.hi}),d);\n    }\n    static Relation join(Relation\
    \ a,Relation b) {\n        if (a.empty() || b.empty()) return {};\n        const\
    \ auto middle = intersect(a.to_,b.from_);\n        if (empty(middle)) return {};\n\
    \        const auto x = intersect(a.from_,{middle.lo-a.delta_.hi,middle.hi-a.delta_.lo});\n\
    \        const auto z = intersect(b.to_,{middle.lo+b.delta_.lo,middle.hi+b.delta_.hi});\n\
    \        return normalize(x,z,{a.delta_.lo+b.delta_.lo,a.delta_.hi+b.delta_.hi});\n\
    \    }\n    Relation identity() const { return Relation({0,cap_},{0,cap_},{0,0});\
    \ }\n    Relation leaf(Step s) const {\n        if (empty(s.delta) || empty(s.before)\
    \ || empty(s.after))\n            throw std::invalid_argument(\"reversed counter\
    \ interval\");\n        return normalize(intersect(s.before,{0,cap_}),intersect(s.after,{0,cap_}),\n\
    \                         intersect(s.delta,{-cap_,cap_}));\n    }\n    void bounds(std::size_t\
    \ l,std::size_t r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    counter step range\");\n    }\n\npublic:\n    explicit BoundedCounterTransitionIndex(Value\
    \ capacity,std::span<const Step> steps)\n        : n_(steps.size()),cap_(capacity)\
    \ {\n        if (cap_ < 0 || cap_ > std::numeric_limits<Value>::max()/2)\n   \
    \         throw std::invalid_argument(\"counter capacity\");\n        while (base_\
    \ < n_) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    counter steps\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_,identity());\n\
    \        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = leaf(steps[i]);\n\
    \        for (auto p = base_; p > 1;) { --p; tree_[p] = join(tree_[2*p],tree_[2*p+1]);\
    \ }\n    }\n    std::size_t size() const { return n_; }\n    Value capacity()\
    \ const { return cap_; }\n\n    void set(std::size_t i,Step s) {\n        if (i\
    \ >= n_) throw std::out_of_range(\"counter step\");\n        auto p = base_+i;\n\
    \        tree_[p] = leaf(s);\n        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);\n\
    \    }\n    Relation relation(std::size_t l,std::size_t r) const {\n        bounds(l,r);\n\
    \        Relation a = identity(), b = identity();\n        for (l += base_,r +=\
    \ base_; l < r; l /= 2,r /= 2) {\n            if (l%2) a = join(a,tree_[l++]);\n\
    \            if (r%2) b = join(tree_[--r],b);\n        }\n        return join(a,b);\n\
    \    }\n    // Returns the lexicographically first state trace (including both\
    \ endpoints).\n    std::optional<std::vector<Value>> restore(std::size_t l,std::size_t\
    \ r,Value x,Value y) const {\n        bounds(l,r);\n        if (x < 0 || x > cap_\
    \ || y < 0 || y > cap_) return std::nullopt;\n        const auto n = r-l;\n  \
    \      std::vector<Bounds> can(n+1);\n        can[n] = {y,y};\n        for (auto\
    \ i = n; i != 0; --i) {\n            const auto& t = tree_[base_+l+i-1];\n   \
    \         const auto after = intersect(t.to_,can[i]);\n            if (empty(after))\
    \ return std::nullopt;\n            can[i-1] = intersect(t.from_,{after.lo-t.delta_.hi,after.hi-t.delta_.lo});\n\
    \            if (empty(can[i-1])) return std::nullopt;\n        }\n        if\
    \ (!can[0].contains(x)) return std::nullopt;\n        std::vector<Value> path(n+1,x);\n\
    \        for (std::size_t i = 1; i <= n; ++i) {\n            const auto& t = tree_[base_+l+i-1];\n\
    \            path[i] = std::max({can[i].lo,t.to_.lo,path[i-1]+t.delta_.lo});\n\
    \        }\n        return path;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/BoundedCounterTransitionIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/BoundedCounterTransitionIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass BoundedCounterTransitionIndex {\npublic:\n \
    \   using Value = std::int64_t;\n    struct Bounds {\n        Value lo,hi;\n \
    \       bool contains(Value v) const { return lo <= v && v <= hi; }\n        friend\
    \ bool operator==(const Bounds&,const Bounds&) = default;\n    };\n    struct\
    \ Step {\n        Bounds delta;\n        Bounds before{0,std::numeric_limits<Value>::max()};\n\
    \        Bounds after{0,std::numeric_limits<Value>::max()};\n    };\n    class\
    \ Relation {\n        friend BoundedCounterTransitionIndex;\n        Bounds from_{1,0},to_{1,0},delta_{1,0};\n\
    \        Relation(Bounds f,Bounds t,Bounds d) : from_(f),to_(t),delta_(d) {}\n\
    \n    public:\n        Relation() = default;\n        bool empty() const { return\
    \ from_.lo > from_.hi; }\n        std::optional<Bounds> inputs() const { if (empty())\
    \ return std::nullopt; return from_; }\n        std::optional<Bounds> outputs()\
    \ const { if (empty()) return std::nullopt; return to_; }\n        std::optional<Bounds>\
    \ deltas() const { if (empty()) return std::nullopt; return delta_; }\n      \
    \  bool reachable(Value x,Value y) const {\n            return from_.contains(x)\
    \ && to_.contains(y) && delta_.contains(y-x);\n        }\n        std::optional<Bounds>\
    \ forward(Value x) const {\n            if (!from_.contains(x)) return std::nullopt;\n\
    \            return Bounds{std::max(to_.lo,x+delta_.lo),std::min(to_.hi,x+delta_.hi)};\n\
    \        }\n        std::optional<Bounds> inverse(Value y) const {\n         \
    \   if (!to_.contains(y)) return std::nullopt;\n            return Bounds{std::max(from_.lo,y-delta_.hi),std::min(from_.hi,y-delta_.lo)};\n\
    \        }\n    };\n\nprivate:\n    std::size_t n_,base_ = 1;\n    Value cap_;\n\
    \    std::vector<Relation> tree_;\n\n    static bool empty(Bounds b) { return\
    \ b.lo > b.hi; }\n    static Bounds intersect(Bounds a,Bounds b) {\n        return\
    \ {std::max(a.lo,b.lo),std::min(a.hi,b.hi)};\n    }\n    static Relation normalize(Bounds\
    \ a,Bounds b,Bounds d) {\n        if (empty(a) || empty(b)) return {};\n     \
    \   d = intersect(d,{b.lo-a.hi,b.hi-a.lo});\n        if (empty(d)) return {};\n\
    \        return Relation(intersect(a,{b.lo-d.hi,b.hi-d.lo}),\n               \
    \         intersect(b,{a.lo+d.lo,a.hi+d.hi}),d);\n    }\n    static Relation join(Relation\
    \ a,Relation b) {\n        if (a.empty() || b.empty()) return {};\n        const\
    \ auto middle = intersect(a.to_,b.from_);\n        if (empty(middle)) return {};\n\
    \        const auto x = intersect(a.from_,{middle.lo-a.delta_.hi,middle.hi-a.delta_.lo});\n\
    \        const auto z = intersect(b.to_,{middle.lo+b.delta_.lo,middle.hi+b.delta_.hi});\n\
    \        return normalize(x,z,{a.delta_.lo+b.delta_.lo,a.delta_.hi+b.delta_.hi});\n\
    \    }\n    Relation identity() const { return Relation({0,cap_},{0,cap_},{0,0});\
    \ }\n    Relation leaf(Step s) const {\n        if (empty(s.delta) || empty(s.before)\
    \ || empty(s.after))\n            throw std::invalid_argument(\"reversed counter\
    \ interval\");\n        return normalize(intersect(s.before,{0,cap_}),intersect(s.after,{0,cap_}),\n\
    \                         intersect(s.delta,{-cap_,cap_}));\n    }\n    void bounds(std::size_t\
    \ l,std::size_t r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    counter step range\");\n    }\n\npublic:\n    explicit BoundedCounterTransitionIndex(Value\
    \ capacity,std::span<const Step> steps)\n        : n_(steps.size()),cap_(capacity)\
    \ {\n        if (cap_ < 0 || cap_ > std::numeric_limits<Value>::max()/2)\n   \
    \         throw std::invalid_argument(\"counter capacity\");\n        while (base_\
    \ < n_) {\n            if (base_ > tree_.max_size()/4) throw std::length_error(\"\
    counter steps\");\n            base_ *= 2;\n        }\n        tree_.resize(2*base_,identity());\n\
    \        for (std::size_t i = 0; i < n_; ++i) tree_[base_+i] = leaf(steps[i]);\n\
    \        for (auto p = base_; p > 1;) { --p; tree_[p] = join(tree_[2*p],tree_[2*p+1]);\
    \ }\n    }\n    std::size_t size() const { return n_; }\n    Value capacity()\
    \ const { return cap_; }\n\n    void set(std::size_t i,Step s) {\n        if (i\
    \ >= n_) throw std::out_of_range(\"counter step\");\n        auto p = base_+i;\n\
    \        tree_[p] = leaf(s);\n        while ((p /= 2) != 0) tree_[p] = join(tree_[2*p],tree_[2*p+1]);\n\
    \    }\n    Relation relation(std::size_t l,std::size_t r) const {\n        bounds(l,r);\n\
    \        Relation a = identity(), b = identity();\n        for (l += base_,r +=\
    \ base_; l < r; l /= 2,r /= 2) {\n            if (l%2) a = join(a,tree_[l++]);\n\
    \            if (r%2) b = join(tree_[--r],b);\n        }\n        return join(a,b);\n\
    \    }\n    // Returns the lexicographically first state trace (including both\
    \ endpoints).\n    std::optional<std::vector<Value>> restore(std::size_t l,std::size_t\
    \ r,Value x,Value y) const {\n        bounds(l,r);\n        if (x < 0 || x > cap_\
    \ || y < 0 || y > cap_) return std::nullopt;\n        const auto n = r-l;\n  \
    \      std::vector<Bounds> can(n+1);\n        can[n] = {y,y};\n        for (auto\
    \ i = n; i != 0; --i) {\n            const auto& t = tree_[base_+l+i-1];\n   \
    \         const auto after = intersect(t.to_,can[i]);\n            if (empty(after))\
    \ return std::nullopt;\n            can[i-1] = intersect(t.from_,{after.lo-t.delta_.hi,after.hi-t.delta_.lo});\n\
    \            if (empty(can[i-1])) return std::nullopt;\n        }\n        if\
    \ (!can[0].contains(x)) return std::nullopt;\n        std::vector<Value> path(n+1,x);\n\
    \        for (std::size_t i = 1; i <= n; ++i) {\n            const auto& t = tree_[base_+l+i-1];\n\
    \            path[i] = std::max({can[i].lo,t.to_.lo,path[i-1]+t.delta_.lo});\n\
    \        }\n        return path;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/BoundedCounterTransitionIndex.hpp
  requiredBy:
  - tests/daily_bounded_counter_transition_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/BoundedCounterTransitionIndex.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u4ED8\u304D\u6709\u754C\u30AB\u30A6\u30F3\u30BF\u306E\u5230\
  \u9054\u53EF\u80FD\u533A\u9593"
---

状態が整数区間 $[0,C]$ に入るカウンタと、時系列に並んだ操作が与えられる。
各操作は前後の状態の範囲と、増分として選べる整数の範囲を指定する。

操作の一点置換を処理しながら、指定した操作区間で到達できる初期・最終状態の組を求める。
初期状態または最終状態を固定した照会と、条件を満たす状態列の復元もできる。

## API

- `BoundedCounterTransitionIndex(capacity,steps)`：上限 $C$ と操作列を指定する。
- `Step{delta,before,after}`：増分、操作前の状態、操作後の状態の各閉区間。前後を省略した場合に許される状態は $[0,C]$ 全体。明示した前後制約は $[0,C]$ との共通部分に限り有効。
- `set(i,step)`：操作の一点置換。 `size()`、`capacity()`：操作数と上限。
- `relation(l,r)`：操作 $[l,r)$ を順に実行できる初期・最終状態の関係。
- `Relation::inputs()`、`outputs()`、`deltas()`：それぞれ実現可能な初期状態・最終状態・全増分の閉区間。実行不可能なら `nullopt`。三つは別々の候補範囲で、実行可能な両端の組は $x$ と $y$ の範囲に加え、$y-x$ の範囲も満たす必要がある。
- `Relation::forward(x)`、`inverse(y)`：片側を固定した場合の反対側の実現可能区間。 `reachable(x,y)` は両端を固定した到達可能性。
- `restore(l,r,x,y)`：両端を含む辞書順最小の状態列。存在しなければ `nullopt`。

増分は区間内の**すべての整数**から選べる。途中の状態が制約外なら、その遷移は不可。丸めやクランプはしない。
各 `Step` に逆転した閉区間を渡すと `std::invalid_argument`、操作の添字や照会区間の範囲外は `std::out_of_range`。
$0\le C\le\lfloor(2^{63}-1)/2\rfloor$。空の操作区間では $0\le x=y\le C$ の組だけが可能で、復元結果は $[x]$。

## 計算量

操作数 $N$ に対して構築・領域は $O(N)$。点置換と非空の操作区間の取得は $O(\log N)$。$N\le1$ の操作と空区間の取得は定数時間。
取得後の `Relation` の各照会は $O(1)$。
長さ $L$ の操作区間の復元は $O(L)$ 時間・領域。空区間では定数時間・領域で $[x]$ を返す。

## 仕組み

合成した操作区間も、前の状態 $x$、後の状態 $z$、差 $z-x$ の三つの閉区間で表せる。
二つの区間をつなぐ中間状態 $y$ の条件をまとめ、下限の最大値が上限の最小値以下であることを使って $y$ を消去する。
各端点が整数なので、下限が上限以下なら中間状態として選べる整数が存在する。

[Codeforces 1304C: Air Conditioner](https://codeforces.com/problemset/problem/1304/C) は、経過時間が $t$ のステップを増分 $[-t,t]$ とし、来客時の温度を操作後の制約にする場合に対応する。
更新せず全体を一度だけ判定する場合は、到達可能区間を順に伝播するだけでよい。

---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_clamped_walk.cpp
    title: tests/daily_clamped_walk.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/ClampedWalkIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ClampedWalkIndex.hpp
  bundledCode: "#line 2 \"daily/data-structure/ClampedWalkIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/ClampedWalkIndex.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/data-structure/ClampedWalkIndex.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/data-structure/ClampedWalkIndex.hpp\"\n\
    #include <cstdint>\n#include <optional>\n#include <span>\n#line 11 \"daily/data-structure/ClampedWalkIndex.hpp\"\
    \n\nnamespace eez::daily {\n\n// Fixed timeline of shifts followed by optional\
    \ clipping. Values are\n// integer states in the closed universe [0,capacity].\n\
    class ClampedWalkIndex {\npublic:\n    using Value=std::uint64_t;\n    struct\
    \ Bounds {\n        Value lo,hi;\n        bool operator==(const Bounds&) const=default;\n\
    \    };\n    enum class Direction { add,subtract };\n    struct Step {\n     \
    \   Value amount;\n        Direction direction=Direction::add;\n        std::optional<Bounds>\
    \ bounds=std::nullopt;\n        static Step shift(std::int64_t delta,std::optional<Bounds>\
    \ b=std::nullopt) {\n            return delta<0?Step{0-Value(delta),Direction::subtract,b}:Step{Value(delta),Direction::add,b};\n\
    \        }\n    };\n    class Transfer {\n        friend class ClampedWalkIndex;\n\
    \        Value capacity_,start_,lo_,hi_;\n\n        Transfer(Value capacity,Value\
    \ start,Value lo,Value hi)\n            :capacity_(capacity),start_(start),lo_(lo),hi_(hi)\
    \ {}\n        Value unchecked(Value x) const {\n            return lo_+std::min(hi_-lo_,x-std::min(start_,x));\n\
    \        }\n    public:\n        static Transfer identity(Value capacity) { return\
    \ Transfer(capacity,0,0,capacity); }\n        Value capacity() const { return\
    \ capacity_; }\n        Bounds image() const { return {lo_,hi_}; }\n        Value\
    \ apply(Value start_value) const {\n            if (start_value>capacity_) throw\
    \ std::out_of_range(\"clamped walk start value\");\n            return unchecked(start_value);\n\
    \        }\n        // Closed interval of inputs giving outputs in the specified\
    \ interval.\n        std::optional<Bounds> preimage(Bounds y) const {\n      \
    \      if (y.lo>y.hi || y.hi>capacity_) throw std::out_of_range(\"clamped walk\
    \ output bounds\");\n            if (y.hi<lo_ || y.lo>hi_) return std::nullopt;\n\
    \            return Bounds{y.lo<=lo_?0:start_+(y.lo-lo_),y.hi>=hi_?capacity_:start_+(y.hi-lo_)};\n\
    \        }\n        // Apply this transfer first, then 'after'.\n        Transfer\
    \ then(const Transfer& after) const {\n            if (capacity_!=after.capacity_)\
    \ throw std::invalid_argument(\"clamped walk capacities\");\n            const\
    \ auto lo=after.unchecked(lo_),hi=after.unchecked(hi_);\n            if (lo==hi)\
    \ return Transfer(capacity_,0,lo,hi);\n            const auto extra=after.start_-std::min(after.start_,lo_);\n\
    \            return Transfer(capacity_,start_+extra,lo,hi);\n        }\n    };\n\
    \    static Transfer single(Value capacity,const Step& step) {\n        const\
    \ auto bounds=step.bounds.value_or(Bounds{0,capacity});\n        if (bounds.lo>bounds.hi\
    \ || bounds.hi>capacity) throw std::out_of_range(\"clamped walk step bounds\"\
    );\n        const auto amount=std::min(step.amount,capacity);\n        const auto\
    \ shift=step.direction==Direction::add?Transfer(capacity,0,amount,capacity)\n\
    \                                                      :Transfer(capacity,amount,0,capacity-amount);\n\
    \        return shift.then(Transfer(capacity,bounds.lo,bounds.lo,bounds.hi));\n\
    \    }\nprivate:\n    struct Compose {\n        Transfer operator()(const Transfer&\
    \ a,const Transfer& b) const { return a.then(b); }\n    };\n    Value capacity_;\n\
    \    SegmentTree<Transfer,Compose> tree_;\n\n    static std::vector<Transfer>\
    \ initial(Value capacity,std::span<const Step> steps) {\n        std::vector<Transfer>\
    \ out;\n        out.reserve(steps.size());\n        for (const auto& step:steps)\
    \ out.push_back(single(capacity,step));\n        return out;\n    }\npublic:\n\
    \    ClampedWalkIndex(Value capacity,std::span<const Step> steps)\n        :capacity_(capacity),tree_(initial(capacity,steps),Transfer::identity(capacity),Compose{})\
    \ {}\n    Value capacity() const { return capacity_; }\n    std::size_t size()\
    \ const { return tree_.size(); }\n    void set(std::size_t i,const Step& step)\
    \ { tree_.set(i,single(capacity_,step)); }\n    Transfer query(std::size_t l,std::size_t\
    \ r) const { return tree_.fold(l,r); }\n    Transfer all() const { return tree_.all_fold();\
    \ }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/ClampedWalkIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/ClampedWalkIndex.hpp.html\n\
    #include \"SegmentTree.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Fixed timeline of shifts followed by\
    \ optional clipping. Values are\n// integer states in the closed universe [0,capacity].\n\
    class ClampedWalkIndex {\npublic:\n    using Value=std::uint64_t;\n    struct\
    \ Bounds {\n        Value lo,hi;\n        bool operator==(const Bounds&) const=default;\n\
    \    };\n    enum class Direction { add,subtract };\n    struct Step {\n     \
    \   Value amount;\n        Direction direction=Direction::add;\n        std::optional<Bounds>\
    \ bounds=std::nullopt;\n        static Step shift(std::int64_t delta,std::optional<Bounds>\
    \ b=std::nullopt) {\n            return delta<0?Step{0-Value(delta),Direction::subtract,b}:Step{Value(delta),Direction::add,b};\n\
    \        }\n    };\n    class Transfer {\n        friend class ClampedWalkIndex;\n\
    \        Value capacity_,start_,lo_,hi_;\n\n        Transfer(Value capacity,Value\
    \ start,Value lo,Value hi)\n            :capacity_(capacity),start_(start),lo_(lo),hi_(hi)\
    \ {}\n        Value unchecked(Value x) const {\n            return lo_+std::min(hi_-lo_,x-std::min(start_,x));\n\
    \        }\n    public:\n        static Transfer identity(Value capacity) { return\
    \ Transfer(capacity,0,0,capacity); }\n        Value capacity() const { return\
    \ capacity_; }\n        Bounds image() const { return {lo_,hi_}; }\n        Value\
    \ apply(Value start_value) const {\n            if (start_value>capacity_) throw\
    \ std::out_of_range(\"clamped walk start value\");\n            return unchecked(start_value);\n\
    \        }\n        // Closed interval of inputs giving outputs in the specified\
    \ interval.\n        std::optional<Bounds> preimage(Bounds y) const {\n      \
    \      if (y.lo>y.hi || y.hi>capacity_) throw std::out_of_range(\"clamped walk\
    \ output bounds\");\n            if (y.hi<lo_ || y.lo>hi_) return std::nullopt;\n\
    \            return Bounds{y.lo<=lo_?0:start_+(y.lo-lo_),y.hi>=hi_?capacity_:start_+(y.hi-lo_)};\n\
    \        }\n        // Apply this transfer first, then 'after'.\n        Transfer\
    \ then(const Transfer& after) const {\n            if (capacity_!=after.capacity_)\
    \ throw std::invalid_argument(\"clamped walk capacities\");\n            const\
    \ auto lo=after.unchecked(lo_),hi=after.unchecked(hi_);\n            if (lo==hi)\
    \ return Transfer(capacity_,0,lo,hi);\n            const auto extra=after.start_-std::min(after.start_,lo_);\n\
    \            return Transfer(capacity_,start_+extra,lo,hi);\n        }\n    };\n\
    \    static Transfer single(Value capacity,const Step& step) {\n        const\
    \ auto bounds=step.bounds.value_or(Bounds{0,capacity});\n        if (bounds.lo>bounds.hi\
    \ || bounds.hi>capacity) throw std::out_of_range(\"clamped walk step bounds\"\
    );\n        const auto amount=std::min(step.amount,capacity);\n        const auto\
    \ shift=step.direction==Direction::add?Transfer(capacity,0,amount,capacity)\n\
    \                                                      :Transfer(capacity,amount,0,capacity-amount);\n\
    \        return shift.then(Transfer(capacity,bounds.lo,bounds.lo,bounds.hi));\n\
    \    }\nprivate:\n    struct Compose {\n        Transfer operator()(const Transfer&\
    \ a,const Transfer& b) const { return a.then(b); }\n    };\n    Value capacity_;\n\
    \    SegmentTree<Transfer,Compose> tree_;\n\n    static std::vector<Transfer>\
    \ initial(Value capacity,std::span<const Step> steps) {\n        std::vector<Transfer>\
    \ out;\n        out.reserve(steps.size());\n        for (const auto& step:steps)\
    \ out.push_back(single(capacity,step));\n        return out;\n    }\npublic:\n\
    \    ClampedWalkIndex(Value capacity,std::span<const Step> steps)\n        :capacity_(capacity),tree_(initial(capacity,steps),Transfer::identity(capacity),Compose{})\
    \ {}\n    Value capacity() const { return capacity_; }\n    std::size_t size()\
    \ const { return tree_.size(); }\n    void set(std::size_t i,const Step& step)\
    \ { tree_.set(i,single(capacity_,step)); }\n    Transfer query(std::size_t l,std::size_t\
    \ r) const { return tree_.fold(l,r); }\n    Transfer all() const { return tree_.all_fold();\
    \ }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/data-structure/ClampedWalkIndex.hpp
  requiredBy:
  - tests/daily_clamped_walk.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/ClampedWalkIndex.hpp
layout: document
title: "\u4E0A\u4E0B\u9650\u4ED8\u304D\u52A0\u6E1B\u7B97\u306E\u533A\u9593\u5408\u6210\
  \u3068\u9006\u50CF"
---

区間 $[0,C]$ の整数状態に対し、加減算した直後に指定の上下限へ切り詰める操作列が与えられる。
各操作を更新しながら、指定した途中の区間だけを実行した結果や、
出力が指定範囲内になる入力の範囲を求める。

## API

- `ClampedWalkIndex(capacity,steps)`：最大状態 $C$ と初期操作列。`capacity()`、`size()` は容量と操作数。
- `Step::shift(delta,bounds)`、`Step{amount,direction,bounds}`：符号付き `int64_t` の増分、または `uint64_t` の増減量と `Direction::add` / `Direction::subtract`。上下限の既定値は $[0,C]$。`single(C,step)` は操作一つの写像。
- `set(i,step)`：時刻 $i$ の操作を更新する。
- `query(l,r)`、`all()`：半開区間または全操作を左から適用した `Transfer`。空区間は恒等写像。取得した Transfer は値なので、その後に点更新しても既取得の写像は変わらない。
- `Transfer::identity(C)` は容量 $C$ の恒等写像、`capacity()` で写像の容量を読む。
- `Transfer::apply(x)`、`image()`：状態 $x$ からの出力、または全ての入力で取り得る出力の閉区間。
- `Transfer::preimage({lo,hi})`：その出力閉区間に入る全ての入力の閉区間。妥当な出力区間と実際の出力範囲が交わらない場合は `nullopt`。逆順や容量超えの出力境界は std::out_of_range。
- `Transfer::then(after)`：この写像の後に、同じ全体容量を持つ `after` を適用する。容量が異なれば std::invalid_argument。

座標・容量は `uint64_t`。途中の状態も全体の容量内に収まり、容量自体は点更新で変更できない。
各操作の上下限は $0\le lo\le hi\le C$。加減算は数学上の整数で行ってから切り詰めた値と同じになり、符号なし整数の折り返しは起きない。
容量を超える入力状態、逆向き・範囲外の操作区間、不正な操作の上下限は std::out_of_range。
途中時点の最大値や、初めて上限に達した時刻は返さない。

[ABC196 E](https://atcoder.jp/contests/abc196/tasks/abc196_e) は、状態全体を平行移動して十分大きな容量に収めると、更新なしの全区間合成で解ける。
容量がある在庫・残量のシミュレーションでは、初期値ごとの最終値と、目標範囲に入る初期値を同じ写像から取得できる。

## 計算量

$N$ 操作で構築・領域 $O(N)$、操作変更・区間取得 $O(\log N)$。$N\le1$ の操作と空区間の取得は定数時間。
全区間の取得、写像の合成・適用・逆像の取得は $O(1)$。
最小出力 $A$、最大出力 $B$、立ち上がり位置 $p$ から
$f(x)=A+\min(B-A,\max(0,x-p))$ と表せるため、累積増分の大きな符号付き整数は不要。

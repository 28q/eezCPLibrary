---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/travel_beats.cpp
    title: tests/travel_beats.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-range-chmin-chmax-add-range-sum.test.cpp
    title: verify/verify-yosupo-ds/yosupo-range-chmin-chmax-add-range-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/TravelBeats.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/TravelBeats.hpp
  bundledCode: "#line 2 \"fast/data-structure/TravelBeats.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/TravelBeats.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <climits>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Current statistics and total L1 travel of the same indices throughout\n\
    // the edit history. Only add, chmin, chmax; no assignment shortcut.\nclass TravelBeats\
    \ {\n    using Int = std::int64_t;\n    using Wide = __int128_t;\n\npublic:\n\
    \    struct Stats {\n        int count = 0, low_count = 0, high_count = 0;\n \
    \       Int low = 0, high = 0;\n        Wide sum = 0, travel = 0;\n    };\n\n\
    private:\n    struct Node {\n        Stats s;\n        // Next distinct values\
    \ above low and below high (same if uniform).\n        Int next, prev;\n    };\n\
    \    struct Shift {\n        Wide net = 0, distance = 0;\n        void append(Shift\
    \ d) { net += d.net; distance += d.distance; }\n    };\n    using Action = std::array<Shift,3>;\
    \ // old minimum, middle, maximum\n    enum class Op { add, cap, floor };\n  \
    \  int n_ = 0;\n    std::uint32_t edits_ = 0;\n    std::vector<Node> node_;\n\
    \    std::vector<Action> pending_;\n\n    static Stats join(const Stats& a, const\
    \ Stats& b) {\n        if (!a.count) return b;\n        if (!b.count) return a;\n\
    \        Stats t;\n        t.count = a.count + b.count;\n        t.low = std::min(a.low,\
    \ b.low);\n        t.high = std::max(a.high, b.high);\n        t.low_count = (a.low\
    \ == t.low ? a.low_count : 0) + (b.low == t.low ? b.low_count : 0);\n        t.high_count\
    \ = (a.high == t.high ? a.high_count : 0) + (b.high == t.high ? b.high_count :\
    \ 0);\n        t.sum = a.sum+b.sum;\n        t.travel = a.travel+b.travel;\n \
    \       return t;\n    }\n    void pull(int i, int j) {\n        auto& t = node_[i];\n\
    \        const auto& a = node_[i+1];\n        const auto& b = node_[j];\n    \
    \    t.s = join(a.s,b.s);\n        t.next = t.s.high;\n        t.prev = t.s.low;\n\
    \        for (const auto* p : {&a,&b}) {\n            Int x = p->s.low > t.s.low\
    \ ? p->s.low : p->next;\n            Int y = p->s.high < t.s.high ? p->s.high\
    \ : p->prev;\n            if (x > t.s.low) t.next = std::min(t.next,x);\n    \
    \        if (y < t.s.high) t.prev = std::max(t.prev,y);\n        }\n    }\n  \
    \  void build(int i, int l, int r, const std::vector<Int>& a) {\n        if (l+1\
    \ == r) {\n            node_[i] = {{1,1,1,a[l],a[l],a[l],0}, a[l],a[l]};\n   \
    \         return;\n        }\n        const int m = (l+r)/2, j = i+2*(m-l);\n\
    \        build(i+1,l,m,a); build(j,m,r,a);\n        pull(i,j);\n    }\n\n    //\
    \ Lazy actions never merge distinct ranks. A child's middle values\n    // must\
    \ also be strictly between the parent's extrema.\n    void apply(int i, int p,\
    \ const Action& a) {\n        auto& t = node_[i];\n        auto& s = t.s;\n  \
    \      int high = s.low == s.high ? 0 : s.high_count;\n        const int num[3]\
    \ = {s.low_count,s.count-s.low_count-high,high};\n        for (int k = 0; k <\
    \ 3; ++k) if (num[k]) {\n            s.sum += a[k].net*num[k];\n            s.travel\
    \ += a[k].distance*num[k];\n            if (s.count > 1) pending_[p][k].append(a[k]);\n\
    \        }\n        auto move = [&](Int x) {\n            int k = x == s.low ?\
    \ 0 : x == s.high ? 2 : 1;\n            return Int(Wide(x)+a[k].net);\n      \
    \  };\n        t.next = move(t.next);\n        t.prev = move(t.prev);\n      \
    \  const Int high_value = move(s.high);\n        s.low = move(s.low);\n      \
    \  s.high = high_value;\n    }\n    // Compact preorder: internal nodes have their\
    \ own array without leaves.\n    void push(int i, int p, int j, int q) {\n   \
    \     auto& a = pending_[p];\n        if (!(a[0].distance || a[1].distance ||\
    \ a[2].distance)) return;\n        const Int lo = std::min(node_[i+1].s.low,node_[j].s.low);\n\
    \        const Int hi = std::max(node_[i+1].s.high,node_[j].s.high);\n       \
    \ auto sub = [&](Int x) { return a[x == lo ? 0 : x == hi ? 2 : 1]; };\n      \
    \  auto send = [&](int child, int tag) {\n            const auto& s = node_[child].s;\n\
    \            Action z{sub(s.low),a[1],sub(s.high)};\n            apply(child,tag,z);\n\
    \        };\n        send(i+1,p+1);\n        send(j,q);\n        a = {};\n   \
    \ }\n    void change(int i,int p,int l,int r,int u,int v,Op op,Int x) {\n    \
    \    const auto& t = node_[i];\n        const auto& s = t.s;\n        if ((op\
    \ == Op::cap && x >= s.high) || (op == Op::floor && x <= s.low)) return;\n   \
    \     if (u <= l && r <= v) {\n            Action a{};\n            if (op ==\
    \ Op::add) {\n                a.fill({x, x < 0 ? -Wide(x) : Wide(x)});\n     \
    \       } else if (op == Op::cap && (s.low == s.high || x > t.prev)) {\n     \
    \           a[s.low == s.high ? 0 : 2] = {Wide(x)-s.high, Wide(s.high)-x};\n \
    \           } else if (op == Op::floor && (s.low == s.high || x < t.next)) {\n\
    \                a[0] = {Wide(x)-s.low, Wide(x)-s.low};\n            } else {\n\
    \                descend(i,p,l,r,u,v,op,x);\n                return;\n       \
    \     }\n            apply(i,p,a);\n            return;\n        }\n        descend(i,p,l,r,u,v,op,x);\n\
    \    }\n    void descend(int i,int p,int l,int r,int u,int v,Op op,Int x) {\n\
    \        int m = (l+r)/2, j = i+2*(m-l), q = p+(m-l);\n        push(i,p,j,q);\n\
    \        if (u < m) change(i+1,p+1,l,m,u,v,op,x);\n        if (m < v) change(j,q,m,r,u,v,op,x);\n\
    \        pull(i,j);\n    }\n    Stats read(int i,int p,int l,int r,int u,int v)\
    \ {\n        if (u <= l && r <= v) return node_[i].s;\n        int m = (l+r)/2,\
    \ j = i+2*(m-l), q = p+(m-l);\n        push(i,p,j,q);\n        if (v <= m) return\
    \ read(i+1,p+1,l,m,u,v);\n        if (m <= u) return read(j,q,m,r,u,v);\n    \
    \    return join(read(i+1,p+1,l,m,u,v),read(j,q,m,r,u,v));\n    }\n    void bounds(int\
    \ l, int r) const {\n        if (l < 0 || l > r || r > n_) throw std::out_of_range(\"\
    TravelBeats range\");\n    }\n    void update(int l,int r,Op op,Int x) {\n   \
    \     bounds(l,r);\n        if (l == r) return;\n        if (edits_ == std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"TravelBeats edit count\");\n        if\
    \ (op == Op::add) {\n            auto s = read(0,0,0,n_,l,r);\n            if\
    \ (Wide(s.high)+x > std::numeric_limits<Int>::max() ||\n                Wide(s.low)+x\
    \ < std::numeric_limits<Int>::min())\n                throw std::overflow_error(\"\
    TravelBeats addition\");\n        }\n        change(0,0,0,n_,l,r,op,x);\n    \
    \    ++edits_;\n    }\n\npublic:\n    explicit TravelBeats(const std::vector<Int>&\
    \ a) {\n        if (a.size() > INT_MAX/2) throw std::length_error(\"TravelBeats\
    \ size\");\n        n_ = int(a.size());\n        if (n_) {\n            node_.resize(2*n_-1);\n\
    \            pending_.resize(n_-1);\n            build(0,0,n_,a);\n        }\n\
    \    }\n    int size() const { return n_; }\n    void add(int l,int r,Int x) {\
    \ update(l,r,Op::add,x); }\n    void chmin(int l,int r,Int x) { update(l,r,Op::cap,x);\
    \ }\n    void chmax(int l,int r,Int x) { update(l,r,Op::floor,x); }\n    Stats\
    \ stats(int l,int r) {\n        bounds(l,r);\n        return l == r ? Stats{}\
    \ : read(0,0,0,n_,l,r);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/TravelBeats.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/TravelBeats.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <climits>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Current statistics and total L1 travel of the same indices throughout\n\
    // the edit history. Only add, chmin, chmax; no assignment shortcut.\nclass TravelBeats\
    \ {\n    using Int = std::int64_t;\n    using Wide = __int128_t;\n\npublic:\n\
    \    struct Stats {\n        int count = 0, low_count = 0, high_count = 0;\n \
    \       Int low = 0, high = 0;\n        Wide sum = 0, travel = 0;\n    };\n\n\
    private:\n    struct Node {\n        Stats s;\n        // Next distinct values\
    \ above low and below high (same if uniform).\n        Int next, prev;\n    };\n\
    \    struct Shift {\n        Wide net = 0, distance = 0;\n        void append(Shift\
    \ d) { net += d.net; distance += d.distance; }\n    };\n    using Action = std::array<Shift,3>;\
    \ // old minimum, middle, maximum\n    enum class Op { add, cap, floor };\n  \
    \  int n_ = 0;\n    std::uint32_t edits_ = 0;\n    std::vector<Node> node_;\n\
    \    std::vector<Action> pending_;\n\n    static Stats join(const Stats& a, const\
    \ Stats& b) {\n        if (!a.count) return b;\n        if (!b.count) return a;\n\
    \        Stats t;\n        t.count = a.count + b.count;\n        t.low = std::min(a.low,\
    \ b.low);\n        t.high = std::max(a.high, b.high);\n        t.low_count = (a.low\
    \ == t.low ? a.low_count : 0) + (b.low == t.low ? b.low_count : 0);\n        t.high_count\
    \ = (a.high == t.high ? a.high_count : 0) + (b.high == t.high ? b.high_count :\
    \ 0);\n        t.sum = a.sum+b.sum;\n        t.travel = a.travel+b.travel;\n \
    \       return t;\n    }\n    void pull(int i, int j) {\n        auto& t = node_[i];\n\
    \        const auto& a = node_[i+1];\n        const auto& b = node_[j];\n    \
    \    t.s = join(a.s,b.s);\n        t.next = t.s.high;\n        t.prev = t.s.low;\n\
    \        for (const auto* p : {&a,&b}) {\n            Int x = p->s.low > t.s.low\
    \ ? p->s.low : p->next;\n            Int y = p->s.high < t.s.high ? p->s.high\
    \ : p->prev;\n            if (x > t.s.low) t.next = std::min(t.next,x);\n    \
    \        if (y < t.s.high) t.prev = std::max(t.prev,y);\n        }\n    }\n  \
    \  void build(int i, int l, int r, const std::vector<Int>& a) {\n        if (l+1\
    \ == r) {\n            node_[i] = {{1,1,1,a[l],a[l],a[l],0}, a[l],a[l]};\n   \
    \         return;\n        }\n        const int m = (l+r)/2, j = i+2*(m-l);\n\
    \        build(i+1,l,m,a); build(j,m,r,a);\n        pull(i,j);\n    }\n\n    //\
    \ Lazy actions never merge distinct ranks. A child's middle values\n    // must\
    \ also be strictly between the parent's extrema.\n    void apply(int i, int p,\
    \ const Action& a) {\n        auto& t = node_[i];\n        auto& s = t.s;\n  \
    \      int high = s.low == s.high ? 0 : s.high_count;\n        const int num[3]\
    \ = {s.low_count,s.count-s.low_count-high,high};\n        for (int k = 0; k <\
    \ 3; ++k) if (num[k]) {\n            s.sum += a[k].net*num[k];\n            s.travel\
    \ += a[k].distance*num[k];\n            if (s.count > 1) pending_[p][k].append(a[k]);\n\
    \        }\n        auto move = [&](Int x) {\n            int k = x == s.low ?\
    \ 0 : x == s.high ? 2 : 1;\n            return Int(Wide(x)+a[k].net);\n      \
    \  };\n        t.next = move(t.next);\n        t.prev = move(t.prev);\n      \
    \  const Int high_value = move(s.high);\n        s.low = move(s.low);\n      \
    \  s.high = high_value;\n    }\n    // Compact preorder: internal nodes have their\
    \ own array without leaves.\n    void push(int i, int p, int j, int q) {\n   \
    \     auto& a = pending_[p];\n        if (!(a[0].distance || a[1].distance ||\
    \ a[2].distance)) return;\n        const Int lo = std::min(node_[i+1].s.low,node_[j].s.low);\n\
    \        const Int hi = std::max(node_[i+1].s.high,node_[j].s.high);\n       \
    \ auto sub = [&](Int x) { return a[x == lo ? 0 : x == hi ? 2 : 1]; };\n      \
    \  auto send = [&](int child, int tag) {\n            const auto& s = node_[child].s;\n\
    \            Action z{sub(s.low),a[1],sub(s.high)};\n            apply(child,tag,z);\n\
    \        };\n        send(i+1,p+1);\n        send(j,q);\n        a = {};\n   \
    \ }\n    void change(int i,int p,int l,int r,int u,int v,Op op,Int x) {\n    \
    \    const auto& t = node_[i];\n        const auto& s = t.s;\n        if ((op\
    \ == Op::cap && x >= s.high) || (op == Op::floor && x <= s.low)) return;\n   \
    \     if (u <= l && r <= v) {\n            Action a{};\n            if (op ==\
    \ Op::add) {\n                a.fill({x, x < 0 ? -Wide(x) : Wide(x)});\n     \
    \       } else if (op == Op::cap && (s.low == s.high || x > t.prev)) {\n     \
    \           a[s.low == s.high ? 0 : 2] = {Wide(x)-s.high, Wide(s.high)-x};\n \
    \           } else if (op == Op::floor && (s.low == s.high || x < t.next)) {\n\
    \                a[0] = {Wide(x)-s.low, Wide(x)-s.low};\n            } else {\n\
    \                descend(i,p,l,r,u,v,op,x);\n                return;\n       \
    \     }\n            apply(i,p,a);\n            return;\n        }\n        descend(i,p,l,r,u,v,op,x);\n\
    \    }\n    void descend(int i,int p,int l,int r,int u,int v,Op op,Int x) {\n\
    \        int m = (l+r)/2, j = i+2*(m-l), q = p+(m-l);\n        push(i,p,j,q);\n\
    \        if (u < m) change(i+1,p+1,l,m,u,v,op,x);\n        if (m < v) change(j,q,m,r,u,v,op,x);\n\
    \        pull(i,j);\n    }\n    Stats read(int i,int p,int l,int r,int u,int v)\
    \ {\n        if (u <= l && r <= v) return node_[i].s;\n        int m = (l+r)/2,\
    \ j = i+2*(m-l), q = p+(m-l);\n        push(i,p,j,q);\n        if (v <= m) return\
    \ read(i+1,p+1,l,m,u,v);\n        if (m <= u) return read(j,q,m,r,u,v);\n    \
    \    return join(read(i+1,p+1,l,m,u,v),read(j,q,m,r,u,v));\n    }\n    void bounds(int\
    \ l, int r) const {\n        if (l < 0 || l > r || r > n_) throw std::out_of_range(\"\
    TravelBeats range\");\n    }\n    void update(int l,int r,Op op,Int x) {\n   \
    \     bounds(l,r);\n        if (l == r) return;\n        if (edits_ == std::numeric_limits<std::uint32_t>::max())\n\
    \            throw std::length_error(\"TravelBeats edit count\");\n        if\
    \ (op == Op::add) {\n            auto s = read(0,0,0,n_,l,r);\n            if\
    \ (Wide(s.high)+x > std::numeric_limits<Int>::max() ||\n                Wide(s.low)+x\
    \ < std::numeric_limits<Int>::min())\n                throw std::overflow_error(\"\
    TravelBeats addition\");\n        }\n        change(0,0,0,n_,l,r,op,x);\n    \
    \    ++edits_;\n    }\n\npublic:\n    explicit TravelBeats(const std::vector<Int>&\
    \ a) {\n        if (a.size() > INT_MAX/2) throw std::length_error(\"TravelBeats\
    \ size\");\n        n_ = int(a.size());\n        if (n_) {\n            node_.resize(2*n_-1);\n\
    \            pending_.resize(n_-1);\n            build(0,0,n_,a);\n        }\n\
    \    }\n    int size() const { return n_; }\n    void add(int l,int r,Int x) {\
    \ update(l,r,Op::add,x); }\n    void chmin(int l,int r,Int x) { update(l,r,Op::cap,x);\
    \ }\n    void chmax(int l,int r,Int x) { update(l,r,Op::floor,x); }\n    Stats\
    \ stats(int l,int r) {\n        bounds(l,r);\n        return l == r ? Stats{}\
    \ : read(0,0,0,n_,l,r);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/TravelBeats.hpp
  requiredBy:
  - tests/travel_beats.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-range-chmin-chmax-add-range-sum.test.cpp
documentation_of: fast/data-structure/TravelBeats.hpp
layout: document
title: "\u533A\u9593\u52A0\u7B97\u30FBchmin\u30FBchmax \u3068\u66F4\u65B0\u6642\u306E\
  \u7D2F\u7A4D\u7D76\u5BFE\u5DEE"
---

区間加算・上下からの切り詰めを続けながら、現在の区間統計と、各添字の値が初期状態からこれまでに動いた距離の合計を得る。終点の差だけでなく、往復した変化も加算する。

## API

`eez::fast::TravelBeats(initial)`。配列要素と更新値は `std::int64_t`。すべて 0-index 半開区間 $$[l,r)$$。

- `size()` は長さ、`add(l,r,x)` は加算、`chmin(l,r,x)`・`chmax(l,r,x)` はそれぞれ上限・下限への切り詰め。
- `stats(l,r)` は `count`、最小・最大 `low/high`、各出現数 `low_count/high_count`、現在の和 `sum` と累積移動量 `travel`。移動量は各更新ごとに $$\sum_{i\in[l,r)} \lvert a_i^{new}-a_i^{old}\rvert$$ を同じ添字に蓄積したもの。要素の並べ替えや添字の挿入・削除はしない。
- 空区間の更新は何もせず、空区間の統計は全て 0。区間不正は例外。現在値を符号付き 64 bit で表せなくなる加算は `std::overflow_error`（値・履歴は変えない）。長さは `INT_MAX/2`、非空の更新回数は $$2^{32}-1$$ 以下（超過すると `std::length_error`）。
- 和・履歴および途中の差分は符号付き 128 bit。1 添字・1 更新の移動は最大 $$2^{64}-1$$ なので全体の履歴は $$2^{126}$$ 未満。

```cpp
#include "fast/data-structure/TravelBeats.hpp"
#include <cassert>
int main(){
    eez::fast::TravelBeats seq({0,5});
    seq.add(0,2,2);   // [2,7]、移動量 +4
    seq.chmin(0,2,5); // [2,5]、移動量 +2
    seq.add(0,1,-2);  // 初期値に戻るが、移動量 +2
    auto s=seq.stats(0,2);
    assert(s.sum==5 && s.travel==8 && s.low==0 && s.high==5);
}
```

## 仕組みと計算量

Segment Tree Beats の各ノードに、最小・第二最小・第二最大・最大と出現数を持たせる。現在の第二最大より**狭義に大きい**上限なら最大値のグループだけを変更できる。下限は対称。等号でグループが併合されるときは子へ下り、極値の個数を決め直す。

遅延作用は古い最小・中間・最大の各グループについて、**正味変化**と**移動距離**を別に保持する。ノードで処理を保留できる間は異なるレベルの厳密な順序が保たれるため、グループの所属が変わらない。それぞれの作用を足し合わせ、親から子へ下ろす際は子の極値が親のどのグループに当たるかで振り分ける。移動距離は正味変化の絶対値ではなく、各操作の変化の絶対値の和を人数倍する。

上限更新で全被覆ノードを一度で処理できない場合、その部分木内で第二最大の葉から上がって初めて最大値に達する辺を選ぶ。この親と子の最大値の厳密な差は、両方が同じ上限に切り詰められるので消える。同じ辺は一更新で高々木の深さ分の祖先に対応する。下限更新では最小値の厳密差が同様に消える。全被覆の単調な作用は内部に新しい厳密差を作らず、新たに差が生まれるのは更新境界の部分被覆ノード周辺の $$O(\log n)$$ 辺だけ。初期 $$O(n)$$ 本も含め、$$q$$ 更新合計は $$O(n\log n+q\log^2 n)$$。単一更新の最悪時間を対数とは保証しない。構築とメモリは $$O(n)$$、統計は $$O(\log n)$$。

## 実測と verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。混合更新と統計、8 要素×3 万回では本実装 6.58 ms、直接走査 1.70 ms。4,000 要素×6,000 回では 12.75 ms 対 20.84 ms、全統計が一致。20 万要素×20 万回の混合では 1.137 秒、独立照合込み約 55 MiB（約 260 添字を197更新ごとにサンプル照合）。第二極値に一致する切り詰めで二つの半区間の値を繰り返し併合すると 0.661 秒、全照会の和・移動量が閉形式と一致した。

加算のみなら通常の遅延セグ木で和と移動量を管理できる。20 万要素×20 万回で本実装 2.16 秒に対し専用 0.850 秒、全件一致。[Library Checker: Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) の公式 33 ケースをローカル照合。公式が確認するのは現在和のみ。その他の統計と履歴は独立走査で検証する。

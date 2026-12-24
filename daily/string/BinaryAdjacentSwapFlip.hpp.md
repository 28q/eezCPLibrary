---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/binary_adjacent_swap_flip.cpp
    title: benchmarks/binary_adjacent_swap_flip.cpp
  - icon: ':warning:'
    path: tests/daily_binary_adjacent_swap_flip.cpp
    title: tests/daily_binary_adjacent_swap_flip.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/BinaryAdjacentSwapFlip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryAdjacentSwapFlip.hpp
  bundledCode: "#line 2 \"daily/string/BinaryAdjacentSwapFlip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BinaryAdjacentSwapFlip.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BinaryAdjacentSwapFlipPlan\
    \ {\n    struct Slide { std::size_t from, to; }; // slide this one through neighboring\
    \ zeroes\n    std::uint64_t cost = 0;\n    // Execute in this order: turn_off,\
    \ slides in recorded order, turn_on.\n    std::vector<std::size_t> turn_off, turn_on;\n\
    \    std::vector<Slide> slides;\n};\n\nnamespace binary_adjacent_swap_flip_detail\
    \ {\nusing U = std::uint64_t;\nusing I = std::int64_t;\ninline int delta(char\
    \ p, char q) { return (p=='1')-(q=='1'); }\ninline U mag(I x) { return x<0 ? U{0}-static_cast<U>(x)\
    \ : static_cast<U>(x); }\ninline void pay(U& sum, U units, U price) {\n    if\
    \ (price && units > (std::numeric_limits<U>::max()-sum)/price)\n        throw\
    \ std::overflow_error(\"optimal binary swap/flip cost exceeds uint64_t\");\n \
    \   sum += units*price;\n}\n\nstruct Mass {\n    U lo=0;\n    unsigned hi=0; //\
    \ at most 3: total slope mass never exceeds 2*A+2*B\n    void add(U x) { const\
    \ U old=lo; lo+=x; hi+=lo<old; }\n    void sub(U x) { hi-=lo<x; lo-=x; } // precondition:\
    \ total >= x\n};\nstruct Slopes {\n    std::deque<Mass> bucket{Mass{}};\n    I\
    \ first=0,last=0;\n    explicit Slopes(U b) { bucket.front().add(b); bucket.front().add(b);\
    \ }\n    void insert(I c,U a) {\n        // The previous c still has positive\
    \ mass. The new c differs by at\n        // most one: the active coordinates form\
    \ a contiguous interval.\n        if (c<first) { --first;bucket.emplace_front();\
    \ }\n        if (c>last) { ++last;bucket.emplace_back(); }\n        auto& m=bucket[static_cast<std::size_t>(c-first)];\n\
    \        m.add(a);m.add(a);\n    }\n    template<bool Left> I trim(U amount) {\n\
    \        for (;;) {\n            auto& m=Left?bucket.front():bucket.back();\n\
    \            I key=Left?first:last;\n            if (m.hi || m.lo>amount) { m.sub(amount);return\
    \ key; }\n            amount-=m.lo;\n            if constexpr (Left) { bucket.pop_front();++first;\
    \ }\n            else { bucket.pop_back();--last; }\n            if (!amount)return\
    \ key;\n        }\n    }\n};\n\ninline void slides(BinaryAdjacentSwapFlipPlan&\
    \ h,std::string_view p,std::string_view q) {\n    std::vector<std::size_t> from,\
    \ to;\n    std::size_t off=0,on=0;\n    for (std::size_t i=0;i<p.size();++i) {\n\
    \        if (off<h.turn_off.size() && h.turn_off[off]==i) ++off;\n        else\
    \ if (p[i]=='1') from.push_back(i);\n        if (on<h.turn_on.size() && h.turn_on[on]==i)\
    \ ++on;\n        else if (q[i]=='1') to.push_back(i);\n    }\n    // Match surviving\
    \ ones by rank, without crossing. Complete all left\n    // movers from left to\
    \ right, then all right movers from right to left.\n    for (std::size_t j=0;j<from.size();++j)\n\
    \        if (from[j]>to[j]) h.slides.push_back({from[j],to[j]});\n    for (std::size_t\
    \ j=from.size();j--;)\n        if (from[j]<to[j]) h.slides.push_back({from[j],to[j]});\n\
    }\n\ntemplate<bool Witness>\nstd::optional<BinaryAdjacentSwapFlipPlan> solve(std::string_view\
    \ p, std::string_view q,U a,U b) {\n    const auto n=p.size();\n    if (n!=q.size())\
    \ return std::nullopt;\n    if (n>static_cast<U>(std::numeric_limits<I>::max()))\n\
    \        throw std::length_error(\"binary string exceeds signed coordinate range\"\
    );\n    I imbalance=0;\n    std::size_t mismatch=0;\n    for (std::size_t i=0;i<n;++i)\
    \ {\n        if ((p[i]!='0' && p[i]!='1') || (q[i]!='0' && q[i]!='1')) return\
    \ std::nullopt;\n        imbalance+=delta(p[i],q[i]); mismatch+=p[i]!=q[i];\n\
    \    }\n    BinaryAdjacentSwapFlipPlan h;\n    if (!mismatch) return h;\n    if\
    \ (a/2>=b) { // one swap can be replaced by two flips\n        pay(h.cost,mismatch,b);\n\
    \        if constexpr (Witness)\n            for (std::size_t i=0;i<n;++i) if\
    \ (p[i]!=q[i])\n                (p[i]=='1' ? h.turn_off : h.turn_on).push_back(i);\n\
    \        return h;\n    }\n    if (!a) {\n        pay(h.cost,mag(imbalance),b);\n\
    \        if constexpr (Witness) {\n            for (std::size_t i=0;i<n && imbalance;++i)\
    \ {\n                if (imbalance>0 && delta(p[i],q[i])==1) { h.turn_off.push_back(i);\
    \ --imbalance; }\n                if (imbalance<0 && delta(p[i],q[i])==-1) { h.turn_on.push_back(i);\
    \ ++imbalance; }\n            }\n            slides(h,p,q);\n        }\n     \
    \   return h;\n    }\n\n    // c_i = prefix source-minus-target. Let y_i be the\
    \ cumulative net\n    // deletions. With endpoints y_-1=0,y_(n-1)=c_(n-1), minimize\n\
    \    // a*sum_{i<n-1}|c_i-y_i| + b*sum_i|y_i-y_(i-1)|.\n    std::vector<std::pair<I,I>>\
    \ bounds; bounds.reserve(n-1);\n    Slopes mass(b);\n    I c=0;\n    for (std::size_t\
    \ i=0;i+1<n;++i) {\n        c+=delta(p[i],q[i]);\n        mass.insert(c,a);\n\
    \        const auto low=mass.trim<true>(a), high=mass.trim<false>(a);\n      \
    \  bounds.emplace_back(low,high);\n    }\n    std::vector<I> z;\n    if constexpr\
    \ (Witness) z.resize(n);\n    I y=imbalance; c=imbalance;\n    for (std::size_t\
    \ i=n;i--;) {\n        const I prev=i ? std::clamp(y,bounds[i-1].first,bounds[i-1].second)\
    \ : 0;\n        pay(h.cost,mag(y-prev),b);\n        pay(h.cost,mag(c-y),a); //\
    \ final edge is zero\n        if constexpr (Witness) z[i]=y-prev;\n        y=prev;\
    \ c-=delta(p[i],q[i]);\n    }\n    if constexpr (Witness) {\n        // Sorted\
    \ real and virtual supply/demand endpoints. n is virtual:\n        // same ordering\
    \ as the position where the sentinel is inserted.\n        // Sum of virtual multiplicities\
    \ <= mismatch since b>0 and flipping\n        // all mismatches costs b*mismatch.\n\
    \        std::vector<std::size_t> supply,demand;\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            const auto d=delta(p[i],q[i]);\n            if (d>0) supply.push_back(i);\n\
    \            if (d<0) demand.push_back(i);\n            auto& virt=z[i]>0?demand:supply;\n\
    \            virt.insert(virt.end(),static_cast<std::size_t>(mag(z[i])),n);\n\
    \        }\n        for (std::size_t j=0;j<supply.size();++j) {\n            if\
    \ (supply[j]!=n && demand[j]==n) h.turn_off.push_back(supply[j]);\n          \
    \  if (supply[j]==n && demand[j]!=n) h.turn_on.push_back(demand[j]);\n       \
    \ }\n        slides(h,p,q);\n    }\n    return h;\n}\n} // namespace binary_adjacent_swap_flip_detail\n\
    \ninline std::optional<std::uint64_t> binary_adjacent_swap_flip_cost(\n      \
    \  std::string_view p,std::string_view q,std::uint64_t swap_price,std::uint64_t\
    \ flip_price) {\n    auto h=binary_adjacent_swap_flip_detail::solve<false>(p,q,swap_price,flip_price);\n\
    \    if (!h) return std::nullopt;\n    return h->cost;\n}\ninline std::optional<BinaryAdjacentSwapFlipPlan>\
    \ binary_adjacent_swap_flip_plan(\n        std::string_view p,std::string_view\
    \ q,std::uint64_t swap_price,std::uint64_t flip_price) {\n    return binary_adjacent_swap_flip_detail::solve<true>(p,q,swap_price,flip_price);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryAdjacentSwapFlip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/BinaryAdjacentSwapFlip.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <deque>\n\
    #include <limits>\n#include <optional>\n#include <stdexcept>\n#include <string_view>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct BinaryAdjacentSwapFlipPlan\
    \ {\n    struct Slide { std::size_t from, to; }; // slide this one through neighboring\
    \ zeroes\n    std::uint64_t cost = 0;\n    // Execute in this order: turn_off,\
    \ slides in recorded order, turn_on.\n    std::vector<std::size_t> turn_off, turn_on;\n\
    \    std::vector<Slide> slides;\n};\n\nnamespace binary_adjacent_swap_flip_detail\
    \ {\nusing U = std::uint64_t;\nusing I = std::int64_t;\ninline int delta(char\
    \ p, char q) { return (p=='1')-(q=='1'); }\ninline U mag(I x) { return x<0 ? U{0}-static_cast<U>(x)\
    \ : static_cast<U>(x); }\ninline void pay(U& sum, U units, U price) {\n    if\
    \ (price && units > (std::numeric_limits<U>::max()-sum)/price)\n        throw\
    \ std::overflow_error(\"optimal binary swap/flip cost exceeds uint64_t\");\n \
    \   sum += units*price;\n}\n\nstruct Mass {\n    U lo=0;\n    unsigned hi=0; //\
    \ at most 3: total slope mass never exceeds 2*A+2*B\n    void add(U x) { const\
    \ U old=lo; lo+=x; hi+=lo<old; }\n    void sub(U x) { hi-=lo<x; lo-=x; } // precondition:\
    \ total >= x\n};\nstruct Slopes {\n    std::deque<Mass> bucket{Mass{}};\n    I\
    \ first=0,last=0;\n    explicit Slopes(U b) { bucket.front().add(b); bucket.front().add(b);\
    \ }\n    void insert(I c,U a) {\n        // The previous c still has positive\
    \ mass. The new c differs by at\n        // most one: the active coordinates form\
    \ a contiguous interval.\n        if (c<first) { --first;bucket.emplace_front();\
    \ }\n        if (c>last) { ++last;bucket.emplace_back(); }\n        auto& m=bucket[static_cast<std::size_t>(c-first)];\n\
    \        m.add(a);m.add(a);\n    }\n    template<bool Left> I trim(U amount) {\n\
    \        for (;;) {\n            auto& m=Left?bucket.front():bucket.back();\n\
    \            I key=Left?first:last;\n            if (m.hi || m.lo>amount) { m.sub(amount);return\
    \ key; }\n            amount-=m.lo;\n            if constexpr (Left) { bucket.pop_front();++first;\
    \ }\n            else { bucket.pop_back();--last; }\n            if (!amount)return\
    \ key;\n        }\n    }\n};\n\ninline void slides(BinaryAdjacentSwapFlipPlan&\
    \ h,std::string_view p,std::string_view q) {\n    std::vector<std::size_t> from,\
    \ to;\n    std::size_t off=0,on=0;\n    for (std::size_t i=0;i<p.size();++i) {\n\
    \        if (off<h.turn_off.size() && h.turn_off[off]==i) ++off;\n        else\
    \ if (p[i]=='1') from.push_back(i);\n        if (on<h.turn_on.size() && h.turn_on[on]==i)\
    \ ++on;\n        else if (q[i]=='1') to.push_back(i);\n    }\n    // Match surviving\
    \ ones by rank, without crossing. Complete all left\n    // movers from left to\
    \ right, then all right movers from right to left.\n    for (std::size_t j=0;j<from.size();++j)\n\
    \        if (from[j]>to[j]) h.slides.push_back({from[j],to[j]});\n    for (std::size_t\
    \ j=from.size();j--;)\n        if (from[j]<to[j]) h.slides.push_back({from[j],to[j]});\n\
    }\n\ntemplate<bool Witness>\nstd::optional<BinaryAdjacentSwapFlipPlan> solve(std::string_view\
    \ p, std::string_view q,U a,U b) {\n    const auto n=p.size();\n    if (n!=q.size())\
    \ return std::nullopt;\n    if (n>static_cast<U>(std::numeric_limits<I>::max()))\n\
    \        throw std::length_error(\"binary string exceeds signed coordinate range\"\
    );\n    I imbalance=0;\n    std::size_t mismatch=0;\n    for (std::size_t i=0;i<n;++i)\
    \ {\n        if ((p[i]!='0' && p[i]!='1') || (q[i]!='0' && q[i]!='1')) return\
    \ std::nullopt;\n        imbalance+=delta(p[i],q[i]); mismatch+=p[i]!=q[i];\n\
    \    }\n    BinaryAdjacentSwapFlipPlan h;\n    if (!mismatch) return h;\n    if\
    \ (a/2>=b) { // one swap can be replaced by two flips\n        pay(h.cost,mismatch,b);\n\
    \        if constexpr (Witness)\n            for (std::size_t i=0;i<n;++i) if\
    \ (p[i]!=q[i])\n                (p[i]=='1' ? h.turn_off : h.turn_on).push_back(i);\n\
    \        return h;\n    }\n    if (!a) {\n        pay(h.cost,mag(imbalance),b);\n\
    \        if constexpr (Witness) {\n            for (std::size_t i=0;i<n && imbalance;++i)\
    \ {\n                if (imbalance>0 && delta(p[i],q[i])==1) { h.turn_off.push_back(i);\
    \ --imbalance; }\n                if (imbalance<0 && delta(p[i],q[i])==-1) { h.turn_on.push_back(i);\
    \ ++imbalance; }\n            }\n            slides(h,p,q);\n        }\n     \
    \   return h;\n    }\n\n    // c_i = prefix source-minus-target. Let y_i be the\
    \ cumulative net\n    // deletions. With endpoints y_-1=0,y_(n-1)=c_(n-1), minimize\n\
    \    // a*sum_{i<n-1}|c_i-y_i| + b*sum_i|y_i-y_(i-1)|.\n    std::vector<std::pair<I,I>>\
    \ bounds; bounds.reserve(n-1);\n    Slopes mass(b);\n    I c=0;\n    for (std::size_t\
    \ i=0;i+1<n;++i) {\n        c+=delta(p[i],q[i]);\n        mass.insert(c,a);\n\
    \        const auto low=mass.trim<true>(a), high=mass.trim<false>(a);\n      \
    \  bounds.emplace_back(low,high);\n    }\n    std::vector<I> z;\n    if constexpr\
    \ (Witness) z.resize(n);\n    I y=imbalance; c=imbalance;\n    for (std::size_t\
    \ i=n;i--;) {\n        const I prev=i ? std::clamp(y,bounds[i-1].first,bounds[i-1].second)\
    \ : 0;\n        pay(h.cost,mag(y-prev),b);\n        pay(h.cost,mag(c-y),a); //\
    \ final edge is zero\n        if constexpr (Witness) z[i]=y-prev;\n        y=prev;\
    \ c-=delta(p[i],q[i]);\n    }\n    if constexpr (Witness) {\n        // Sorted\
    \ real and virtual supply/demand endpoints. n is virtual:\n        // same ordering\
    \ as the position where the sentinel is inserted.\n        // Sum of virtual multiplicities\
    \ <= mismatch since b>0 and flipping\n        // all mismatches costs b*mismatch.\n\
    \        std::vector<std::size_t> supply,demand;\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            const auto d=delta(p[i],q[i]);\n            if (d>0) supply.push_back(i);\n\
    \            if (d<0) demand.push_back(i);\n            auto& virt=z[i]>0?demand:supply;\n\
    \            virt.insert(virt.end(),static_cast<std::size_t>(mag(z[i])),n);\n\
    \        }\n        for (std::size_t j=0;j<supply.size();++j) {\n            if\
    \ (supply[j]!=n && demand[j]==n) h.turn_off.push_back(supply[j]);\n          \
    \  if (supply[j]==n && demand[j]!=n) h.turn_on.push_back(demand[j]);\n       \
    \ }\n        slides(h,p,q);\n    }\n    return h;\n}\n} // namespace binary_adjacent_swap_flip_detail\n\
    \ninline std::optional<std::uint64_t> binary_adjacent_swap_flip_cost(\n      \
    \  std::string_view p,std::string_view q,std::uint64_t swap_price,std::uint64_t\
    \ flip_price) {\n    auto h=binary_adjacent_swap_flip_detail::solve<false>(p,q,swap_price,flip_price);\n\
    \    if (!h) return std::nullopt;\n    return h->cost;\n}\ninline std::optional<BinaryAdjacentSwapFlipPlan>\
    \ binary_adjacent_swap_flip_plan(\n        std::string_view p,std::string_view\
    \ q,std::uint64_t swap_price,std::uint64_t flip_price) {\n    return binary_adjacent_swap_flip_detail::solve<true>(p,q,swap_price,flip_price);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/BinaryAdjacentSwapFlip.hpp
  requiredBy:
  - tests/daily_binary_adjacent_swap_flip.cpp
  - benchmarks/binary_adjacent_swap_flip.cpp
  timestamp: '2026-12-24 01:26:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/BinaryAdjacentSwapFlip.hpp
layout: document
title: "\u4E8C\u9032\u5217\u3092\u96A3\u63A5\u4EA4\u63DB\u3068 1 \u70B9\u53CD\u8EE2\
  \u3067\u4E00\u81F4\u3055\u305B\u308B\u6700\u5C0F\u8CBB\u7528"
---

## 問題

長さ $N$ の二進列 $P,Q$ と非負費用 $A,B$ が与えられる。隣り合う 2 ビットの交換に $A$、任意の 1 ビットの反転に $B$ かかる。$P$ を $Q$ にする**最小費用**と、その手順を求める。

例えば `10010` から `01000` へ、$A=2,B=5$ なら最小費用は **7**。位置 3 の 1 を消し、位置 0 の 1 を右に一つ動かす。3 箇所の不一致をすべて反転すると 15 かかる。

## API と使用例

| API (`eez::daily`) | 結果 |
|---|---|
| `binary_adjacent_swap_flip_cost(p,q,A,B)` | 最小費用 |
| `binary_adjacent_swap_flip_plan(p,q,A,B)` | 最小費用 `cost` と、次の 3 段階の手順 |

1. `turn_off` の各位置を $1\to0$ にする。
2. `slides` の各 `{from,to}` を**格納順**に実行する。そのときの位置 `from` にある 1 を、隣の 0 と交換しながら `to` まで進める。
3. `turn_on` の各位置を $0\to1$ にする。

添字はすべて 0 始まり。最小化するのは費用であり、同額の中での素操作数ではない。両 API とも **$O(N)$ 時間・$O(N)$ 追加領域**。手順は $O(N)$ 個のブロックで表現できるが、全交換を 1 手ずつ実行する場合のみ二次時間になることがある。

~~~cpp
#include "daily/string/BinaryAdjacentSwapFlip.hpp"
#include <cassert>
#include <string>
#include <utility>

int main() {
    std::string p="10010", q="01000";
    auto h=eez::daily::binary_adjacent_swap_flip_plan(p,q,2,5).value();
    assert(h.cost==7);
    for(auto i:h.turn_off) p[i]='0';
    for(auto [i,j]:h.slides) while(i!=j) {
        auto next=i<j ? i+1 : i-1;
        std::swap(p[i],p[next]); i=next;
    }
    for(auto i:h.turn_on) p[i]='1';
    assert(p==q);
}
~~~

価格・戻り値は `uint64_t`。長さ不一致または `0,1` 以外の文字なら `nullopt`。それ以外は必ず変換できるが、**真の最小費用**が型の上限を超える場合は `overflow_error`。添字に使う符号付き 64 bit の範囲を超える文字列は `length_error`。空列同士は 0。$A=B=0$ なら任意の有効な手順が最適。$A=0<B$ なら 1 の個数差だけ反転し、$A\ge 2B$ ならすべての不一致をその場で反転すれば最適である。

## 解法：境界を何個の 1 が越えるか

位置 $i$ までの 1 の個数の差を $c_i=\sum_{j=0}^i(P_j-Q_j)$ とする。その区間で反転操作が消す 1 の純個数を $y_i$ とすれば、位置 $i$ と $i+1$ の間を右に流れる 1 の純個数は $c_i-y_i$。端点は $y_{-1}=0,\ y_{N-1}=c_{N-1}$。従ってどの手順の費用も、次式の最小値以上である。

$$
 A\sum_{i=0}^{N-2}\lvert c_i-y_i\rvert + B\sum_{i=0}^{N-1}\lvert y_i-y_{i-1}\rvert .
$$

**この下界から実際の手順が作れる。** $P_i-Q_i$ が正なら「余った 1」、負なら「足りない 1」を位置 $i$ に置く。$y_i-y_{i-1}$ が正ならその数の仮想的な不足、負ならその数の仮想的な余りも置く。余りと不足は同数になる。それぞれを位置順に並べて同じ順位を対応させると、各境界を逆向きのペアが同時に越えないので、距離の総和は上式の第 1 項を $A$ 倍する前の値になる。

実物同士は運ぶ候補とし、仮想との対は実物の位置で反転すればよい。仮想同士の対は捨てる。まず余った 1 を消し、残る 1 を目標の 1 と順に対応させ直す。この対応の距離総和は元の候補以下。左向きに動くものを左から、次に右向きに動くものを右から動かすと、前の 1 に塞がれず全交換を行える。最後に足りない 1 を作る。こうして下界以下の費用を達成できるので、上式の最小値が答えである。

## 一次元の凸 DP を線形時間で復元する

以下 $A,B>0$ とする。左端の条件による費用関数 $G(t)=B\lvert t\rvert$ から始め、$i=0,\ldots,N-2$ の順に次の更新を行う。最後は $t=c_{N-1}$ で評価する。

$$
 F(x)=G(x)+A\lvert x-c_i\rvert,\qquad
 G_{\mathrm{new}}(t)=\min_x\bigl(F(x)+B\lvert t-x\rvert\bigr).
$$

凸な折れ線 $F$ の傾きが $-B$ 未満の領域では、$x$ を右に動かすほうが得。$B$ より大きい領域では左が得になる。そのため更新後の傾きは $[-B,B]$ に切り詰めた値になり、両端の境界座標を $l_i,r_i$ とすれば $x=\min(r_i,\max(l_i,t))$ が最適解の一つとなる。傾きが境界値に等しい区間ではどの端を取ってもよい。記録した境界を逆順にたどれば $y_i$ がすべて整数で復元できる。

傾きの**増分**を座標別に持てば、各更新は $c_i$ に質量 $2A$ を足して、両端から質量 $A$ ずつを取り除くだけ。取り除いた最後の座標が $l_i,r_i$ である。これが一般の座標に対する平衡木を不要にする：

- **追加先の質量は必ず一部残る。** 足した $2A$ をすべて消すには、両端から消す質量がすべてこの座標でなければならない。以前から同じ座標に質量があればその分は残る。なければ別座標にある以前の正の質量が先に削られるため、やはり残る。
- 次の $c_i$ は前回と等しいか、その隣の整数。従って正の質量を持つ座標は常に連続で、新しい座標は両端から高々一つ外側にある。両端キューに座標ごとの質量を置けば、追加は定数時間。完全に削除できる座標の総数も追加回数以下なので、全体で $O(N)$ 時間となる。

傾きの切り詰めは [Kolmogorov・Pock・Rolinek, *Total variation on a tree*, Algorithm 2 / §4.2](https://arxiv.org/pdf/1502.07770#page=9) の一次元の場合。ここでは二進列の累積差が一度に高々 1 だけ動くことを利用している。

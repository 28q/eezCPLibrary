---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sequence_judge_samples.cpp
    title: tests/daily_sequence_judge_samples.cpp
  - icon: ':warning:'
    path: tests/move_to_end_transform.cpp
    title: tests/move_to_end_transform.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoveToEndTransform.hpp
  bundledCode: "#line 2 \"daily/algorithm/MoveToEndTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <map>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// An operation removes one occurrence, then inserts it at the front/back.\n\
    // Values equivalent under Compare are interchangeable; witnesses identify\n//\
    \ physical occurrences by both original index and current (pre-move) index.\n\
    class MoveToEndTransform {\n    using S = std::size_t;\n    using Segment = std::pair<S,S>;\n\
    \    std::vector<S> p_, q_;\n    std::vector<std::vector<S>> pos_; // target positions\
    \ for each symbol\n    bool ok_ = false, equal_ = false;\n\n    Segment front_segment()\
    \ const {\n        S j = q_.size();\n        for (S i = p_.size(); i && j; --i)\n\
    \            if (p_[i-1] == q_[j-1]) --j;\n        return {j,q_.size()};\n   \
    \ }\n    Segment back_segment() const {\n        S j = 0;\n        for (S x :\
    \ p_)\n            if (j < q_.size() && q_[j] == x) ++j;\n        return {0,j};\n\
    \    }\n    // d[r] = maximum length of a suffix of q[0,r) that is a subsequence\
    \ of p.\n    // Descend through matches, so one source occurrence is never used\
    \ twice.\n    std::vector<S> lengths() const {\n        std::vector<S> d(q_.size()+1,\
    \ 0);\n        for (S x : p_) {\n            const auto& v = pos_[x];\n      \
    \      for (auto it = v.rbegin(); it != v.rend(); ++it) {\n                const\
    \ S j = *it;\n                d[j+1] = std::max(d[j+1], d[j]+1);\n           \
    \ }\n        }\n        return d;\n    }\n    Segment either_segment() const {\n\
    \        if (equal_) return {0,q_.size()};\n        const auto d = lengths();\n\
    \        const S r = static_cast<S>(std::max_element(d.begin(),d.end())-d.begin());\n\
    \        return {r-d[r],r};\n    }\npublic:\n    enum class End { front, back\
    \ };\n    struct Move { S original_index, current_index; End to; };\n    struct\
    \ Plan {\n        S kept_first, kept_last; // half-open target block of unmoved\
    \ occurrences\n        std::vector<Move> moves; // in execution order\n    };\n\
    \n    // Seq: vector, string, span, ...; indices [0,size()), copyable ordered\
    \ keys.\n    template<class Seq, class Compare = std::less<>>\n    MoveToEndTransform(const\
    \ Seq& p, const Seq& q, Compare cmp = {}) {\n        const S n = p.size();\n \
    \       if (n != q.size()) return;\n        std::map<typename Seq::value_type,S,Compare>\
    \ id(cmp);\n        p_.reserve(n); q_.reserve(n);\n        std::vector<S> freq;\n\
    \        for (const auto& x : p) {\n            auto [it, fresh] = id.try_emplace(x,id.size());\n\
    \            if (fresh) freq.push_back(0);\n            p_.push_back(it->second);\n\
    \            ++freq[it->second];\n        }\n        pos_.resize(id.size());\n\
    \        for (const auto& x : q) {\n            auto it = id.find(x);\n      \
    \      if (it == id.end() || !freq[it->second]) return;\n            const S k\
    \ = it->second;\n            --freq[k]; pos_[k].push_back(q_.size()); q_.push_back(k);\n\
    \        }\n        ok_ = true; equal_ = (p_ == q_);\n    }\n    bool reachable()\
    \ const { return ok_; }\n\n    std::optional<S> front_count() const {\n      \
    \  if (!ok_) return std::nullopt;\n        return front_segment().first;\n   \
    \ }\n    std::optional<S> back_count() const {\n        if (!ok_) return std::nullopt;\n\
    \        return q_.size()-back_segment().second;\n    }\n    std::optional<S>\
    \ either_count() const {\n        if (!ok_) return std::nullopt;\n        auto\
    \ [l,r] = either_segment();\n        return q_.size()-(r-l);\n    }\n\nprivate:\n\
    \    // A move to the front in reverse target-prefix order, then moves to the\n\
    \    // back in suffix order. Fenwick stores only as-yet-unmoved source tokens.\n\
    \    std::optional<Plan> make_plan(Segment block) const {\n        if (!ok_) return\
    \ std::nullopt;\n        const S n = p_.size(); const auto [l,r] = block;\n  \
    \      Plan out{l,r,{}};\n        if (r-l == n) return equal_ ? std::optional<Plan>(std::move(out))\
    \ : std::nullopt;\n        std::vector<std::vector<S>> spare(pos_.size());\n \
    \       S j = l;\n        for (S i = 0; i < n; ++i) {\n            if (j < r &&\
    \ p_[i] == q_[j]) ++j;\n            else spare[p_[i]].push_back(i);\n        }\n\
    \        if (j != r) return std::nullopt;\n        out.moves.reserve(n-(r-l));\n\
    \        std::vector<S> bit(n+1);\n        for (S i = 1; i <= n; ++i) bit[i] =\
    \ i & (S(0)-i);\n        S front = 0;\n        auto emit = [&](S dst, End to)\
    \ {\n            auto& v = spare[q_[dst]]; const S src = v.back(); v.pop_back();\n\
    \            S current = front;\n            for (S i = src; i; i &= i-1) current\
    \ += bit[i];\n            // A budget witness need not move an element already\
    \ at that end.\n            if (!((to == End::front && current == 0) ||\n    \
    \              (to == End::back && current == n-1)))\n                out.moves.push_back({src,current,to});\n\
    \            for (S i = src+1; i <= n;) {\n                --bit[i];\n       \
    \         const S step = i & (S(0)-i);\n                if (step > n-i) break;\n\
    \                i += step;\n            }\n            if (to == End::front)\
    \ ++front;\n        };\n        for (S k = l; k; --k) emit(k-1, End::front);\n\
    \        for (S k = r; k < n; ++k) emit(k, End::back);\n        return out;\n\
    \    }\npublic:\n    std::optional<Plan> front_plan() const {\n        if (!ok_)\
    \ return std::nullopt;\n        return make_plan(front_segment());\n    }\n  \
    \  std::optional<Plan> back_plan() const {\n        if (!ok_) return std::nullopt;\n\
    \        return make_plan(back_segment());\n    }\n    std::optional<Plan> either_plan()\
    \ const {\n        if (!ok_) return std::nullopt;\n        return make_plan(either_segment());\n\
    \    }\n    // At most front_limit front moves and back_limit back moves. Only\
    \ the\n    // target block between the budgets is forced to remain a subsequence.\n\
    \    bool reachable_with_limits(S front_limit, S back_limit) const {\n       \
    \ if (!ok_) return false;\n        const S n = q_.size(), l = std::min(n,front_limit);\n\
    \        const S r = n-std::min(n,back_limit);\n        if (l >= r) return true;\n\
    \        S j = l;\n        for (S x : p_) if (x == q_[j] && ++j == r) return true;\n\
    \        return false;\n    }\n    // One witness respecting both budgets. Does\
    \ not promise minimum length.\n    std::optional<Plan> with_limits(S front_limit,\
    \ S back_limit) const {\n        if (!ok_) return std::nullopt;\n        const\
    \ S n = q_.size(), l = std::min(n,front_limit);\n        if (equal_) return make_plan({0,n});\n\
    \        const S r = std::max(l,n-std::min(n,back_limit));\n        return make_plan({l,r});\n\
    \    }\n    // All undominated feasible (front count, back count) pairs, in order\n\
    \    // of increasing front count (and strictly decreasing back count).\n    std::vector<Segment>\
    \ pareto_counts() const {\n        if (!ok_) return {};\n        if (equal_) return\
    \ {{0,0}};\n        const auto d = lengths(); const S n = q_.size();\n       \
    \ std::vector<Segment> out;\n        for (S r = 0; r <= n; ++r) {\n          \
    \  const S l = r-d[r];\n            if (!out.empty() && out.back().first == l)\
    \ out.back().second = n-r;\n            else out.emplace_back(l,n-r);\n      \
    \  }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoveToEndTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MoveToEndTransform.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <map>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// An operation removes one occurrence, then inserts it at the front/back.\n\
    // Values equivalent under Compare are interchangeable; witnesses identify\n//\
    \ physical occurrences by both original index and current (pre-move) index.\n\
    class MoveToEndTransform {\n    using S = std::size_t;\n    using Segment = std::pair<S,S>;\n\
    \    std::vector<S> p_, q_;\n    std::vector<std::vector<S>> pos_; // target positions\
    \ for each symbol\n    bool ok_ = false, equal_ = false;\n\n    Segment front_segment()\
    \ const {\n        S j = q_.size();\n        for (S i = p_.size(); i && j; --i)\n\
    \            if (p_[i-1] == q_[j-1]) --j;\n        return {j,q_.size()};\n   \
    \ }\n    Segment back_segment() const {\n        S j = 0;\n        for (S x :\
    \ p_)\n            if (j < q_.size() && q_[j] == x) ++j;\n        return {0,j};\n\
    \    }\n    // d[r] = maximum length of a suffix of q[0,r) that is a subsequence\
    \ of p.\n    // Descend through matches, so one source occurrence is never used\
    \ twice.\n    std::vector<S> lengths() const {\n        std::vector<S> d(q_.size()+1,\
    \ 0);\n        for (S x : p_) {\n            const auto& v = pos_[x];\n      \
    \      for (auto it = v.rbegin(); it != v.rend(); ++it) {\n                const\
    \ S j = *it;\n                d[j+1] = std::max(d[j+1], d[j]+1);\n           \
    \ }\n        }\n        return d;\n    }\n    Segment either_segment() const {\n\
    \        if (equal_) return {0,q_.size()};\n        const auto d = lengths();\n\
    \        const S r = static_cast<S>(std::max_element(d.begin(),d.end())-d.begin());\n\
    \        return {r-d[r],r};\n    }\npublic:\n    enum class End { front, back\
    \ };\n    struct Move { S original_index, current_index; End to; };\n    struct\
    \ Plan {\n        S kept_first, kept_last; // half-open target block of unmoved\
    \ occurrences\n        std::vector<Move> moves; // in execution order\n    };\n\
    \n    // Seq: vector, string, span, ...; indices [0,size()), copyable ordered\
    \ keys.\n    template<class Seq, class Compare = std::less<>>\n    MoveToEndTransform(const\
    \ Seq& p, const Seq& q, Compare cmp = {}) {\n        const S n = p.size();\n \
    \       if (n != q.size()) return;\n        std::map<typename Seq::value_type,S,Compare>\
    \ id(cmp);\n        p_.reserve(n); q_.reserve(n);\n        std::vector<S> freq;\n\
    \        for (const auto& x : p) {\n            auto [it, fresh] = id.try_emplace(x,id.size());\n\
    \            if (fresh) freq.push_back(0);\n            p_.push_back(it->second);\n\
    \            ++freq[it->second];\n        }\n        pos_.resize(id.size());\n\
    \        for (const auto& x : q) {\n            auto it = id.find(x);\n      \
    \      if (it == id.end() || !freq[it->second]) return;\n            const S k\
    \ = it->second;\n            --freq[k]; pos_[k].push_back(q_.size()); q_.push_back(k);\n\
    \        }\n        ok_ = true; equal_ = (p_ == q_);\n    }\n    bool reachable()\
    \ const { return ok_; }\n\n    std::optional<S> front_count() const {\n      \
    \  if (!ok_) return std::nullopt;\n        return front_segment().first;\n   \
    \ }\n    std::optional<S> back_count() const {\n        if (!ok_) return std::nullopt;\n\
    \        return q_.size()-back_segment().second;\n    }\n    std::optional<S>\
    \ either_count() const {\n        if (!ok_) return std::nullopt;\n        auto\
    \ [l,r] = either_segment();\n        return q_.size()-(r-l);\n    }\n\nprivate:\n\
    \    // A move to the front in reverse target-prefix order, then moves to the\n\
    \    // back in suffix order. Fenwick stores only as-yet-unmoved source tokens.\n\
    \    std::optional<Plan> make_plan(Segment block) const {\n        if (!ok_) return\
    \ std::nullopt;\n        const S n = p_.size(); const auto [l,r] = block;\n  \
    \      Plan out{l,r,{}};\n        if (r-l == n) return equal_ ? std::optional<Plan>(std::move(out))\
    \ : std::nullopt;\n        std::vector<std::vector<S>> spare(pos_.size());\n \
    \       S j = l;\n        for (S i = 0; i < n; ++i) {\n            if (j < r &&\
    \ p_[i] == q_[j]) ++j;\n            else spare[p_[i]].push_back(i);\n        }\n\
    \        if (j != r) return std::nullopt;\n        out.moves.reserve(n-(r-l));\n\
    \        std::vector<S> bit(n+1);\n        for (S i = 1; i <= n; ++i) bit[i] =\
    \ i & (S(0)-i);\n        S front = 0;\n        auto emit = [&](S dst, End to)\
    \ {\n            auto& v = spare[q_[dst]]; const S src = v.back(); v.pop_back();\n\
    \            S current = front;\n            for (S i = src; i; i &= i-1) current\
    \ += bit[i];\n            // A budget witness need not move an element already\
    \ at that end.\n            if (!((to == End::front && current == 0) ||\n    \
    \              (to == End::back && current == n-1)))\n                out.moves.push_back({src,current,to});\n\
    \            for (S i = src+1; i <= n;) {\n                --bit[i];\n       \
    \         const S step = i & (S(0)-i);\n                if (step > n-i) break;\n\
    \                i += step;\n            }\n            if (to == End::front)\
    \ ++front;\n        };\n        for (S k = l; k; --k) emit(k-1, End::front);\n\
    \        for (S k = r; k < n; ++k) emit(k, End::back);\n        return out;\n\
    \    }\npublic:\n    std::optional<Plan> front_plan() const {\n        if (!ok_)\
    \ return std::nullopt;\n        return make_plan(front_segment());\n    }\n  \
    \  std::optional<Plan> back_plan() const {\n        if (!ok_) return std::nullopt;\n\
    \        return make_plan(back_segment());\n    }\n    std::optional<Plan> either_plan()\
    \ const {\n        if (!ok_) return std::nullopt;\n        return make_plan(either_segment());\n\
    \    }\n    // At most front_limit front moves and back_limit back moves. Only\
    \ the\n    // target block between the budgets is forced to remain a subsequence.\n\
    \    bool reachable_with_limits(S front_limit, S back_limit) const {\n       \
    \ if (!ok_) return false;\n        const S n = q_.size(), l = std::min(n,front_limit);\n\
    \        const S r = n-std::min(n,back_limit);\n        if (l >= r) return true;\n\
    \        S j = l;\n        for (S x : p_) if (x == q_[j] && ++j == r) return true;\n\
    \        return false;\n    }\n    // One witness respecting both budgets. Does\
    \ not promise minimum length.\n    std::optional<Plan> with_limits(S front_limit,\
    \ S back_limit) const {\n        if (!ok_) return std::nullopt;\n        const\
    \ S n = q_.size(), l = std::min(n,front_limit);\n        if (equal_) return make_plan({0,n});\n\
    \        const S r = std::max(l,n-std::min(n,back_limit));\n        return make_plan({l,r});\n\
    \    }\n    // All undominated feasible (front count, back count) pairs, in order\n\
    \    // of increasing front count (and strictly decreasing back count).\n    std::vector<Segment>\
    \ pareto_counts() const {\n        if (!ok_) return {};\n        if (equal_) return\
    \ {{0,0}};\n        const auto d = lengths(); const S n = q_.size();\n       \
    \ std::vector<Segment> out;\n        for (S r = 0; r <= n; ++r) {\n          \
    \  const S l = r-d[r];\n            if (!out.empty() && out.back().first == l)\
    \ out.back().second = n-r;\n            else out.emplace_back(l,n-r);\n      \
    \  }\n        return out;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MoveToEndTransform.hpp
  requiredBy:
  - tests/daily_sequence_judge_samples.cpp
  - tests/move_to_end_transform.cpp
  timestamp: '2026-12-24 00:31:55+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MoveToEndTransform.hpp
layout: document
title: "1 \u8981\u7D20\u3092\u5217\u306E\u5148\u982D\u30FB\u672B\u5C3E\u306B\u79FB\
  \u3059\u6700\u5C0F\u56DE\u6570"
---

## 問題

列 $P,Q$ が与えられる。1 回で $P$ の好きな位置から 1 要素を抜き、先頭または末尾に挿し直せる。他の要素の順序は変わらない。$P$ を $Q$ にできるか、可能なら最小回数と操作列を求める。重複する値があってよい。

- **先頭のみ / 末尾のみ**：片方向の操作だけで最短化する。
- **両端**：各操作で先頭か末尾かを選ぶ。どちらか一方向だけを使うより短い場合がある。
- **方向別の上限**：先頭へ $F$ 回以下、末尾へ $B$ 回以下で可能かを判定する。両方向の回数のトレードオフも列挙できる。

これは隣接交換の回数ではない。先頭へ移すなら、移動前の位置によらず 1 回と数える。

## 使用例

~~~cpp
#include "daily/algorithm/MoveToEndTransform.hpp"
#include <cassert>
#include <vector>

int main() {
    using T = eez::daily::MoveToEndTransform;
    const std::vector<int> p{5, 2, 3, 4, 1}, q{1, 2, 3, 4, 5};
    const T t(p, q);
    assert(t.front_count() == 4 && t.back_count() == 4);
    assert(t.either_count() == 2);
    assert(t.reachable_with_limits(1, 1) && !t.reachable_with_limits(0, 1));
    auto plan = t.either_plan().value();
    auto a = p;
    for (auto op : plan.moves) {
        // current_index は各操作の直前の位置。original_index は元の P 内の位置。
        int v = a[op.current_index];
        a.erase(a.begin() + op.current_index);
        a.insert(op.to == T::End::front ? a.begin() : a.end(), v);
    }
    assert(a == q); // 1 を先頭へ、5 を末尾へ。erase/insert は例示用。
}
~~~

## API・計算量

名前空間は `eez::daily`。$N=\lvert P\rvert$、$D$ を異なる値の数とする。到達可能なとき、値 $x$ の出現回数を $f_x$ として $R=\sum_x f_x^2$ とおく。位置はすべて 0-indexed。呼び出し間で結果をキャッシュしない。

| API (`t` は構築後のオブジェクト) | 意味 | 時間 |
|---|---|---|
| `MoveToEndTransform t(p,q[,cmp])` | 値を順序圧縮し、長さと多重集合を比較 | $O(N\log D)$ |
| `t.reachable()` | 各方向に制限なく操作できるときの可否。先頭のみ、末尾のみ、両端のいずれでも同じ | $O(1)$ |
| `t.front_count()`, `t.back_count()` | 先頭のみ、末尾のみの最小回数 | $O(N)$ |
| `t.either_count()` | 両端を許す最小回数 | $O(N+R)$ |
| `t.front_plan()`, `t.back_plan()` | 指定した片方向の最短手順 | $O(N\log N)$ |
| `t.either_plan()` | 両端を許す最短手順 | $O(N\log N+R)$ |
| `t.reachable_with_limits(F,B)` | 方向別の上限を満たすか | $O(N)$ |
| `t.with_limits(F,B)` | その上限を満たす一例。回数最小とは限らない | $O(N\log N)$ |
| `t.pareto_counts()` | 非支配な (先頭回数, 末尾回数) を先頭回数の昇順で返す | $O(N+R)$ |

空間は構築・各 API ともに最大 $O(N)$。比較 1 回を定数時間とし、計算量中の対数は 1 以上とする。入力は `std::vector<int>`・`std::string` 等の同型の列で、値は比較可能かつコピー可能。厳密弱順序 `cmp` を渡すと、互いに小さくない 2 値を同じとみなす。

回数は `std::optional<std::size_t>`、手順は `std::optional<Plan>`。不可能なら `std::nullopt`。非支配対は `std::vector<std::pair<std::size_t,std::size_t>>` で、不可能なら空、既に一致なら $(0,0)$ だけを返す。各対 $(a,b)$ の手順は `with_limits(a,b)` で取得できる。

`Plan::moves` は実行順の `{original_index, current_index, to}`。同じ値の別の出現を区別できる。`[kept_first,kept_last)` は $Q$ において動かさずに残した区間（上限つきの一例では、他にも動かさなかった要素があり得る）。

**使い分け**：全値が異なれば $R=N$ なので、前処理後の両端の最小回数も $O(N)$。重複が多く $P\ne Q$ のときは $R=\Theta(N^2)$ になり得る。回数上限の可否だけなら、両端の最適化を呼ばず線形の判定を使う。$P=Q$ は両端の DP を行わない。

## 根拠

- 操作は各値の個数を変えない。逆に個数が一致すれば、先頭へ移すだけでも、$Q$ の末尾から順に目的の出現を移すことで並べ替えられる。
- 一度も動かさない要素は元の相対順序を保つ。最後の操作が先頭移動だった要素はそのすべての左、最後が末尾移動だった要素はそのすべての右にある。従って動かさない部分は、$P$ の部分列であり、$Q$ の**連続区間** $Q[l,r)$ でもある。
- 逆に、そのような区間を残せば、残りの出現を割り当てて $Q[0,l)$ は逆順に先頭へ、$Q[r,N)$ は順に末尾へ移せる。最小総回数は $N$ から最長区間長を引いた値。先頭のみなら残す区間は接尾辞、末尾のみなら接頭辞になり、貪欲走査でよい。
- 両端では $d[r]$ を「$Q[0,r)$ の接尾辞で、走査済みの $P$ の部分列となるものの最長長」とする。次の値が $Q[j]$ と等しい各 $j$ を降順に処理し $d[j+1]\gets\max(d[j+1],d[j]+1)$。降順なので同じ出現を 2 回使わない。全体の更新数は $R$。
- 上限 $F,B$ なら $Q[\min(F,N), N-\min(B,N))$ が $P$ の部分列であることが必要十分（左端が右端以上なら空とみなす）。終了位置 $r$ を固定すると最善の回数対は $(r-d[r],N-r)$。$r$ が増えると $r-d[r]$ は減らないため、同じ第 1 成分では最後の対だけを残せば非支配対が得られる。
- 手順中の現在位置は、まだ選んでいない元の添字に 1 を立てた Fenwick 木で求める。「先頭へ移した個数 + 元の添字より前の未選択個数」が操作直前の添字になる。

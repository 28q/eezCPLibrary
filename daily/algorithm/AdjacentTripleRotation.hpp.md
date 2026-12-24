---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_adjacent_triple_rotation.cpp
    title: tests/daily_adjacent_triple_rotation.cpp
  - icon: ':warning:'
    path: tests/daily_sequence_judge_samples.cpp
    title: tests/daily_sequence_judge_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentTripleRotation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentTripleRotation.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentTripleRotation.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass FenwickTree\
    \ {\n    std::vector<T> tree_;\n    static std::size_t lowbit(std::size_t n) {\
    \ return n & (std::size_t(0) - n); }\n\npublic:\n    using size_type = std::size_t;\n\
    \    explicit FenwickTree(size_type n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T>\
    \ values) : tree_(std::move(values)) {\n        for (size_type i = 1; i <= size();\
    \ ++i) {\n            const auto step = lowbit(i);\n            if (step <= size()\
    \ - i) tree_[i + step - 1] += tree_[i - 1];\n        }\n    }\n    size_type size()\
    \ const noexcept { return tree_.size(); }\n    void add(size_type i, const T&\
    \ value) {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        for (++i;;) {\n            tree_[i - 1] += value;\n            const\
    \ auto step = lowbit(i);\n            if (step > size() - i) break;\n        \
    \    i += step;\n        }\n    }\n    T prefix_sum(size_type r) const {\n   \
    \     if (r > size()) throw std::out_of_range(\"Fenwick prefix\");\n        T\
    \ result{};\n        for (; r; r -= lowbit(r)) result += tree_[r - 1];\n     \
    \   return result;\n    }\n    T sum(size_type l, size_type r) const {\n     \
    \   if (l > r) throw std::out_of_range(\"Fenwick range\");\n        return prefix_sum(r)\
    \ - prefix_sum(l);\n    }\n    T get(size_type i) const {\n        if (i >= size())\
    \ throw std::out_of_range(\"Fenwick index\");\n        return sum(i, i + 1);\n\
    \    }\n    void set(size_type i, const T& value) { add(i, value - get(i)); }\n\
    \n    // First i with prefix_sum(i+1) >= target; size() if none.\n    // Point\
    \ values must all be nonnegative and prefix sums must not overflow.\n    size_type\
    \ lower_bound(const T& target) const {\n        if (!(T{} < target)) return 0;\n\
    \        size_type i = 0;\n        T sum{};\n        for (auto step = std::bit_floor(size());\
    \ step; step >>= 1) {\n            if (step > size() - i) continue;\n        \
    \    T next = sum + tree_[i + step - 1];\n            if (next < target) {\n \
    \               i += step;\n                sum = std::move(next);\n         \
    \   }\n        }\n        return i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree\
    \ {\n    static std::vector<T> differences(const std::vector<T>& a, bool weighted)\
    \ {\n        std::vector<T> d = a;\n        for (std::size_t i = a.size(); i >\
    \ 1; --i) d[i - 1] = a[i - 1] - a[i - 2];\n        if (weighted)\n           \
    \ for (std::size_t i = 0; i < d.size(); ++i) d[i] = d[i] * T(i);\n        return\
    \ d;\n    }\n    FenwickTree<T> diff_, weighted_;\n    void endpoint(std::size_t\
    \ i, const T& value) {\n        if (i == size()) return;\n        diff_.add(i,\
    \ value);\n        weighted_.add(i, value * T(i));\n    }\n\npublic:\n    using\
    \ size_type = std::size_t;\n    explicit RangeFenwickTree(size_type n) : diff_(n),\
    \ weighted_(n) {}\n    explicit RangeFenwickTree(const std::vector<T>& a)\n  \
    \      : diff_(differences(a, false)), weighted_(differences(a, true)) {}\n  \
    \  size_type size() const noexcept { return diff_.size(); }\n    void add(size_type\
    \ l, size_type r, const T& value) {\n        if (l > r || r > size()) throw std::out_of_range(\"\
    RangeFenwick range\");\n        if (l == r) return;\n        endpoint(l, value);\n\
    \        if (r != size()) endpoint(r, T{} - value);\n    }\n    T prefix_sum(size_type\
    \ r) const { return diff_.prefix_sum(r) * T(r) - weighted_.prefix_sum(r); }\n\
    \    T sum(size_type l, size_type r) const {\n        if (l > r) throw std::out_of_range(\"\
    RangeFenwick range\");\n        return prefix_sum(r) - prefix_sum(l);\n    }\n\
    \    T get(size_type i) const {\n        if (i >= size()) throw std::out_of_range(\"\
    RangeFenwick index\");\n        return sum(i, i + 1);\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 4 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n#include\
    \ <algorithm>\n#line 6 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n\
    #line 14 \"daily/algorithm/AdjacentTripleRotation.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// In this phase, bring the token currently at \"from\" to \"to\" (from\
    \ > to).\n// The (from-to)/2 starts are from-2, from-4, ...; for odd distance\
    \ append to twice.\nstruct AdjacentTriplePhase { int from, to; };\nstruct AdjacentTripleRotationPlan\
    \ {\n    std::uint64_t operation_count = 0;  // count of THIS witness, not generally\
    \ minimum\n    std::vector<AdjacentTriplePhase> phases;\n\n    template<class\
    \ Visit>\n    void for_each_move(Visit visit) const {\n        for (auto [from,to]\
    \ : phases) {\n            while (from - to >= 2) { from -= 2; visit(from); }\n\
    \            if (from != to) { visit(to); visit(to); }\n        }\n    }\n};\n\
    \nnamespace adjacent_triple_detail {\n// Assign distinct source-position tokens\
    \ to target positions. If the stable\n// assignment is odd, two equal-valued tokens\
    \ can swap destinations at no cost.\ntemplate<class Seq>\nstd::optional<std::vector<int>>\
    \ assignment(const Seq& p, const Seq& q) {\n    if (p.size() != q.size()) return\
    \ std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"AdjacentTripleRotation: length exceeds INT32_MAX\"\
    );\n    const auto n = static_cast<int>(p.size());\n    struct Occurrences { std::vector<int>\
    \ ids; std::size_t used = 0; };\n    std::map<typename Seq::value_type,Occurrences>\
    \ source;\n    for (int i = 0; i < n; ++i) source[p[std::size_t(i)]].ids.push_back(i);\n\
    \    std::vector<int> target(n);\n    int first = n, last = -1;\n    for (int\
    \ i = 0; i < n; ++i) {\n        auto it = source.find(q[std::size_t(i)]);\n  \
    \      if (it == source.end() || it->second.used == it->second.ids.size()) return\
    \ std::nullopt;\n        auto& occ = it->second;\n        target[i] = occ.ids[occ.used++];\n\
    \        if (target[i] != i) { first = std::min(first, i); last = i; }\n    }\n\
    \    std::vector<bool> seen(n);\n    bool odd = false;\n    for (int i = 0; i\
    \ < n; ++i) if (!seen[i]) {\n        for (int j = target[i]; j != i; j = target[j])\
    \ {\n            seen[j] = true;\n            odd = !odd;\n        }\n       \
    \ seen[i] = true;\n    }\n    if (odd) {\n        // Prefer a pair near the changed\
    \ block instead of disturbing a long\n        // matching prefix just because\
    \ that value also occurs near index 0.\n        int twin1 = -1, twin2 = -1;\n\
    \        std::pair<int,int> best{n,n};\n        for (const auto& entry : source)\
    \ {\n            const auto& ids = entry.second.ids;\n            for (std::size_t\
    \ j = 1; j < ids.size(); ++j) {\n                const int a = ids[j-1], b = ids[j];\n\
    \                const std::pair score{std::max(last, b) - std::min(first, a),\
    \ b-a};\n                if (score < best) { best = score; twin1 = a; twin2 =\
    \ b; }\n            }\n        }\n        if (twin1 < 0) return std::nullopt;\n\
    \        std::iter_swap(std::find(target.begin(), target.end(), twin1),\n    \
    \                   std::find(target.begin(), target.end(), twin2));\n    }\n\
    \    return target;\n}\n}  // namespace adjacent_triple_detail\n\ntemplate<class\
    \ Seq>\nbool adjacent_triple_rotation_reachable(const Seq& p, const Seq& q) {\n\
    \    return adjacent_triple_detail::assignment(p, q).has_value();\n}\n\n// Each\
    \ emitted i means one RIGHT rotation: (a[i],a[i+1],a[i+2]) -> (c,a,b).\n// The\
    \ compressed plan has O(N) phases even when its witness has Theta(N^2) moves.\n\
    template<class Seq>\nstd::optional<AdjacentTripleRotationPlan> adjacent_triple_rotation_plan(const\
    \ Seq& p, const Seq& q) {\n    auto target = adjacent_triple_detail::assignment(p,\
    \ q);\n    if (!target) return std::nullopt;\n    const auto n = static_cast<int>(target->size());\n\
    \    AdjacentTripleRotationPlan result;\n    std::vector<int> slot(n);\n    std::iota(slot.begin(),\
    \ slot.end(), 0);\n    auto token = slot;\n    FenwickTree<int> active(std::vector<int>(std::size_t(n),\
    \ 1));\n    for (int i = 0; i < n - 2; ++i) {\n        const int pos = slot[(*target)[i]];\n\
    \        const int d = active.prefix_sum(pos);\n        if (d) {\n           \
    \ result.phases.push_back({i + d, i});\n            result.operation_count +=\
    \ std::uint64_t(d / 2) + 2U * (d % 2);\n        }\n        active.add(pos, -1);\n\
    \        if (d % 2) {\n            // The last two right rotations send [a, target,\
    \ b] to [target, b, a].\n            // Removing target from the active order\
    \ therefore swaps its first two survivors.\n            auto a = active.lower_bound(1),\
    \ b = active.lower_bound(2);\n            std::swap(slot[token[a]], slot[token[b]]);\n\
    \            std::swap(token[a], token[b]);\n        }\n    }\n    // The two\
    \ untouched positions agree because all our moves preserve parity.\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentTripleRotation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentTripleRotation.hpp.html\n\
    #include \"../data-structure/FenwickTree.hpp\"\n#include <algorithm>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// In this phase, bring the token currently at \"\
    from\" to \"to\" (from > to).\n// The (from-to)/2 starts are from-2, from-4, ...;\
    \ for odd distance append to twice.\nstruct AdjacentTriplePhase { int from, to;\
    \ };\nstruct AdjacentTripleRotationPlan {\n    std::uint64_t operation_count =\
    \ 0;  // count of THIS witness, not generally minimum\n    std::vector<AdjacentTriplePhase>\
    \ phases;\n\n    template<class Visit>\n    void for_each_move(Visit visit) const\
    \ {\n        for (auto [from,to] : phases) {\n            while (from - to >=\
    \ 2) { from -= 2; visit(from); }\n            if (from != to) { visit(to); visit(to);\
    \ }\n        }\n    }\n};\n\nnamespace adjacent_triple_detail {\n// Assign distinct\
    \ source-position tokens to target positions. If the stable\n// assignment is\
    \ odd, two equal-valued tokens can swap destinations at no cost.\ntemplate<class\
    \ Seq>\nstd::optional<std::vector<int>> assignment(const Seq& p, const Seq& q)\
    \ {\n    if (p.size() != q.size()) return std::nullopt;\n    if (p.size() > std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"AdjacentTripleRotation: length exceeds INT32_MAX\"\
    );\n    const auto n = static_cast<int>(p.size());\n    struct Occurrences { std::vector<int>\
    \ ids; std::size_t used = 0; };\n    std::map<typename Seq::value_type,Occurrences>\
    \ source;\n    for (int i = 0; i < n; ++i) source[p[std::size_t(i)]].ids.push_back(i);\n\
    \    std::vector<int> target(n);\n    int first = n, last = -1;\n    for (int\
    \ i = 0; i < n; ++i) {\n        auto it = source.find(q[std::size_t(i)]);\n  \
    \      if (it == source.end() || it->second.used == it->second.ids.size()) return\
    \ std::nullopt;\n        auto& occ = it->second;\n        target[i] = occ.ids[occ.used++];\n\
    \        if (target[i] != i) { first = std::min(first, i); last = i; }\n    }\n\
    \    std::vector<bool> seen(n);\n    bool odd = false;\n    for (int i = 0; i\
    \ < n; ++i) if (!seen[i]) {\n        for (int j = target[i]; j != i; j = target[j])\
    \ {\n            seen[j] = true;\n            odd = !odd;\n        }\n       \
    \ seen[i] = true;\n    }\n    if (odd) {\n        // Prefer a pair near the changed\
    \ block instead of disturbing a long\n        // matching prefix just because\
    \ that value also occurs near index 0.\n        int twin1 = -1, twin2 = -1;\n\
    \        std::pair<int,int> best{n,n};\n        for (const auto& entry : source)\
    \ {\n            const auto& ids = entry.second.ids;\n            for (std::size_t\
    \ j = 1; j < ids.size(); ++j) {\n                const int a = ids[j-1], b = ids[j];\n\
    \                const std::pair score{std::max(last, b) - std::min(first, a),\
    \ b-a};\n                if (score < best) { best = score; twin1 = a; twin2 =\
    \ b; }\n            }\n        }\n        if (twin1 < 0) return std::nullopt;\n\
    \        std::iter_swap(std::find(target.begin(), target.end(), twin1),\n    \
    \                   std::find(target.begin(), target.end(), twin2));\n    }\n\
    \    return target;\n}\n}  // namespace adjacent_triple_detail\n\ntemplate<class\
    \ Seq>\nbool adjacent_triple_rotation_reachable(const Seq& p, const Seq& q) {\n\
    \    return adjacent_triple_detail::assignment(p, q).has_value();\n}\n\n// Each\
    \ emitted i means one RIGHT rotation: (a[i],a[i+1],a[i+2]) -> (c,a,b).\n// The\
    \ compressed plan has O(N) phases even when its witness has Theta(N^2) moves.\n\
    template<class Seq>\nstd::optional<AdjacentTripleRotationPlan> adjacent_triple_rotation_plan(const\
    \ Seq& p, const Seq& q) {\n    auto target = adjacent_triple_detail::assignment(p,\
    \ q);\n    if (!target) return std::nullopt;\n    const auto n = static_cast<int>(target->size());\n\
    \    AdjacentTripleRotationPlan result;\n    std::vector<int> slot(n);\n    std::iota(slot.begin(),\
    \ slot.end(), 0);\n    auto token = slot;\n    FenwickTree<int> active(std::vector<int>(std::size_t(n),\
    \ 1));\n    for (int i = 0; i < n - 2; ++i) {\n        const int pos = slot[(*target)[i]];\n\
    \        const int d = active.prefix_sum(pos);\n        if (d) {\n           \
    \ result.phases.push_back({i + d, i});\n            result.operation_count +=\
    \ std::uint64_t(d / 2) + 2U * (d % 2);\n        }\n        active.add(pos, -1);\n\
    \        if (d % 2) {\n            // The last two right rotations send [a, target,\
    \ b] to [target, b, a].\n            // Removing target from the active order\
    \ therefore swaps its first two survivors.\n            auto a = active.lower_bound(1),\
    \ b = active.lower_bound(2);\n            std::swap(slot[token[a]], slot[token[b]]);\n\
    \            std::swap(token[a], token[b]);\n        }\n    }\n    // The two\
    \ untouched positions agree because all our moves preserve parity.\n    return\
    \ result;\n}\n\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AdjacentTripleRotation.hpp
  requiredBy:
  - tests/daily_adjacent_triple_rotation.cpp
  - tests/daily_sequence_judge_samples.cpp
  timestamp: '2026-12-24 01:06:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentTripleRotation.hpp
layout: document
title: "\u9023\u7D9A 3 \u8981\u7D20\u306E\u53F3\u56DE\u8EE2\u3060\u3051\u3067\u5217\
  \u3092\u4E00\u81F4\u3055\u305B\u308B"
---

列 $P,Q$ が与えられる。一回の操作で、連続する 3 要素を $(a,b,c)\to(c,a,b)$ と**右に 1 個だけ**回す。$P$ を $Q$ にできるか判定し、可能なら回転手順とその回数を求める。値の重複を許す。

$(a,b,c)\to(c,a,b)$ は $1$ 回だが、$(a,b,c)\to(b,c,a)$ は右回転が $2$ 回必要。出力の回数は一貫して右回転を単位とする。

## API

`eez::daily` 名前空間。$N\le 2^{31}-1$。同一型の列に `size()`、添字アクセス、`value_type` が必要で、値はコピー可能・狭義弱順序で比較可能とする。比較上同値な値を等しいものとして扱う。

- `adjacent_triple_rotation_reachable(p,q)`：到達可能なら真。
- `adjacent_triple_rotation_plan(p,q)`：不可能なら `std::nullopt`、可能なら手順を圧縮した結果。長さ 3 未満では操作できず、同じ列のみ成功する。
- `plan->operation_count`：**返した手順**の正確な回数（`uint64_t`）。一般の最小回数ではない。例えば $0123456\to0124365$ は最短 $2$ 回だが、この構成は $4$ 回を返す。
- `plan->phases`：高々 $N$ 個の `{from,to}`。各段階の開始時に `from` にある要素を `to` まで運ぶ。右回転の開始位置を `from-2, from-4, ...` と降ろし、差が奇数なら最後に `to` でさらに 2 回右回転する。
- `plan->for_each_move(visit)`：実際の右回転の開始添字を順番に `visit(i)` へ渡す。回数だけを使うときは展開しなくてよい。

~~~cpp
#include "daily/algorithm/AdjacentTripleRotation.hpp"
#include <algorithm>
#include <cassert>
#include <string>
int main() {
    using namespace eez::daily;
    std::string p = "abc", q = "bca";
    auto plan = adjacent_triple_rotation_plan(p, q);
    assert(plan && plan->operation_count == 2);
    plan->for_each_move([&](int i) {
        std::rotate(p.begin()+i, p.begin()+i+2, p.begin()+i+3);
    });
    assert(p == q);
    assert(!adjacent_triple_rotation_reachable(std::string("abc"), std::string("bac")));
    assert(adjacent_triple_rotation_reachable(std::string("aab"), std::string("aba")));
}
~~~

## 到達条件と構成

まず長さと値の多重集合の一致が必要。各要素に元の位置番号を付け、同じ値は出現順で $Q$ の位置と対応させる。右回転は交換 2 回に等しいので、この番号の置換が奇置換なら、その対応を保つままでは不可能。値がすべて異なるならこの条件がそのまま判定になる。重複が 1 組でもあれば、その 2 個の対応だけを交換して偶置換にできる。

偶置換からは次のように必ず構成できる。目標を左から順に確定し、欲しい番号が $d$ 個右なら、まず $\lfloor d/2\rfloor$ 回の右回転で 2 個ずつ左へ運ぶ。$d$ が奇数なら先頭の $[a,x,b]$ を 2 回右回転して $[x,b,a]$ にする。残りが 2 個になるまで繰り返す。確定部分は一致し、偶奇は変わらないので、残りの 2 個も一致する。

要素を 2 個ずつ左に動かしても、運んだもの以外の相対順は変わらない。奇数距離の最後にだけ、残った先頭 2 個が入れ替わる。このため列全体を回し直す代わりに、Fenwick 木で未確定な位置の順位を調べ、削除と先頭 2 個の番号交換だけで全段階を記録できる。

## 計算量・検証

判定・圧縮手順の生成はともに $O(N\log N)$ 時間、$O(N)$ 空間。展開は出力する操作数を $K$ として $O(K)$ 時間。標準の右回転を $1$ 本の有向辺として BFS を行い、重複列を含む 71,470 組で可否と手順再生を照合した。長さ 20 万で 50 億回の右回転になる例を、10 万段階に圧縮したまま検査する。

## 対応する問題

[AtCoder ARC136 B — Triple Shift](https://atcoder.jp/contests/arc136/tasks/arc136_b) は、連続する 3 項にこのライブラリと同じ向きの右回転だけを許す。任意の 3 添字を選ぶ操作ではない。入力の 2 列をそのまま `adjacent_triple_rotation_reachable(a,b)` に渡し、真なら `Yes`、偽なら `No` を出力すればよい。重複値も許される。手順の生成や展開は不要。公式 3 サンプルの判定をローカルで確認した（オンライン提出ではない）。

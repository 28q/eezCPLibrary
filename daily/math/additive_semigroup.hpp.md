---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/additive_semigroup.cpp
    title: tests/additive_semigroup.cpp
  - icon: ':warning:'
    path: tests/additive_semigroup_luogu_p2371.cpp
    title: tests/additive_semigroup_luogu_p2371.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/additive_semigroup.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/additive_semigroup.hpp
  bundledCode: "#line 2 \"daily/math/additive_semigroup.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/additive_semigroup.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Distinct sums of arbitrarily many\
    \ copies of nonnegative generators, including 0.\nclass AdditiveSemigroup {\n\
    \    using I = std::int64_t;\n    using U = std::uint64_t;\n    static constexpr\
    \ U limit = std::numeric_limits<I>::max();\n    static constexpr U inf = std::numeric_limits<U>::max();\n\
    \    U gcd_ = 0, mod_ = 0;\n    std::vector<U> dist_;\n\npublic:\n    // Space\
    \ O(m), where m = min positive generator / gcd of generators.\n    // Choose only\
    \ when m is small enough to allocate arrays of length m.\n    template<std::signed_integral\
    \ T = long long> requires (sizeof(T) <= sizeof(I))\n    explicit AdditiveSemigroup(const\
    \ std::vector<T>& generators) {\n        U smallest = inf;\n        for (I x :\
    \ generators) {\n            if (x < 0) throw std::invalid_argument(\"negative\
    \ generator\");\n            if (!x) continue;\n            gcd_ = std::gcd(gcd_,\
    \ U(x));\n            smallest = std::min(smallest, U(x));\n        }\n      \
    \  if (!gcd_) return;\n        mod_ = smallest / gcd_;\n        if (mod_ > dist_.max_size())\
    \ throw std::length_error(\"modulus too large\");\n        const U cap = limit\
    \ / gcd_;\n        std::vector<U> step(mod_, inf);\n        for (I value : generators)\
    \ if (value) {\n            const U x = U(value) / gcd_;\n            const U\
    \ r = x % mod_;\n            if (r) step[r] = std::min(step[r], x);\n        }\n\
    \        step.erase(std::remove(step.begin(), step.end(), inf), step.end());\n\
    \n        dist_.assign(mod_, inf);\n        dist_[0] = 0;\n        std::set<std::pair<U,\
    \ U>> queue{{0, 0}};\n        while (!queue.empty()) {\n            const U d\
    \ = queue.begin()->first;\n            queue.erase(queue.begin());\n         \
    \   for (U w : step) {\n                if (w > cap - d) continue;\n         \
    \       const U next = d + w, to = next % mod_;\n                if (next >= dist_[to])\
    \ continue;\n                if (dist_[to] != inf) queue.erase({dist_[to], to});\n\
    \                dist_[to] = next;\n                queue.emplace(next, to);\n\
    \            }\n        }\n    }\n\n    bool contains(I x) const {\n        if\
    \ (x < 0) return false;\n        if (!gcd_) return x == 0;\n        if (U(x) %\
    \ gcd_) return false;\n        const U y = U(x) / gcd_;\n        return dist_[y\
    \ % mod_] <= y;\n    }\n\n    U count_leq(I x) const {\n        if (x < 0) return\
    \ 0;\n        if (!gcd_) return 1;\n        const U y = U(x) / gcd_;\n       \
    \ U count = 0;\n        for (U d : dist_) if (d <= y) count += (y - d) / mod_\
    \ + 1;\n        return count;\n    }\n\n    U count_range(I lo, I hi) const {\
    \ // inclusive\n        if (lo > hi) return 0;\n        return count_leq(hi) -\
    \ (lo > 0 ? count_leq(lo - 1) : 0);\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/additive_semigroup.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/additive_semigroup.hpp.html\n\
    #include <algorithm>\n#include <concepts>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Distinct sums of arbitrarily many\
    \ copies of nonnegative generators, including 0.\nclass AdditiveSemigroup {\n\
    \    using I = std::int64_t;\n    using U = std::uint64_t;\n    static constexpr\
    \ U limit = std::numeric_limits<I>::max();\n    static constexpr U inf = std::numeric_limits<U>::max();\n\
    \    U gcd_ = 0, mod_ = 0;\n    std::vector<U> dist_;\n\npublic:\n    // Space\
    \ O(m), where m = min positive generator / gcd of generators.\n    // Choose only\
    \ when m is small enough to allocate arrays of length m.\n    template<std::signed_integral\
    \ T = long long> requires (sizeof(T) <= sizeof(I))\n    explicit AdditiveSemigroup(const\
    \ std::vector<T>& generators) {\n        U smallest = inf;\n        for (I x :\
    \ generators) {\n            if (x < 0) throw std::invalid_argument(\"negative\
    \ generator\");\n            if (!x) continue;\n            gcd_ = std::gcd(gcd_,\
    \ U(x));\n            smallest = std::min(smallest, U(x));\n        }\n      \
    \  if (!gcd_) return;\n        mod_ = smallest / gcd_;\n        if (mod_ > dist_.max_size())\
    \ throw std::length_error(\"modulus too large\");\n        const U cap = limit\
    \ / gcd_;\n        std::vector<U> step(mod_, inf);\n        for (I value : generators)\
    \ if (value) {\n            const U x = U(value) / gcd_;\n            const U\
    \ r = x % mod_;\n            if (r) step[r] = std::min(step[r], x);\n        }\n\
    \        step.erase(std::remove(step.begin(), step.end(), inf), step.end());\n\
    \n        dist_.assign(mod_, inf);\n        dist_[0] = 0;\n        std::set<std::pair<U,\
    \ U>> queue{{0, 0}};\n        while (!queue.empty()) {\n            const U d\
    \ = queue.begin()->first;\n            queue.erase(queue.begin());\n         \
    \   for (U w : step) {\n                if (w > cap - d) continue;\n         \
    \       const U next = d + w, to = next % mod_;\n                if (next >= dist_[to])\
    \ continue;\n                if (dist_[to] != inf) queue.erase({dist_[to], to});\n\
    \                dist_[to] = next;\n                queue.emplace(next, to);\n\
    \            }\n        }\n    }\n\n    bool contains(I x) const {\n        if\
    \ (x < 0) return false;\n        if (!gcd_) return x == 0;\n        if (U(x) %\
    \ gcd_) return false;\n        const U y = U(x) / gcd_;\n        return dist_[y\
    \ % mod_] <= y;\n    }\n\n    U count_leq(I x) const {\n        if (x < 0) return\
    \ 0;\n        if (!gcd_) return 1;\n        const U y = U(x) / gcd_;\n       \
    \ U count = 0;\n        for (U d : dist_) if (d <= y) count += (y - d) / mod_\
    \ + 1;\n        return count;\n    }\n\n    U count_range(I lo, I hi) const {\
    \ // inclusive\n        if (lo > hi) return 0;\n        return count_leq(hi) -\
    \ (lo > 0 ? count_leq(lo - 1) : 0);\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/additive_semigroup.hpp
  requiredBy:
  - tests/additive_semigroup_luogu_p2371.cpp
  - tests/additive_semigroup.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/additive_semigroup.hpp
layout: document
title: "\u52A0\u6CD5\u534A\u7FA4\uFF08\u4F5C\u308C\u308B\u548C\u306E\u5224\u5B9A\u3068\
  \u533A\u9593\u5185\u306E\u500B\u6570\uFF09"
---

与えた非負整数をそれぞれ何回でも使えるとき、作れる和を扱う。
空の和 0 も含む。**作り方ではなく異なる値の個数**を数える。

例えば硬貨の額面が 4 と 7 なら、28 は 4 を 7 枚でも 7 を 4 枚でも作れるが、
区間内の個数には 1 回だけ加える。

## API

```cpp
#include "daily/math/additive_semigroup.hpp"
using eez::daily::AdditiveSemigroup;
```

- `AdditiveSemigroup s(a)`：生成元の列を渡す。
  `a` は 64 bit 以下の符号付き整数の `std::vector`。初期化リストも使える。
  重複や 0 は許容し、負数があれば `std::invalid_argument` を投げる。
- `s.contains(x)`：和として作れるかを `bool` で返す。
- `s.count_leq(x)`：$x$ 以下で作れる値の個数を返す。
- `s.count_range(l, r)`：**両端を含む**区間 $[l,r]$ で作れる値の個数を返す。
  $l>r$ なら 0。

クエリの引数は `std::int64_t`。負の値は作れない。
個数は最大 $2^{63}$ なので、戻り値は `std::uint64_t`。
生成元が空または全て 0 なら、作れるのは 0 だけ。

### 使用例

```cpp
#include "daily/math/additive_semigroup.hpp"
#include <cassert>

int main() {
    std::vector<long long> coins{4, 7};
    eez::daily::AdditiveSemigroup s(coins);
    assert(s.contains(28) && !s.contains(17));
    assert(s.count_leq(7) == 3);       // 0, 4, 7
    assert(s.count_range(7, 12) == 4); // 7, 8, 11, 12
}
```

### 原理と計算量

正の生成元があれば、最大公約数 $g$ で全ての生成元を割り、正の最小値を $m$ とする。
$m$ を法とする剰余を頂点とし、生成元 $w$ を加えるコスト $w$ の辺を考える。
Dijkstra 法で 0 から各剰余 $r$ に至る最小の和 $d_r$ を求める。

$m$ 自身を何回でも足せるため、剰余 $r$ で作れる和はちょうど
$d_r, d_r+m, d_r+2m, \ldots$ となる。元の尺度ではこれらを $g$ 倍する。
同じ剰余の生成元は最小のものだけ残せばよい。
クエリの上限を超える経路は非負の辺を追加しても上限以下に戻らないため、探索しない。

生成元の個数を $n$、最大値を $A$、残した非零剰余の数を $k$ とする。

- 前処理：$O(n\log A+m(k+1)\log m)$ 時間、入力を除き $O(m)$ 空間。
- `contains`：$O(1)$、`count_leq` と `count_range`：$O(m)$。
- 正の生成元がなければ前処理 $O(n)$、空間と各クエリは $O(1)$。

**$m$ が小さい場合に使う。** クエリの上限には比例しないが、
$m$ 個の距離を保存できるメモリが必要。
配列長が `vector` の上限を超えれば `std::length_error` を投げる。

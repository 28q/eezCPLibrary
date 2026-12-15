---
title: 加法半群（作れる和の判定と区間内の個数）
documentation_of: ../../daily/math/additive_semigroup.hpp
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

- 前処理：$O(n\log(A+1)+m(k+1)\log(m+1))$ 時間、入力を除き $O(m)$ 空間。
- `contains`：$O(1)$、`count_leq` と `count_range`：$O(m)$。
- 正の生成元がなければ前処理 $O(n)$、空間と各クエリは $O(1)$。

**$m$ が小さい場合に使う。** クエリの上限には比例しないが、
$m$ 個の距離を保存できるメモリが必要。
配列長が `vector` の上限を超えれば `std::length_error` を投げる。

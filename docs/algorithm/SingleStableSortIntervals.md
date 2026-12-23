---
title: 1 回の区間安定ソートで 2 列を一致させる全区間
documentation_of: ../../daily/algorithm/SingleStableSortIntervals.hpp
---

2 列 $P,Q$ とキーの順序が与えられる。$P$ の 1 区間だけをキー順に安定ソートすると $Q$ になる区間を、**すべて**求める。
値の重複を許し、キーが等しい要素は元の相対順を保つ。区間は 0 始まりの半開区間 $[l,r)$。

**例**：$P=(1,3,2,4,0)$、$Q=(1,2,3,4,0)$。昇順ソートで一致するのは $l\in\lbrace 0,1\rbrace$、$r\in\lbrace 3,4\rbrace$ の 4 通り。末尾の $0$ を含めると一致しない。

## API

`eez::daily::single_stable_sort_intervals(p,q,comp)` は `vector<StableSortIntervalRegion>` を返す。

- 各領域は `l_first <= l <= l_last`、`r_first <= r <= r_last`、さらに **`l <= r`** を同時に満たす区間を表す。`region.contains(l,r)` で判定できる。異なる領域が同じ区間を含むことはない。
- `comp` は厳密弱順序で、既定は昇順の `std::less<>`。降順は `std::greater<>{}`。レコードのキーを比べる比較器も渡せる。レコード全体の `==` は比較器の同値関係より細かくてよいが、等しいレコードのキーは等しいこと。
- 不可能な場合や長さが異なる場合は空。$P=Q$ なら、空区間を含む、すでに整列したすべての区間が該当する。空列でも唯一の区間 $[0,0)$ が返る。
- 列の `size()` と定数時間の添字アクセスが必要。入力の要素は変更もコピーもしない。

## 使用例

```cpp
#include "daily/algorithm/SingleStableSortIntervals.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using Item = std::pair<int,char>;
    std::vector<Item> p{ {2,'a'},{1,'b'},{2,'c'}};
    std::vector<Item> q{ {1,'b'},{2,'a'},{2,'c'}};
    auto by_key = [](const Item& x, const Item& y) { return x.first < y.first; };
    auto v = eez::daily::single_stable_sort_intervals(p, q, by_key);
    assert(v.size() == 1 && v.front().contains(0, 2) && v.front().contains(0, 3));
    std::swap(q[1], q[2]); // キー順は同じでも a,c の相対順が逆になった
    assert(eez::daily::single_stable_sort_intervals(p, q, by_key).empty());
}
```

## 判定方法

$P\ne Q$ のとき、不一致位置をすべて覆う最小区間を $[a,b)$ とする。有効なソート区間は必ずこれを含み、対応する $Q$ の区間は整列済みである。

1. $Q[a,b)$ がキー順か確かめ、同じキーをもつ連続部分に分ける。
2. $P[a,b)$ を先頭から読み、各要素に対応するキーの部分を二分探索する。そのキーで次に来るべき **レコード全体** と一致するか確かめる。この照合は安定ソートした結果が $Q[a,b)$ であるための必要十分条件である。
3. 区間の外側では $P$ と $Q$ が一致している。各キーに着目したとき、外側で加わるレコードは同じ接頭列・接尾列になるため、区間を広げてもキー内の順序を変えたり、不一致を修復したりできない。したがって照合に成功すれば、$Q$ の順序を保つ範囲で $a$ を左、$b$ を右へ独立に広げた区間がちょうど全解になる。

$P=Q$ のときは各極大整列区間に含まれる部分区間だけを返す。左端の担当範囲を分け、境界の空区間が重複しないようにする。

## 計算量

長さを $N$、最小不一致区間の長さを $M$、その区間の $Q$ の異なるキー数を $D$ とする。要素比較を定数時間とする。

- $P\ne Q$：$D\ge2$ なら時間 $O(N+M\log D)$、$D=1$ なら $O(N)$。補助領域 $O(D)$。解は高々 1 領域。
- $P=Q$：時間 $O(N)$、結果を除く補助領域 $O(1)$。全区間を列挙せず、各極大整列区間を 1 領域にまとめる。

区間を順次ソートして列を更新する用途は、[RangeStableSort](../../fast/data-structure/RangeStableSort.hpp.html) を参照。

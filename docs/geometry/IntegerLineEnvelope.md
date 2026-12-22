---
title: 整数区間で最小・最大の直線が切り替わる位置を列挙する
documentation_of: ../../fast/geometry/IntegerLineEnvelope.hpp
---

直線集合と整数の閉区間 $[L,R]$ に対し、$ax+b$ を最小（または最大）にする直線が一定な区間を左から順に求める。
例えば候補の料金が「単価 × 個数 ＋ 固定費」のとき、個数ごとに最安プランを求めず、プランが変わる個数だけを取り出せる。

```cpp
#include "fast/geometry/DynamicConvexHull.hpp"
#include "fast/geometry/IntegerLineEnvelope.hpp"
#include <cassert>

int main() {
    eez::fast::DynamicConvexHull h;
    h.insert({2, 0}); h.insert({0, 4});   // 2x と 4
    auto v = eez::fast::minimum_line_runs(h, 0, 5);
    assert(v.size() == 2);
    assert(v[0].first == 0 && v[0].last == 1 && v[0].line.first == 2);
    assert(v[1].first == 2 && v[1].last == 5 && v[1].value_at(5) == 4);
    h.erase({0, 4});
    assert(eez::fast::minimum_line_runs(h, 0, 5).size() == 1);
}
```

## API

- `minimum_line_runs(h,L,R)` / `maximum_line_runs(h,L,R)`：両端を含む極大区間の列。空集合または $L>R$ なら空。
- 各 `IntegerLineRun{first,last,line}` の `line=(a,b)` は係数の組。同値なら $(a,b)$ の辞書順最小を選ぶ。
  係数は符号付き 32 bit、$x,L,R$ は符号付き 64 bit の全域。`value_at(x)` はその直線の値を符号付き 128 bit で返す。
- `h` には係数 $(a,b)$ を点として登録する。[DynamicConvexHull](https://28q.github.io/eezCPLibrary/fast/geometry/DynamicConvexHull.hpp.html) または [IndexedDynamicHull](https://28q.github.io/eezCPLibrary/fast/geometry/IndexedDynamicHull.hpp.html) をそのまま渡せる。更新は元のクラスに対して行い、列挙は集合を変更しない。

## 計算量

出力が $K$ 区間、支持点の照会が $T$ 時間なら、空でない集合・範囲で $O(KT)$ 時間・$O(K)$ 追加領域。
上記の凸包で異なる点が $N$ 個なら、$N\ge2$ で $O(K\log N)$。点が 1 個なら定数時間。
空集合は左端の照会だけ、空範囲は照会しない。座標幅の二分探索や全凸包の展開は不要。

両端で同じ直線が最適なら、他の直線との値の差が一次式なので途中でも同じ直線が勝つ。
異なる場合、右端の直線が左端の直線に初めて勝つ整数 $t$ を厳密な整数除算で求め、$t-1$ と $t$ の勝者を調べて左右に分ける。
切れ目が本当の切替なら、未発見の切替が 1 個減る。切替でないなら、そこで勝つのは両端と異なる直線なので、左右に少なくとも 1 個ずつ未発見の切替が残る。
したがって分割回数は $O(K)$。実数でしか勝たない直線は列挙しない。有理数上の切替も必要なら [ParametricOptimumEnvelope](https://28q.github.io/eezCPLibrary/daily/optimization/ParametricOptimumEnvelope.hpp.html) を使う。

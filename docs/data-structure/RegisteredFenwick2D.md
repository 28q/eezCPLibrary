---
title: 座標を事前登録する疎な2次元 Fenwick 木 (RegisteredFenwick2D)
documentation_of: ../../daily/data-structure/RegisteredFenwick2D.hpp
---

更新する点の座標だけが先に分かっているときに、点の重みの加算と
長方形内の総和を扱います。問い合わせの境界座標は登録不要です。

```cpp
#include "daily/data-structure/RegisteredFenwick2D.hpp"

int main() {
    std::vector<std::pair<long long, long long>> points;
    points.emplace_back(-2, 7);
    points.emplace_back(10, 9);
    eez::daily::RegisteredFenwick2D<long long> sums(points);
    if (!sums.add(-2, 7, 4) || !sums.add(10, 9, 6)) return 1;
    return sums.rectangle(-10, 0, 0, 12) != 4;
}
```

## API

型名は `eez::daily::RegisteredFenwick2D<T>` です。
座標は `long long` で、`Point` は座標の組です。
`T{}` は加法単位元とし、`+` と `-` は加法可換群の演算とします。
固定幅整数を重みに使う場合は、中間計算も表現範囲に収めてください。

- `RegisteredFenwick2D(std::span<const Point> registered)`:
  更新できる座標を登録します。重複は一つにまとめ、初期値はすべて `T{}` です。
- `bool add(Coord x, Coord y, const T& delta)`:
  登録済みの点に `delta` を加算して `true` を返します。
  座標の組が未登録なら、状態を変えず `false` を返します。
- `T prefix(Coord x, Coord y) const`:
  横座標が `x` 未満、縦座標が `y` 未満の点の重みの総和です。
- `T rectangle(Coord l, Coord r, Coord d, Coord u) const`:
  半開長方形 `[l,r) × [d,u)` 内の総和です。
  幅または高さが正でなければ `T{}` を返します。

入力座標数を N、重複を除いた点数を K とします。
構築は O(N log(N+1)) 時間・O(N+K log(K+1)) 一時領域、
構築後は O(K log(K+1)) 領域です。
更新と問い合わせは O(log²(K+1)) 時間です（K = 0 では定数時間）。
座標同士の加減算はせず、大小比較だけで処理します。
ただし右端・上端は排他的で、`LLONG_MAX` を超える境界は指定できません。

横座標で外側の Fenwick 木を作り、各節が管轄する点の縦座標だけを
内側の Fenwick 木に登録します。`prefix` の 4 通りの差から長方形和を求めます。
C++20 で動作し、AVX2 は不要です。

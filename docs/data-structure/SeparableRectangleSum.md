---
title: 分離重み付きの静的な長方形加算・長方形総和 (SeparableRectangleSum)
documentation_of: ../../daily/data-structure/SeparableRectangleSum.hpp
---

すべての長方形加算を先に与え、問い合わせ長方形との共通部分の
重み付き面積をまとめて求めます。単位マスを数えるほか、
横方向と縦方向の重みを別々に指定できます。

```cpp
#include "daily/data-structure/SeparableRectangleSum.hpp"

int main() {
    using namespace eez::daily;
    std::vector<WeightedRectangle<int, long long>> updates;
    updates.push_back({ {0, 0, 3, 2}, 2});
    std::vector<HalfOpenRectangle<int>> queries;
    queries.push_back({1, -1, 2, 1});
    auto ans = separable_rectangle_sum<int, long long>(
        updates, queries, [](long long x) { return x * x; },
        [](long long y) { return y; });
    return ans[0] != 6; // 2 * (2² - 1²) * (1 - 0)
}
```

## API

`eez::daily::separable_rectangle_sum<Coord,T>(updates, queries, F, G, zero=T{})`。
updates は `std::span<const WeightedRectangle<Coord,T>>`、
queries は `std::span<const HalfOpenRectangle<Coord>>` を渡します。
`WeightedRectangle` のフィールドは `box, weight`、
`HalfOpenRectangle` は `left, bottom, right, top` です。

長方形は `[left,right) × [bottom,top)` とします。
加算値が w の長方形と問い合わせの共通部分 `[l,r) × [d,u)` は、
`w * (F(r)-F(l)) * (G(u)-G(d))` を寄与します。
戻り値の順番は queries と同じです。幅・高さのどちらかが 0 なら寄与はありません。
境界の順が逆なら `std::invalid_argument`。更新・照会の全境界を先に検査し、不正な長方形があれば F・G を一度も呼ばない。

座標型では大小比較のみを使い、座標の差や +1 は計算しません。
F と G は座標を T へ写す累積重み。同じ座標には毎回同じ値を返すこと。
単調性は不要で、累積値の差が負なら寄与も負になり得る。問い合わせは座標順で処理するが、答えは入力順。
整数格子上で `F(x)=x, G(y)=y` とすれば通常の総和です。
T は加減乗算ができる可換環で、zero は加法単位元です。
演算の表現範囲は呼び出し側で管理してください。

加算長方形を境界の差分点に変換し、横方向に走査しながら
縦方向の Fenwick 木に 4 種の係数を足します。
同じ横座標の問い合わせは加算より先に処理します。
加算数 U と問い合わせ数 Q の合計を N として、
$O(N\log N)$ 時間・$O(N)$ 領域を使う。$N\le1$ なら定数時間。座標比較・環演算が定数時間の場合の値。
空の長方形は F・G を呼ばない。空でない加算・照会それぞれ一件につき F を2回、G を4回呼ぶ。各呼び出しの計算費用は上の時間に別途加える。C++20 で動作し、SIMD は不要です。

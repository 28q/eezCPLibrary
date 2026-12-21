---
title: 重み付き Slope Trick (WeightedSlopeTrick)
documentation_of: ../../daily/optimization/WeightedSlopeTrick.hpp
---

## 問題

折れ曲がりの追加や区間最小化を繰り返す区分線形凸関数に対して、最小値、最小点の区間、指定座標での値を求める。重みの回数だけ折れ曲がりを追加する必要はない。

```cpp
#include "daily/optimization/WeightedSlopeTrick.hpp"

int main() {
    eez::daily::WeightedSlopeTrick f(37);
    f.add_abs(0, 2);
    f.add_abs(3, 2);
    auto [l, r] = f.minimizers(); // 両端を含めて [0, 3]
    if (l != 0 || r != 3 || f.minimum() != 6) return 1;
    f.shift(-2, 1);
    return f.evaluate(-2) != 6 || f.evaluate(4) != 6 || f.evaluate(5) != 10;
}
```

## API

型名は `eez::daily::WeightedSlopeTrick` です。初期状態はどの点でも 0 です。
座標と重みは `long long`、関数の値を返す `Wide` は符号付き 128 bit 整数です。
GCC / Clang の C++20 と 128 bit 整数拡張を使います。SIMD は不要です。
コピーはできませんがムーブできます。

- `add_left(a, w=1)`: `w * max(a-x, 0)` を加えます。
- `add_right(a, w=1)`: `w * max(x-a, 0)` を加えます。
- `add_abs(a, w=1)`: `w * abs(x-a)` を加えます。
- `shift(lo, hi)`: 各 x の値を、閉区間 `[x-hi, x-lo]` 内での変更前の
  最小値に置き換えます。 `lo <= hi` が必要です。
- `clear_left()` / `clear_right()`: 各 x の値をそれぞれ
  `y >= x` / `y <= x` での変更前の最小値に置き換えます。
- `minimum() const`: 関数全体の最小値。
- `minimizers() const`: 最小値をとる閉区間の両端点。
  無限に続く側は `std::nullopt` です。
- `evaluate(x) const`: 指定した座標での関数の値。状態は変わりません。

重みは非負です。全履歴で足した重みの合計は `LLONG_MAX` 以下が必要です。
`add_abs` は左右に足すため 2w と数え、`clear_left/right` でも使用量は戻りません。
負の重み、または `shift(lo,hi)` の `lo>hi` は `std::invalid_argument`。累積重みの上限超過、折れ点が座標の表現範囲から出る移動、128 bit に収まらない評価結果では `std::overflow_error`。

左右の折れ点を各座標の重みの合計として集約したランダム化二分探索木で保持します。
左向きの項を追加すると、右側で a より小さい折れ点から必要量だけ切り出して
左側へ移し、重みと座標の加重和から最小値の増分を求めます。
左右の相異なる折れ点の総数を $B$ とする。$B\ge2$ で領域 $O(B)$、項の追加・評価は期待 $O(\log B)$。小さい場合は定数で、移動・最小値・最小点区間は常に $O(1)$。
片側の消去時間は、消去した相異なる折れ点数に比例します。
コンストラクターで固定 seed を指定できます。

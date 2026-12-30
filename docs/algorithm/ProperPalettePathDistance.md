---
title: 隣接異値制約付きの一点 mod 加減算による列変換
documentation_of: ../../daily/algorithm/ProperPalettePathDistance.hpp
---

隣同士の色を異なるまま保ち、一点の色を環状の色順で一段だけ進退して指定列へ変える。 最小操作回数または到達不能。

## API

`eez::daily::proper_palette_path_distance(p,q,palette)`

色数 M≥2、値域 [0,M)。N≤200000、M≤1000000 の範囲（超過は `std::length_error`）。入力の隣接同色や不能は `std::nullopt`。

**計算量：** 中央値選択の平均 $O(N)$ 時間、$O(N)$ 空間（std::nth_element）。

## 使用例

~~~cpp
#include "daily/algorithm/ProperPalettePathDistance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,1},q{1,2};
    assert(proper_palette_path_distance(p,q,3)==2);
    assert(!proper_palette_path_distance(p,std::vector<int>{1,0},2));
}
~~~

## 成立する理由

各列を、隣接差が 1 以上 $M-1$ 以下になるよう整数直線へ持ち上げる。一点の合法な変更は対応する座標の ±1。目標側は全体に $tM$ を足した全てが候補。$M>2$ では、二つの道の座標別の最小値まで一方ずつ下げて戻せる。下げたい点を隣が妨げるならその隣も下げる必要がある。隣接差の下限と上限は異なり、同じ辺が両方向を妨げることはないため、道上の依存列は必ず止まる。よって各持ち上げ間の座標差の絶対値和が達成可能。両列の差の中央値の上下にある $M$ の倍数だけ試す。$M=2$ で長さ 2 以上では全点が凍結する。

関連問題：[AtCoder ARC182 D](https://atcoder.jp/contests/arc182/tasks/arc182_d)。

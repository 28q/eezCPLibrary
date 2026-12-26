---
title: 各袋を少なくとも一度覆う最短の値域を求める
documentation_of: ../../daily/algorithm/RepresentativeValueRange.hpp
---

複数の整数袋が与えられる。各袋から 1 個ずつ代表を選ぶ。 全代表を含む幅最小の閉区間と各袋の代表添字を求める。

## API

`representative_range(bags)` は `optional<RepresentativeValueRange>`。空の袋がある場合・袋が 0 個の場合は解なし。同じ幅は左端の小さい方を採用する。

~~~cpp
#include "daily/algorithm/RepresentativeValueRange.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> a{ {4,10,15,24,26},{0,9,12,20},{5,18,22,30} };
    auto p=representative_range(a); assert(p && p->low==20 && p->high==24);
}
~~~

## 正当性と計算量

全要素を値順にまとめ、右端を進めながら全袋を覆う限り左端を縮める。最適区間の両端は選んだ値でよく、各右端で最も狭い候補を必ず検査する。最良区間を得てから各袋を再走査する。

合計 $T$ 要素、袋数 $K$ に対し時間 $O(T\log T+K)$、空間 $O(T+K)$。

## 用途

CF1413C *Perform Easily* では、音符 $b_i$ と六つの弦の値 $a_j$ に対して、音符ごとの候補袋 $\{b_i-a_j\}$ を作る。各音符で使う弦を一つずつ選んで差の幅を最小化する問題は、この API の一回の呼び出しに帰着する（別の操作ではない）。

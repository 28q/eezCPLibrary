---
title: 指定点を含む極大同値区間の一括代入による等値化
documentation_of: ../../daily/algorithm/GrowingComponentFloodPaint.hpp
---

起点を一つ選び、そこを含む極大同色区間全体の塗り替えだけで指定色の一様列を作る。 最小手数の起点と塗り替え色列。

## API

`eez::daily::growing_component_flood_paint(p,final_color,run_limit)`

空列は seed=0・色列空（添字を使わない）。色は任意の int。圧縮後の連数が run_limit（既定 1500、ハード上限 20000）を越えると `std::length_error`。

**計算量：** 連数 $R$ として $O(N+R^2)$ 時間、$O(R^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/GrowingComponentFloodPaint.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,2,1};
    auto a=growing_component_flood_paint(p,1);
    assert(a.seed==1 && a.colors.size()==1);
}
~~~

## 成立する理由

同色連を一つに圧縮する。終端でない塗り替えでどちらの隣の色にも合わせない手は区間を広げず省略できる。区間 [l,r] を吸収し終え、現在色がいずれの端の元の色かを二状態にする。最後に左端または右端を加えた一つ小さい区間から、必要な色変更があるときだけ一手足す。同色の両側を一度に取る場合は、二つ目の取り込みが追加 0 手となる。最後の全体一色の塗り替えも候補に入れる。

---
title: 重みの幅を最小化して端から端まで区間をつなぐ
documentation_of: ../../daily/algorithm/NarrowWeightIntervalCover.hpp
---

閉区間に符号付き重みがある。選んだ区間を乗り継いで整数直線の零から $D$ に行けるようにするとき、最大重みと最小重みの差を最小にする。

## API

`eez::daily::narrow_weight_interval_cover(d,intervals)`

実現する指示番号と最小重み幅。つなげないと nullopt。 各区間は $0\le l<r\le D$。$D=0$ には空の選択を返す。番号は入力順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M\log M)$ 時間、$O(M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NarrowWeightIntervalCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=narrow_weight_interval_cover(4,{ {0,2,3},{2,4,5},{1,4,8} }); assert(p && p->width==2);
}
~~~

## 成立する理由

重みを昇順に並べ、許す重み帯を一つの窓にする。両端を動かして端点間の各隙間の被覆数を区間加減算し、全隙間の最小被覆数が正の間は左端を詰められる。

**関連問題：** [CF1555E](https://codeforces.com/contest/1555/problem/E)

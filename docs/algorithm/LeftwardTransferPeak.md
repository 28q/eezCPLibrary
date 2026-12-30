---
title: 左隣への単位移送による列の最大値の最小化
documentation_of: ../../daily/algorithm/LeftwardTransferPeak.hpp
---

非負の整数列で、右の点から左隣へ1単位ずつ移せる。最終列の最大値の最小値と移送量を求める。

## API

`eez::daily::leftward_transfer_peak(a)`

最小最大値 `peak`、各境界を左に渡る量 `crossings`。 右端の境界から順に出力量を移すと、途中で在庫が不足しない。負値は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(N)$ 空間（出力）。

## 使用例

~~~cpp
#include "daily/algorithm/LeftwardTransferPeak.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=leftward_transfer_peak({3,7,1,6});
    assert(x.peak==5 && x.crossings==std::vector<std::int64_t>({2,0,1}));
}
~~~

## 成立する理由

接頭辞の和は減らせないため、各接頭辞平均の天井が最大値の下限となる。その最大を $H$ とし、右から $H$ を超えた分だけ左へ送る。左端で $H$ を超えて余ることは、ある接頭辞の和が長さ×$H$ を超えることを意味するので起こらない。

**関連問題：** [LC2439](https://leetcode.com/problems/minimize-maximum-of-array/)

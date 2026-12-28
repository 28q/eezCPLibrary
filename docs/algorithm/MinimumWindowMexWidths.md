---
title: 区間長ごとの最小MEXと実現する左端をすべて求める
documentation_of: ../../daily/algorithm/MinimumWindowMexWidths.hpp
---

整数列と区間長 $1,\ldots,N$ に対し、その長さの連続区間の MEX として可能な最小値と一つの左端を求める。

## API

`eez::daily::minimum_window_mex_widths(a)`

出力 [w−1] が mex と left。MEX は不在の最小非負整数。 範囲外や負の値も可。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumWindowMexWidths.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=minimum_window_mex_widths({0,2,0}); assert(v[0].mex==0 && v[2].mex==1);
}
~~~

## 成立する理由

各値が出ない最長連続区間を計算する。値を0から試し、その値が現れずに入る幅のうち未回答のものを埋める。小さい値なら既にその幅が埋まっているため、今の不在値がそのまま最小MEX。

**関連問題：** [ABC194E](https://atcoder.jp/contests/abc194/tasks/abc194_e)

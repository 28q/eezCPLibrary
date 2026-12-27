---
title: 全ての長さ k の窓に現れる最小ラベルを長さ別に求める
documentation_of: ../../daily/algorithm/EveryWindowMinimumLabel.hpp
---

整数列に対して、長さ $k$ の連続区間すべてに現れる値のうち最小のものを、各 $k$ について求める。

## API

`eez::daily::every_window_minimum_label(a)`

長さ順の optional 列。共通値がなければ nullopt。 値は任意の int。添字 $k-1$ が長さ $k$ に対応する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EveryWindowMinimumLabel.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=every_window_minimum_label({3,1,3,2}); assert(!p[0] && p[1]==3 && p[2]==1);
}
~~~

## 成立する理由

ラベルのない連続区間の最長長さが $k$ 未満であることが必要十分。左右の番兵を含む最大出現間隔を求め、使える最短長に登録して小さい候補を長い窓へ伝える。

**関連問題：** [CF1416A](https://codeforces.com/contest/1416/problem/A)

---
title: 二つの部分列への振り分けで増加する隣接対を最少化する
documentation_of: ../../daily/algorithm/TwoTrackRisePartition.hpp
---

整数列を元の順序を保った二列へ振り分ける。二列のそれぞれで直前より値が大きい箇所の総数を最小化する。

## API

`eez::daily::two_track_rise_partition(a)`

最小個数と各位置の振り分け先（0 または 1）。 片方または双方の列が空でもよい。負値・重複値に対応。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、出力を除く補助領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/TwoTrackRisePartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_track_rise_partition({1,2,3,4}); assert(p.rises==2 && p.track.size()==4);
}
~~~

## 成立する理由

空の末尾を $+\infty$ とする。追加先が二つとも無償なら小さい末尾を置換し、大きい末尾を残す。両方で増加なら同じ理由で小さい末尾を置換する。一方だけが無償ならそこを選ぶ。有償の方を選んで温存した大きい末尾が後で節約できるのは、その列の次の採用時の一回までで、それ以降は末尾が同じになる。

**関連問題：** [CF1919C](https://codeforces.com/problemset/problem/1919/C)

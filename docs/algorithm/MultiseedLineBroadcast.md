---
title: 複数初期1から隣接0を同時に1にする最小操作回数
documentation_of: ../../daily/algorithm/MultiseedLineBroadcast.hpp
---

初期二値列 P の1から開始する。各同時操作の開始時に値1である位置は、隣接する0を高々1点ずつ1へ変更できる。目標二値列 Q に一致する最小同時操作回数を求める。 最少ラウンドと、各種点からの両腕の広げ方。

## API

`eez::daily::multiseed_line_broadcast(p,q)`

P,Q は二値。元の 1 は消せず、目標 0 は通過できない。各種点について left_cells, right_cells と left_first を返す。先に選んだ方向は第1ラウンド、反対は第2ラウンドから毎回一セル伸ばす（長さ0の腕は動かさない）。不正・不能は `std::nullopt`。 N が INT_MAX/2 を超えると `std::length_error`。

**計算量：** $O(N\log(N+1))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MultiseedLineBroadcast.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,0,0,1},q(5,1);
    auto a=multiseed_line_broadcast(p,q);
    assert(a && a->rounds==2 && a->seeds.size()==2);
}
~~~

## 成立する理由

期限 $T$ で、ある起点が両側に伸ばすなら、一方は高々 $T$、もう一方は高々 $T-1$ セルまで。隣接起点間の空白は左右から埋めるしかなく、両腕の容量の和が空白長以上なら割当可能。区間端は片側だけで覆う。各起点が最初に通知する側を二状態の DP にし、期限の可否を二分探索する。目標の連結成分に起点が一つもなければ不能。

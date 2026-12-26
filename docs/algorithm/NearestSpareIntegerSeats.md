---
title: 各希望番号に最も近い未割当の整数枠を取り出す
documentation_of: ../../daily/algorithm/NearestSpareIntegerSeats.hpp
---

初期の利用可能な番号が整数閉区間の列で与えられる。希望番号ごとに最も距離が小さい未使用番号を割り当て、同距離なら小さい方を選ぶ。 各希望への実割当または在庫切れを逐次返す。

## API

`NearestSpareIntegerSeats(intervals)` と `take(preferred)`。符号付き64ビット全域に対応し、重複・隣接区間はまとめる。初期から空でもよい。

~~~cpp
#include "daily/algorithm/NearestSpareIntegerSeats.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int64_t,std::int64_t>> a{ {1,2},{6,7} }; NearestSpareIntegerSeats seats(a); assert(seats.take(4)==2 && seats.take(4)==6);
}
~~~

## 正当性と計算量

未割当の整数を互いに離れた極大区間で管理する。希望値が区間内ならその値を取れる。含まれないときは直前の区間の右端と直後の区間の左端だけが最近傍候補。選んだ番号を含む区間を消して左右の残りを戻す。整数端でも左右が空のときに加減算しない。

初期区間数 $N$ に対し構築 $O(N\log N)$、現存区間数 $D$ で一回の割当 $O(\log(D+2))$、空間 $O(D)$。

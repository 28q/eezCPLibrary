---
title: 二つの倉庫間で容器ごと交互に四回運び、最初の倉庫の正味変化を列挙する
documentation_of: ../../daily/algorithm/FourDayPailExchanges.hpp
---

各倉庫に容量が既知の容器がある。初日は第一から第二、二日目は逆向き、以降も交互に、出発側の容器一個を満たして運び、中身を移し容器も到着側に残す。各倉庫の液は十分にある。 四日後に第一倉庫で生じうる正味液量変化を、重複なし昇順で返す。

## API

`four_day_pail_exchanges(first,second)`。非負32ビット容量、全容器30個以下。運べる容器がない日はその経路を採らない。

~~~cpp
#include "daily/algorithm/FourDayPailExchanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1},b{5}; auto z=four_day_pail_exchanges(a,b); assert((z==std::vector<std::int64_t>{0,4}));
}
~~~

## 正当性と計算量

容器に固有番号を振り、その日の第一倉庫内の番号集合だけを保持する。持ち出すたび所属を反転し、第一倉庫の液量に符号付き容量を足す。四回の全手順を列挙して変化量を整列・重複除去すればよい。

全容器数 $N$、四手列数 $L$ に対して時間 $O(N^4+L\log(L+2))$、空間 $O(N+L)$。

---
title: 希望席付きの券を運行回に分け、必要回数と前席への昇格数を順に最小化する
documentation_of: ../../daily/algorithm/ReservedSeatPromotions.hpp
---

各券に顧客と希望席番号がある。一回の運行に各顧客・各席は一度まで。希望席か、それより小さい番号の席を使え、後者なら昇格一件と数える。 全券を使うための最少運行回数と、その回数における最少昇格数を返す。

## API

`reserved_seat_promotions(seat_count,tickets)`。各券は `{0始まり席,顧客番号}`。空なら両方0。

~~~cpp
#include "daily/algorithm/ReservedSeatPromotions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::uint32_t>> a{ {1,0},{1,1},{1,2} }; auto z=reserved_seat_promotions(2,a); assert(z.rides==2 && z.promotions==1);
}
~~~

## 正当性と計算量

同じ顧客の最大券数および、先頭 $j$ 席を希望する総数を $j$ で割り切り上げた値の最大が回数の下界 $R$。希望席に最大 $R$ 枚残し、超過分を前方の空きへ置けることは接頭辞条件から従う。顧客と割当済み席を二部グラフの両側にして各券を辺とすれば最大次数は $R$ 以下。二部多重グラフの辺彩色定理により $R$ 色、すなわち $R$ 回で運行できる。各席の超過分だけが昇格を強制され、この構成は下界通り。

券数 $N$、顧客種類 $C$、席数 $S$ として時間 $O(N\log(C+2)+S)$、空間 $O(C+S)$。

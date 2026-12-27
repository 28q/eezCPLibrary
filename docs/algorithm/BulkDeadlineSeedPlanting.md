---
title: 種類ごとに在庫と生育日数がある種を植えて収益を最大化する
documentation_of: ../../daily/algorithm/BulkDeadlineSeedPlanting.hpp
---

全 $D$ 日に一日あたり最大 $X$ 個を植えられる。各種は数量、生育日数、販売額が指定され、収穫が最終日に間に合う場合だけ収益になる。 最大収益と、種類ごとの植付個数を返す。

## API

`bulk_deadline_seed_planting(days,slots,seeds)`。日数、日当たり枠、数量、成長日数、単価は32ビット非負整数。植付可能日数は $\max(0,D-L_i)$、収益の総和が64ビットに収まらなければ例外。

~~~cpp
#include "daily/algorithm/BulkDeadlineSeedPlanting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<SeasonalSeedStock>a{ {4,2,9},{8,0,3} }; auto z=bulk_deadline_seed_planting(4,1,a); assert(z.revenue==24 && z.planted[0]==2);
}
~~~

## 正当性と計算量

最終植付日を大きい順に見て、同じ期限の品を最大ヒープに加える。次の期限までの空き日に、現時点で植えられるもののうち最も高価な種を割り当てる。選ばなかった高価な品がそれより前の日にあるなら交換でき、前に無ければ追加して改善できる。在庫の同種は一括で扱い、日数や数量に比例する配列を作らない。

種類数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。

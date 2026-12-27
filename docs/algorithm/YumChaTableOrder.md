---
title: 卓全体の茶代・サービス料・皿数制限を満たして点心の評価を最大化する
documentation_of: ../../daily/algorithm/YumChaTableOrder.hpp
---

卓人数 $P$ と一人あたり予算・茶代、各皿の価格と全員分の合計評価がある。各種類の皿は二皿まで、卓には合計 $2P$ 皿まで。茶と料理の合計に10%のサービス料を加え、合計は単位通貨に切り上げる。 予算内の最大評価合計を返す。平均評価はこれを人数で割る。

## API

`yum_cha_table_order(people,budget_per_person,tea_per_person,dishes)`。皿は `{price,table_favor}`。人数1..50、茶代を除いた使用可能な料理代は1万以下。茶代だけで予算超過なら `nullopt`。

~~~cpp
#include "daily/algorithm/YumChaTableOrder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {6,27},{10,37} }; assert(yum_cha_table_order(4,10,5,a)==64);
}
~~~

## 正当性と計算量

予算合計 $B$ に対してサービス料込みの支払条件は、税前小計 $s\le\lfloor10B/11\rfloor$ と同値。茶代を引いた残りを料理代の上限にする。各品を二枚の0/1候補として、皿数と価格の双方が増えない向きに更新すれば、赤字なく最大評価を選べる。

料理の種類数 $N$・利用可能価格 $C$ として時間 $O(NP(C+1))$、空間 $O(P(C+1))$。

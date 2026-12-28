---
title: 貸出・返却・損傷イベントから利用者ごとの請求を集計する
documentation_of: ../../daily/algorithm/RentalEventBilling.hpp
---

車種ごとの料金表に対し、一人一台の貸出、距離付き返却、割合付き損傷を時刻順に処理する。 利用者別の料金を返す。貸出が重なる、未貸出への記録がある、未返却などの矛盾はその人だけ無効。

## API

<code>RentalEventBilling(catalog)</code> の <code>pickup(name,type), give_back(name,km), damage(name,percent), charges()</code>。料金は非負32ビット、総額は64ビットに収まること。

~~~cpp
#include "daily/algorithm/RentalEventBilling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RentalEventBilling b({ {"van",{101,3,2}} });b.pickup("p","van");b.damage("p",1);b.give_back("p",4);assert(b.charges().at("p")==13);
}
~~~

## 正当性と計算量

各人の現在の車種・累積料金・恒久的な違反印を順に更新する。損傷費用は各イベントごとに切り上げる。最後に貸出中なら精算できない。

車種数 $M$、利用者数 $N$。イベントごと $O(\log N+\log M)$、一覧 $O(N\log N)$、空間 $O(N+M)$。文字列の比較費用を除く。

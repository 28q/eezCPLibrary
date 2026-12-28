---
title: 班長の能力を全員が使える試合で、しきい値を厳密に超える班の最大数を求める
documentation_of: ../../daily/algorithm/CaptainBoostedTeams.hpp
---

各人の能力があり、一班の得点は人数と班内の最大能力の積になる。互いに素な任意の班を作り、余った人は参加しなくてよい。 得点がしきい値を超える最多の班とそのメンバーを返す。

## API

`captain_boosted_teams(strength,threshold)`。能力は非負32ビット、しきい値は非負64ビット。班の先頭添字が班長。

~~~cpp
#include "daily/algorithm/CaptainBoostedTeams.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{7,6,1,1,1};auto z=captain_boosted_teams(a,10);assert(z.size()==2);
}
~~~

## 正当性と計算量

残る最強者を班長にするのが必要人数を最少にする。必要な他メンバーは最弱者から取ってよく、より強い人を残すと将来の班長候補が悪化しない。残り人数が最強者に必要な数にも足りなければ以後の全班も作れない。

時間 $O(N\log N)$、空間 $O(N)$。

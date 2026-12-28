---
title: 各人が許す人数区間を守って二チームに分かれる方法を数える
documentation_of: ../../daily/algorithm/TeamSizeConsentSplits.hpp
---

各人には自分の所属チームに許容する人数の閉区間がある。人を区別し、全員を空でない名前付き二チームに分ける。 許容条件を全て満たす分け方を、第一チームの人数ごとに法998244353で返す。

## API

`team_size_consent_splits(intervals)`。人数20万以下、端点は0〜N、空チームは不可。返値の添字が第一チーム人数。

~~~cpp
#include "daily/algorithm/TeamSizeConsentSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<unsigned,unsigned>>a{ {1,1},{1,2},{2,2} };auto z=team_size_consent_splits(a);assert(z[1]+z[2]==2);
}
~~~

## 正当性と計算量

第一チームが $s$ 人なら、各人の第ニチーム側の許容区間を $N-s$ を介して反転できる。それぞれの区間と交わりの点被覆数を差分で集計する。どちらにも入れない人がいれば0。片方だけの人を固定し、両方可の人から残席分を選ぶ。

時間・空間 $O(N)$。

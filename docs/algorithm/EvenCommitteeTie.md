---
title: 独立に投票する人から偶数人を選び賛否が同数になる確率を最大化する
documentation_of: ../../daily/algorithm/EvenCommitteeTie.hpp
---

各人の賛成確率が既知で投票は互いに独立である。ちょうど偶数 $K$ 人を選んで一人一票を投じる。 賛否同数となる最大確率と選んだ元添字を返す。

## API

`even_committee_tie(probabilities,k)`。$K$ は偶数かつ人数以下、$K\le 1000$。空委員会は確率1。

~~~cpp
#include "daily/algorithm/EvenCommitteeTie.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<long double>a{0,0.5L,1}; auto z=even_committee_tie(a,2); assert(z.probability==1 && z.members.size()==2);
}
~~~

## 正当性と計算量

ほかの選択を固定すると同票確率は選ぶ一人の賛成率の一次関数なので、残り全候補の端点のどちらかに置き換えても下がらない。固定した端を除いてこれを繰り返すと、最小側 $i$ 人と最大側 $K-i$ 人を合わせる最適解がある。それぞれの接頭辞について賛成人数分布をDPし、和が $K/2$ になる項を足す。

人数 $N$ に対し時間 $O(N\log N+K^2)$、空間 $O(N+K^2)$。

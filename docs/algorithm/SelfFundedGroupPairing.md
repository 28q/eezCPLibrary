---
title: 各班の予算が費用を上回るよう、作れる二人以上の班数を最大化する
documentation_of: ../../daily/algorithm/SelfFundedGroupPairing.hpp
---

各参加者は費用と予算を一つずつ持つ。参加しない人がいてよい。各班では全員の予算合計が費用合計以上でなければならない。 二人以上の班の最大数と、それを達成する二人組の元添字列を返す。

## API

`self_funded_group_pairing(members)`。各組は(費用,予算)で非負32ビット。班数は返り値の長さ。

~~~cpp
#include "daily/algorithm/SelfFundedGroupPairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {6,1},{1,6},{4,4} };assert(self_funded_group_pairing(a).size()==1);
}
~~~

## 正当性と計算量

総余剰が非負な二人以上の班には、上位二人を取れば非負のペアがあるので、各班を一組へ縮められる。余剰順で最小と最大を足して不足するなら最小の人は誰とも組めない。組めるなら、二端を組ませるように他の二組を交換しても組数を保てる。

時間 $O(N\log N)$、空間 $O(N)$。

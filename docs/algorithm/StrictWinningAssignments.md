---
title: 全ラウンドで相手より強い札を出す全割当を数える
documentation_of: ../../daily/algorithm/StrictWinningAssignments.hpp
---

二つの同じ長さの袋がある。自分の各札を一度ずつ使い、相手の各札にそれより厳密に強い自分の札を一枚割り当てる。 全ラウンドに勝つ添字全単射の個数を指定法で求める。

カタログでは同じ契約を二度数えず、[全位置で相手を上回る割当数](ConstrainedArrangementGoals.hpp.html#count-reorders-winning-at-every-position) に統合している。このページと既存APIは今まで通り利用できる。

## API

`strict_winning_assignments(own,opponent,mod=1000000007)`。同値札でも元添字は区別。異なる長さは 0、空対空は 1 の剰余。法は正32ビット、札数は32ビット以内。

~~~cpp
#include "daily/algorithm/StrictWinningAssignments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{3,4,5},b{1,2,4}; assert(strict_winning_assignments(a,b)==2);
}
~~~

## 正当性と計算量

強い相手から順に処理する。より強い相手に勝った使用済みの札は、今の相手にも必ず勝てる。したがって各段階の選択肢数は「今の相手を超す全札数」から既に使った枚数を引いたもの。具体的にどの札を使ったかに依存せず、これらの個数を掛ければよい。

時間 $O(N\log N)$、空間 $O(N)$。

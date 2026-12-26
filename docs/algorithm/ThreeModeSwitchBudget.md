---
title: 三つの設定を予算内で切り替えて時刻別の得点を最大化する
documentation_of: ../../daily/algorithm/ThreeModeSwitchBudget.hpp
---

各時刻で三つのモードから一つを選び、そのモードの得点を受け取る。初回の選択は無料で、以降のモード変更は $K$ 回以内として総得点を最大化する。

## API

`eez::daily::three_mode_switch_budget(rewards, budget)`

最大総得点。負の得点でも毎時刻一つを選ぶ。 予算は非負。負は `invalid_argument`。空列の総得点は 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N(1+\min(N,K)))$、領域 $O(1+\min(N,K))$。

## 使用例

~~~cpp
#include "daily/algorithm/ThreeModeSwitchBudget.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::array<int,3>> p={ {5,0,0},{0,5,0},{0,0,5} }; assert(three_mode_switch_budget(p,1)==10);
}
~~~

## 成立する理由

現在のモードと残り変更回数だけで次の選択の可否が決まる。現在のモード維持と他の二モードからの変更を比較し当日の得点を加える。時刻の一つ前の層だけ保持すればよい。

**関連問題：** [USACO 2017 January Gold Hoof Paper Scissors](https://usaco.org/index.php?page=viewproblem2&cpid=694)

---
title: 連続同手を禁止した三すくみの得点差分布を求める
documentation_of: ../../daily/algorithm/NoRepeatCyclicScoreLaw.hpp
---

相手の手列が与えられる。自分は直前と異なる手を選ぶとき、各最終得点差になる選び方の個数を求める。

## API

`eez::daily::no_repeat_cyclic_score_law(opponent,mod=1000000007)`

count[offset+d] が得点差 d の個数。正の d を足すと勝ち手列数。 手は0,1,2。1は0に、2は1に、0は2に勝つ。勝ち+1、負け−1、あいこ0。法は正。列長は INT_MAX/4 以下。

**計算量：** $O(N^2)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NoRepeatCyclicScoreLaw.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=no_repeat_cyclic_score_law({0,0,0}); int w=0; for(int d=1;d<=3;++d) w+=z.count[z.offset+d]; assert(w==3);
}
~~~

## 成立する理由

最後の自手と得点差が等しければ未来の選択肢は同じ。直前と異なる二手から個数を足し、相手の次の手に応じて得点軸を −1、0、+1 のいずれかだけ平行移動する。

**関連問題：** [LC3320](https://leetcode.com/problems/count-the-number-of-winning-sequences/)

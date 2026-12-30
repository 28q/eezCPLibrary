---
title: 三ラベルの循環勝敗関係における一対一対応の最小・最大勝数
documentation_of: ../../daily/algorithm/CyclicGestureMatches.hpp
---

両者の 3 種の手の枚数が与えられ、カードを 1 対 1 に組んで使い切る。手 $i$ は $(i+1)\bmod3$ にだけ勝つ。 左側の勝ち数の最小値と最大値を求める。

## API

名前空間は `eez::daily`。`cyclic_gesture_win_range(left,right)`。3 要素ずつで同じ総枚数が必要。違反は `nullopt`。引き分けは勝ちに含めない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CyclicGestureMatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto r=cyclic_gesture_win_range(A{2,0,0},A{0,1,1}); assert(r && r->first==1 && r->second==1);
}
~~~

## 正当性と計算量

勝つ相手は一意なので最多勝数は各勝ち組の頻度の小さい方の和。最少勝数では勝たない組だけを最大限対応させる。左の同じ手 $i$ は、右の負け手以外のカード数を超えた分だけ勝ちが必須。相異なる 2 種以上の左の手には、勝たずに当てられる相手の和集合が右全体となるため、ホールの条件で他の不足は生じない。

時間・追加空間とも $O(1)$。

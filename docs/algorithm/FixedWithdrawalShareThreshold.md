---
title: 毎朝固定個数を取り夕方に残りの一定割合が減る在庫で、目標量を得る最小の朝量を求める
documentation_of: ../../daily/algorithm/FixedWithdrawalShareThreshold.hpp
---

朝は設定した個数まで手元に取る。続いて残りの $1/D$ を切り捨てた個数が他方に渡る。空になるまで繰り返す。 最初の在庫から指定量以上を朝に確保できる最小の設定を返す。目標が初期在庫を超えれば解なし。

## API

`fixed_withdrawal_share_threshold(stock,goal,d=10)`。$2\le D\le10^4$。目標0なら0。

~~~cpp
#include "daily/algorithm/FixedWithdrawalShareThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(fixed_withdrawal_share_threshold(68,34)==3);
}
~~~

## 正当性と計算量

朝量が大きい過程の残りは各夕方に小さい過程以下で、他方に渡る量も各日以下。従って朝に取る総数は単調である。残量が $D$ 未満なら以後の減耗は0。残量が大きい間はほぼ比率 $1-1/D$ 以下で減るため、二分探索の各判定は全在庫個数を展開しない。

初期在庫 $V$ に対して時間 $O(D\log^2(V+2))$、空間 $O(1)$。

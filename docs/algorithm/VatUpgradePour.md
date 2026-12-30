---
title: 個別容量増分と全成分同時加算による上限到達の最少操作数
documentation_of: ../../daily/algorithm/VatUpgradePour.hpp
---

バケツ $i$ の容量と水槽 $i$ の必要量がある。一手は 1 個のバケツ容量を 1 増やすか、全バケツで対応水槽へそれぞれ容量ぶんを注ぐ。 すべての水槽を必要量以上にする最少手数を求める。

## API

名前空間は `eez::daily`。`minimum_vat_actions(buckets,vat,event_limit=3000000)`。長さ不一致は `invalid_argument`。生成する商の変化点の延べ件数が上限超なら `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/VatUpgradePour.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_vat_actions(A{1,3},A{6,8})==4);
}
~~~

## 正当性と計算量

容量拡張は注水より前に移して損しない。注水を $t$ 回に固定すると、各槽の拡張費用は $\max(0,\lceil v_i/t\rceil-b_i)$。その総和は $t$ の増加で段階的に減る。$\lfloor(v_i-1)/t\rfloor$ の一定区間の末端を割り算で求め、変化点でだけ減分を集める。費用 $t$ 自体は狭義増加なので、一定区間の先頭だけ調べれば最適。

槽数 $N$、列挙した延べ変化点数 $E$ として時間 $O(N+E\log E)$、追加空間 $O(E)$。各槽の変化点は $O(\sqrt{v_i})$。 対数の引数は計算量表記では最低 2 とする。

---
title: 全要素 1 から一要素を総和で置換する配列構築
documentation_of: ../../daily/algorithm/ReplaceByWholeBagSum.hpp
---

目標と同数の山がすべて 1 から始まる。1 手で一山を、その手の直前の全体和に置き換える。 目標多重集合に到達できるなら最少手数を返す。

## API

名前空間は `eez::daily`。`whole_sum_build_moves(target)`。0 を含む目標は不可能。空袋は 0 手、1 山は値 1 のみ可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ReplaceByWholeBagSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(whole_sum_build_moves(A{9,3,5})==3);
}
~~~

## 正当性と計算量

正の山が 2 個以上なら、最後に書き換えた値 $x$ は他山合計 $s$ より厳密に大きく、唯一の最大。従って逆向きには $x$ から $s$ を引く手が強制される。$x$ が $s$ 以下になるまで $(x-1)/s$ 回をまとめて引く（0 にはしない）。全部 1 になる前に $x\le s$ に詰まれば不可能。手順が逆向きに強制なので総手数も確定する。

山数 $N$、総量 $S$ として時間 $O(N+\log S\log N)$、追加空間 $O(N)$。逆処理が継続する間、最大値の連続処理 1 回で総量は高々定数倍に減る（減少率は少なくとも 1/3）。 対数の引数は計算量表記では最低 2 とする。

---
title: 2×2 の重ね塗りを逆順に復元する
documentation_of: ../../daily/algorithm/SquareOverwriteRecovery.hpp
---

空白盤面から $2\times2$ の正方形を正の単色で何度でも上書きする。非負整数の目標盤面 $Q$ を作る操作列を求める。$0$ は一度も塗れない空白。

## API

`square_overwrite_recovery(q)`（名前空間 `eez::daily::board`）

`optional<vector<SquareStroke>>`。`{r,c,color}` は左上と塗る色。不能なら `nullopt`。最短とは限らない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareOverwriteRecovery.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = square_overwrite_recovery({{1,2,2},{1,2,2}});
    assert(plan && plan->size()==2 && plan->back().color==2);
}
~~~
{% endraw %}

## 判定の根拠

逆向きに、未処理セルがすべて同じ正の色で空白を含まない正方形を消す。解がある場合、最後の有効な一手はこの条件を満たす。他の候補を先に消しても未処理セルが減るだけなので解を失わない。消去位置の周囲だけを再評価し、未処理の正のセルが残るか調べる。

## 計算量と契約

各消去で一つ以上のセルが消え、候補の再評価は定数個。時間・空間 $O(HW)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

対応問題：[Codeforces 1638D: Big Brush](https://codeforces.com/contest/1638/problem/D)。

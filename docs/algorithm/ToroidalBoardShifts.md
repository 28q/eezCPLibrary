---
title: トーラス平行移動で一致するずれをすべて求める
documentation_of: ../../daily/algorithm/ToroidalBoardShifts.hpp
---

同じ形の整数行列 $P,Q$ に対し、全体を上下・左右へ循環移動して $Q$ に一致する行ずれ・列ずれをすべて求める。

## API

`toroidal_board_shifts(p,q)`（名前空間 `eez::daily::board`）

`vector<Cell>` の `{r,c}` は $Q_{ij}=P_{(i+r)\bmod H,(j+c)\bmod W}$ を表す。一致方法なしなら空。空の同形盤面は恒等移動 `{0,0}` の一件。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ToroidalBoardShifts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=toroidal_board_shifts({{1,2,3}},{{2,3,1}});
    assert(v.size()==1 && v.front().c==1);
}
~~~
{% endraw %}

## 判定の根拠

必要なら転置して行数を短辺とする。行ずれを固定し、各列全体を一文字とみなすと、列ずれ候補は二重化した元の列列に現れる目標列列の一致位置。KMP の文字比較で列の全成分を直接比較し、ハッシュ衝突なしですべて列挙する。

## 計算量と契約

時間 $O(HW\min(H,W))$、出力を除く空間 $O(\max(H,W))$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。

---
title: 対応セルが一致する部分行列の反射折り重ねによる変換
documentation_of: ../../daily/algorithm/MatchingPaperFoldPlan.hpp
---

整数の絵柄が印刷された長方形を格子線で折る。短い方を長い方へ重ね（同長ならどちらも可）、重なる全セルの絵柄が一致する場合だけ折れる。指定した目標盤面が残る折り順を求める。

## API

`matching_paper_fold_plan(p,q,max_axis=120)`（名前空間 `eez::daily::board`）

`PaperPlan{verdict,folds}`。`PaperFold{row,drop_low,crease}` の `crease` は元の行・列番号でその直前、`drop_low` は小さい添字側を折り畳む。`axis_limit` は未判定。最大辺上限 $0$～$1000$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatchingPaperFoldPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=matching_paper_fold_plan({{1,2,2,1}},{{1,2}});
    assert(p.verdict==FoldVerdict::solved && p.folds.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

合法な列折りでは捨てる列と対応する残存列の全セルが等しい。従って任意の二行が同じかどうかは列折りで変わらない。行折りと列の比較も対称。各軸を独立に解き、残存区間から折り目の両側の短い側まで行（列）列が鏡映一致するか調べる。両軸で到達可能な区間の組から、目標と値が一致するものを選んで親をたどる。

## 計算量と契約

目標が $A\times B$ とすると時間 $O(H^3+W^3+HWAB)$、空間 $O(H^2+W^2)$。最短の折り回数は保証しない。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。

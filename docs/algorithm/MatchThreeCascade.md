---
title: 縦横の長さ3以上の同値連続区間消去と列圧縮の反復
documentation_of: ../../daily/algorithm/MatchThreeCascade.hpp
---

空セル $0$ と正の色番号からなる盤面について、縦または横に三個以上連続する同色をすべて同時に消し、各列を下詰めする操作を、消去がなくなるまで繰り返す。

## API

`match_three_cascade(a)`（名前空間 `eez::daily::board`）

`CascadeResult` の `stable` が最終盤面。`removed` は各ラウンドの**その時点での座標**。空セルは連の対象外。初期盤面では消去判定の前に重力を適用しない。補充・交換は行わない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatchThreeCascade.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=match_three_cascade({{1,1,1},{2,3,4}});
    assert(p.removed.size()==1 && p.stable[0][0]==0);
}
~~~
{% endraw %}

## 判定の根拠

縦と横の最大同色連をすべて調べ、長さ三以上の連の和集合に印を付けてから消す。この順により交点セルが重複しない。各列を下から安定に圧縮することで重力後も上下の相対順が保存される。毎回少なくとも三セルが消えるため停止する。

## 計算量と契約

消去ラウンド数 $R$ に対して時間 $O((R+1)HW)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。

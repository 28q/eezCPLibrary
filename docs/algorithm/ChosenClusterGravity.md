---
title: 選んだ同値成分を消して下詰め・左詰めする指示列を再生する
documentation_of: ../../daily/algorithm/ChosenClusterGravity.hpp
---

文字盤で指定座標を順に選ぶ。同じ値の四連結成分が2個以上なら除去し、各列を下に詰めて空列を右へ寄せる。孤立・空・盤外指定は無視する。

## API

`chosen_cluster_gravity(board,moves)`。ドットは空。行番号は上から。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChosenClusterGravity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("aab");auto z=chosen_cluster_gravity(b,{{0,0}});assert(z.board[0]=="b..");
}
~~~
{% endraw %}

## 正当性

選択セルの四連結成分を列挙してから消去する。残存セルの列内の順と非空列の左右順を保った安定圧縮が、二つの重力規則に対応する。

## 計算量・制約

セル数 $V$、指示数 $Q$ に対し時間 $O((Q+1)V)$、空間 $O(V+Q)$。

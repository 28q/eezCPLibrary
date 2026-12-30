---
title: 成長付き自己回避格子経路の最初の衝突時刻
documentation_of: ../../daily/algorithm/GrowingAppleSnake.hpp
---

長方形の左上から右向きに長さ1の蛇が動く。毎秒、次のセルへ頭を伸ばし、リンゴなら食べ、無ければ尾を縮める。指定した秒の終了時に左右へ曲がるとき、最初の衝突時刻を求める。

## API

`growing_apple_snake(board,turns)`。盤は `.` と `a`。1秒目以降の相異なる時刻と L/R の組を時刻順に渡す。衝突検査は尾を縮める前に行う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingAppleSnake.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(growing_apple_snake({"...","..."},{{2,'R'}})==4);
}
~~~
{% endraw %}

## 正当性

胴体を尾から頭へのキュー、占有セルを盤上に保持する。次の頭が現在の胴体と重なれば即衝突する。空きセルならリンゴの有無によって尾を取り除くか決めるので、占有セルとキューは常に一致する。

## 計算量・制約

時間 $O(HW+K+T)$、領域 $O(HW)$。$K$ は旋回指示数、$T$ は衝突時刻。最後の指示後は直進するため必ず停止する。

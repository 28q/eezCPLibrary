---
title: 一行飛ばし回数を制限して滑る石の川を最少危険で渡る
documentation_of: ../../daily/algorithm/SlipperySteppingRows.hpp
---

各行の石に列座標と滑り度がある。次行へのジャンプのほか、高々 K 回だけ二行進める。石同士の危険度は滑り度の和×列差の絶対値、岸の発着は0。総危険度を最小化する。

## API

`slippery_stepping_rows(rows,k)`。石は {column,slipperiness}。座標の絶対値・滑り度・行数は10万以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlipperySteppingRows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using P=std::pair<int,int>; std::vector<std::vector<P>> a={{{0,1}},{{5,2}}};
    assert(slippery_stepping_rows(a,0)==15 && slippery_stepping_rows(a,1)==0);
}
~~~
{% endraw %}

## 正当性

行・着地石・使用券数を状態とし、次の行か二つ先の行へ遷移する。両岸を仮想の一石として足せば岸に接する飛び越しも扱える。

## 計算量・制約

一行最大 $P$ 石、行数 $N$、予算 $K$ として時間 $O((N+1)(K+1)(P+1)^2)$、入力を除く空間 $O((K+1)(P+1))$。

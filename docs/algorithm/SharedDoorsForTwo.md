---
title: 二人が外へ出るために一度だけ開けるドアの最少数
documentation_of: ../../daily/algorithm/SharedDoorsForTwo.hpp
---

壁・廊下・閉じたドアの長方形で、指定した二人の開始セルから盤外に出る。開けたドアは両方の経路で何度でも使える。合計で開けるドアの最少数を求める。

## API

`shared_doors_for_two(g,a,b)`。*は壁、.は空き、#はドア。開始セルは空き。盤の直外はぐるっと一続きの廊下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SharedDoorsForTwo.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(shared_doors_for_two({"**#**","*...*","*****"},{1,1},{1,3})==1);
}
~~~
{% endraw %}

## 正当性

盤外と二人の3点をつなぐ最小の連結部分を考える。木に余計な枝を残す必要がなく、3点への枝が合流するセルが存在する。各起点からドアに入るときだけ1を払う最短路を0–1 BFSで求め、合流セルごとに3距離を足す。合流セルがドアなら三重計上のうち2回分を引く。

## 計算量・制約

時間・領域 $O(HW)$。外枠込みのセル数は int に収まること。

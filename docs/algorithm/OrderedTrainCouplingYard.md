---
title: 連結列の末尾・先頭連結と隣接箇所分割・所属列照会
documentation_of: ../../daily/algorithm/OrderedTrainCouplingYard.hpp
---

## 問題

初めは単独の車両を、指定された前編成の末尾と後編成の先頭で連結し、指定した隣接二両で切り離す。ある車両が属する全編成を先頭順に取得する。

## API

`OrderedTrainCouplingYard(n)`、`couple(tail,head)`、`uncouple(front,back)`、`train(v)`。端でない・同一編成の連結等は変更せず `false`。切離しの順序も確認する。

## 計算量

構築 $O(N)$、連結・切離しは償却 $O(\log N)$。長さ $L$ の編成出力は $O(L)$。記憶 $O(N)$。

## なぜ正しいか

各車両の直前・直後を持てば、連結・切離しは端の参照二つを書き換えるだけ。循環編成を防ぐため、動的森で同じ編成への連結を拒否する。出力は先頭まで戻ってから後続を列挙する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedTrainCouplingYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    OrderedTrainCouplingYard y(3);
    assert(y.couple(2,1) && y.couple(0,2) && !y.couple(1,0));
    assert((y.train(2)==std::vector<int>{0,2,1}) && y.uncouple(2,1));
}
~~~
{% endraw %}

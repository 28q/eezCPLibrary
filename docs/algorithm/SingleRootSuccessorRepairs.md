---
title: 各駅の後続を最少個変更して同じ自ループ根に集める
documentation_of: ../../daily/algorithm/SingleRootSuccessorRepairs.hpp
---

## 問題

各駅に後続駅が一つある。後続を変更する駅数を最小にして、全駅が最終的に同じ自ループ根へ到達する後続列を一つ求める。

## API

`repair(next)` は非空の 0 始まり後続列から `{root, next, changed}` を作る。木への正規化で返る根だけは自身を指す。元の列は変更しない。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

後続をたどるグラフの各弱連結成分には一閉路がある。最終根以外の閉路は最低一辺ずつ変更する必要がある。既に自ループがあればその一つを保って残りをそこへつなぐ。なければ一閉路の代表を新たな自ループとし、ほかの閉路代表を全てそこへ向ける。どちらも必要最少の辺数に一致する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRootSuccessorRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,0,3,2};auto a=SingleRootSuccessorRepairs::repair(p);
    assert(a.changed.size()==2 && a.next[a.root]==a.root);
}
~~~
{% endraw %}

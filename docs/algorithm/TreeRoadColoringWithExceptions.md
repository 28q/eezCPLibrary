---
title: 隣接同色辺を持つ頂点数上限付き木の最少辺彩色数
documentation_of: ../../daily/algorithm/TreeRoadColoringWithExceptions.hpp
---

## 問題

木の道路を塗る。隣接する道路に同色が現れる駅を高々 $K$ 個に制限したとき、最小色数と実際の彩色を求める。

## API

`TreeRoadColoringWithExceptions::minimum(parent,k)` は `{palette,color}` を返す。`color[v]` は親辺の 0 始まりの色、根だけ `-1`。$0\le K\le N$。辺のない木の色数は 0。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

色数 $c$ より次数が大きい駅は必ず例外になる。次数分布で、そのような駅が $K$ 以下になる最小の正の $c$ を求める。根から子へ色を配り、次数が $c$ 以下の駅では親辺の色を避けて残りを一つずつ使う。それ以外の駅では循環配色でよく、例外数は予算を超えない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeRoadColoringWithExceptions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,0,0};
    auto z=TreeRoadColoringWithExceptions::minimum(p,1);
    assert(z.palette==1 && z.color[0]==-1);
}
~~~
{% endraw %}

---
title: 全葉のラベルが一致する木の連結誘導部分木数
documentation_of: ../../daily/algorithm/MonochromeLeafTreeRegions.hpp
---

## 問題

駅に色を付けた木が与えられる。空でない連結な誘導部分木のうち、次数一の駅の色がすべて同じものを数える。一駅だけの区間も一つと数える。

## API

`count(parent, color, mod)` は根を `-1` で表す木の答えを返す。色は任意の整数、法は正で既定値 $998244353$。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

葉が色 $c$ の連結領域は、色 $c$ の頂点同士を結ぶ経路の和である。色ごとの頂点とその LCA だけを残した仮想木では、圧縮された辺を通る際、その途中の頂点は強制される。親辺につなぐ場合、非 $c$ の頂点では子を一つ以上選ぶ。最上点では二つ以上必要で、色 $c$ の最上点では制限しない。子ごとの独立な選択積から不要な選択を引く。単独駅は自分の色のときだけ数える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeLeafTreeRegions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1}, c{2,3,2};
    assert(MonochromeLeafTreeRegions::count(p,c)==4);
}
~~~
{% endraw %}

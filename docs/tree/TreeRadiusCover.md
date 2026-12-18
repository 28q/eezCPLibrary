---
title: 森の指定頂点を覆う最少の中心
documentation_of: ../../daily/tree/TreeRadiusCover.hpp
---

辺重みなしの森、指定頂点の集合、距離上限に対し、全指定頂点がいずれかの中心から上限以内になる最少個数の中心を求める。

中心には森の任意の頂点を選べる。距離は辺数。指定頂点の入力で重複を許す。各連結成分を独立に覆う。

## 問題例

木状の道路網に指定集落がある。各集落から所定距離以内に消防拠点が一つ以上あるよう、拠点の個数を最小にする。

## API

`cover_tree_terminals(n, edges, terminals, radius)` を呼ぶ。
- `centers`: 最少個数の中心の列。
- `separated`: 同じ連結成分にある各対の距離が半径の倍より大きい指定頂点の列。中心の個数と同数であり、下界の証明となる。

## 計算量

重心分解と二分累乗法の前処理を含め、指定数 $T$ に対し時間 $O(N\log(N+2)+T\log(T+2)+T\log^2(N+2))$、領域 $O(N\log(N+2)+T)$。深い指定頂点から見て未被覆なら、半径分の祖先（途中で根に達すれば根）を選ぶ。

```cpp
#include "daily/tree/TreeRadiusCover.hpp"
int main() {
    std::vector<std::pair<int,int>> e={ {0,1},{1,2} };
    std::vector<int> points={0,2};
    auto a=eez::daily::cover_tree_terminals(3,e,points,1);
    return !(a.centers==std::vector<int>{1} && a.separated.size()==1);
}
```

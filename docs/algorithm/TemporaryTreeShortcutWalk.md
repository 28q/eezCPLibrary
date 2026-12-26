---
title: 木に1本だけ臨時道路を加えてちょうど指定歩数で移る
documentation_of: ../../daily/algorithm/TemporaryTreeShortcutWalk.hpp
---

## 問題

無向木に各問い合わせだけで有効な辺 $(x,y)$ を1本加える。指定の始点から終点までちょうど $K$ 回の移動が可能か判定する。

## API

`temporary_tree_shortcut_walk(tree,x,y,a,b,k)` は `HeavyLightDecomposition` で前処理済みの木を受け取る。臨時辺は両方向に何回でも使える。元の辺との平行も可。$x\ne y$。$k$ は非負64ビットで、待機はできない。

## 計算量

前処理 $O(N)$ 時間・領域、問い合わせ $O(\log N)$ 時間、補助領域 $O(1)$。

## なぜ正しいか

経路中で連続する2回の臨時辺の利用を取る。逆向きなら間は木上で同一頂点に戻る偶数長の歩道なので、その区間全体を消せる。同じ向きなら、2回の間に木上で反対側の端点まで移っている。この区間全体を端点間の木の単純路で置き換えると、長さは増えず偶奇は同じ。これを繰り返すと、木のみ・臨時辺を順向きに1回・逆向きに1回の3通りになる。それぞれの木部分は単純路で最短にできる。余分な偶数歩は辺の往復で加えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TemporaryTreeShortcutWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    HeavyLightDecomposition t(3,e);
    assert(temporary_tree_shortcut_walk(t,0,2,0,0,3));
}
~~~
{% endraw %}

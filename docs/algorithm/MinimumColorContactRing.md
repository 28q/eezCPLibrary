---
title: 全色在庫を円に並べ、隣り合う異色の組の種類数を最小化する
documentation_of: ../../daily/algorithm/MinimumColorContactRing.hpp
---

色付き玉が与えられ、各玉を一回使って円周上に配置する。同色の接触は数えず、同じ異色対は何回接しても一種類とする。 異色接触の最少種類数と、それを達成する色列を返す。

## API

`minimum_color_contact_ring(colors)`。色は任意のint、玉100万以下。左右は区別しない。

~~~cpp
#include "daily/algorithm/MinimumColorContactRing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int>a{1,1,2,3};auto z=minimum_color_contact_ring(a);assert(z.first==2 && z.second.size()==4);
}
~~~

## 正当性と計算量

色を頂点にした接触グラフは連結ゆえ、$D$ 色なら少なくとも $D-1$ 辺。木にできるなら閉歩道は各辺を両方向に通るため、その色の玉数は次数以上必要。逆に全頂点に次数1を与え、玉数までの容量から残り $D-2$ を加算できれば、その次数列を持つ木の往復で全辺を通れる。余る同色玉を連続挿入する。容量不足なら各色を塊に並べた $D$ 辺が最適。

時間 $O(N\log D)$、空間 $O(N)$。$D<2$ は線形時間。

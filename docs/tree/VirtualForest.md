---
title: 仮想森と向き付き経路
documentation_of: ../../daily/tree/VirtualForest.hpp
---

森と指定頂点の列に対して、各成分で指定頂点同士を結ぶ経路を、補助頂点と圧縮辺で表す仮想森を求める。
仮想辺は元の森のパスに対応し、元の辺は異なる仮想辺に重複して現れません。

## API

- `make_virtual_forest(hld,terminals,anchors={})`：重軽分解済みの木から構築。
- `make_virtual_forest(n,terminals,anchors,component,preorder,subtree_end,lca)`：
  一般の森用。成分IDと、各成分内で一貫した DFS 前順・半開部分木区間を返す
  コールバックを渡します。LCA は同じ成分にだけ問い合わせます。
- `anchors` は追加で含める頂点です。成分ごとに異なる頂点を二つ以上指定することはできず、
  その頂点を仮想木の根にします。その頂点までの経路も含むため、端点だけを結ぶ部分木より大きくなる場合があります。
  同じ頂点の重複指定は一つにまとめます。端点がない成分でも、指定すれば 1 頂点が残ります。
- `vertices` は圧縮ID順の元頂点、`parent` は圧縮親ID（根は −1）。
  `terminal_index` は入力位置から圧縮IDへの写像で、重複入力も保存します。
  `order` は親が子より先に現れる走査順です。根を変えると圧縮 ID の大小と親子の順序は一致しないことがあります。
- `for_each_edge(emit)` は `emit(parent_id,child_id,original_from,original_to)` を
  根から子に向かう順で呼びます。経路上の非可換な集約には元の端点をこの順で使います。

## 計算量

前順で隣接する頂点の LCA を追加し、最も近い祖先と結びます。
端点と根指定を重複込みで $K$ 件とすると、LCA 以外は時間 $O(K\log K)$（$K\le1$ は定数時間）、領域 $O(K)$。
LCA の呼び出しは最大 $\max(0,K-1)$ 回です。前順・成分 ID・部分木末尾の照会が定数時間の場合の上界です。
重軽分解版では LCA が $O(\log N)$ なので、$K,N\geq 2$ では全体で $O(K\log K+K\log N)$。$K\leq 1$ なら定数時間です。元の頂点数に比例した領域を照会ごとに確保しません。

```cpp
#include <cassert>
#include "daily/tree/VirtualForest.hpp"
int main(){
    const std::pair<int,int> edges[] = { {0,1}, {1,2} };
    const int terminals[] = {0,2,2}, anchor[] = {2};
    const eez::daily::HeavyLightDecomposition hld(3,edges);
    const auto v=eez::daily::make_virtual_forest(hld,terminals,anchor);
    assert(v.vertices.size()==2 && v.vertices[v.order[0]]==2);
    assert(v.terminal_index[1]==v.terminal_index[2]);
}
```

木上の最小 Steiner 部分木の頂点数を数える
[ABC368 D](https://atcoder.jp/contests/abc368/tasks/abc368_d) は特殊例です。

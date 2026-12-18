---
title: 複数の木上パスに覆われる頂点・辺の順位
documentation_of: ../../daily/tree/TreePathCoverageIndex.hpp
---

ラベル付きの根付き森と利用回数付きのパス列に対して、合計利用回数がしきい値以上の頂点または辺のラベルを集め、範囲別の件数や第 $k$ 小を求める。
各頂点・辺は一度だけ数えますが、異なる対象の同じラベルは重複して数えます。

## API

- `TreePathCoverageIndex(parent,labels,mode=Mode::vertex)`：固定された根付き森。
  `parent[v]=-1` は成分の根です。`Mode::edge` では v のラベルが
  親と v を結ぶ辺に対応し、根のラベルは使いません。ただし `labels` の長さは親配列と同じにします。
  ラベルは符号付き 64 ビット。内部ではコンパイラの `__int128_t` を使います。
- `prepare(paths,threshold=1)`：`Path{u,v,multiplicity}` の列と正のしきい値。
  利用回数は符号なし64ビットで、既定は1、0は集計しません。
  利用回数が $0$ でも、端点は有効で、同じ成分内でなければなりません。自己パスは頂点モードだけに寄与する。しきい値 $0$ や異なる成分をまたぐパスは `std::invalid_argument`、無効な頂点番号は `std::out_of_range`。
- 結果の `size()` は対象数、`count_below(x)` は x 未満、
  `count_range(lo,hi)` は半開区間のラベル数、
  `kth(k)` は0始まりの第 k 小です（範囲外なら `nullopt`）。
  準備済み結果は元のインデックスを破棄しても使える。度数表を共有所有するため、元のインデックスを破棄しても結果が残る間は度数表の領域を解放しない。`count_range` は逆順なら `std::invalid_argument`。

根から各頂点までのラベルの度数表を永続化します。
問い合わせではパスの端点と LCA で差分を取り、仮想森上で集約します。
## 計算量

頂点数 $N$、異なるラベル数 $\sigma$、パス数 $K$ とします。
前処理時間は $O(1+N\log(N+1))$、共有する索引領域は $O(1+N\log(\sigma+2))$。
準備は時間 $O(K\log(K+1)+K\log(N+1))$、追加領域 $O(K)$。$K=0$ の準備は定数時間です。
準備後の範囲件数・順位照会は時間 $O((K+1)\log(\sigma+2))$。`size()` は $O(1)$。

```cpp
#include <cassert>
#include "daily/tree/TreePathCoverageIndex.hpp"
int main(){
    using I=eez::daily::TreePathCoverageIndex;
    const int parent[] = {-1,0,1};
    const std::int64_t label[] = {9,3,5};
    const I index(parent,label);
    const I::Path paths[] = { {0,2,1}, {1,2,1} };
    auto result=index.prepare(paths,2);
    assert(result.size()==2 && result.kth(0)==3);
}
```

[SPOJ COT](https://www.spoj.com/problems/COT/) の単一パス第 k 小は特殊例です。

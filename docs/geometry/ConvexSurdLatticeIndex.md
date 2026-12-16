---
title: 二次無理数の凸多角形を格子点で数え上げ・順位付け
documentation_of: ../../daily/geometry/ConvexSurdLatticeIndex.hpp
---

同じ二次体に頂点を持つ閉凸多角形の格子点を列挙せずに数えます。
座標和に加え、辞書順の順位と逆引きを求められます。
負座標、境界上の点、整数でない左右端にも対応します。

## API

- `ConvexSurdLatticeIndex<Int>::Surd{a,b,c}` は $(a+b\sqrt D)/c$。
  $D\ge 0$、$c>0$。平方数の $D$ は有理数として処理します。
  `Int` に符号付き任意精度整数（例：`boost::multiprecision::cpp_int`）を使用してください。
  固定幅整数のオーバーフローは検査しません。
- `ConvexSurdLatticeIndex<Int>(D, polygon, xmin, xmax)`：
  `Vertex{x,y}` を時計回りまたは反時計回りに渡します。
  **面積が正**の凸多角形に限ります。連続する重複頂点、先頭の再掲、辺上の冗長頂点は許可します。
  自己交差、非凸、退化した多角形、反転したクリップは `std::invalid_argument`。
  `xmin,xmax` は両端を含む符号付き 64 ビットの x 範囲で、省略時は全域。
  多角形が範囲外なら結果は空です。 y に固定幅の制約はありません。
- `totals()` は `{count,xsum,ysum}`（いずれも `Int`）への const 参照。
- `rank_less(x,y)` は点 `(x,y)` より辞書順で小さい格子点の個数。
  点自身が多角形内にある必要はありません。
- `kth(k)` は 0 始まりの順位から `{x,y}` を返し、範囲外なら `std::out_of_range`。

左右端からの二つの連鎖を走査して上下境界を確認し、頂点の x 座標で区間を分けます。
各縦列の整数 y 範囲は `[-floor(-lower), floor(upper)]`。
上下境界がそれぞれ一次式の区間では二次無理数の床関数モーメントを使い、
個数と座標和を同時に得ます。2^64 列が一つの区間に入る場合も二回に分けて処理します。

頂点数 $v$、クリップの幅 $W$ とすると、構築 $O(v\log(W+1))$、
順位 $O(\log v+\log(W+1))$、逆引き $O(\log v+\log^2(W+1))$ の算術ステップ。
空区間や幅 1 の処理は定数回です。保存する区間数は $O(v)$。
整数のビット長に依存する比較・約分・平方根などのコストと一時領域は別です。

```cpp
#include "daily/geometry/ConvexSurdLatticeIndex.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <cassert>
#include <vector>
int main() {
    using Index = eez::daily::ConvexSurdLatticeIndex<boost::multiprecision::cpp_int>;
    Index::Surd zero{0,0,1}, root2{0,1,1};
    std::vector<Index::Vertex> box = { {zero,zero}, {root2,zero}, {root2,root2}, {zero,root2} };
    Index grid(2,box);
    assert(grid.totals().count==4);
    assert(grid.rank_less(1,0)==2);
}
```

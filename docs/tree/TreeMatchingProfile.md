---
title: 森の個数別最小・最大重みマッチング
documentation_of: ../../daily/tree/TreeMatchingProfile.hpp
---

# 森の個数別最小・最大重みマッチング

森の辺から端点が重ならないように k 本選ぶとき、
全ての可能な k について最良の重み合計を求めます。
重みが負でも、指定本数を減らさずに比較します。

## API

- `tree_matching_profile(n,edges,mode=TreeMatchingObjective::maximum)`：
  `TreeMatchingEdge{u,v,weight}` の重みは符号付き64ビット。
  最小化は `TreeMatchingObjective::minimum` を指定します。
  頂点は `[0,n)`、自己ループ・平行辺・閉路は例外です。
- 返値の第 k 要素がちょうど k 本選んだ最適値（符号付き128ビット）。
  第0要素は常に0。選んだ辺自体は返しません。

重軽分解した鎖を分割し、軽い部分木を頂点でまとめます。
境界頂点が使用禁止かどうかごとに、個数別の値を保持します。
最大化のプロファイルは区間ごとの増分が非増加なので、
結合は増分をマージするだけで行えます。凹性は、k−1 本と k+1 本の最適解の
対称差にある交互道を1本交換して、合計重みを保った2つの k 本解を作れることから従います。
部分木の大きさで分割を平衡化するため、構築は O(n log(n+1))。
作業領域は入力を含め O(n log(n+1)) 以下です。

```cpp
#include <cassert>
#include "daily/tree/TreeMatchingProfile.hpp"
int main() {
    using namespace eez::daily;
    const TreeMatchingEdge es[] = { {0,1,2}, {1,2,9}, {2,3,3} };
    const auto p=tree_matching_profile(4,es);
    assert(p.size()==3 && p[1]==9 && p[2]==5);
}
```

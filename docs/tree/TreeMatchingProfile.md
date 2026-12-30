---
title: 森の辺数別（個数別）最小・最大重みマッチング
documentation_of: ../../daily/tree/TreeMatchingProfile.hpp
---

辺に重みのある森に対して、端点が重ならないように辺を選ぶとき、可能なすべての本数 $k$ の最小または最大の重み合計を求める。
重みが負でも、指定本数を減らさずに比較します。

## API

- `tree_matching_profile(n,edges,mode=TreeMatchingObjective::maximum)`：
  `TreeMatchingEdge{u,v,weight}` の重みは符号付き64ビット。
  最小化は `TreeMatchingObjective::minimum` を指定します。
  頂点は `[0,n)`。範囲外の端点は `std::out_of_range`、自己ループ・平行辺・閉路は `std::invalid_argument`。
- 戻り値の添字 $k$ は、ちょうど $k$ 本選んだ最適値。最大マッチングの本数を $R$ とすると、結果は $R+1$ 要素です。
  先頭は常に $0$。空の森でも結果は長さ $1$ の列です。選んだ辺番号は返しません。合計に符号付き 128 ビット整数（コンパイラの `__int128_t`）を使います。

重軽分解した鎖を分割し、軽い部分木を頂点でまとめます。
境界頂点が使用禁止かどうかごとに、個数別の値を保持します。
最大化のプロファイルは区間ごとの増分が非増加なので、
結合は増分をマージするだけで行えます。凹性は、k−1 本と k+1 本の最適解の
対称差にある交互道を1本交換して、合計重みを保った2つの k 本解を作れることから従います。
## 計算量

部分木の大きさを使って分割を平衡化します。頂点数 $N$ に対し、時間・作業領域は $O(N\log N)$（$N\le1$ では定数）。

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

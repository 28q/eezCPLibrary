---
title: 走査順から二分木を復元
documentation_of: ../../daily/tree/BinaryTreeReconstruction.hpp
---

相異なるラベルの中順走査と、前順走査または後順走査に対し、両方と一致する二分木の形を求める。

結果中の頂点番号は、元のラベルそのものではなく、中順列での $0$ 始まりの位置です。
比較は狭義弱順序で、比較上同値なラベルを同一と扱います。

## API

`reconstruct_binary_tree<T>(inorder, order, kind)` の結果は `optional<BinaryTreeShape>`。列長が異なる、同値ラベルが重複する、または異なるラベル集合、または走査順が両立しなければ `nullopt`。長さが一致していても `INT_MAX` を超えれば `std::length_error`。
両方が空の場合は成功し、根 `-1` と空の左右配列を持つ空木になります。
- `kind`：`BinaryTreeOrder::preorder`（既定）または `BinaryTreeOrder::postorder`。第 4 引数に比較関数を指定できます。
  入力は `span<const T>` です。`vector<T>` から暗黙変換して渡すときはテンプレート引数 `T` を明示します。
- `root, left[v], right[v]`: 根・左右の子の位置。子がなければ `-1`。

## 計算量

非空入力で時間 $O(N\log(N+1))$、領域 $O(N)$。ラベルのコピーと比較は定数時間とする。空入力や長さが異なる入力では時間・領域とも定数。中順列の各区間を根で左右に分け、明示的スタックで処理する。

```cpp
#include "daily/tree/BinaryTreeReconstruction.hpp"
int main() {
    std::vector<int> in = {1,2,3}, pre = {2,1,3};
    auto t = eez::daily::reconstruct_binary_tree<int>(in,pre);
    return !(t && t->root==1 && t->left[1]==0 && t->right[1]==2);
}
```

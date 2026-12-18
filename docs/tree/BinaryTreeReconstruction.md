---
title: 走査順から二分木を復元
documentation_of: ../../daily/tree/BinaryTreeReconstruction.hpp
---

相異なるラベルの中順走査と、前順走査または後順走査に対し、それらと一致する二分木を求める。

すべての頂点は中順列での位置（0 始まり）で表す。同じ比較順序で同値なラベルは重複として扱う。

## API

`reconstruct_binary_tree<T>(inorder, order, kind)` の結果は `optional<BinaryTreeShape>`。一致する木がなければ `nullopt`、空入力では根 `-1` の空木。
- `kind`: `BinaryTreeOrder::preorder`（既定）または `postorder`。任意で比較関数も渡せる。
- `root, left[v], right[v]`: 根・左右の子の位置。子がなければ `-1`。

## 計算量

時間 $O(N\log N)$、領域 $O(N)$。中順列の各区間を根で左右に分け、明示的スタックで処理する。

```cpp
#include "daily/tree/BinaryTreeReconstruction.hpp"
int main() {
    std::vector<int> in = {1,2,3}, pre = {2,1,3};
    auto t = eez::daily::reconstruct_binary_tree<int>(in,pre);
    return !(t && t->root==1 && t->left[1]==0 && t->right[1]==2);
}
```

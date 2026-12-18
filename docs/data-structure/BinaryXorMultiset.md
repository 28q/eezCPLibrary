---
title: 動的 XOR 最小・最大（多重集合）
documentation_of: ../../daily/data-structure/BinaryXorMultiset.hpp
---

非負整数キーの追加・削除と照会値 $x$ が与えられる。
現在の集合に含まれるキー $k$ のうち、$k\mathbin{\oplus}x$ を最小または最大にするものを求める。

## API

- `BinaryXorMultiset<Width> s`：空から開始。キーと照会値は `uint64_t` の下位 $W=\texttt{Width}$ ビットに収まる必要があり、既定は $64$。
- `insert(k)`、`erase_one(k)`、`count(k)`：1個挿入、1個削除、個数。未登録の削除は `false`。
- `min_xor_key(x)` / `max_xor_key(x)`：対応する**元のキー**を返す。XOR 値が必要なら戻り値と $x$ の XOR を取る。空集合では `nullopt`。
- `size()`：重複を含む要素数。`storage_nodes()`：再利用待ちを含む確保済みノード数。

## 計算量

操作は $O(W)$（挿入はならし）。削除で不要になった枝を再利用するため、過去に処理した操作の総数ではなく、同時に存在した異なるキーの最大数 $P$ に対し領域 $O(1+PW)$。
過去の版を参照する必要がある場合は `PersistentXorTrie` を使います。

---
title: 動的 XOR 最小・最大（多重集合）
documentation_of: ../../daily/data-structure/BinaryXorMultiset.hpp
---

非負整数キーの追加・削除と照会値 $x$ が与えられる。
現在の集合に含まれるキー $k$ のうち、$k\mathbin{\oplus}x$ を最小または最大にするものを求める。

## API

- `BinaryXorMultiset<Width> s`：空から開始。キー・照会値は `uint64_t` の下位 $W=\texttt{Width}$ ビットに収まること。$1\le W\le64$、既定は $64$。
  幅を超える引数は空集合への照会でも `std::out_of_range`。
- `insert(k)`、`erase_one(k)`、`count(k)`：1個挿入、1個削除、個数。未登録の削除は `false`。
- `min_xor_key(x)` / `max_xor_key(x)`：対応する**元のキー**を返す。XOR 値が必要なら戻り値と $x$ の XOR を取る。空集合では `nullopt`。
- `size()`：重複を含む要素数。総数が `UINT64_MAX` のときの挿入は `std::overflow_error`。
  `storage_nodes()`：根と再利用待ちを含むノード数。空でも根の 1 個があります。

## 計算量

$W$ ビットのキーによる照会と削除は最悪 $O(W)$、挿入はノード配列の再確保を含めて償却 $O(W)$。`size` と `storage_nodes` は $O(1)$。
削除で不要になった枝を再利用するため、過去に処理した操作の総数ではなく、同時に存在した異なるキーの最大数 $P$ に対し領域 $O(PW)$。$P=0$ のときは定数領域。
過去の版を参照する必要がある場合は `PersistentXorTrie` を使います。

---
title: 全要素 XOR と順位検索ができる完全永続トライ
documentation_of: ../../daily/data-structure/PersistentXorTrie.hpp
---

固定ビット幅の整数多重集合です。任意の過去版から挿入や削除を分岐でき、
全要素への XOR は要素を走査せずに適用できます。同じ値の複数のコピーも区別して数えます。

## API

`eez::daily::PersistentXorTrie<Width>` のビット幅は 1〜64（既定64）です。
値と XOR マスクには `uint64_t` を使います。コンストラクタの省略可能な引数は確保するノード数の目安です。

- `empty()`：空の版。版は値としてコピー可能ですが、生成元オブジェクトの生存中、そのオブジェクトでだけ使えます。
- `insert(v, key, amount=1)` / `erase(v, key, amount=1)`：指定個数を追加・削除した新しい版。
  `amount=0` は変化せず、存在数を超えて削除すると `std::invalid_argument` を送出します。
- `xor_all(v, mask)`：全ての値に XOR を適用した版。ノードは追加しません。
- `count(v, key)` / `size(v)`：値の個数 / 多重集合の総要素数。
- `kth(v, k, xor_order=0)`：各値を `key ^ xor_order` の順に並べた、0-index の第 k 要素。
  戻り値は XOR 後のスコアではなく、版 v における元の値です。範囲外は `std::nullopt`。
  最小 XOR スコアは `kth(v, 0, x)` が返した値に、もう一度 x を XOR して得ます。
- `count_below(v, bound, xor_order=0)`：`key ^ xor_order < bound` の個数。
  ビット幅を超える閾値は全要素を数えます。他の値やマスクの幅超過は `std::out_of_range` です。
- `storage_nodes()`：このオブジェクトに保持されたノード数（空の番兵は除外）。

総要素数および保持ノード数の上限はそれぞれ `2^32-1` です。過去版が使う可能性のあるノードは解放しません。
挿入・削除は O(Width) 償却時間で、高々 Width+1 ノードを追加します。照会は O(Width)、
`empty`・`size`・`xor_all` は O(1) です。
版に持たせた XOR マスクで論理値から物理キーへ変換し、順位検索では各ビットで先に探索する枝を切り替えます。

```cpp
#include "daily/data-structure/PersistentXorTrie.hpp"
#include <cassert>

int main() {
    eez::daily::PersistentXorTrie<30> trie;
    const auto a = trie.insert(trie.insert(trie.empty(), 3, 2), 8);
    const auto b = trie.xor_all(a, 7); // 4, 4, 15
    assert(trie.count(a, 3) == 2 && trie.count_below(b, 5) == 2);
    assert(trie.kth(b, 0, 12) == 15); // 15 ^ 12 = 3
    assert(trie.size(trie.erase(b, 4)) == 2 && trie.size(b) == 3);
}
```

検証：[Set Xor-Min](https://judge.yosupo.jp/problem/set_xor_min)（現在版・重複なしへの特殊化）。

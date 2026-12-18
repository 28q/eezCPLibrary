---
title: 任意の整数キーを持つ永続連想配列
documentation_of: ../../daily/data-structure/PersistentRadixMap.hpp
---

符号なし整数キーに対して値を代入・削除する操作が与えられる。
過去の任意の版を基に新しい版を作り、各版の検索や二つの版の差分を求める。

## API

- `PersistentRadixMap<Key,T>()`：空の版を作る。キーは bool を除く 64 ビット以下の符号なし整数型で、事前登録は不要。
- `set(key,value)`、`erase(key)`：変更した新しい版を返す。元の版は変更されない。未登録キーの削除は変更なし。
- `get(key)`、`contains(key)`：値（なければ `nullopt`）、または登録の有無。
- `size()`、`empty()`、`order_of_key(key)`、`kth(k)`：キー数、空判定、指定キー未満のキー数、小さい方から $0$ 始まりの `{key,value}` の optional。順位がキー数以上なら nullopt。値を変えるハンドルではなく、値のコピーを返す。
- `differences(other,emit,equal)`：値が異なるキーをキー昇順で `emit(key,before,after)` に渡す。before はこの版、after は other。登録のない側は `nullopt`。両方に登録されている値だけを equal で比較する。`equal` の既定値は `std::equal_to<T>`。emit に渡す `before`、`after` は一時的な `const std::optional<T>&` なので、後から使うならコピーする。emit の返り値は停止条件に使わない。
- `allocated_nodes()`、`allocated_values()`：その版と同じアリーナに累積されたノード・値の数。

値はコピー可能とする。差分比較を使う場合のみ値の等値判定が必要。
別アリーナの版も比較できる。同じアリーナへの並行した変更には非対応。
一つのアリーナでノード・値ともに $2^{32}-1$ 件が上限。個数超過は `std::length_error`。
共有アリーナは最後の版がなくなるまで、使わなくなった版の記録も保持する。版を捨てたりキーを削除しても allocated_nodes・allocated_values は減らない。
同値への set も新しい値を格納する。元の版の検索結果は変わらないが、共有アリーナの割当数は増える。

## 計算量

キーのビット幅を $W$ とする。検索・順位・更新は $O(W)$、
各更新の追加ノードは $O(W)$、新しい値は高々一つ。版のハンドルのコピーとサイズ取得は $O(1)$。
圧縮した二分トライで版の差分をたどり、共有ノードを飛ばす。
キー数が各 $N,M$ の二版の差分列挙は最悪 $O(1+N+M)$。同じアリーナで根も同じ版同士なら定数時間で終わる。コールバックの費用は別。値のコピーと比較は定数時間とする。

---
title: 順序付き集約ができる完全永続 deque (PersistentFoldDeque)
documentation_of: ../../daily/data-structure/PersistentFoldDeque.hpp
---

両端キューの任意の過去版への追加・削除・反転に対して、新しい版を作り、指定した版の前から後ろへの集約を求める。
行列積などの非可換な演算も扱えます。

```cpp
#include "daily/data-structure/PersistentFoldDeque.hpp"
#include <string>

int main() {
    eez::daily::PersistentFoldDeque d(
        std::string{}, [](const std::string& a, const std::string& b) { return a + b; });
    int one = d.push_back(0, "b");
    int two = d.push_front(one, "a");
    int reversed = d.reverse(two);
    return d.fold(one) != "b" || d.fold(two) != "ab" || d.fold(reversed) != "ba";
}
```

## API

型名は `eez::daily::PersistentFoldDeque<T, Op>` です。
コンストラクター `(identity, op, reserve_updates=0)` に
モノイドの両側単位元と結合的な演算を渡す。`reserve_updates` は容量予約で、版や要素は作らない。要素はコピー可能で、演算オブジェクトは `const` からも呼び出せること。
バージョン $0$ は空で、整数のバージョン ID は同じインスタンス内だけで使います。
整数 ID 自体は所有元を記録しないため、別インスタンスの有効な同番号の ID と区別できない。

- `push_front(version, x)` / `push_back(version, x)`:
  指定バージョンの前 / 後に x を置いた新バージョンの ID。
- `pop_front(version)` / `pop_back(version)`:
  指定バージョンの前 / 後の要素を取り除いた新バージョンの ID。
- `reverse(version)`：前後を反転した新バージョンの ID。空の版でも新しい ID を発行します。
- `size(version)` / `empty(version)`: 要素数 / 空かどうか。
- `at(version, i)` / `front(version)` / `back(version)`:
  0 始まりの i 番目 / 前端 / 後端の要素を値として返します。
- `fold(version)`: 前から後ろの順に集約した値。空なら単位元です。

元のバージョンは更新で変化しません。
不正なバージョン ID・要素位置や、空のバージョンへの削除・端点アクセスは `std::out_of_range`。
内部の節点数・版数にはそれぞれ `INT_MAX/2`（初期のダミー節点・初期版を含む）の上限があり、追加や予約の上限超過は `std::length_error`。

各バージョンを、追加専用の木の 2 頂点間のパスで表します。
各ノードは親に加え、長さ 1, 3, 7, ... の祖先ジャンプを一つ持ちます。
ジャンプごとに両方向の集約を保持し、共通祖先を経由してパスを集約します。

push と reverse は確保のため償却 O(1) です。
pop・at・fold は $O(\log P)$（$P$ はこれまでの push 回数。$P\le1$ なら定数時間）で、
pop にはバージョン追加の償却 O(1) が別にかかります。
size・empty・front・back は O(1) です。
これらは T のコピーと演算の費用を除いた計算量です。
初期化は $O(1)$（型の処理と予約の生メモリ確保を除く）。領域は $O(P+V+R)$（$V$ は初期版を含む版数、$R$ は予約した更新数）。

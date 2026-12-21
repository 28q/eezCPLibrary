---
title: 長さが変わる列の区間集約・作用・反転 (DynamicSequenceFold)
documentation_of: ../../daily/data-structure/DynamicSequenceFold.hpp
---

挿入・削除、区間反転、一様な作用、区間移動を受ける列に対し、指定区間の順方向または逆方向の集約値を求める。
前向きと後ろ向きの集約を持つため、関数合成などの非可換な演算にも使えます。

```cpp
#include "daily/data-structure/DynamicSequenceFold.hpp"
#include <string>

int main() {
    const std::vector<std::string> a{"a", "b", "c", "d", "e"};
    auto join = [](const std::string& x, const std::string& y) { return x + y; };
    auto assign = [](char x, const std::string&, int n) { return std::string(n, x); };
    auto newer = [](char x, char) { return x; };
    eez::daily::DynamicSequenceFold<std::string, char, decltype(join),
                                    decltype(assign), decltype(newer)>
        t(a, "", join, assign, newer);
    t.move(1, 3, 2); // adbce
    return t.fold(0, 5) != "adbce" || t.fold(0, 5, true) != "ecbda";
}
```

## API

型名は `eez::daily::DynamicSequenceFold<T, Action, Combine, Map, Compose>`。
コンストラクター引数から Action 型は推論されないため、例のようにテンプレート引数を明示する。
コンストラクターに `(initial, identity, combine, map, compose, seed)` を渡します
（seed は省略可能）。initial は `std::span<const T>`、
identity は集約の単位元です。 `combine(lhs,rhs)` は左から右への結合、
`map(action,aggregate,length)` は同じ作用を全要素へ適用した後の集約を返します。
`compose(newer,older)` は古い作用の後に新しい作用を適用する合成です。
作用は各要素に同じように適用し、列の連結と反転の双方に両立させる。
区間内の位置で作用が変わる等差加算などは、この作用インターフェースでは表せない。

- `insert(k,x)`: 位置 k の直前に x を挿入。末尾への挿入もできます。
- `erase(k)`: 位置 k の要素を削除し、その値を返します。
- `reverse(l,r)` / `apply(l,r,action)`: 半開区間の反転 / 作用を適用。
- `fold(l,r,reversed=false)`: 半開区間を左から右へ集約します。
  reversed が真なら右から左へ集約する。空区間は単位元。要素列は変えないが、内部の木を分割・再結合するため `const` メンバーではない。
- `move(l,r,k)`: 半開区間 `[l,r)` を切り取り、残った列の位置 k に挿入します。
  元の列での k ではなく、切り取り後の列長以下の挿入位置。末尾を許す。例えば `abcde` に `move(1,3,2)`
  を適用すると、残り `ade` の 2 番目の位置の直前に `bc` が入り、
  `adbce` になります。
- `size() const` / `storage_nodes() const`: 現在の列長 / 再利用枠も含むノード数。

位置は 0 始まりです。範囲外や逆向きの区間は `std::out_of_range`。空区間の作用・反転は何もしない。
`move` は空区間でも切り取り後の挿入位置を検査する。
公開操作は同じ列を更新し、過去の版や別の列との結合は扱わない。添字と列長は `int`。同時要素数が `INT_MAX - 1` を超える構築・挿入は `std::length_error`。

暗黙 Treap を使い、初期構築は O(N)、各操作は独立な優先度のモデルで
期待 $O(\log N)$ 個のノードを処理する（$N\le1$ なら定数個）（挿入・削除での配列確保は償却）。
集約値や作用のコピー・合成・適用コストが定数でなければ、その費用を別に数える。
最悪時間を保証しません。既定の seed は固定で、
優先度列に合わせて操作が選ばれる場合は、既定 seed に依存しない値を指定してください。
削除したノードの枠は再利用し、領域は最大同時要素数に比例します。
参考: [Seidel–Aragon, Randomized Search Trees](https://faculty.washington.edu/aragon/pubs/rst96.pdf)。

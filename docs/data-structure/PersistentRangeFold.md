---
title: 区間作用・履歴間コピー・順序付き集約 (PersistentRangeFold)
documentation_of: ../../daily/data-structure/PersistentRangeFold.hpp
---

固定長の列と、過去版への区間作用・版の間の同位置コピーに対して、新しい版を作り、指定版で区間の値を左から順に集約する。
行列積などの非可換な演算も使えます。

```cpp
#include "daily/data-structure/PersistentRangeFold.hpp"
#include <functional>

int main() {
    const std::vector<int> a{1, 2, 3};
    auto assign = [](int x, int, int length) { return x * length; };
    auto newer = [](int x, int) { return x; };
    eez::daily::PersistentRangeFold<int, int, std::plus<int>,
                                    decltype(assign), decltype(newer)>
        t(a, 0, std::plus<int>{}, assign, newer);
    auto v = t.apply(0, 0, 2, 5);           // [5, 5, 3]
    auto w = t.splice(v, 0, 1, 2);           // [5, 2, 3]
    return t.fold(w, 0, 3) != 10 || t.fold(v, 0, 3) != 13;
}
```

## API

型名は `eez::daily::PersistentRangeFold<T, Action, Combine, Map, Compose>`。
コンストラクターに `(initial, identity, combine, map, compose)` を渡します。
`initial` は `std::span<const T>`、`identity` は集約の単位元です。
`combine(lhs,rhs)` は左から右へ結合し、
`map(action, aggregate, length)` は長さを渡して集約に作用させます。
`compose(newer,older)` は古い作用の後に新しい作用を適用する合成です。
作用は、左右の部分集約への作用とその結合に分配でき、合成どおりに作用する必要があります。
作用型の等値比較や単位元は渡す必要がありません。集約の照会が `const` なので、三つの演算オブジェクトも `const` から呼び出せる必要があります。

- `initial_version()`: 初期版の ID（0）。
- `apply(version,l,r,action)`: 半開区間 `[l,r)` へ作用を適用した新しい版。
- `splice(dst,src,l,r)`: dst の `[l,r)` を src の同じ添字の値で
  置き換えた新しい版。移動や添字のずらしは行いません。
- `fold(version,l,r) const`: 指定版の半開区間を左から右に集約します。
  空区間なら単位元を返します。新しい版や木のノードは作りません。
- `size() const`: 固定の列長。 `storage_nodes() const`: 木のノード総数。

空区間の更新・コピーも新しい版 ID を返しますが、木を変更しません。同じ根を持つ二つの版の間でコピーした場合も同様です。
版 ID は単なる番号なので、元のインスタンスで使うこと。別のインスタンスに同じ番号の版があっても、取り違えは検出しません。
範囲外の添字、逆向きの区間、存在しない版番号は `std::out_of_range`。初期列長が `INT_MAX / 2` を超えるか、内部のノード番号を使い切ると `std::length_error`。

例えば区間に `a[i] ← b*a[i]+c` を適用して総和を管理する場合、
作用の型を `(b,c)` とし、 `map` は
`b*aggregate+c*length` とします。新しい `(bn,cn)` と古い
`(bo,co)` の合成は `(bn*bo,bn*co+cn)` です。

経路コピーによる永続化と遅延作用の合成を使います。
各ノードの集約にはそのノードの遅延作用がすでに含まれ、
未適用の祖先側の作用だけを再帰に引き継ぎます。
コピーでは移植元と移植先の遅延作用を別々に管理します。
初期化 $O(N)$、照会は $O(\log N)$、更新・コピーは確保を含めて償却 $O(\log N)$（$N\le1$ は定数）。
更新・コピーは経路上で $O(\log N)$ ノードを新設し、各版の管理に別途 $O(1)$ を使います。
C++20・SIMD 不要です。
参考: [Driscoll et al., Making Data Structures Persistent](https://www.cs.cmu.edu/~sleator/papers/making-data-structures-persistent.pdf)。

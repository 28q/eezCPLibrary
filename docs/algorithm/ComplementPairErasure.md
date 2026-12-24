---
title: 和が一定の隣接二要素を消す
documentation_of: ../../daily/algorithm/ComplementPairErasure.hpp
---

和が H になる隣接した二点を同時に削除し、残る列を Q にする。 削除すべき元添字のペアを実行順で返す。

## API

`eez::daily::complement_pair_erasure(p,q,h)`

負数や同値の対も可。不能なら `std::nullopt`。成功時は $(N-M)/2$ 手に固定。

**計算量：** $O((N+M)\log(N+M+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ComplementPairErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{2,1,3,2,5},q{5};
    auto a=complement_pair_erasure(p,q,4);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

左から値をスタックに入れ、頂との和が H のときだけ相殺する。任意の隣接相殺はスタックの終状態を変えない。各値 x の遷移は補数 H−x の遷移で取り消せるので、二つの接頭辞のスタックが等しいことは、その間の部分列を空にできることと同値（既約な非空部分列は木上で後戻りしない道）。同じスタックを親と値で一意に番号づけし、残す各要素の前で Q 側の状態に合う最左出現を取る。後続は同じ状態から始まるため早めても損せず、各隙間を別々に相殺できる。

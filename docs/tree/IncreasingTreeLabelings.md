---
title: 全ての根での単調増加ラベル付け数 (IncreasingTreeLabelings)
documentation_of: ../../daily/tree/IncreasingTreeLabelings.hpp
---

無向木と法が与えられる。各頂点を根にしたとき、親から子へ増加するように $1,2,\ldots,N$ を一度ずつ割り当てる方法の数を、それぞれ法で割った余りを求める。

## 問題例

根から順番に頂点を追加し、常に追加済みの頂点と隣接する未追加の頂点を選ぶ。その順番を全ての開始頂点について数える。[ABC160 F](https://atcoder.jp/contests/abc160/tasks/abc160_f) は法が素数の場合の例。

## API

- `increasing_tree_labelings(n,edges,modulus)`: 答えを根の頂点番号順に返す。辺は無向、入力は連結な木。
- 法は正の `uint32_t`。合成数を許し、法が 1 なら全要素が 0。空の木では空の配列を返す。法 $0$ は `std::invalid_argument`。法が 1 でも木の妥当性を検査します。

## 計算量

時間 $O(N(1+D)+\sqrt M)$、領域 $O(N(1+D))$。
$M$ は法、$D$ は $M$ の相異なる素因数の数。法が 1 の場合は因数分解を行わず、時間・領域 $O(N)$（空木は定数）です。法と互いに素な因子の逆元はまとめて求めます。 C++20、AVX2 不要です。

根ごとの個数は $N!$ を部分木サイズの積で割った値。根を隣へ動かすと変わる部分木サイズは一組だけなので、法と共通する素因数の指数と、法と互いに素な部分を分けて更新する。

```cpp
#include "daily/tree/IncreasingTreeLabelings.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {2,3}, {2,4} };
        const auto a = increasing_tree_labelings(5,edges,6);
        const std::vector<std::uint32_t> expected{2,2,0,3,3};
        assert(a == expected);
}
```

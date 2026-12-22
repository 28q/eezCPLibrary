---
title: XOR アフィン空間の共通部分と分離証明
documentation_of: ../../daily/linear-algebra/AffineXorIntersection.hpp
---

固定した2つの XOR 線形空間 U、V に対して、原点のずらし方を変えながら
`(a XOR U) ∩ (b XOR V)` を調べます。共通部分が空なら、そのことを検証できるパリティマスクを返します。

## API

`eez::daily::AffineXorIntersection<Word>(generators_u, generators_v)` を構築します。
生成元は `std::span<const Word>` です。Word は8・16・32・64ビットの符号なし整数で、既定は `uint64_t` です。
線型従属・重複・ゼロを含む生成元列も使えます。

- `directions()`：共通の方向空間 U∩V の線型独立な基底を読み取り専用 span で返します。
  基底の各要素は最上位のセットビットの位置が異なります。span は索引の生存中だけ有効です。
- `query(a,b)`：`std::variant<Hit, Disjoint>` を返します。
  - `Hit{origin}`：共通部分中の1点。共通部分の全体は origin と U∩V の要素との XOR です。
  - `Disjoint{parity_mask}`：U、V の全ての生成元 g に対して
    `popcount(parity_mask & g)` は偶数、`popcount(parity_mask & (a^b))` は奇数です。
    従って、2つのアフィン空間はこのパリティの値で分離されています。

```cpp
#include "daily/linear-algebra/AffineXorIntersection.hpp"
#include <cassert>
#include <cstdint>
#include <variant>

int main() {
    using Index = eez::daily::AffineXorIntersection<std::uint64_t>;
    const std::uint64_t u[]{1, 2}, v[]{2, 4};
    const Index index(u, v);
    assert(index.directions().size() == 1 && index.directions()[0] == 2);
    assert(std::holds_alternative<Index::Hit>(index.query(1, 4)));
    assert(std::get<Index::Disjoint>(index.query(8, 0)).parity_mask == 8);
}
```

## アルゴリズムと計算量

U と V の生成元を同じ消去表に挿入し、消去行には U 側で選んだ生成元の XOR も記録します。
全体の合成値が0になった従属関係から、共通方向の基底を作ります。
原点の差 a XOR b が消去できれば、U 側の成分を a に加えて共通原点が得られます。
消去できなければ残った非ピボットビットを1つ選び、各消去行とのパリティが0となるよう
ピボット側のビットを下位から決めます。

ビット幅 W、生成元数 n,m に対し、構築 $O(WK)$（$K=n+m>0$）、照会 $O(W)$、
構築データのメモリは $O(W)$。生成元がなければ構築は $O(W)$。元の生成元を保持しておく必要はありません。

検証：[Intersection of F₂ Vector Spaces](https://judge.yosupo.jp/problem/intersection_of_f2_vector_spaces)（原点を移さない場合）。
アフィン原点と分離証明は、別の部分集合全探索で検証します。

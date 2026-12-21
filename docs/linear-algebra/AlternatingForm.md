---
title: 交代形式の標準形・ランク・パフィアン
documentation_of: ../../daily/linear-algebra/AlternatingForm.hpp
---

## 問題

体上の交代行列に対して、パフィアンとランク、および2次の交代ブロックとゼロ部分への合同変換を求める。標数2も扱う。

## API

`eez::daily::reduce_alternating_form<T>(n, matrix, zero, one, inverse, with_basis=false)` を呼び出します。
`matrix` は n×n の行優先の `std::span<const T>` です。
`zero` は加法単位元、`one` は乗法単位元、`inverse(x)` は非ゼロ元 x の逆元を返す関数です。
対角がゼロで、対角線を挟む成分が互いに負であることを検査します。
サイズ $n^2$ が `size_t` に収まらない、配列長が一致しない、または交代行列の条件を満たさない場合は `std::invalid_argument` です。

戻り値は次を持ちます。

- `rank()`：行列のランク。 `pivots.size()*2` に等しくなります。
- `pfaffian`：元の頂点順でのパフィアン。奇数次または特異なら0、0次なら1です。
- `pivots`：標準形の各2次ブロックの右上成分 α。各ブロックは行優先で `[0, α, -α, 0]` です。
- `basis`：`with_basis=true` のときだけ、行優先の n×n 変換行列 Q を返します。
  `Q^T * matrix * Q` は上のブロックを並べたものに一致します。
  0-index で `rank()` 列目以降が根基の基底です。基底を要求しない場合は `std::nullopt`、$n=0$ で要求した場合は空配列を持つ値が返る。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/linear-algebra/AlternatingForm.hpp"
#include <cassert>
#include <vector>

int main() {
    using eez::daily::ntt998::mint;
    const std::vector<mint> a{0, 3, 0, -3, 0, 0, 0, 0, 0};
    const auto r = eez::daily::reduce_alternating_form<mint>(3, a, 0, 1,
        [](mint x) { return x.inv(); }, true);
    assert(r.rank() == 2 && r.pfaffian == 0 && r.basis.has_value());
}
```

## 計算量

O(n³) 体演算、O(n²) 空間です。基底を要求しない場合は Q の計算・保存を省きます。
非ゼロの対をピボットにして、基底の残りの列からピボットとの相互作用を消します。
同時の行・列交換ではパフィアンの符号が変わり、加算による基底変換では変わりません。
2 で割る処理はなく、逆元計算はピボットごとに1回です。

参考：[Wimmer, Efficient numerical computation of the Pfaffian](https://arxiv.org/abs/1102.3440)。
検証：[Pfaffian of Matrix](https://judge.yosupo.jp/problem/pfaffian_of_matrix)。

---
title: 符号付き最大小行列式の一括計算
documentation_of: ../../daily/math/maximal_minors.hpp
---

$m$ 行 $m+1$ 列の行列 $A$ に最後の行 $b$ を追加したとき、
行列式を $b$ の一次式として表す係数を求める。
同じ $A$ に対して最後の行だけが変わる場合、以降は内積だけでよい。

## API

```cpp
#include "daily/math/maximal_minors.hpp"
using eez::daily::signed_maximal_minors;
```

- `signed_maximal_minors(a)` は `std::vector<std::vector<F>>` を値で受け取り、
  長さ $m+1$ の `std::vector<F>` を返す。
- 列は 0 始まり。第 $j$ 列を除いた行列を $A_{-j}$ とすると、
  戻り値は $y_j = (-1)^{m+j} \det A_{-j}$。特に末尾は符号反転なし。
- $m=0$ なら `{1}`、行が一次従属なら全成分が 0。
  列数が不正な行があれば `std::invalid_argument` を投げる。
- `F` は素数を法とする modint など、零判定が正確な体を使う。
  `F(0)`, `F(1)`, `==`, `-`, `*`, `-=`, `*=`, 非零元の `.inv()` が必要。

### 使用例

```cpp
#include "daily/math/maximal_minors.hpp"
#include "daily/convolution/ntt998.hpp"

int main() {
    using F = eez::daily::ntt998::mint;
    std::vector<std::vector<F>> a{ {1, 2, 3}, {0, 1, 4}};
    auto y = eez::daily::signed_maximal_minors(a); // (5, -4, 1)
    // 最後に (2, 1, 3) を追加した行列の行列式
    F det = 2 * y[0] + y[1] + 3 * y[2];
    return det == F(9) ? 0 : 1;
}
```

### 原理と計算量

最後の行で余因子展開すると、行列式は $b \cdot y$ になる。
$b$ が $A$ のいずれかの行なら行列式は 0 なので $Ay=0$。

列交換を許して掃き出し、各行でピボットを選ぶ。
途中で選べなくなれば階数は $m$ 未満であり、全ての $m$ 次小行列式が消える。
最後まで選べれば、残った自由列に対応する成分は、
ピボットの積に列交換の符号を掛けた値になる。
この成分を固定すると他の成分は後退代入で一意に定まる。

体の演算は $O(m^3)$ 回、うち逆元は高々 $m$ 回。
行列を含む空間は $O(m^2)$。
入力行列を残す必要がなければ `std::move(a)` でコピーを省ける。

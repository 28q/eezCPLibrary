---
title: 分割統治 DP 最適化（最左最小位置が単調な行列）
documentation_of: ../../daily/dp/DivideConquerDP.hpp
---

値を照会でき、各行の最左の最小位置が非減少な行列に対して、行ごとの最小値を取る最左列の添字を求める。

## API

- `eez::daily::monotone_row_minima(rows,cols,value)`：0始まりの行・列を取る `value(i,j)` を渡す。戻り値は行順の `vector<int>` で、格納されるのは最左の列の添字。セルの最小値自体は返さない。値型は `<` で比較できればよい。
- 層別DPでは、前の層と遷移費用から `value` を定義し、行ごとに返った列を遷移元に使う。

## 制約（適用条件）

- 行数・列数は非負。$R>0$ かつ $C=0$、または負の次元は `invalid_argument`。$R=0$ では空の結果を返し、値を照会しない。
- 最左の最小位置が行番号とともに非減少でなければならない。最小位置の候補で同値の場合も最左を選んだ位置にこの条件が必要。単調性は実装で検査しない。照会の順序は行番号順ではないため、安定した値を返すコールバックを使う。
- $R\ge2$ に対して値照会 $O(R+C\log R)$ 回。結果の $O(R)$ を除く追加空間は $O(\log R)$。$R=1$ では列数に対して線形回の値照会、追加空間は定数。

## 使用例

~~~cpp
#include "daily/dp/DivideConquerDP.hpp"
#include <cassert>
int main() {
    const auto argmin = eez::daily::monotone_row_minima(4, 6, [](int i, int j) {
        const auto d = j - i;
        return d*d;
    });
    assert((argmin == std::vector<int>{0, 1, 2, 3}));
}
~~~

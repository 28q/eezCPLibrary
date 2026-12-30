---
title: 因果順序付き Monge DP（確定済み DP 値で遷移）
documentation_of: ../../daily/dp/CausalMongeDP.hpp
---

遷移元の DP 値が確定してからでないと行を評価できない Monge 型の最小化を、
遷移コストの呼び出し回数を抑えて解きます。

## API

- `causal_monge_dp(n,initial,cost,row_weight)`：
  `values[0]=initial`、j>0 に対し
  `values[j] = min_{i<j}(row_weight(i,values[i]) + cost(i,j))`。
  `predecessor[j]` は最小の最適遷移元。`predecessor[0]=n`。
  n=0 は空。確定した `row_weight` は各状態につき1回だけ呼びます。
- 固定された有限の遷移費用が、a<b<c<d に対して
  `cost(a,c)+cost(b,d) <= cost(a,d)+cost(b,c)` を満たす必要があります。
  条件は自動検査しません。遷移元は必ず確定済みですが、遷移先 j の費用を
  j の値が確定する前に問い合わせるので、未来の費用パラメータはあらかじめ必要です。
- 加算・比較は引数の型に従います。和が収まる型（例: 符号付き128ビット）を
  選んでください。無限大の特別扱い・オーバーフロー検査はありません。

確定済みの行に SMAWK を適用し、新たに確定した行が解を変えるところで探索範囲を切り直します。
繰り越す行は、それ以前の行の最小値です。各候補には有効な列の前方区間があり、
後の列で候補になる行は先の列でも候補です。新しい行が先の列でこの最小値を
厳密に下回れば、Monge 条件により後の列でも残る全候補を下回ります。
各段の費用は捨てる行または確定する列に割り当てられるため、費用・行重みの呼び出しは O(n)。
補助領域も O(n) です。

```cpp
#include <cassert>
#include "daily/dp/CausalMongeDP.hpp"
int main(){
    const auto r=eez::daily::causal_monge_dp(5,0LL,
        [](std::size_t i,std::size_t j){const auto d=static_cast<long long>(j-i);return d*d;},
        [](std::size_t,const long long& x){return x;});
    assert(r.values[4]==4 && r.predecessor[4]==3);
}
```

参考: [Galil–Park, A linear-time algorithm for concave one-dimensional dynamic programming](https://gwern.net/doc/cs/algorithm/1990-galil.pdf)。
高さが昇順の [AtCoder DP Contest Z](https://atcoder.jp/contests/dp/tasks/dp_z) は二乗距離を使う特殊例です。

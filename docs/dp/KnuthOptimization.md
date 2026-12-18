---
title: Knuth最適化による区間分割DP
documentation_of: ../../daily/dp/KnuthOptimization.hpp
---

順序付きの要素列と区間の結合費用に対して、隣り合う区間を繰り返し結合する最小費用と、各区間の最適な分割点を求める。

## API

- `eez::daily::knuth_optimization<T>(n,cost)`：長さ $n$ と、0始まり半開区間 $[l,r)$ の結合費用を返す `cost(l,r)` を渡す。$n<0$ なら `invalid_argument`。
- 長さ $0,1$ の費用は $0$。それ以外は
  $dp[l][r]=cost(l,r)+\min_{l<k<r}(dp[l][k]+dp[k][r])$。
- 結果の `dp` と `split` はともに $(n+1)\times(n+1)$。$l<r$ の区間に対し `dp[l][r]` が最小費用。`split[l][r]` は長さ2以上での最左の最適分割点で、長さ0・1の区間では復元に使わない。
- `T{}` を零とし、加算・比較と全中間値を正しく表せる型を使う。

## 制約（適用条件）

- 最左の最適分割点が $opt(l,r-1)\leq opt(l,r)\leq opt(l+1,r)$ を満たす。
- 例えば非負列の区間和を結合費用とする場合、この条件を満たす。条件そのものは検査しない。実際の探索範囲が空なら `invalid_argument` だが、単調性違反で誤答しても必ず検出できるわけではない。
- $n\ge1$、費用評価と演算が定数時間なら時間・空間ともに $O(n^2)$。費用を評価するのは長さ2以上の区間について。$n=0$ では定数時間・空間。

## 使用例

~~~cpp
#include "daily/dp/KnuthOptimization.hpp"
#include <cassert>
int main() {
    const int prefix[]{0, 1, 3, 6};
    const auto result = eez::daily::knuth_optimization<int>(3, [&](int l, int r) {
        return prefix[r] - prefix[l];
    });
    assert(result.dp[0][3] == 9 && result.split[0][3] == 2);
}
~~~

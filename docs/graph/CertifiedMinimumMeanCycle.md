---
title: 最小平均有向サイクルと最適性証明
documentation_of: ../../daily/graph/CertifiedMinimumMeanCycle.hpp
---

符号付き辺重みを持つ有向グラフに対し、閉路の辺重みの総和を辺数で割った値の最小値を厳密に求める。
例えば、遷移を繰り返すときの定常的な平均コストを最小化したり、
重みを一律シフトすると負閉路が生じる境界を求めたりできます。

## API

- `MeanCycleEdge{from, to, weight}`：0 始まりの端点と符号付き 64 ビット重み。
  自己ループ・多重辺・非連結なグラフも可。辺 ID は入力順。
- `certified_minimum_mean_cycle(n, edges, max_relaxation_work)`：
  閉路がなければ `std::nullopt`、あれば既約分数 `numerator/denominator`
  （分母は正）、最適単純閉路の辺 ID 列 `cycle`、全頂点の `potential` を返す。
  辺列は巡回順で、各辺の終点は次の辺の始点と一致する（最後と最初も）。負・0・正の平均すべてを扱い、自己ループは辺 1 本。
  分子とポテンシャルは符号付き `__int128`。最適閉路が複数ある場合はその一つを返し、
  辺 ID 列の辞書順最小性は保証しません。
- `p/q` を返された最小値、`h` をポテンシャルとすると、全辺 `u -> v` で
  `h[v] <= h[u] + q*w - p`。返された閉路では全辺が等号です。
  どの閉路でもポテンシャル差の総和は 0 なので、不等式の総和から平均が `p/q` 以上と分かる。
  返却された閉路は全辺が等号なので下界を達成する。この二点を 128 ビットで検算できる。
  ポテンシャルの原点や正規化は保証しません。
- 頂点数・辺数は `INT_MAX` 以下。負の頂点数・大きすぎる辺数は
  `std::invalid_argument`、不正な端点は `std::out_of_range`。
  予算の既定値は `UINT64_MAX`。内部の重みが一様でない各強連結成分について
  `5*頂点数*内部辺数` を予算から差し引き、足りなければ
  `std::length_error`（部分結果は返しません）。閉路のある成分すべてを調べるので、より良い平均の閉路が別成分で既に見つかっていても、重みが混在する成分は課金する。線形処理・メモリそのものの上限ではない。

時間 $O(1+N+M+\sum_C N_CM_C)$、追加領域 $O(1+N+M)$。和は内部辺の重みが混在する強連結成分 $C$ に限り、$N_C,M_C$ はその成分の頂点数・内部辺数。
閉路のない成分と全内部辺が同じ重みの成分は線形に処理する。予算を 0 にしても、これらの線形処理は許される。
重みの異なる巨大な強連結成分では二次以上になり得ます。

強連結成分ごとに、仮想始点から各頂点へ重み 0 で入れる
[Karp の式](https://www2.eecs.berkeley.edu/Pubs/TechRpts/1977/Archive/ERL-m-77-47.pdf)
で最小値を出します。DP を二度走査し、全長の履歴は保存しません。
最小値 $p/q$ を求めたら、$qw-p$ を重みとして成分内最短距離を求めます。
成分間の辺も不等式を満たすよう縮約 DAG の順に各成分を定数だけ下げます。
平均が最小の閉路は全辺の余裕が 0 になるため、その辺だけで閉路を復元できます。

```cpp
#include "daily/graph/CertifiedMinimumMeanCycle.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<MeanCycleEdge> edges = { {0,1,-2}, {1,0,1}, {1,1,8} };
    auto ans = certified_minimum_mean_cycle(2, edges);
    assert(ans && ans->numerator == -1 && ans->denominator == 2);
}
```

---
title: 複数の前提を持つ規則の最小導出費用 (HypergraphDerivation)
documentation_of: ../../daily/graph/HypergraphDerivation.hpp
---

各規則の出力頂点、必要な前提頂点の列、非負の規則費用が与えられる。全ての前提を満たして規則を適用するとき、各頂点を得る最小費用を求める。

## 問題例

素材を全て用意して製品を作る。素材調達や作り方には選択肢があり、規則の依存関係に閉路があっても、有限の手順で作れる製品とその最小費用を求める。前提を並行処理した場合の完了時刻も扱う。

## API

- `minimum_hypergraph_derivation(n,rules,mode)`: `DerivationRule{head,cost,premises}` の前提を全て満たして出力を得る。前提が空なら、規則費用だけで直接作れる。
- `DerivationCost::sum`（既定）は前提費用の和に規則費用を足す。重複前提の費用も出現ごとに数え、異なる枝の作業を共有する最適化は行わない。
- `DerivationCost::parallel_max` は前提費用の最大値に規則費用を足す（前提が空なら最大値は 0）。
- `cost[v]` と `chosen_rule[v]` は最小費用と選んだ規則の入力順 ID。有限の導出がないか費用が `uint64_t` に収まらない場合は `nullopt`。`order` では各選択規則の前提が出力より先に現れる。`order` は費用が確定した頂点のみを、費用の非減少順に一度ずつ並べる。

頂点番号は $0$ 以上 $N$ 未満。規則の出力や前提が範囲外なら `std::out_of_range`。
`uint64_t` の最大値ちょうどの費用は有効。範囲を超える候補は、その規則での導出だけを除外する。

## 計算量

時間 $O(N+P+M\log M)$、領域 $O(N+P+M)$。辺数が $1$以下なら、その整列費用は入力走査に含まれる。
$N$ は頂点数、$M$ は規則数、$P$ は全前提の延べ個数。 C++20、AVX2 不要です。

最小費用が確定した頂点から、その頂点を前提とする規則の未確定数を減らす。全ての前提が確定した規則だけを優先キューに追加する。

```cpp
#include "daily/graph/HypergraphDerivation.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DerivationRule> rules{ {0,2,{} }, {1,5,{} }, {2,1,{0,1,0} } };
        const auto a = minimum_hypergraph_derivation(3,rules);
        const auto b = minimum_hypergraph_derivation(3,rules,DerivationCost::parallel_max);
        assert(a.cost[2] == 10 && b.cost[2] == 6);
}
```

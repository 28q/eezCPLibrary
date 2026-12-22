---
title: パス・サイクルの個数別最適マッチング (CardinalityPathMatching)
documentation_of: ../../daily/graph/CardinalityPathMatching.hpp
---

辺重み付きのパスまたはサイクルに対し、頂点を共有しない辺をちょうど $k$ 本選んだときの重み和の最大値または最小値を、実現可能なすべての $k$ について求める。
入力は経路または環をたどる順の辺重み。端点番号の配列は渡さない。数列から隣り合わない位置をちょうど $k$ 個選ぶ問題にも使える。

たとえば、時間順に並ぶ作業のうち同時に採用できないのが隣同士だけなら、
採用枠がいくつの場合でも使える最適値の表を 1 回の計算で作れます。

```cpp
#include "daily/graph/CardinalityPathMatching.hpp"

int main() {
    using namespace eez::daily;
    std::vector<long long> weights{6, 10, 6};
    auto best = cardinality_path_matching(weights); // {0, 10, 12}
    auto ring = cardinality_path_matching(weights, MatchingTopology::cycle);
    auto low = cardinality_path_matching(weights, MatchingTopology::path,
                                         MatchingObjective::minimum);
    return best != std::vector<long long>{0, 10, 12}
        || ring != std::vector<long long>{0, 10} || low[1] != 6;
}
```

## API

```text
std::vector<long long> cardinality_path_matching(
    std::span<const long long> weights,
    MatchingTopology topology = MatchingTopology::path,
    MatchingObjective objective = MatchingObjective::maximum);
```

名前空間は `eez::daily`。上記の関数宣言は説明用です。
`objective` は `maximum` または `minimum`、`topology` は `path` または `cycle`。
サイクルでは 2 要素以上のときだけ、先頭と末尾を隣り合うものとみなします。
1 要素ならどちらでもその要素を選べます。自己ループを選ぶ意味ではありません。

結果の `result[k]` は、ちょうど $k$ 個選んだときの最適値。高々 $k$ 個ではなく、負の重みがある最大化などでは結果表が単調とは限らない。
`result[0]` は常に 0。N 要素のパスでは `ceil(N/2)` 個まで、
2 要素以上のサイクルでは `floor(N/2)` 個まで結果を返します。
空列の結果は最大化・最小化とも `{0}`。選べない個数は配列に入らず、位置は復元しない。

負の重みや同じ重みを含められます。
全要素の絶対値の合計が `LLONG_MAX` を超える場合は `std::overflow_error` を送出します。
絶対値を符号付き64ビットに表せない `LLONG_MIN` は単独でもその範囲を外れる。
要素数が `int` の上限を超える場合は `std::length_error` を送出します。

## 仕組みと計算量

最大化では、現在の候補のうち重み最大の位置をヒープから取ります。
最適解でその左右のうち片方だけを選んでいるなら、
最大の位置に置き換えても選択数は変わらず、重みは減りません。
中央も両隣も選ばない非空の最適解では、選んだ位置を一つ中央に置き換えても、個数は同じで重みは減らない。

したがって、最大の位置を取る場合と、両隣をまとめて取る場合だけを考えます。
最大の位置の重みを答えに加え、両隣があるときは 3 位置を仮の 1 位置に縮めます。
仮の重みを「両隣の重みの和 − 最大の位置の重み」にすれば、
この仮の位置を選ぶことが、中央の 1 個を両隣の 2 個に置き換える操作に対応します。
最小化は符号を反転して処理し、サイクルは先頭を選ぶかどうかでパスに分けます。

要素数 $N\ge2$ に対して時間 $$O(N\log N)$$、領域 $$O(N)$$。$N\le1$ は定数時間・領域。C++20 で動作し、AVX2 は不要です。

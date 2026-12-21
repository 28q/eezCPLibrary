---
title: 木上の重み付き距離畳み込み (TreeDistanceConvolution)
documentation_of: ../../daily/tree/TreeDistanceConvolution.hpp
---

単位辺の木で、距離ごとに順序付き頂点対の重みの積を集約します。
両方の頂点重みを 1 にすれば距離ごとの頂点対数、
0/1 にすれば二つの指定集合の間の距離分布を求められます。

```cpp
#include "daily/tree/TreeDistanceConvolution.hpp"

int main() {
    std::vector<std::pair<int, int>> edges;
    edges.emplace_back(0, 1);
    const std::vector<int> a{2, 3}, b{5, 7};
    auto direct = [](std::span<const int> x, std::span<const int> y) {
        std::vector<int> c(x.size() + y.size() - 1);
        for (std::size_t i = 0; i < x.size(); ++i)
            for (std::size_t j = 0; j < y.size(); ++j) c[i + j] += x[i] * y[j];
        return c;
    };
    auto c = eez::daily::tree_distance_convolution<int>(edges, a, b, 0, direct);
    return c != std::vector<int>{31, 29}; // 距離 0、距離 1
}
```

## API

`eez::daily::tree_distance_convolution<T>(edges, a, b, zero, convolution, add, sub)`。
引数の辺集合と二つの重み列は `std::span<const ...>` を渡します。
頂点番号は 0 始まりです。 `a` と `b` は同じ長さ N で、
辺は連結な木を表す N−1 本の無向辺を渡します。
N=0 では空の辺と空の重み列を許し、空列を返す。非連結・ループ・範囲外端点や辺数・重み列の長さの不一致は `std::invalid_argument`。

戻り値は長さ N で、d 番目は距離 d の順序付き頂点対 (u,v) について
`a[u]*b[v]` を足した値です。 d=0 も含みます。
両方の重みが 1 なら、距離が正の順序なし対の個数は結果の半分。距離 0 の $(v,v)$ は一度だけ数える。
一般の別々の重み列や非可換積では、結果を単純に半分にして順序なしの重み集約とはみなせない。

`zero` は加法単位元で、`add` と `sub` は加法可換群の演算です。
省略時は `+` と `-` を使います。
`convolution(span<const T> x, span<const T> y)` は、左入力を左因子とした
双線形な畳み込みを、長さ `x.size()+y.size()-1` の列で返します。
非可換な積でも、この順序を保つ実装なら使える。コールバックが返す長さが仕様と異なれば `std::length_error`。
整数の中間値や剰余の扱いは、渡す演算と畳み込みに従います。

重心からの距離で両列を集約して畳み込み、同じ枝の中にある頂点対を引きます。
二頂点が初めて別れる重心で一度だけ寄与し、同一頂点の対も一度数えます。
グラフ処理は $O(N\log N)$ 時間で、畳み込みコールバックの累計時間を加える。

頂点数 $1$ 以下なら、畳み込みコールバックを除くグラフ処理は定数時間・領域。
各畳み込みを準線形に実行できる環境（適切な NTT など）なら、全体は $O(N\log^2 N)$。
追加領域は O(N) と、使用する畳み込みの作業領域です。
木の走査は反復で行い、深い木でも再帰を使いません。
C++20・SIMD 不要です。

---
title: 非復元抽出の個数ごとに、得られる色の種類数の期待値を求める
documentation_of: ../../daily/algorithm/WithoutReplacementColorProfile.hpp
---

各色の品の個数が与えられる。個体を区別し、全体から一様にちょうど $K$ 個を非復元抽出する。 抽出サイズ $K=0,\ldots,N$ ごとの異色数の期待値を法998244353で返す。

## API

`without_replacement_color_profile(counts)`。在庫総数は5万以下、在庫0の色は無視。

~~~cpp
#include "daily/algorithm/WithoutReplacementColorProfile.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{2,1};auto a=without_replacement_color_profile(c);assert(a[0]==0 && a[1]==1 && a[3]==2);
}
~~~

## 正当性と計算量

頻度 $f$ の色が出ない確率は $\binom{N-f}K/\binom NK$。期待値の線形性で各色の出現確率を足す。異なる正の頻度数は $O(\sqrt N)$ なので、頻度ごとに色の数をまとめて全 $K$ に反映できる。

入力色数 $C$、異なる正頻度数 $F$ に対し時間 $O(C+N(F+1))$、空間 $O(N)$。

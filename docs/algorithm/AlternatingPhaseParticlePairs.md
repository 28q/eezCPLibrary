---
title: 等差的な向き反転区間を持つ一次元点列の衝突消滅の観測番号
documentation_of: ../../daily/algorithm/AlternatingPhaseParticlePairs.hpp
---

## 問題

偶数個の点が昇順座標に並び、初期の移動向きは右・左の交互。全点は長さ1,2,3,…の各時間区間の末尾で向きを反転し、衝突した二点は消える。各点が消滅した最初の観測番号を求める。 各点の消滅観測番号を返す。

## API

`rounds(position,speed)`。非空でなくてもよい偶数個の駒を座標昇順に渡す。座標は $10^{18}$ 以下、速さは正の `uint32_t`。観測は時刻 $1,3,6,10,\ldots$。出力は時刻そのものではなく何回目の観測で既に消えているか。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

反転のたびの共通変位係数は $1,-1,2,-2,\ldots$。向かい合う向きの隣接対では、座標差を速度和で切り上げて $d$ とすると、左が最初に右向きなら $2d-1$ 回目、左向きなら $2d$ 回目の観測までに出会う。一対を消すと残る駒は再び交互になる。隣接対だけを優先キューで処理し、新たな隣人を追加する。同じラウンドに一駒の両隣が候補になることはない（偶奇が異なる）。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingPhaseParticlePairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> x{1,11};std::vector<std::uint32_t>s{1,1};
    assert(AlternatingPhaseParticlePairs::rounds(x,s)[0]==9);
}
~~~
{% endraw %}

---
title: 十字近傍の同時 XOR による二値行列変換の最少回数
documentation_of: ../../daily/algorithm/CrossLightsOutPlan.hpp
---

二値盤面 $P,Q$ に対し、押したマスと上下左右の盤内の隣を反転して $P$ を $Q$ にする最小押下列を求める。壁・周回なし。

## API

`cross_lights_out(p,q,width_limit=18)`（名前空間 `eez::daily::board`）

`LightsPlan{verdict,presses}`。`solved` は最短解、`impossible` は解なし、`width_limit` は未判定。`width_limit` は $0$ 以上 $24$ 以下。形不一致は `impossible`、一致済みなら上限によらず空の最短解。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrossLightsOutPlan.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto plan = cross_lights_out({"00","00"},{"11","10"});
    assert(plan.verdict==LightsVerdict::solved && plan.presses.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

短辺が幅になるよう必要なら転置する。どのセルも二度押す必要はない。最初の行の押し方を決めると、前の行を正すには次の行で同じ列を押す以外になく、最後まで一意。最終行も一致した候補のうち、押した個数が最小のものを返す。

## 計算量と契約

$S=\min(H,W), L=\max(H,W)$。計算対象なら時間 $O(HW+L2^S)$、出力を除く空間 $O(L)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

---
title: 交互に数を取るドラフトで後手が両者の合計を法Mで一致させられるか判定する
documentation_of: ../../daily/algorithm/ModularDraftEqualityGame.hpp
---

偶数枚の公開整数カードを先手と後手が一枚ずつ交互に選んで取り切る。両者の合計の剰余が等しいと後手の勝ち、それ以外は先手の勝ち。 最善手どうしで後手が勝てるかを返す。

## API

`modular_draft_second_equal(modulus,cards)`。法は正の32ビットで2以上、札は非負32ビットで剰余に正規化する。空札なら後手勝ち。

~~~cpp
#include "daily/algorithm/ModularDraftEqualityGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,4,2,5}; assert(modular_draft_second_equal(6,a) && !modular_draft_second_equal(7,a));
}
~~~

## 正当性と計算量

加法で自分の負と等しい剰余の集合を $H$ と置く（奇数法なら0のみ、偶数法なら0と半周）。$H$ を法とする各類で札数が偶数なら、同じ類内でペアにして相手の相方を取れる。各ペアの差は向きによらず、非零の半周差ペアの個数の偶奇は半周側の札数で決まる。逆も残り枚数に関する帰納法で従う。過去の点差を含めても、後手勝ちには各類が偶数かつ、それらの固定差と過去差の和が0であることが必要。最初の二手後に各類が偶数となるには、現状態の奇数類は0か2個。2個なら先手がどちらの類からも始められ、後手は他方で応じるしかない。各札の半周成分は符号によらず一定なので、双方で勝つには両代表の差がその負と等しい必要があるが、それなら両代表は同じ類で矛盾する。奇数類0なら先手と後手は同じ類で取る必要があり、固定差条件に帰着する。

出現剰余数 $D$ として時間 $O(N\log(D+2))$、空間 $O(D)$。

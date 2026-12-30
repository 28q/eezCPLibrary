---
title: 各要素の添字上限付き一対一割当と個別の代替費用の最小化
documentation_of: ../../daily/algorithm/DisplayGiftOrCash.hpp
---

商品価格は番号順に非減少で、各実物の在庫は 1 個。希望番号 $k_i$ の人には番号 $j\le k_i$ の未使用品を買うか、$k_i$ 番商品の価格と同額の現金を渡せる。 全員に贈る最少支出と商品・現金の内訳を求める。

## API

`gift_or_cash(prices,requests)`。商品番号は0始まり。各人の `gift` が `nullopt` なら希望額の現金。値下がり順や不明な番号は不正。支出は64ビット以内。

~~~cpp
#include "daily/algorithm/DisplayGiftOrCash.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> prices{1,3,8}; std::vector<std::size_t> requests{2,2,0}; auto p=gift_or_cash(prices,requests); assert(p.cost==5);
}
~~~

## 正当性と計算量

現金代が高い人から順に処理する。今の最安未使用品がその人の希望額より安ければ割り当ててよい。もし他人に使っていたなら、今の人を現金から置き換えて他人に現金を渡しても支出は増えない。他の実物があれば、希望順位を満たす場合は入れ替え、満たさない場合は他人の現金額がその実物代以下なので現金に替える。誰も使っていなければ単にこの人を安くできる。

人数 $N$・商品数 $M$ として時間 $O(M+N\log N)$、追加空間 $O(N)$。

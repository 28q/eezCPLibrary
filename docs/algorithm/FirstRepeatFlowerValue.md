---
title: 各種類で初回と二回目以降の利得が異なる K 回選択
documentation_of: ../../daily/algorithm/FirstRepeatFlowerValue.hpp
---

各花は初回の価値 $a_i$ と二本目以降毎回の価値 $b_i$ を持ち、同じ種類を何本でも選べる。 ちょうど $K$ 本で最大の総価値とその購入内訳を求める。

## API

`best_flower_multibuy(types,k)` の `counts` は各種類の個数、`value` は総価値。価値・本数は非負32ビット。空の種類から正本数を選ぶ場合は `nullopt`。

~~~cpp
#include "daily/algorithm/FirstRepeatFlowerValue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> f{ {2,9},{10,1} }; auto p=best_flower_multibuy(f,4); assert(p && p->value==30 && p->counts[0]==3);
}
~~~

## 正当性と計算量

複数の種類で二本目以降を買う解では、再購入をその中で $b$ が最大の種類に全て寄せてよい。繰返し先 $t$ を決め、その初回一本を確保する。他の種類のうち $a_i>b_t$ のものだけが追加の $b_t$ より得なので、最大 $K-1$ 個を降順で取る。残りはすべて $t$ で埋める。全て一種類ずつの解もこの候補に含まれる。

種類数 $N$ として時間 $O(N\log N)$、空間 $O(N)$。

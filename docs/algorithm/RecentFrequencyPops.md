---
title: 最多頻度の中で最も新しく積んだ値を取り出す
documentation_of: ../../daily/algorithm/RecentFrequencyPops.hpp
---

品を一つ挿入する操作と、最多出現の品を一つ取り出す操作を行う。同頻度の値が複数なら現在残る挿入の時刻が最も新しいものを優先する。 取り出した品と、現在の最大出現回数を返す。

## API

`RecentFrequencyPops` の `push(value), pop(), peak_frequency(), size()`。値は符号付き32ビット、空での pop は `nullopt`。

~~~cpp
#include "daily/algorithm/RecentFrequencyPops.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RecentFrequencyPops f; for(auto x:{5,7,5,7,4,5})f.push(x); assert(f.pop()==5 && f.pop()==7 && f.pop()==5);
}
~~~

## 正当性と計算量

挿入でその値が頻度 $f$ に達した時刻を、第 $f$ 層の末尾に積む。削除は最多層の末尾を消して頻度を戻す。下の層には最後にその頻度に達した順番が残っている。空になった最上層は取り除くので、常に同点時刻を含む順位が復元される。

異なる値 $D$・現在の要素数 $N$ として挿入・除去は償却 $O(\log(D+2))$、照会 $O(1)$。記憶容量は過去最大要素数まで。

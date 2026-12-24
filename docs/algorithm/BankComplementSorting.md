---
title: 各点を候補との差に一度だけ置き換えて整列する
documentation_of: ../../daily/algorithm/BankComplementSorting.hpp
---

各要素 x をそのままにするか、候補 b を選んで一度だけ b−x に置き換え、列を非減少にする。 可能な辞書順最小の完成列。

## API

`eez::daily::bank_complement_sorting(p,bank)`

候補 b は位置間で再利用可能。値は int64_t に拡張して返す。不能は std::nullopt。

**計算量：** 候補数 $M$ として $O((N+M)\log(M+2))$ 時間、出力込み $O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BankComplementSorting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2},b{4};
    auto a=bank_complement_sorting(p,b);
    assert(a && (a->values==std::vector<std::int64_t>{1,1,2}));
}
~~~

## 成立する理由

前の確定値を v とすると、現位置では v 以上になる選択肢の最小を選んでよい。小さい値を選んでも残りが選べる値は減らないためである。反射後の候補は b の順に並び、$b\ge v+x$ の最小候補を二分探索すればよい。

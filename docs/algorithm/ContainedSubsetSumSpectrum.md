---
title: 各部分区間に含まれる部分集合を総和別に数える
documentation_of: ../../daily/algorithm/ContainedSubsetSumSpectrum.hpp
---

非負整数列について、非空連続区間と、その区間内から選ぶ添字部分集合との組を数える。選んだ要素の総和が上限以下の各値に一致する組数を求める。

## API

`eez::daily::contained_subset_sum_spectrum(a,limit,mod)`

目標和ごとの組数を正の法で返す。空部分集合も許し、容器の区間や選択添字が違えば別に数える。 要素と上限は非負 int。総和上限 0・値 0 も扱う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(S+1))$ 時間、$O(S+1)$ 空間（和の上限 $S$）。

## 使用例

~~~cpp
#include "daily/algorithm/ContainedSubsetSumSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=contained_subset_sum_spectrum({1,2},3,100); assert((p==std::vector<int>{3,2,2,1}));
}
~~~

## 成立する理由

各右端で終わる全区間の部分集合数をまとめて保つ。一つ前の右端の区間を延ばすか、新しく長さ 1 の区間を開始し、新しい要素を使うか使わないかを遷移する。各右端の値を出力に足す。

**関連問題：** [ABC159F](https://atcoder.jp/contests/abc159/tasks/abc159_f)

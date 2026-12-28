---
title: 資源別の必要担当人数を保ったまま外せる担当者を全て求める
documentation_of: ../../daily/algorithm/RemovableCoverageProviders.hpp
---

各担当者の受け持つ資源と各資源の必要人数を与える。同じ人の同じ資源への重複登録は一人と数える。 一人だけ外しても全資源が必要人数に届く担当者番号を返す。

## API

`removable_coverage_providers(required,providers)`。各資源番号は0始まり。

~~~cpp
#include "daily/algorithm/RemovableCoverageProviders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>r{2,1};std::vector<std::vector<std::size_t>>p{ {0},{0,1},{1} };assert((removable_coverage_providers(r,p)==std::vector<std::size_t>{2}));
}
~~~

## 正当性と計算量

資源ごとの異なる担当者の数を時刻印で数える。元から不足なら解なし。余り0の資源を持つ担当者だけが外せない。

人数 $N$、資源数 $M$、登録総数 $L$ で時間 $O(N+M+L)$、空間 $O(N+M)$。

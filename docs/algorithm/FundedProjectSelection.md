---
title: 資本下限と非負増分のある K 操作以下の最大到達値
documentation_of: ../../daily/algorithm/FundedProjectSelection.hpp
---

各事業には必要資金と非負の純利益がある。着手時の資金は減らず、完了後に利益がそのまま加わる。 初期資金から高々 $K$ 件を選び最終資金を最大化する。

## API

`select_funded_projects(projects,capital,k)` に `(必要資金,利益)` の列を渡す。結果の `capital` は最終額、`order` は実行する元添字。結果が64ビットに収まらなければ `overflow_error`。

~~~cpp
#include "daily/algorithm/FundedProjectSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint64_t,std::uint64_t>> a{ {0,1},{1,2},{1,3} };
    assert(select_funded_projects(a,0,2).capital==4);
}
~~~

## 正当性と計算量

現在可能な事業のうち最大利益のものを先に選べば以降の可用事業集合は小さくならない。この事業が後にある解なら順序交換し、ない解なら先頭を置換できる。必要資金で整列して、着手可能な事業をヒープに移す。利益 0 だけなら以降の資金も増えない。

時間 $O(N\log N)$、空間 $O(N)$。

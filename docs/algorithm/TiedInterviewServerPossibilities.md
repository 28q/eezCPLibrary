---
title: 同時に空く並列処理器の任意選択で次タスクを担当可能な処理器集合
documentation_of: ../../daily/algorithm/TiedInterviewServerPossibilities.hpp
---

## 問題

当初は窓口ごとに一人を割り当て、その後は先着の人から、空いた窓口のいずれかを選ぶ。全ての所要時間がわかるとき次の人が呼ばれる時刻と担当可能な窓口を求める。

## API

`tied_interview_server_possibilities(duration,k)`。全所要時間は正の 32 bit 整数、$1\le k\le N$。窓口 $i$ は時刻 0 に客 $i$ を担当し、同時空きでは任意の割当を許す。

## 計算量

時間 $O(N\log K)$、空間 $O(N+K)$。

## なぜ正しいか

どの窓口を選んでも、完了時刻の多重集合は次の仕事の長さだけで決まる。同時に空く窓口間で担当者の身元を自由に置換できるので、任意の順に割り当てながら各時刻の交換グループを記録する。最終同時空きの候補を逆順に広げれば、その窓口を担当できた全初期番号を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TiedInterviewServerPossibilities.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=tied_interview_server_possibilities({3,1,20,2,6,5},3);
    assert(x.start==8 && (x.servers==std::vector<int>{0,1}));
}
~~~
{% endraw %}

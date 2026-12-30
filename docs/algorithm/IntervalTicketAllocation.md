---
title: 各指定区間の有限回数の一点加算で目標列への変換判定
documentation_of: ../../daily/algorithm/IntervalTicketAllocation.hpp
---

選択区間の使用可能範囲と使用個数上限が与えられる。各使用回を範囲内の一点にだけ割り当てて不足量を満たせるか判定する。 使ったグループ・位置・枚数の圧縮列。

## API

`eez::daily::interval_ticket_allocation(p,q,groups)`

グループは [left,right), stock。未使用のまま残せる。長さ違い、負の在庫、範囲外、不能なら `std::nullopt`。

**計算量：** グループ数 $M$ として $O((N+M)\log(M+2))$ 時間、$O(N+M)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/IntervalTicketAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(2),q{2,1};
    std::vector<IntervalTicketStock> g{ {0,2,1},{0,1,2} };
    auto a=interval_ticket_allocation(p,q,g);
    assert(a && a->size()==2);
}
~~~

## 成立する理由

左の位置から順に、使用可能な未使用券のうち終点が最も早いものを消費する。より後まで使える券をここに充てる解が存在しても、先に失効する券と入れ替えられる。今後に回す券の有効範囲は狭まらない。位置または券グループを一つ処理し切る単位でまとめるため、大きな在庫を展開しない。

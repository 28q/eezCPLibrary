---
title: 役割別重みの単射割当と残余の高々 K 個の選択の最大重み和
documentation_of: ../../daily/algorithm/AudienceAndRoleAssignment.hpp
---

各要素に一般選択の重みと役割別の重みが与えられる。各役割へ相異なる要素を1つずつ割り当て、残った要素から高々 K 個を一般選択として追加し、総重み和を最大化する。

## API

`eez::daily::audience_and_role_assignment(general,roles,position_count,k)`

最大価値。必要な役割を埋められなければ nullopt。 役割数 $P$ は 0 以上 19 以下。一般価値と各役割価値は非負 int。候補ごとに一般・いずれか一役・不選択のいずれか。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+N(P+1)2^P)$ 時間、入力を除き $O(N+2^P)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AudienceAndRoleAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(audience_and_role_assignment({5,3,1},{ {1},{7},{8} },1,1)==13);
}
~~~

## 成立する理由

一般価値の高い順に処理する。役に就けない人は最初の $K$ 人だけ一般枠へ入れれば最適で、処理人数から割当済み役数を引けば一般枠の対象順位が分かる。割り当て済み役集合だけを DP 状態にする。

**関連問題：** [CF1316E](https://codeforces.com/contest/1316/problem/E)

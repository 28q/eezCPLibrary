---
title: 区間長と等しい値を左右端のどちらかに持つブロック分割判定
documentation_of: ../../daily/algorithm/TwoSidedLengthBlockDecode.hpp
---

連続した非空のデータの左端または右端に、そのデータ数と等しい正の長さ印が一つ付く。受信列全体をそのようなブロックに分けられるか判定する。

## API

`eez::daily::two_sided_length_block_decode(a)`

成功なら各ブロック全体 [l,r) と長さ印の添字。失敗なら nullopt。 データは任意の int。データ削除や並べ替えはしない。空入力は空の分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoSidedLengthBlockDecode.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_sided_length_block_decode({2,8,9,7,1}); assert(p && p->size()==2);
}
~~~

## 成立する理由

確定し得る各ブロックの長さと境界は長さ印から一意。左印なら確定済み始点から終点へ、右印なら印が終点の候補として対応する始点の到達性を読む。到達した終点ごとに一つの親を持てばよい。

**関連問題：** [CF1741E](https://codeforces.com/contest/1741/problem/E)

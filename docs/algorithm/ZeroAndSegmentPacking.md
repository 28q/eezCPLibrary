---
title: 各ブロックの AND の総和を最小にした上で個数を最大にする
documentation_of: ../../daily/algorithm/ZeroAndSegmentPacking.hpp
---

非負整数列を連続ブロックに分ける。各ブロックのビット AND の総和を最小化し、その最小値を保てる最多ブロック数の分割を一つ求める。

## API

`eez::daily::zero_and_segment_packing(a)`

AND 総和の最小値と分割の右端。 値は `uint32_t`。空列は総和 0・空分割。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ZeroAndSegmentPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=zero_and_segment_packing({1,0,2,0,1}); assert(p.minimum==0 && p.ends.size()==2);
}
~~~

## 成立する理由

全列の AND は、どの区間の AND にも含まれるビットなので一個への分割が最小総和を達成する。それが正なら二ブロック以上では必ず悪化する。0 なら各 AND を 0 にする必要があり、条件を初めて満たした位置で切る貪欲が後続部分を最も長く残す。余った末尾は最後の区間に吸収できる。

**関連問題：** [LC2871](https://leetcode.com/problems/split-array-into-maximum-number-of-subarrays/)

---
title: 同色の固定長ブロックを並べた最長部分列を数える
documentation_of: ../../daily/algorithm/MonochromeSubsequenceBlockCount.hpp
---

色列から部分列を選び、選んだ列を長さ $K$ の同色ブロックに分解する。選べる最大長と、その長さを達成する添字列の個数を求める。

## API

`eez::daily::monochrome_subsequence_blocks(a,k,mod)`

最長長と指定法での通り数。何も選べなければ空列が一通り。 色は任意の `int`。歩数 $K$ と法は正、合成数法でもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(K+\log N))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MonochromeSubsequenceBlockCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=monochrome_subsequence_blocks({1,2,1,1},2,1000); assert(p.length==2 && p.ways==3);
}
~~~

## 成立する理由

完成した列と、色・未完成ブロック長ごとの最適な列を保持する。新しい点は飛ばすか、同色の未完成列へ足すか、完成列から新ブロックを始めるかのどれか。異なる遷移は選ぶ添字が違うため、同じ長さでは数を加えてよい。

**関連問題：** [CF1811G2](https://codeforces.com/contest/1811/problem/G2)

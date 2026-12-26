---
title: 各組のどちらか一端を残す区間の個数を長さ別に求める
documentation_of: ../../daily/algorithm/PairEndpointWindowSpectrum.hpp
---

$M$ 個の並んだ位置と、位置の組が与えられる。両端から削って一つの非空区間を残し、どの組も少なくとも片方を残す。各区間長について選び方を数える。

## API

`eez::daily::pair_endpoint_window_spectrum(m,pairs)`

長さ $d$ の個数を `result[d]` に返す（`result[0]=0`）。 端点は0始まり。同一位置同士の組と重複した組を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(M+N)$ 時間・空間（$N$ は組数）。

## 使用例

~~~cpp
#include "daily/algorithm/PairEndpointWindowSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=pair_endpoint_window_spectrum(3,{ {0,2} }); assert((p==std::vector<int>{0,2,2,1}));
}
~~~

## 成立する理由

各左端に対して、全組を満たす最小右端は単調に進む。出入りする点に接続する各組の被覆数を更新する。ある右端で成立すればそれ以上でも成立するので長さの連続範囲に一括で一を加える。

**関連問題：** [ABC260E](https://atcoder.jp/contests/abc260/tasks/abc260_e)

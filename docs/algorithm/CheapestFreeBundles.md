---
title: 指定サイズのグループの最小 F 要素を無料にする総費用最小化
documentation_of: ../../daily/algorithm/CheapestFreeBundles.hpp
---

$K$ 品で 1 グループを作ると、そのうち安い方から $F$ 個が無料になる。グループ外は定価で買う。 全品の最小合計金額を求める。

## API

名前空間は `eez::daily`。`minimum_bundle_receipt(prices,k,free_count)`。$K>0$、$0\le F\le K$。違反は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CheapestFreeBundles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_bundle_receipt(A{1,2,3,4,5},3,1)==12);
}
~~~

## 正当性と計算量

価格上位 $t$ 品だけを見ると、その中で無料にできる個数は $\lfloor t/K\rfloor F+\max(0,t\bmod K-(K-F))$ 以下。無料品を得る各グループで、より高い有料品 $K-F$ 個を先に確保する必要があるため。また無料品数は全体で $F\lfloor N/K\rfloor$ 以下。価格を降順に $K$ 個ずつまとめると、この 2 上界の小さい方を各 $t$ について同時に達成する。未完成グループでは割引なし。各価格しきい値で無料個数を最大化するので割引総額も最大。

品数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。

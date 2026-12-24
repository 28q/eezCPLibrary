---
title: 指定した人数の班だけに参加できる人を最大限まとめる
documentation_of: ../../daily/algorithm/RequestedGroupSizes.hpp
---

各人が希望する正の班人数が与えられる。その人を採用するには、希望人数ちょうどの班に入れる必要がある。 採用人数最大の班分けを元添字で返す。

## API

名前空間は `eez::daily`。`requested_size_teams(sizes)`。0 人希望はどの非空班にも入れず、未採用。全員採用の可否は戻り値の総人数を比較する。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RequestedGroupSizes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto g=requested_size_teams(A{2,2,1,2}); assert(g.size()==2);
}
~~~

## 正当性と計算量

サイズ $s$ の班には希望 $s$ の人しか入れない。その集合は他サイズと独立で、人数を $f_s$ とすると $\lfloor f_s/s\rfloor$ 班が上限かつ構成可能。その個体の元添字を $s$ 個ずつ区切るだけでよい。

人数 $N$、希望の種類 $D$ に対して時間 $O(N\log D)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。

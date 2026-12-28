---
title: 同色を同じ班に入れないラベル付き個人の班分けを、全班数について数える
documentation_of: ../../daily/algorithm/DistinctColorGroupSpectrum.hpp
---

色ごとの人数が与えられる。人は区別し、同一色から各班に入る人数は高々一人とする。班には名前がなく空班は作らない。 班数ごとの相異なる分割数を指定した法で返す。

## API

`distinct_color_group_spectrum(counts,mod=998244353)`。総人数5000以下。合成数を含む正の32ビット法。

~~~cpp
#include "daily/algorithm/DistinctColorGroupSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{2,2};auto a=distinct_color_group_spectrum(c);assert(a[1]==0 && a[2]==2 && a[3]==4 && a[4]==1);
}
~~~

## 正当性と計算量

同色の人を連続して処理する。同色の先行者が $s$ 人なら既に相異なる $s$ 班が埋まっている。現在 $j$ 班からは既存の $j-s$ 班のどれかに加わるか、新しい一班を作る。各完成分割では最新の人を取り除く逆操作が一意。

色数 $C$、総人数 $N$ に対し時間 $O(C+N^2)$、空間 $O(N)$。

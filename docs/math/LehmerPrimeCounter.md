---
title: Lehmer 法による素数の個数
documentation_of: ../../daily/math/LehmerPrimeCounter.hpp
---

## 問題

全クエリの上限と複数の照会区間に対して、各区間に含まれる素数の個数を求める。
区間端点を固定した商列に限定せず、前計算と計算済みの部分問題を使い回す。

## API

- `LehmerPrimeCounter(max_value, max_sieve=4000000, max_cache=65536)`: 照会できる上限を指定する。
  ふるいの必要な最大添字が予算を超えたら std::length_error。`max_cache` は保存する照会値の個数。上限に達すると既存の項目を残し、新規項目は追加しない。0ならメモ化しない。
- `count(x)`: \\(x\\) 以下の素数の個数。\\(x=0,1\\) はゼロ。
- `count_range(first,last)`: 両端を含む区間の素数の個数。逆順の端点は空区間。
  非空の照会で上限を超えると std::out_of_range。端点と個数は uint64_t。

照会はキャッシュを更新する。同一インスタンスへの並行アクセスは同期が必要。
重み付き集計や固定した商列の全項を必要とする場合は PrimeFloorTable を使う。

## 計算量

上限を \\(U\\)、ふるいの最大添字を \\(S=\min(U,\max(512,\lfloor\sqrt U\rfloor))\\) とする。
ふるいの前計算は \\(O(S\log\log S)\\)。\\(U>S\\) の場合は別途 $64\cdot 32768$ 個の `uint32_t` を持つ除外個数表（8 MiB）を作る。
`max_sieve` はふるいの添字の上限であり、この表を含む総メモリの上限ではない。
この表を除く保存領域は \\(O(S+C)\\)（\\(C\\) はキャッシュの上限）。
ふるい内の照会は \\(O(1)\\)。

ふるい外は Lehmer の公式で、\\(x^{1/4}\\) 以下の素数を除外してから
二つまたは三つの素因数を持つ積を補正する。
除外個数は再帰・小表・周期表を併用する。
実行時間は初計算の部分問題、除外個数の再帰、補正項の個数に依存し、
キャッシュにある値はハッシュ表で参照する。

[Library Checker: Counting Primes](https://judge.yosupo.jp/problem/counting_primes) の公式生成ケースで確認した。

## 使用例

~~~cpp
#include "daily/math/LehmerPrimeCounter.hpp"
#include <cassert>
int main() {
    eez::daily::LehmerPrimeCounter counter(10000);
    assert(counter.count(1000)==168);
    assert(counter.count_range(11,20)==4);
}
~~~

---
title: 整数重みに比例した離散サンプリング
documentation_of: ../../daily/math/IntegerAliasSampler.hpp
---

## 問題

非負整数の重み列に対して、添字をそれぞれの重みに厳密に比例する確率で繰り返し抽選する。

## API

- `IntegerAliasSampler(weights)`: `std::span<const std::uint64_t>` を受け取る。合計 $S$ は正で同じ型に収まること。空の入力は合計0として扱い、元の重み列は保持しない。
  合計がゼロなら std::invalid_argument、範囲外なら std::overflow_error。個々の重みはゼロでよい。
- `size()` / `total_weight()`: 添字の数と合計重み。
- `pick(column,ticket)`: 列 $[0,N)$ と券 $[0,S)$ の整数を受け取り、元の重み列の0始まり添字を返す。0重みの添字は選ばれず、同じ列・券は常に同じ添字を返す。
  二つが独立かつ一様なら、添字 $i$ の確率は厳密に $w_i/S$。範囲外は std::out_of_range。
- `sample(engine)`: C++ の一様乱数ビット生成器を二つの整数一様分布に渡す。
  エンジンは参照で受け取り、その状態を進める。標準ライブラリ実装をまたいで同じシードの出力列が一致するとは限らない。固定の列・券の対応が必要なら `pick` を使う。

## 計算量

保存領域 $O(N)$、前計算は最悪 $O(N(1+\log N))$。
すべての $Nw_i$ が uint64_t に収まる場合は $O(N)$。
pick は $O(1)$、sample は整数一様乱数をそれぞれ一回要求する（再試行は分布実装に依存）。

概念上の $NS$ 枚の券のうち $Nw_i$ 枚を添字 $i$ に割り当てる。
容量未満の列に容量以上の列から不足分を回し、各列を高々二つの添字で満たす。
大きい積は実際に構築せず、$S$ で割った商と剰余で管理する。

## 使用例

~~~cpp
#include "daily/math/IntegerAliasSampler.hpp"
#include <cassert>
#include <random>
int main() {
    const std::uint64_t w[]={0,4,0};
    const eez::daily::IntegerAliasSampler sampler(w);
    std::mt19937 rng(2026);
    assert(sampler.sample(rng)==1);
}
~~~

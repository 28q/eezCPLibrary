---
title: 算術式の優先順位を反映した後置記法への変換
documentation_of: ../../daily/string/ArithmeticExpressionParser.hpp
---

## 問題

整数リテラルと識別子を含む中置算術式に対して、構文が正しければ元の位置を残した後置記法に変換し、誤りがあればその位置を求める。

## API

- `eez::daily::parse_arithmetic_expression(s)`：結果の `postfix` は `{kind,begin,end}` の列。位置は元の式の0始まりのバイト添字による半開区間。構文エラー時は `error_at` に検出位置を返し、後置列は空。入力末尾でオペランドが必要なら `error_at == s.size()`。
- 演算子は二項 `+ - * / % ^`、単項 `+ -` と括弧。冪は右結合、ほかの二項演算子は左結合。 `-2^2` は `-(2^2)`、`2^-3` は `2^(-3)`。
- リテラルは十進数字列。識別子は ASCII の英字またはアンダースコアで始まり、以降に十進数字も使える。ASCII の空白は読み飛ばす。評価・数値範囲の判定・暗黙の乗算は行わない。

~~~cpp
#include "daily/string/ArithmeticExpressionParser.hpp"
#include <cassert>
int main() {
    using K = eez::daily::ArithmeticTokenKind;
    const auto x = eez::daily::parse_arithmetic_expression("-2^x");
    assert(!x.error_at && x.postfix.size() == 4);
    assert(x.postfix[2].kind == K::power && x.postfix[3].kind == K::negative);
}
~~~

## 計算量

入力のバイト長 $N$ に対して時間・追加空間ともに $O(N)$。空入力も構文エラーで、検出位置は0。

---
title: 小文字を削除または大文字化して略記を作る
documentation_of: ../../daily/string/CaseAbbreviationPlan.hpp
---

## 問題

英字列 $P$ と大文字列 $Q$ が与えられる。元からの大文字には触れず、小文字は削除するか対応する大文字にする。$Q$ を得る手順を求める。

## API

`case_abbreviation_plan(P,Q,cell_limit=20000000)`（名前空間 `eez::daily`）。`optional<string>`。`-` は削除、`^` は大文字化、`=` は元の大文字の保持。不正な文字や到達不能は `nullopt`。必要な DP 表が上限を超えると `length_error`。

## 判定と計算量

双方の接頭辞が一致可能かを DP する。次の小文字は削除で目標側の長さを保つか、大文字化後に一致する目標の次の文字を消費する。大文字の遷移は対応する一致しかない。各状態に選んだ遷移を記録し逆順に復元する。変更回数は元の小文字の個数で固定。

$N=\lvert P\rvert, M=\lvert Q\rvert$。両方非空なら時間・領域 $O(NM)$。目標が空なら時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/CaseAbbreviationPlan.hpp"
#include <array>
#include <cassert>
int main() {
    auto w=eez::daily::case_abbreviation_plan("daBcd","ABC");
    assert(w && *w=="-^=^-");
}
~~~

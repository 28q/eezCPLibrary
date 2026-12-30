---
title: 十進表記の分割・併合・隣接和
documentation_of: ../../daily/string/DecimalWordAssembly.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="split-nondecreasing-decimal-numbers"></a>

## 桁列を非減少な正整数の列に区切る

十進列 P に区切りを加える。各項が先頭ゼロなしの正整数で、非減少になる区切り方の数を求める。

- **API:** `nondecreasing_decimal_splits(P,mod,max_n=1400)`。空列は空の分割1通り。法0・非数字は invalid_argument。長さ上限超過は length_error。
- **根拠:** 直前の項が短ければ必ず条件を満たす。同桁数なら接尾辞間の最長共通接頭辞表で比較する。直前の長さ以下の通り数を累積して各候補を定数時間で処理する。
- **計算量:** 時間・領域 $O(N^2)$。

<a id="append-sort-decimal-prefixes"></a>

## 各数の末尾に桁を足して狭義増加にする

正整数の十進表記列の各項に数字を追記し、与えられた順で狭義増加にする。総追記桁数を最小化する。

- **API:** `increasing_append_sort(words)`。空語・0始まり・負数・非数字は invalid_argument。固定幅整数への変換は不要。
- **根拠:** 各項は、直前の確定値を超える候補のうち最小のものにする。接頭辞が等しい場合だけ直前値の接尾辞を繰り上げ、桁を増やさずに済むか調べる。小さい確定値は将来の制約を強くしない。
- **計算量:** 総出力長を S として時間・領域 $O(S)$。

<a id="maximum-two-source-interleaved-number"></a>

## 2つの数字列から順序を保って最大数を作る

P,Q のそれぞれから部分列を選び、各列内の順を保ちながら交ぜる。全 K 桁の辞書順最大の結果を求める。

- **API:** `maximum_two_source_number(P,Q,K)`。先頭0可。桁不足は nullopt、非数字は invalid_argument。
- **根拠:** P から取る個数を固定すると、両方で辞書順最大の部分列を取ればよい。併合時は残りの接尾辞が大きい側から取り、同じ先頭文字の先での大小も比較する。
- **計算量:** 分配候補数 B として時間 $O(B(N+M+K^2))$、領域 $O(K)$。

<a id="split-additive-decimal-word"></a>

## 十進列を加法列に分割する

P を3項以上の非負整数へ区切り、第3項以降が直前2項の和になるかを判定する。

- **API:** `additive_decimal_split(P,max_n=400)`。先頭0は単独の0のみ許す。不能は nullopt、上限超過は length_error。既存の SignedDecimalInteger で多倍長和を扱う。
- **根拠:** 最初の2つの終端が決まると残りの表記は全て一意。各終端を試し、必要な十進和と次の部分が一致する限り進める。
- **計算量:** 時間 $O(N^3)$、領域 $O(N)$。

<a id="adjacent-decimal-sum-triangle"></a>

## 隣接2桁の和 mod 10 の同時縮約後の指定桁照会

P の各隣接対を同時に和の一の位へ置換して1桁短くする。指定した回数後の位置 i の桁を求める。

- **API:** `DecimalSumTriangle(P).at(rounds,i)`。0始まり。範囲外は nullopt、数字以外は invalid_argument。
- **根拠:** t 段後は二項係数による重み付き和。係数を2と5で求め、法5の値またはそこに5を足した値のうち正しい偶奇のものを選ぶ。法5では5進各桁の小二項係数の積を用いる。
- **計算量:** 1照会 $O(t\log(t+2))$、照会補助領域 $O(1)$。元列の保存 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/DecimalWordAssembly.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::nondecreasing_decimal_splits("327",101)==2); }
    { auto w=eez::daily::increasing_append_sort({"100","7","10"}); assert(w[1]=="700" && w[2]=="1000"); }
    { assert(eez::daily::maximum_two_source_number("39","85",3).value()=="985"); }
    { auto w=eez::daily::additive_decimal_split("112358"); assert(w && w->size()==6); }
    { eez::daily::DecimalSumTriangle p("1234"); assert(p.at(2,0)==8); }
}
~~~

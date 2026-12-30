---
title: キー配列・ロック・七セグの固定入力操作
documentation_of: ../../daily/string/KeypadDisplayOperations.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="caps-lock-or-shift-cost-typing"></a>

## Shift と CapsLock を使い分けて最小費用で打つ

英字列の各文字を通常または Shift 付きで入力し、任意で打鍵前に CapsLock を切り替える。初期オフからの最小費用を求める。

- **API:** `caps_shift_typing(P,plain,shift,toggle)`。各費用は非負の uint64_t。CapsTyping の cost と toggled を返す。英字以外は nullopt、最適値の桁あふれのみ overflow_error。
- **根拠:** 打鍵後のロック状態を2状態とする。一つの打鍵前に2回以上切り替える利点はないため、切替なし/1回だけを調べる。
- **計算量:** 時間 $O(N)$、復元領域 $O(N)$。

<a id="optimize-multitap-key-layout"></a>

## 同一枠の第 d 文字の取得費用 d の最適文字割当

K 個の同形な枠に文字を割り当てる。枠内の第 d 位置の文字を使用する費用を d とするとき、入力文字列 P の使用費用の総和を最小化する。

- **API:** `best_multitap_layout(P,K)`。TapLayout の presses と bindings。キー番号は0始まり、深さは1始まり。キー不足は nullopt、桁あふれは overflow_error。
- **根拠:** 深いスロットの高頻度文字と浅いスロットの低頻度文字を入れ替えると改善できる。頻度降順で浅いスロットに置く。
- **計算量:** $A=256$ として時間 $O(N+A\log A)$、領域 $O(A)$。

<a id="decode-unseparated-multitap-presses"></a>

## 同じ数字の長さ上限付き区間分割による復号数

2..9 のキー入力を同じ数字のグループに区切る。7 と 9 は最大4個、他は最大3個で1文字とする。復号文字列の数を求める。

- **API:** `multitap_message_count(keys,mod)`。不正キーは nullopt、法0は invalid_argument。空入力は1通り。合成数や UINT64_MAX も指定可能。
- **根拠:** 最後の文字を作るグループは同じ数字1..4個。それを除いた接頭辞の通り数を加える。最初に異なるグループ長が別々の文字に対応するので二重計数はない。
- **計算量:** 時間 $O(N)$、領域 $O(1)$。

<a id="seven-segment-add-exact-lights"></a>

## 七セグ表示にちょうど K 本点灯して最大化する

複数の七セグ表示で消えた区画を合計ちょうど K 本点灯し、全てを十進数字にする。辞書順最大の数字列を求める。

- **API:** `brighten_seven_segments(masks,K,cells=20000000)`。bit 0..6 は上、右上、右下、下、左下、左上、中央。不能・不正は nullopt。DP表上限超過は length_error。先頭0可。
- **根拠:** 元マスクを含む数字だけを各桁の候補にする。接尾辞で残り予算をちょうど使い切れる状態へ進む選択のうち最大の先頭数字を記録する。
- **計算量:** 正の予算で時間・領域 $O(NK)$。予算0では $O(N)$。

## 使用例

~~~cpp
#include "daily/string/KeypadDisplayOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::caps_shift_typing("AAA",1,5,2); assert(w && w->cost==5); }
    { auto w=eez::daily::best_multitap_layout("aaaabbc",2); assert(w && w->presses==8); }
    { assert(eez::daily::multitap_message_count("22233",1000)==8); }
    { std::array<std::uint8_t,1> a{6}; assert(eez::daily::brighten_seven_segments(a,1).value()=="7"); }
}
~~~

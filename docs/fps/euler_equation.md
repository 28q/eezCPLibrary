---
title: Euler作用素による疎な FPS 線形微分方程式と係数固定
documentation_of: ../../fast/fps/EulerEquation.hpp
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 既知の右辺、各シフトの多項式 P_d、および任意個の係数固定条件が与えられます。
- 求める級数 y に対し、各項で E=x·d/dx の多項式 P_d(E) を先に作用させ、次に x^d を掛けます。

### 求めるもの

- x^n 未満の係数について、解があれば特解と核基底、なければ矛盾の証拠を返します。

式で書くと、$\sum_d x^d P_d(E)y = \mathrm{rhs} \pmod{x^n}$ です。

## 制約（適用条件）

- 正確な体上の方程式です。浮動小数点や零因子のある環は対象外です。
- 効率は対角が 0 でピン固定されない位置数 r に依存します。limit は核の次元ではなく r の上限です。

## API

`eez::fast::EulerEquation<F>::solve(terms,rhs,pins={},limit=128)`。

- `rhs`：右辺の係数を低次順に並べます。長さが $n$ です。
- `Term{shift,polynomial}`：$x^d P_d(E)$ を表します。$d$ は非負、係数は低次順、空は零です。同じシフトは足し、$d\ge n$ の項は影響しません。
- `Pin{index,value}`：係数 $y_{index}$ を固定します。並び順・重複は問いません。

- 可解なら `Result{true,particular,kernel,{}}`。 `particular` は長さ $n$ の特解、`kernel` は長さ $n$ の独立なベクトルからなる核基底。全解は特解＋その線形結合。零空間の次元は `kernel.size()`、ピン込みの係数行列の階数は $n-\dim\ker$。
- 不可解なら `feasible=false` と長さ $n+\texttt{pins.size()}$ の `obstruction`。方程式 $Ay=b$ を元の係数式順、次いで入力ピン順に並べたとき、行ベクトル $w$ が $wA=0,w b\ne0$ を満たす。特解・核は空。
- `limit` が制限するのは対角が零で**その係数にピンがない**位置数 $r$（実際の核次元ではない）。上限超過、$n+p>\texttt{INT_MAX}$、縮約ベクトル長 $s+p+r\ge\texttt{INT_MAX}$ には `std::length_error`。ここで $s$ は対角零の全位置数、$p$ はピン数。負のシフトや上限は `std::invalid_argument`、範囲外ピンは `std::out_of_range`。
- `F` は整数からの構築、$+,-,\times$、等値比較、非零元の `.inv()` を持つ正確な体。有限体の標数による対角零も扱う。浮動小数点や零因子を含む環は対象外。

```cpp
#include "fast/fps/EulerEquation.hpp"
#include <cassert>

struct Bit {
    int v;
    Bit(int x) : v(x & 1) {}
    Bit operator+(Bit z) const { return v ^ z.v; }
    Bit operator-(Bit z) const { return *this+z; }
    Bit operator*(Bit z) const { return v & z.v; }
    bool operator==(Bit z) const { return v==z.v; }
    Bit inv() const { assert(v); return *this; }
};
int main() {
    using E = eez::fast::EulerEquation<Bit>;
    auto a = E::solve({ {0,{0,1}} }, {0,1,0}, { {0,1} });
    assert(a.feasible && a.particular[0]==Bit(1) && a.particular[1]==Bit(1));
    assert(a.kernel.size()==1 && a.kernel[0][2]==Bit(1));
    auto b = E::solve({ {0,{0,1}} }, {0,1,1}, { {0,1} });
    assert(!b.feasible && b.obstruction[2]==Bit(1));
}
```

## 計算量とアルゴリズム

$E x^j=jx^j$ なので、行 $i$ の列 $j\le i$ は $P_{i-j}(j)$。非零対角は積・接頭積でまとめて逆元を取り、通常の前進代入で決まる。零対角ではピンの値または独立な仮変数を採用し、元の行の残差と全ピンの残差を制約として残す（重複・衝突するピンもここに入る）。定数項と仮変数ごとの列を前進代入し、縮約系を列 Gauss–Jordan で処理する。零残差の列は、仮変数座標で独立だから全系の核基底を与える。定数残差が残る場合は、失敗行を選んでピボット行を引いた線形結合を、前進代入の逆順の転置で元の行とピンへ戻す。自由列への作用は零、右辺への作用は非零なので矛盾が証明される。

$L$ は前進代入またはその転置 1 回の費用です。$p$ はピン数、$s$ は対角零の全位置数、$r$ は未固定の対角零位置数です。

- 前処理：対角項の Horner 評価と $O(n+p)$。
- 解法：$O((r+1)(L+n+p)+r^2(s+p+r))$ 回の体演算、$O(r+1)$ 回の逆元。
- 領域：$$O((r+1)(n+p+r)+\#\mathrm{terms})$$（返す核と下側の項への参照を含む）。

下側の各項では最大 $n$ 回シフトを調べ、有効な位置で多項式を Horner 法で評価します。シフトが疎で未固定の共鳴位置が少ない入力に向きます。

## 検証・計測

Library Checker の疎な FPS Exp 25 ケース・Log 24 ケースをローカル照合（$y_0$ を固定した後は共鳴しない特殊例）。有限体 F2/F3/F11 の独立 6,180 例で特異、ピン、完全な核基底と矛盾証明を確認。オンライン提出は行っていない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。500 係数・対角零 12 個・複数シフト＋ピンの可解例は 0.139 ms、独立の密 Gaussian は 1.46 ms。真正の自由変数が 32 個ある 500 係数では、完全な基底を返す比較で 8.54 ms 対 9.78 ms と近い。一方、8 項・20 万係数を 2 回解くと、疎な Exp は 19.3 ms 対専用漸化式 17.3 ms、Log は 29.8 ms 対 18.7 ms。自由変数 64 個・1 万係数は約 0.74 s、自由変数 20 個・4 万係数は約 0.27 s・6 MiB（ピーク、検証込み）。自由変数が増えると基底の構築・出力も重くなる。

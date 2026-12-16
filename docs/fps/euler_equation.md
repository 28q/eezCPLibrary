---
title: Euler 作用素の疎な係数方程式
documentation_of: ../../fast/fps/EulerEquation.hpp
---

Euler 作用素 $E=x\,d/dx$ の多項式を使う疎な線形方程式を、正確な体上で $x^n$ 未満の係数について解く。各項では **$P_d(E)$ を先に作用させ、その後で $x^d$ を掛ける**。特異な対角を含め、係数の固定、全ての解を生成する核基底、矛盾の証明に対応する。

## API

`eez::fast::EulerEquation<F>::solve(terms,rhs,pins={},limit=128)`。 `rhs` の長さが $n$。 `Term{shift,polynomial}` は $x^d P_d(E)$、$d$ は非負、係数は低次順、空は零。シフトが同じ項は加算し、$d\ge n$ は出力に影響しない。各 `Pin{index,value}` は $y_{index}$ の値を固定し、並び順・重複を許す。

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

## 原理と計算量

$E x^j=jx^j$ なので、行 $i$ の列 $j\le i$ は $P_{i-j}(j)$。非零対角は積・接頭積でまとめて逆元を取り、通常の前進代入で決まる。零対角ではピンの値または独立な仮変数を採用し、元の行の残差と全ピンの残差を制約として残す（重複・衝突するピンもここに入る）。定数項と仮変数ごとの列を前進代入し、縮約系を列 Gauss–Jordan で処理する。零残差の列は、仮変数座標で独立だから全系の核基底を与える。定数残差が残る場合は、失敗行を選んでピボット行を引いた線形結合を、前進代入の逆順の転置で元の行とピンへ戻す。自由列への作用は零、右辺への作用は非零なので矛盾が証明される。

1 回の前進代入または転置の費用を $L$ とする。具体的に下側の各項は最大 $n$ 回シフトを調べ、有効な位置では多項式を Horner 法で評価する。前処理に対角項の同様の Horner 評価と $O(n+p)$、解法に $O((r+1)(L+n+p)+r^2(s+p+r))$ 回の体演算と $O(r+1)$ 回の逆元。領域は $O((r+1)(n+p+r)+\#\mathrm{terms})$（返す核と保持する下側の項への参照を含む）。疎なシフトと少ない未固定の共鳴位置が適した用途。

## 検証・計測

Library Checker の疎な FPS Exp 25 ケース・Log 24 ケースをローカル照合（$y_0$ を固定した後は共鳴しない特殊例）。有限体 F2/F3/F11 の独立 6,180 例で特異、ピン、完全な核基底と矛盾証明を確認。オンライン提出は行っていない。

Linux GCC 14・C++20・`-O3 -mno-avx -mno-avx2`、3 シード中央値。500 係数・対角零 12 個・複数シフト＋ピンの可解例は 0.139 ms、独立の密 Gaussian は 1.46 ms。真正の自由変数が 32 個ある 500 係数では、完全な基底を返す比較で 8.54 ms 対 9.78 ms と近い。一方、8 項・20 万係数を 2 回解くと、疎な Exp は 19.3 ms 対専用漸化式 17.3 ms、Log は 29.8 ms 対 18.7 ms。自由変数 64 個・1 万係数は約 0.74 s、自由変数 20 個・4 万係数は約 0.27 s・6 MiB（ピーク、検証込み）。自由変数が増えると基底の構築・出力も重くなる。

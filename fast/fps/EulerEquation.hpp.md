---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/euler_equation.cpp
    title: tests/euler_equation.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-exp-of-formal-power-series-sparse.test.cpp
    title: verify/verify-yosupo-fps/yosupo-exp-of-formal-power-series-sparse.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp
    title: verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/EulerEquation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/EulerEquation.hpp
  bundledCode: "#line 2 \"fast/fps/EulerEquation.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/EulerEquation.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// E=x*d/dx. Solve sum x^d P_d(E)y=f\
    \ modulo x^n over an exact field,\n// optionally fixing individual coefficients\
    \ of y (repeated pins allowed).\ntemplate<class F>\nclass EulerEquation {\n  \
    \  using Vec = std::vector<F>;\npublic:\n    struct Term { int shift; Vec polynomial;\
    \ }; // low coefficient first\n    struct Pin { int index; F value; };\n    struct\
    \ Result {\n        bool feasible;\n        Vec particular;\n        std::vector<Vec>\
    \ kernel;\n        Vec obstruction; // left null-vector, equations first then\
    \ pins\n    };\nprivate:\n    static F eval(const Vec& p, int j) {\n        if\
    \ (p.empty()) return F(0);\n        F y = p.back();\n        for (auto it = p.rbegin()+1;\
    \ it != p.rend(); ++it) y = y*F(j)+*it;\n        return y;\n    }\npublic:\n \
    \   // limit bounds the number of zero diagonal entries with no pin.\n    static\
    \ Result solve(const std::vector<Term>& terms, const Vec& rhs,\n             \
    \           const std::vector<Pin>& pins = {}, int limit = 128) {\n        if\
    \ (limit < 0) throw std::invalid_argument(\"EulerEquation: limit\");\n       \
    \ if (rhs.size() > INT_MAX || pins.size() > INT_MAX-rhs.size())\n            throw\
    \ std::length_error(\"EulerEquation: size\");\n        const int n = int(rhs.size()),\
    \ p = int(pins.size());\n        std::vector<int> fixed(n,-1), free_id(n,-1),\
    \ singular;\n        for (int j = 0; j < p; ++j) {\n            int i = pins[j].index;\n\
    \            if (i < 0 || i >= n) throw std::out_of_range(\"EulerEquation: pin\"\
    );\n            if (fixed[i] < 0) fixed[i] = j;\n        }\n\n        Vec inv(n,F(0));\n\
    \        std::vector<const Term*> lower;\n        for (const auto& t : terms)\
    \ {\n            if (t.shift < 0) throw std::invalid_argument(\"EulerEquation:\
    \ negative shift\");\n            if (t.shift == 0) {\n                for (int\
    \ i = 0; i < n; ++i) inv[i] = inv[i]+eval(t.polynomial,i);\n            } else\
    \ if (t.shift < n && !t.polynomial.empty()) lower.push_back(&t);\n        }\n\
    \        int r = 0;\n        // Batch invert nonzero diagonal entries.\n     \
    \   F product(1);\n        Vec prefix(n,F(1));\n        for (int i = 0; i < n;\
    \ ++i) {\n            if (inv[i] == F(0)) {\n                singular.push_back(i);\n\
    \                if (fixed[i] < 0) free_id[i] = r++;\n            } else {\n \
    \               prefix[i] = product;\n                product = product*inv[i];\n\
    \            }\n        }\n        const int s = int(singular.size()), m = s+p;\n\
    \        if (r > limit || r >= INT_MAX-m) throw std::length_error(\"EulerEquation:\
    \ parameters\");\n        product = product.inv();\n        for (int i = n; i--\
    \ > 0;) if (!(inv[i] == F(0))) {\n            F value = prefix[i]*product;\n \
    \           product = product*inv[i];\n            inv[i] = value;\n        }\n\
    \n        Vec y(n,F(0));\n        // The column holds the residual on singular\
    \ equations and pins,\n        // followed by coordinates at unpinned singular\
    \ indices.\n        auto sweep = [&](Vec& column, bool affine) {\n           \
    \ int row = 0;\n            for (int i = 0; i < n; ++i) {\n                F v\
    \ = affine ? rhs[i] : F(0);\n                for (auto t : lower) if (t->shift\
    \ <= i) {\n                    int j = i-t->shift;\n                    v = v-eval(t->polynomial,j)*y[j];\n\
    \                }\n                if (inv[i] == F(0)) {\n                  \
    \  column[row++] = v;\n                    y[i] = fixed[i] < 0 ? column[m+free_id[i]]\n\
    \                         : (affine ? pins[fixed[i]].value : F(0));\n        \
    \        } else y[i] = inv[i]*v;\n            }\n            for (int j = 0; j\
    \ < p; ++j)\n                column[s+j] = (affine ? pins[j].value : F(0))-y[pins[j].index];\n\
    \        };\n\n        Vec base(m+r,F(0));\n        sweep(base,true);\n      \
    \  std::vector<Vec> cols;\n        std::vector<int> pivots;\n        // Column\
    \ Gauss-Jordan: the chosen residual rows form an identity\n        // on pivot\
    \ columns; all other columns have zero residual.\n        for (int k = 0; k <\
    \ r; ++k) {\n            Vec c(m+r,F(0));\n            c[m+k] = F(1);\n      \
    \      sweep(c,false);\n            auto remove = [&](Vec& a, const Vec& b, int\
    \ row) {\n                F z = a[row];\n                if (!(z == F(0))) for\
    \ (int j = 0; j < m+r; ++j) a[j] = a[j]-z*b[j];\n            };\n            int\
    \ rank = int(pivots.size());\n            for (int j = 0; j < rank; ++j) remove(c,cols[j],pivots[j]);\n\
    \            int i = 0;\n            while (i < m && c[i] == F(0)) ++i;\n    \
    \        if (i < m) {\n                F z = c[i].inv();\n                for\
    \ (auto& a : c) a = a*z;\n                remove(base,c,i);\n                for\
    \ (int j = 0; j < rank; ++j) remove(cols[j],c,i);\n                pivots.push_back(i);\n\
    \            }\n            cols.push_back(std::move(c));\n            if (i <\
    \ m) cols[rank].swap(cols.back());\n        }\n\n        const int rank = int(pivots.size());\n\
    \        for (int i = 0; i < m; ++i) if (!(base[i] == F(0))) {\n            //\
    \ Undo pivot rows, then transpose the triangular forward\n            // sweep.\
    \ This lifts the failed constraint to all n+p rows.\n            Vec w(n+p,F(0)),\
    \ adj(n,F(0));\n            auto original = [&](int row) { return row < s ? singular[row]\
    \ : n+(row-s); };\n            w[original(i)] = F(1);\n            for (int j\
    \ = 0; j < rank; ++j)\n                w[original(pivots[j])] = F(0)-cols[j][i];\n\
    \            for (int j = 0; j < p; ++j) {\n                int a = pins[j].index;\n\
    \                adj[a] = adj[a]-w[n+j];\n            }\n            for (int\
    \ a = n; a-- > 0;) {\n                if (!(inv[a] == F(0))) w[a] = adj[a]*inv[a];\n\
    \                else if (fixed[a] >= 0) w[n+fixed[a]] = w[n+fixed[a]]+adj[a];\n\
    \                for (auto t : lower) if (t->shift <= a) {\n                 \
    \   int b = a-t->shift;\n                    adj[b] = adj[b]-w[a]*eval(t->polynomial,b);\n\
    \                }\n            }\n            return {false,{},{},std::move(w)};\n\
    \        }\n\n        if (r) sweep(base,true);\n        Result ans{true,y,{},{}};\n\
    \        for (int j = rank; j < r; ++j) {\n            sweep(cols[j],false);\n\
    \            ans.kernel.push_back(y);\n        }\n        return ans;\n    }\n\
    };\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/EulerEquation.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/EulerEquation.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// E=x*d/dx. Solve sum x^d P_d(E)y=f\
    \ modulo x^n over an exact field,\n// optionally fixing individual coefficients\
    \ of y (repeated pins allowed).\ntemplate<class F>\nclass EulerEquation {\n  \
    \  using Vec = std::vector<F>;\npublic:\n    struct Term { int shift; Vec polynomial;\
    \ }; // low coefficient first\n    struct Pin { int index; F value; };\n    struct\
    \ Result {\n        bool feasible;\n        Vec particular;\n        std::vector<Vec>\
    \ kernel;\n        Vec obstruction; // left null-vector, equations first then\
    \ pins\n    };\nprivate:\n    static F eval(const Vec& p, int j) {\n        if\
    \ (p.empty()) return F(0);\n        F y = p.back();\n        for (auto it = p.rbegin()+1;\
    \ it != p.rend(); ++it) y = y*F(j)+*it;\n        return y;\n    }\npublic:\n \
    \   // limit bounds the number of zero diagonal entries with no pin.\n    static\
    \ Result solve(const std::vector<Term>& terms, const Vec& rhs,\n             \
    \           const std::vector<Pin>& pins = {}, int limit = 128) {\n        if\
    \ (limit < 0) throw std::invalid_argument(\"EulerEquation: limit\");\n       \
    \ if (rhs.size() > INT_MAX || pins.size() > INT_MAX-rhs.size())\n            throw\
    \ std::length_error(\"EulerEquation: size\");\n        const int n = int(rhs.size()),\
    \ p = int(pins.size());\n        std::vector<int> fixed(n,-1), free_id(n,-1),\
    \ singular;\n        for (int j = 0; j < p; ++j) {\n            int i = pins[j].index;\n\
    \            if (i < 0 || i >= n) throw std::out_of_range(\"EulerEquation: pin\"\
    );\n            if (fixed[i] < 0) fixed[i] = j;\n        }\n\n        Vec inv(n,F(0));\n\
    \        std::vector<const Term*> lower;\n        for (const auto& t : terms)\
    \ {\n            if (t.shift < 0) throw std::invalid_argument(\"EulerEquation:\
    \ negative shift\");\n            if (t.shift == 0) {\n                for (int\
    \ i = 0; i < n; ++i) inv[i] = inv[i]+eval(t.polynomial,i);\n            } else\
    \ if (t.shift < n && !t.polynomial.empty()) lower.push_back(&t);\n        }\n\
    \        int r = 0;\n        // Batch invert nonzero diagonal entries.\n     \
    \   F product(1);\n        Vec prefix(n,F(1));\n        for (int i = 0; i < n;\
    \ ++i) {\n            if (inv[i] == F(0)) {\n                singular.push_back(i);\n\
    \                if (fixed[i] < 0) free_id[i] = r++;\n            } else {\n \
    \               prefix[i] = product;\n                product = product*inv[i];\n\
    \            }\n        }\n        const int s = int(singular.size()), m = s+p;\n\
    \        if (r > limit || r >= INT_MAX-m) throw std::length_error(\"EulerEquation:\
    \ parameters\");\n        product = product.inv();\n        for (int i = n; i--\
    \ > 0;) if (!(inv[i] == F(0))) {\n            F value = prefix[i]*product;\n \
    \           product = product*inv[i];\n            inv[i] = value;\n        }\n\
    \n        Vec y(n,F(0));\n        // The column holds the residual on singular\
    \ equations and pins,\n        // followed by coordinates at unpinned singular\
    \ indices.\n        auto sweep = [&](Vec& column, bool affine) {\n           \
    \ int row = 0;\n            for (int i = 0; i < n; ++i) {\n                F v\
    \ = affine ? rhs[i] : F(0);\n                for (auto t : lower) if (t->shift\
    \ <= i) {\n                    int j = i-t->shift;\n                    v = v-eval(t->polynomial,j)*y[j];\n\
    \                }\n                if (inv[i] == F(0)) {\n                  \
    \  column[row++] = v;\n                    y[i] = fixed[i] < 0 ? column[m+free_id[i]]\n\
    \                         : (affine ? pins[fixed[i]].value : F(0));\n        \
    \        } else y[i] = inv[i]*v;\n            }\n            for (int j = 0; j\
    \ < p; ++j)\n                column[s+j] = (affine ? pins[j].value : F(0))-y[pins[j].index];\n\
    \        };\n\n        Vec base(m+r,F(0));\n        sweep(base,true);\n      \
    \  std::vector<Vec> cols;\n        std::vector<int> pivots;\n        // Column\
    \ Gauss-Jordan: the chosen residual rows form an identity\n        // on pivot\
    \ columns; all other columns have zero residual.\n        for (int k = 0; k <\
    \ r; ++k) {\n            Vec c(m+r,F(0));\n            c[m+k] = F(1);\n      \
    \      sweep(c,false);\n            auto remove = [&](Vec& a, const Vec& b, int\
    \ row) {\n                F z = a[row];\n                if (!(z == F(0))) for\
    \ (int j = 0; j < m+r; ++j) a[j] = a[j]-z*b[j];\n            };\n            int\
    \ rank = int(pivots.size());\n            for (int j = 0; j < rank; ++j) remove(c,cols[j],pivots[j]);\n\
    \            int i = 0;\n            while (i < m && c[i] == F(0)) ++i;\n    \
    \        if (i < m) {\n                F z = c[i].inv();\n                for\
    \ (auto& a : c) a = a*z;\n                remove(base,c,i);\n                for\
    \ (int j = 0; j < rank; ++j) remove(cols[j],c,i);\n                pivots.push_back(i);\n\
    \            }\n            cols.push_back(std::move(c));\n            if (i <\
    \ m) cols[rank].swap(cols.back());\n        }\n\n        const int rank = int(pivots.size());\n\
    \        for (int i = 0; i < m; ++i) if (!(base[i] == F(0))) {\n            //\
    \ Undo pivot rows, then transpose the triangular forward\n            // sweep.\
    \ This lifts the failed constraint to all n+p rows.\n            Vec w(n+p,F(0)),\
    \ adj(n,F(0));\n            auto original = [&](int row) { return row < s ? singular[row]\
    \ : n+(row-s); };\n            w[original(i)] = F(1);\n            for (int j\
    \ = 0; j < rank; ++j)\n                w[original(pivots[j])] = F(0)-cols[j][i];\n\
    \            for (int j = 0; j < p; ++j) {\n                int a = pins[j].index;\n\
    \                adj[a] = adj[a]-w[n+j];\n            }\n            for (int\
    \ a = n; a-- > 0;) {\n                if (!(inv[a] == F(0))) w[a] = adj[a]*inv[a];\n\
    \                else if (fixed[a] >= 0) w[n+fixed[a]] = w[n+fixed[a]]+adj[a];\n\
    \                for (auto t : lower) if (t->shift <= a) {\n                 \
    \   int b = a-t->shift;\n                    adj[b] = adj[b]-w[a]*eval(t->polynomial,b);\n\
    \                }\n            }\n            return {false,{},{},std::move(w)};\n\
    \        }\n\n        if (r) sweep(base,true);\n        Result ans{true,y,{},{}};\n\
    \        for (int j = rank; j < r; ++j) {\n            sweep(cols[j],false);\n\
    \            ans.kernel.push_back(y);\n        }\n        return ans;\n    }\n\
    };\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/EulerEquation.hpp
  requiredBy:
  - tests/euler_equation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-log-of-formal-power-series-sparse.test.cpp
  - verify/verify-yosupo-fps/yosupo-exp-of-formal-power-series-sparse.test.cpp
documentation_of: fast/fps/EulerEquation.hpp
layout: document
title: "Euler\u4F5C\u7528\u7D20\u306B\u3088\u308B\u758E\u306A FPS \u7DDA\u5F62\u5FAE\
  \u5206\u65B9\u7A0B\u5F0F\u3068\u4FC2\u6570\u56FA\u5B9A"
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

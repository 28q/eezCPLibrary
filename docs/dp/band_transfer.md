---
title: 単調境界に挟まれた格子経路数・点作用付き DP
documentation_of: ../../fast/dp/BandTransfer.hpp
---

格子で右・上へ移る経路を、二つの単調な境界の間で集約する。長方形の左辺・下辺へ任意の値を入れ、右辺・上辺の全出力を求める。少数のマスでは通過前に値を置換し、その場で観測できる。単なる一点の経路数や特定の障害物問題に限定しない。

## API

名前空間は `eez::fast::band`。

- `transfer(lower,upper,left,bottom,touches,convolution)`: 横幅 $$W=\texttt{bottom.size()}$$、高さ $$H=\texttt{left.size()}$$ を正とする。マス $$(x,y)$$ は $$0\le x<W,\;0\le y<H$$。有効範囲は各列 $$\texttt{lower[x]}\le y<\texttt{upper[x]}$$。両境界とも非減少、$$0\le\texttt{lower[x]}\le\texttt{upper[x]}\le H$$（空の列可）。
- 有効なマスの値は左と下から入る値の和。左端では `left[y]`、下端では `bottom[x]` が対応する入力。無効マスは 0 として扱い、右・上へも 0 を渡す。
- `Touch<F>{x,y,scale,bias}`: そのマスが有効なら、流入和 $$s$$ を $$\mathrm{scale}\,s+\mathrm{bias}$$ に置き換える。結果を `Result::values` に指定順で返し、無効マスの観測は 0。観測だけなら `scale=1,bias=0`。同一座標を複数回指定できない。出力の `right[y]` と `top[x]` はそれぞれ右端と上端の値。
- `count<F>(m,lower,upper,convolution)`: 値が $$[0,m)$$ の弱増加列 $$a_i$$ で、各 $$\texttt{lower[i]}\le a_i<\texttt{upper[i]}$$ を満たす個数。境界が単調でなくても可。下限を接頭辞最大、上限を接尾辞最小で締めてから処理する。空配列の列は 1 通り。
- 型 $$F$$ は厳密な可換体（`bool` 不可）。`F(0)`、整数からの構築、等値、加算、乗算、非零元の `.inv()` を用いる。$$(W+H-2)!$$ が可逆でなければ `std::domain_error`（たとえば素数法では法が $$W+H-2$$ より大きいこと）。
- `convolution(a,b)` は同じ体の線形畳み込みを長さ $$\lvert a\rvert+\lvert b\rvert-1$$ で返す。ゼロ末尾を勝手に切らない。ヘッダーは NTT や特定の法に依存しない。サイズ上限は各 $$W,H,k$$ が `INT_MAX/4`、ただし畳み込み側の上限も適用される。形・単調性・重複・畳み込み出力長が不正なら `std::invalid_argument`、観測座標の範囲外は `std::out_of_range`、サイズ上限超過は `std::length_error`。

```cpp
#include "fast/dp/BandTransfer.hpp"
#include <cassert>
struct F {
    int v;
    explicit F(int a):v(a%101){}
    F operator+(F b)const{return F(v+b.v);}
    F operator*(F b)const{return F(v*b.v);}
    bool operator==(const F&)const=default;
    F inv()const{
        for(int i=1;i<101;++i)if((v*i)%101==1)return F(i);
        throw std::domain_error("zero inverse");
    }
};
int main(){
    auto convolution=[](const std::vector<F>& a,const std::vector<F>& b){
        std::vector<F> c(a.size()+b.size()-1,F(0));
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    };
    std::vector<eez::fast::band::Touch<F>> touch = { {1,0,F(2),F(1)} };
    auto r=eez::fast::band::transfer({0,0},{2,2},{F(1),F(0)},
                                    {F(0),F(0)},touch,convolution);
    assert(r.right[1]==F(4) && r.values[0]==F(3));
}
```

## 仕組みと計算量

長方形を分割し、左下から右上の依存順に、境界値の配列を上書きする。点変更がなく全マス有効な小長方形は、左・下からの寄与を重ね合わせて処理する。例えば入力辺の長さを $$k$$、隣の出力辺の長さを $$d$$ とすると、入口 $$i$$ から向かいの出力 $$j$$ までの経路数は $$\binom{d-1+j-i}{d-1}$$（$$j<i$$ なら 0）。入口 $$i$$ から隣の出力 $$j$$ までは $$\binom{j+k-1-i}{j}$$。前者は差 $$j-i$$ の畳み込み、後者は分母の階乗をそれぞれの辺に分離した畳み込みになる。全マス無効と判定できる領域は出力を 0 にし、短辺が定数以下の部分は直接 DP。点変更がある領域は分割する。列の上下限が同方向に進むので、各境界は単調階段になる。

$$N=W+H$$、点 $$k$$ 個、長さ $$L$$ の畳み込みを $$O(L\log L)$$ と仮定。深さ $$d$$ で二つの単調階段が交差する分割枠は $$O(2^d)$$ 個、各周長は $$O(N/2^d)$$ なので、点変更なしに訪れる各深さの周長合計は $$O(N)$$。点変更で余分に開く親は高々 $$\min(4^d,k)$$ 個で、周長の追加は各深さで $$O(N\sqrt{k})$$ 以下。従って点なしは $$O(N\log^2 N)$$、ありでは安全な上界として $$O(N\sqrt{k}\log^2 N+k\log(k+N))$$（点分割・整列込み）。メモリは $$O(N+k)$$ と、渡した畳み込みの作業領域。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の portable NTT、3 試行の中央値。12,000×12,000 の全領域＋15 点で本実装 0.226 秒、直接 DP 0.268 秒。広い斜め帯＋30 点では 0.224 秒 対 0.307 秒。4,000×4,000 の広い帯＋30 点では逆に 34.4 ms 対 24.3 ms。対角線周囲の幅 9 に絞った 131,072×131,072 ＋256 点では 27.8 ms 対、帯の中だけ走査する専用 DP 3.05 ms で、細い帯には専用法が有利。以上の比較では全出力を照合した。

131,072×131,072 の点なし全領域は 0.144 秒、対角線で切った半領域は 0.952 秒。各境界の 257 位置で二項係数・投票数の式と照合。全領域に加算点を散らして 256 個置くと 8.54 秒（全観測と境界サンプルを独立な二項係数の重ね合わせで照合）。点が少なくても分割の仕方によっては大きな定数倍がかかる。

[Library Checker: Number of Increasing Sequences Between Two Sequences](https://judge.yosupo.jp/problem/number_of_increasing_sequences_between_two_sequences) の公式 17 ケースをローカルで照合。`count` の専用アダプターであり、任意境界入力・点作用・観測は独立テストで確認する。

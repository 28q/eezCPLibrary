---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/recurrence_window.cpp
    title: tests/recurrence_window.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp
    title: verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/RecurrenceWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/RecurrenceWindow.hpp
  bundledCode: "#line 2 \"fast/fps/RecurrenceWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/RecurrenceWindow.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Reuse a fixed linear recurrence and window for many initial vectors,\n\
    // or obtain a linear statistic of that window in the initial basis.\n// The caller\
    \ provides a cyclic transform and its normalized inverse.\ntemplate<class F, class\
    \ Transform>\nclass RecurrenceWindow {\n    using Vec = std::vector<F>;\n    int\
    \ d_, m_;\n    Transform transform_;\n    Vec q_, window_;\n\n    void run(Vec&\
    \ v, bool inverse) {\n        auto n = v.size();\n        transform_(v,inverse);\n\
    \        if (v.size() != n) throw std::invalid_argument(\"transform resized vector\"\
    );\n    }\n    static int length(int n) { return int(std::bit_ceil(unsigned(n)));\
    \ }\n\n    // Take coefficients [l,l+n) by cyclic convolution; higher folded\n\
    \    // coefficients, if any, land strictly below l.\n    Vec middle(Vec a, Vec\
    \ b, int l, int n) {\n        int len = length(std::max({l+n,int(a.size()),int(b.size()),int(a.size()+b.size())-1-l}));\n\
    \        a.resize(len,F(0)); b.resize(len,F(0));\n        run(a,false);\n    \
    \    run(b,false);\n        for (int j = 0; j < len; ++j) a[j] = a[j]*b[j];\n\
    \        run(a,true);\n        return Vec(a.begin()+l,a.begin()+l+n);\n    }\n\
    \    Vec reciprocal(const Vec& q,int n) {\n        Vec z{F(1)};\n        while\
    \ (int(z.size()) < n) {\n            int h = int(z.size()), extra = std::min(h,n-h);\n\
    \            Vec p(q.begin(),q.begin()+std::min(h+extra,int(q.size())));\n   \
    \         Vec error = middle(std::move(p),z,h,extra);\n            Vec tail =\
    \ middle(Vec(z.begin(),z.begin()+extra),std::move(error),0,extra);\n         \
    \   for (const auto& e : tail) z.push_back(F(0)-e);\n        }\n        return\
    \ z;\n    }\n\n    // Return cnt terms of 1/q starting at lo, with coefficients\
    \ of\n    // negative degree defined to be zero. No computation of lo+cnt.\n \
    \   Vec extract(const Vec& q,__int128_t lo,int cnt) {\n        if (lo <= 0) {\n\
    \            int pad = int(-lo);\n            auto z = reciprocal(q,cnt-pad);\n\
    \            z.insert(z.begin(),pad,F(0));\n            return z;\n        }\n\
    \        // 1/Q(x) = Q(-x) / R(x^2), R(x^2) = Q(x)Q(-x).\n        const auto sub\
    \ = lo > d_ ? (lo-d_+1)/2 : 0;\n        const int bias = int(lo-2*sub);\n    \
    \    const int take = (cnt+bias+1)/2;\n        int len = length(std::max(2*d_+1,cnt+d_));\n\
    \        Vec neg = q;\n        for (int j = 1; j <= d_; j += 2) neg[j] = F(0)-neg[j];\n\
    \        neg.resize(len,F(0));\n        run(neg,false);\n        Vec next;\n \
    \       {\n            Vec f = q;\n            f.resize(len,F(0));\n         \
    \   run(f,false);\n            for (int j = 0; j < len; ++j) f[j] = f[j]*neg[j];\n\
    \            run(f,true);\n            next.reserve(d_+1);\n            for (int\
    \ j = 0; j <= d_; ++j) next.push_back(f[2*j]);\n        }\n        auto half =\
    \ extract(next,sub,take);\n        Vec up(len,F(0));\n        for (int i = 0;\
    \ i < take; ++i) up[2*i] = half[i];\n        run(up,false);\n        for (int\
    \ j = 0; j < len; ++j) up[j] = up[j]*neg[j];\n        run(up,true);\n        //\
    \ The product degree is < cnt+bias+d_; len >= cnt+d_.\n        return Vec(up.begin()+bias,up.begin()+bias+cnt);\n\
    \    }\n\npublic:\n    RecurrenceWindow(const Vec& coeff, std::uint64_t start,\
    \ int count, Transform transform)\n        : d_(0), m_(count), transform_(std::move(transform))\
    \ {\n        if (coeff.empty() || count < 0) throw std::invalid_argument(\"invalid\
    \ recurrence\");\n        if (coeff.size() > INT_MAX/8 || count > INT_MAX/8)\n\
    \            throw std::length_error(\"recurrence window size\");\n        d_\
    \ = int(coeff.size());\n        q_.reserve(d_+1);\n        q_.push_back(F(1));\n\
    \        for (const auto& c : coeff) q_.push_back(F(0)-c);\n        if (m_) window_\
    \ = extract(q_,__int128_t(start)-d_+1,d_+m_-1);\n    }\n\n    Vec apply(const\
    \ Vec& initial) {\n        if (initial.size() != std::size_t(d_))\n          \
    \  throw std::invalid_argument(\"initial size\");\n        if (!m_) return {};\n\
    \        Vec p = middle(initial,q_,0,d_);\n        return middle(std::move(p),window_,d_-1,m_);\n\
    \    }\n\n    Vec transpose(const Vec& weights) {\n        if (weights.size()\
    \ != std::size_t(m_)) throw std::invalid_argument(\"weights size\");\n       \
    \ if (!m_) return Vec(d_,F(0));\n        // Reversed gradient w.r.t. p, then reversed\
    \ initial gradient.\n        Vec v = middle(Vec(weights.rbegin(),weights.rend()),window_,m_-1,d_);\n\
    \        Vec x = middle(std::move(v),q_,0,d_);\n        std::reverse(x.begin(),x.end());\n\
    \        return x;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/RecurrenceWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/RecurrenceWindow.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <climits>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// Reuse a fixed linear recurrence and window for many initial vectors,\n//\
    \ or obtain a linear statistic of that window in the initial basis.\n// The caller\
    \ provides a cyclic transform and its normalized inverse.\ntemplate<class F, class\
    \ Transform>\nclass RecurrenceWindow {\n    using Vec = std::vector<F>;\n    int\
    \ d_, m_;\n    Transform transform_;\n    Vec q_, window_;\n\n    void run(Vec&\
    \ v, bool inverse) {\n        auto n = v.size();\n        transform_(v,inverse);\n\
    \        if (v.size() != n) throw std::invalid_argument(\"transform resized vector\"\
    );\n    }\n    static int length(int n) { return int(std::bit_ceil(unsigned(n)));\
    \ }\n\n    // Take coefficients [l,l+n) by cyclic convolution; higher folded\n\
    \    // coefficients, if any, land strictly below l.\n    Vec middle(Vec a, Vec\
    \ b, int l, int n) {\n        int len = length(std::max({l+n,int(a.size()),int(b.size()),int(a.size()+b.size())-1-l}));\n\
    \        a.resize(len,F(0)); b.resize(len,F(0));\n        run(a,false);\n    \
    \    run(b,false);\n        for (int j = 0; j < len; ++j) a[j] = a[j]*b[j];\n\
    \        run(a,true);\n        return Vec(a.begin()+l,a.begin()+l+n);\n    }\n\
    \    Vec reciprocal(const Vec& q,int n) {\n        Vec z{F(1)};\n        while\
    \ (int(z.size()) < n) {\n            int h = int(z.size()), extra = std::min(h,n-h);\n\
    \            Vec p(q.begin(),q.begin()+std::min(h+extra,int(q.size())));\n   \
    \         Vec error = middle(std::move(p),z,h,extra);\n            Vec tail =\
    \ middle(Vec(z.begin(),z.begin()+extra),std::move(error),0,extra);\n         \
    \   for (const auto& e : tail) z.push_back(F(0)-e);\n        }\n        return\
    \ z;\n    }\n\n    // Return cnt terms of 1/q starting at lo, with coefficients\
    \ of\n    // negative degree defined to be zero. No computation of lo+cnt.\n \
    \   Vec extract(const Vec& q,__int128_t lo,int cnt) {\n        if (lo <= 0) {\n\
    \            int pad = int(-lo);\n            auto z = reciprocal(q,cnt-pad);\n\
    \            z.insert(z.begin(),pad,F(0));\n            return z;\n        }\n\
    \        // 1/Q(x) = Q(-x) / R(x^2), R(x^2) = Q(x)Q(-x).\n        const auto sub\
    \ = lo > d_ ? (lo-d_+1)/2 : 0;\n        const int bias = int(lo-2*sub);\n    \
    \    const int take = (cnt+bias+1)/2;\n        int len = length(std::max(2*d_+1,cnt+d_));\n\
    \        Vec neg = q;\n        for (int j = 1; j <= d_; j += 2) neg[j] = F(0)-neg[j];\n\
    \        neg.resize(len,F(0));\n        run(neg,false);\n        Vec next;\n \
    \       {\n            Vec f = q;\n            f.resize(len,F(0));\n         \
    \   run(f,false);\n            for (int j = 0; j < len; ++j) f[j] = f[j]*neg[j];\n\
    \            run(f,true);\n            next.reserve(d_+1);\n            for (int\
    \ j = 0; j <= d_; ++j) next.push_back(f[2*j]);\n        }\n        auto half =\
    \ extract(next,sub,take);\n        Vec up(len,F(0));\n        for (int i = 0;\
    \ i < take; ++i) up[2*i] = half[i];\n        run(up,false);\n        for (int\
    \ j = 0; j < len; ++j) up[j] = up[j]*neg[j];\n        run(up,true);\n        //\
    \ The product degree is < cnt+bias+d_; len >= cnt+d_.\n        return Vec(up.begin()+bias,up.begin()+bias+cnt);\n\
    \    }\n\npublic:\n    RecurrenceWindow(const Vec& coeff, std::uint64_t start,\
    \ int count, Transform transform)\n        : d_(0), m_(count), transform_(std::move(transform))\
    \ {\n        if (coeff.empty() || count < 0) throw std::invalid_argument(\"invalid\
    \ recurrence\");\n        if (coeff.size() > INT_MAX/8 || count > INT_MAX/8)\n\
    \            throw std::length_error(\"recurrence window size\");\n        d_\
    \ = int(coeff.size());\n        q_.reserve(d_+1);\n        q_.push_back(F(1));\n\
    \        for (const auto& c : coeff) q_.push_back(F(0)-c);\n        if (m_) window_\
    \ = extract(q_,__int128_t(start)-d_+1,d_+m_-1);\n    }\n\n    Vec apply(const\
    \ Vec& initial) {\n        if (initial.size() != std::size_t(d_))\n          \
    \  throw std::invalid_argument(\"initial size\");\n        if (!m_) return {};\n\
    \        Vec p = middle(initial,q_,0,d_);\n        return middle(std::move(p),window_,d_-1,m_);\n\
    \    }\n\n    Vec transpose(const Vec& weights) {\n        if (weights.size()\
    \ != std::size_t(m_)) throw std::invalid_argument(\"weights size\");\n       \
    \ if (!m_) return Vec(d_,F(0));\n        // Reversed gradient w.r.t. p, then reversed\
    \ initial gradient.\n        Vec v = middle(Vec(weights.rbegin(),weights.rend()),window_,m_-1,d_);\n\
    \        Vec x = middle(std::move(v),q_,0,d_);\n        std::reverse(x.begin(),x.end());\n\
    \        return x;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/RecurrenceWindow.hpp
  requiredBy:
  - tests/recurrence_window.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-consecutive-terms-of-linear-recurrent-sequence.test.cpp
documentation_of: fast/fps/RecurrenceWindow.hpp
layout: document
title: "\u7DDA\u5F62\u6F38\u5316\u5F0F\u306E\u9023\u7D9A\u9805\uFF08\u4EFB\u610F\u958B\
  \u59CB\u6DFB\u5B57\uFF09\u3068\u8EE2\u7F6E"
---

線形漸化式と連続する添字区間を固定して前処理し、異なる初期条件から同じ区間を何度も求める。逆に、その区間の線形統計を初期条件の係数へ引き戻すこともできる。

## API

`eez::fast::RecurrenceWindow<F,Transform>(coeff,start,count,transform)`。$$d=\texttt{coeff.size()}\ge1$$ について、$$a_j=\sum_{i=0}^{d-1}\texttt{coeff[i]}a_{j-i-1}$$（$$j\ge d$$）。`start` は $$0$$〜$$2^{64}-1$$ の `uint64_t`。区間の終端が $$2^{64}-1$$ を超えてもよく、内部で終端を unsigned 64 bit に丸めない。

- `apply(initial)`: 長さ $$d$$ の初期値から $$a_{\mathrm{start}},\ldots,a_{\mathrm{start}+\mathrm{count}-1}$$ を返す。初期値は添字0から古い順。一方、漸化式係数は直前の項に掛かるものが先頭。同じ計画を初期値を変えて再利用できる。
- `transpose(weights)`: 長さ `count` の係数を掛けた出力和と同じ値を、初期値との内積で得られる長さ $$d$$ の係数。$$\langle w,\texttt{apply}(a)\rangle=\langle\texttt{transpose}(w),a\rangle$$。
- `count=0` なら変換は呼ばない。適用は初期値が長さ $$d$$ かを検査して空、転置は空の重み列から長さ $$d$$ の零配列を返す。空の係数配列、負の `count`、不正な入力配列長・変換による長さ変更には `std::invalid_argument`。$$d$$、`count` の上限は `INT_MAX/8`（超過は `std::length_error`）。実用上は変換の最大長やメモリが先に効く。

型 $$F$$ は厳密な可換環（0、1 と加減乗算）。`transform(v,false)` は巡回畳み込みを成分積へ移し、`transform(v,true)` はその**正規化済み逆変換**。長さは 2 冪、入出力長は同じ。NTT の場合、必要な長さの根と長さの逆元を呼び出し側で保証する。ヘッダーは特定の法や NTT に依存しない。

```cpp
#include "fast/fps/RecurrenceWindow.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main(){
    namespace ntt=eez::daily::ntt998;
    using F=ntt::mint;
    auto transform=[](std::vector<F>& a,bool inv){
        if(inv)ntt::detail::transform<true>(a);
        else ntt::detail::transform<false>(a);
    };
    eez::fast::RecurrenceWindow<F,decltype(transform)> w({1,1},4,3,transform);
    assert((w.apply({0,1})==std::vector<F>{3,5,8}));
    assert((w.transpose({1,0,0})==std::vector<F>{2,3}));
}
```

## 仕組みと計算量

分母 $$Q=1-\sum_i c_i x^{i+1}$$ を使うと、母関数は $$P/Q$$。分子 $$P$$ は初期配列と $$Q$$ の積の次数 $$d$$ 未満。区間の出力は、$$1/Q$$ の $$\mathrm{start}-d+1$$ から $$d+m-1$$ 項との中間畳み込み（負次数は 0、$$m=\texttt{count}$$）。この逆数の区間だけを前計算する。

$$Q(x)Q(-x)=R(x^2)$$ より $$1/Q(x)=Q(-x)/R(x^2)$$。必要区間の少し手前から $$1/R$$ の半分程度の長さの区間を再帰で取り、偶数添字に挿入して $$Q(-x)$$ を掛ける。変換長は $$\max(2d+1,\mathrm{cnt}+d)$$ 以上の 2 冪とし、前者で分母積の巻き戻りを防ぐ。後者により復元の高次項が巡回で折り返しても取得区間より前へ落ちる。開始添字が非正に達したら、逆級数の接頭辞を Newton 法で作り、必要な負添字を 0 で埋める。各 $$Q$$ の定数項が 1 なので係数を割る必要はない。転置は二つの中間畳み込みを逆順に適用し、係数順を反転して相関に直す。

最大変換長 $$L=O(d+m)$$、変換1回と長さ $$L$$ の配列処理を合わせた時間を $$T(L)$$、基底処理を含む再帰段数を $$b=O(\log(\mathrm{start}))$$ とする。開始位置0でも逆級数の接頭辞を作る。NTT のように長さの倍増で総コストが最後の項に比例する変換なら、前処理 $$O(bT(L))$$、再帰中の追加メモリ $$O(bL)$$ と変換の作業領域。分母と区間を保存するサイズは $$O(d+m)$$。適用と転置は各 $$O(T(L))$$、作業領域 $$O(L)$$ と変換の作業領域。`count=0` は例外で、構築と転置の出力は $$O(d)$$、適用は定数時間。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353、portable NTT、3 試行中央値。次数 4・8 項の一回は前処理 22 µs＋適用 3.46 µs に対し直接 1.29 µs。次数 128・2,048 項を 25 回は前処理 1.22 ms＋適用 11.8 ms 対直接 9.74 ms。次数 2,048・8,192 項を 3 回は 5.72＋7.97 ms 対直接 59.6 ms。

$$k=2^{64}-1$$、次数 64・512 項を 15 回で前処理 2.60 ms＋適用 1.89 ms、各回 $$x^k$$ を剰余累乗する Kitamasa 法は 38.9 ms。次数・出力長とも 65,536 の密な係数では前処理 3.585 秒、2 回の適用計 0.0819 秒、転置 0.0414 秒、約 64 MiB。検証では 64 bit の終端を超える項も閉形式と比較した。

[Library Checker: Consecutive Terms of Linear Recurrent Sequence](https://judge.yosupo.jp/problem/consecutive_terms_of_linear_recurrent_sequence) の 43 公式ケースをローカル照合。公式は連続項の値のみ。転置・再利用・添字の上限付近は独立テストで確認する。

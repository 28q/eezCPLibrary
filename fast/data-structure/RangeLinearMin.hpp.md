---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/range_linear_min.cpp
    title: tests/range_linear_min.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp
    title: verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/RangeLinearMin.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/RangeLinearMin.hpp
  bundledCode: "#line 2 \"fast/data-structure/RangeLinearMin.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/RangeLinearMin.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Add a*i+b to a half-open interval, or assign one position.\n// Find\
    \ the leftmost minimum of value[i]+slope*i in any interval.\nclass RangeLinearMin\
    \ {\npublic:\n    using Wide = __int128_t;\n    struct Answer { Wide value; int\
    \ index; };\n\nprivate:\n    // Every inner node stores only the endpoints of\
    \ the lower bridge\n    // between its two children. The left child follows it\
    \ in preorder.\n    struct Node {\n        Wide yl = 0, yr = 0, lazy_a = 0, lazy_b\
    \ = 0;\n        int xl = 0, xr = 0, right = -1;\n    };\n    struct Cursor { int\
    \ id; Wide a = 0, b = 0; };\n    struct Sample { Wide rise, height; int run; };\n\
    \    std::vector<Node> tree_;\n    int n_;\n    Wide budget_;\n\n    static Wide\
    \ magnitude(Wide x) { return x < 0 ? -x : x; }\n    void check(int l,int r) const\
    \ {\n        if (l < 0 || l > r || r > n_) throw std::out_of_range(\"interval\"\
    );\n    }\n    Cursor below(Cursor c,bool right) const {\n        const auto&\
    \ p = tree_[c.id];\n        return {right ? p.right : c.id+1,c.a+p.lazy_a,c.b+p.lazy_b};\n\
    \    }\n    Wide left_y(Cursor c) const {\n        const auto& p = tree_[c.id];\n\
    \        return p.yl+c.a*p.xl+c.b;\n    }\n    Sample sample(Cursor c,int split)\
    \ const {\n        const auto& p = tree_[c.id];\n        const int d = p.xr-p.xl;\n\
    \        const Wide h = p.yr-p.yl+c.a*d;\n        // At slope k=h/d its two endpoints\
    \ both minimize y-k*x.\n        // Height is d times the supporting line's value\
    \ at split.\n        return {h,left_y(c)*d+h*(split-p.xl),d};\n    }\n    Wide\
    \ at_leaf(Cursor c,const Sample& s,int split) const {\n        return left_y(c)*s.run+s.rise*(split-tree_[c.id].xl);\n\
    \    }\n    void bridge(int id,int split) {\n        auto& p = tree_[id];\n  \
    \      Cursor l{id+1}, r{p.right};\n        // At x=split, F(k)=min_j(y[j]+k*(split-j))\
    \ is strictly\n        // increasing on the left and nonincreasing on the right.\n\
    \        // Find their unique crossing, dropping one half at each step.\n    \
    \    for (;;) {\n            const bool a = tree_[l.id].right < 0, b = tree_[r.id].right\
    \ < 0;\n            if (a && b) break;\n            if (a) {\n               \
    \ auto y = sample(r,split);\n                r = below(r,at_leaf(l,y,split) <\
    \ y.height);\n            } else if (b) {\n                auto x = sample(l,split);\n\
    \                l = below(l,x.height < at_leaf(r,x,split));\n            } else\
    \ {\n                auto x = sample(l,split), y = sample(r,split);\n        \
    \        bool larger_slope = x.rise*y.run >= y.rise*x.run;\n                bool\
    \ lower_height = x.height*y.run < y.height*x.run;\n                if (larger_slope\
    \ != lower_height) l = below(l,lower_height);\n                else r = below(r,lower_height);\n\
    \            }\n        }\n        p.xl = tree_[l.id].xl;\n        p.xr = tree_[r.id].xl;\n\
    \        p.yl = left_y(l);\n        p.yr = left_y(r);\n    }\n    void build(int\
    \ id,int l,int r,const std::vector<long long>& a) {\n        auto& p = tree_[id];\n\
    \        if (r-l == 1) {\n            p.xl = p.xr = l;\n            p.yl = p.yr\
    \ = a[l];\n            return;\n        }\n        int m = l+(r-l)/2;\n      \
    \  p.right = id+2*(m-l);\n        build(id+1,l,m,a);\n        build(p.right,m,r,a);\n\
    \        bridge(id,m);\n    }\n    void apply(int id,Wide a,Wide b) {\n      \
    \  Node& p = tree_[id];\n        p.yl += a*p.xl+b;\n        p.yr += a*p.xr+b;\n\
    \        if (p.right >= 0) {\n            p.lazy_a += a;\n            p.lazy_b\
    \ += b;\n        }\n    }\n    void edit(int id,int l,int r,int lo,int hi,Wide\
    \ a,Wide b,bool overwrite) {\n        Node& p = tree_[id];\n        if (lo <=\
    \ l && r <= hi) {\n            if (overwrite) p.yl = p.yr = b;\n            else\
    \ apply(id,a,b);\n            return;\n        }\n        int m = l+(r-l)/2;\n\
    \        if (p.lazy_a || p.lazy_b) {\n            apply(id+1,p.lazy_a,p.lazy_b);\n\
    \            apply(p.right,p.lazy_a,p.lazy_b);\n            p.lazy_a = p.lazy_b\
    \ = 0;\n        }\n        if (lo < m) edit(id+1,l,m,lo,hi,a,b,overwrite);\n \
    \       if (hi > m) edit(p.right,m,r,lo,hi,a,b,overwrite);\n        bridge(id,m);\n\
    \    }\n    Answer query(Cursor c,int l,int r,int lo,int hi,Wide slope) const\
    \ {\n        if (lo <= l && r <= hi) {\n            while (tree_[c.id].right >=\
    \ 0) {\n                const auto& p = tree_[c.id];\n                c = below(c,p.yr-p.yl+(slope+c.a)*(p.xr-p.xl)\
    \ < 0);\n            }\n            int i = tree_[c.id].xl;\n            return\
    \ {left_y(c)+slope*i,i};\n        }\n        int m = l+(r-l)/2;\n        if (hi\
    \ <= m) return query(below(c,false),l,m,lo,hi,slope);\n        if (lo >= m) return\
    \ query(below(c,true),m,r,lo,hi,slope);\n        auto x = query(below(c,false),l,m,lo,hi,slope);\n\
    \        auto y = query(below(c,true),m,r,lo,hi,slope);\n        return x.value\
    \ <= y.value ? x : y;\n    }\n\npublic:\n    explicit RangeLinearMin(const std::vector<long\
    \ long>& values) {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()/4))\n\
    \            throw std::length_error(\"too many positions\");\n        n_ = int(values.size());\n\
    \        Wide d = std::max(1,n_);\n        budget_ = (Wide(1)<<124)/(d*d)-(Wide(1)<<63);\n\
    \        if (n_) {\n            tree_.resize(2*n_-1);\n            build(0,0,n_,values);\n\
    \        }\n    }\n    int size() const { return n_; }\n    Wide remaining_budget()\
    \ const { return budget_; }\n\n    void add(int l,int r,long long slope,long long\
    \ intercept) {\n        check(l,r);\n        if (l == r) return;\n        Wide\
    \ fee = std::max(magnitude(intercept),magnitude(Wide(slope)*(n_-1)+intercept));\n\
    \        if (fee > budget_) throw std::overflow_error(\"linear update budget exceeded\"\
    );\n        budget_ -= fee;\n        edit(0,0,n_,l,r,slope,intercept,false);\n\
    \    }\n    void set(int i,long long value) {\n        if (i < 0 || i >= n_) throw\
    \ std::out_of_range(\"position\");\n        edit(0,0,n_,i,i+1,0,value,true);\n\
    \    }\n    std::optional<Answer> minimum(int l,int r,long long slope = 0) const\
    \ {\n        check(l,r);\n        if (l == r) return std::nullopt;\n        return\
    \ query({0},0,n_,l,r,slope);\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/RangeLinearMin.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/RangeLinearMin.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Add a*i+b to a half-open interval, or assign one position.\n// Find\
    \ the leftmost minimum of value[i]+slope*i in any interval.\nclass RangeLinearMin\
    \ {\npublic:\n    using Wide = __int128_t;\n    struct Answer { Wide value; int\
    \ index; };\n\nprivate:\n    // Every inner node stores only the endpoints of\
    \ the lower bridge\n    // between its two children. The left child follows it\
    \ in preorder.\n    struct Node {\n        Wide yl = 0, yr = 0, lazy_a = 0, lazy_b\
    \ = 0;\n        int xl = 0, xr = 0, right = -1;\n    };\n    struct Cursor { int\
    \ id; Wide a = 0, b = 0; };\n    struct Sample { Wide rise, height; int run; };\n\
    \    std::vector<Node> tree_;\n    int n_;\n    Wide budget_;\n\n    static Wide\
    \ magnitude(Wide x) { return x < 0 ? -x : x; }\n    void check(int l,int r) const\
    \ {\n        if (l < 0 || l > r || r > n_) throw std::out_of_range(\"interval\"\
    );\n    }\n    Cursor below(Cursor c,bool right) const {\n        const auto&\
    \ p = tree_[c.id];\n        return {right ? p.right : c.id+1,c.a+p.lazy_a,c.b+p.lazy_b};\n\
    \    }\n    Wide left_y(Cursor c) const {\n        const auto& p = tree_[c.id];\n\
    \        return p.yl+c.a*p.xl+c.b;\n    }\n    Sample sample(Cursor c,int split)\
    \ const {\n        const auto& p = tree_[c.id];\n        const int d = p.xr-p.xl;\n\
    \        const Wide h = p.yr-p.yl+c.a*d;\n        // At slope k=h/d its two endpoints\
    \ both minimize y-k*x.\n        // Height is d times the supporting line's value\
    \ at split.\n        return {h,left_y(c)*d+h*(split-p.xl),d};\n    }\n    Wide\
    \ at_leaf(Cursor c,const Sample& s,int split) const {\n        return left_y(c)*s.run+s.rise*(split-tree_[c.id].xl);\n\
    \    }\n    void bridge(int id,int split) {\n        auto& p = tree_[id];\n  \
    \      Cursor l{id+1}, r{p.right};\n        // At x=split, F(k)=min_j(y[j]+k*(split-j))\
    \ is strictly\n        // increasing on the left and nonincreasing on the right.\n\
    \        // Find their unique crossing, dropping one half at each step.\n    \
    \    for (;;) {\n            const bool a = tree_[l.id].right < 0, b = tree_[r.id].right\
    \ < 0;\n            if (a && b) break;\n            if (a) {\n               \
    \ auto y = sample(r,split);\n                r = below(r,at_leaf(l,y,split) <\
    \ y.height);\n            } else if (b) {\n                auto x = sample(l,split);\n\
    \                l = below(l,x.height < at_leaf(r,x,split));\n            } else\
    \ {\n                auto x = sample(l,split), y = sample(r,split);\n        \
    \        bool larger_slope = x.rise*y.run >= y.rise*x.run;\n                bool\
    \ lower_height = x.height*y.run < y.height*x.run;\n                if (larger_slope\
    \ != lower_height) l = below(l,lower_height);\n                else r = below(r,lower_height);\n\
    \            }\n        }\n        p.xl = tree_[l.id].xl;\n        p.xr = tree_[r.id].xl;\n\
    \        p.yl = left_y(l);\n        p.yr = left_y(r);\n    }\n    void build(int\
    \ id,int l,int r,const std::vector<long long>& a) {\n        auto& p = tree_[id];\n\
    \        if (r-l == 1) {\n            p.xl = p.xr = l;\n            p.yl = p.yr\
    \ = a[l];\n            return;\n        }\n        int m = l+(r-l)/2;\n      \
    \  p.right = id+2*(m-l);\n        build(id+1,l,m,a);\n        build(p.right,m,r,a);\n\
    \        bridge(id,m);\n    }\n    void apply(int id,Wide a,Wide b) {\n      \
    \  Node& p = tree_[id];\n        p.yl += a*p.xl+b;\n        p.yr += a*p.xr+b;\n\
    \        if (p.right >= 0) {\n            p.lazy_a += a;\n            p.lazy_b\
    \ += b;\n        }\n    }\n    void edit(int id,int l,int r,int lo,int hi,Wide\
    \ a,Wide b,bool overwrite) {\n        Node& p = tree_[id];\n        if (lo <=\
    \ l && r <= hi) {\n            if (overwrite) p.yl = p.yr = b;\n            else\
    \ apply(id,a,b);\n            return;\n        }\n        int m = l+(r-l)/2;\n\
    \        if (p.lazy_a || p.lazy_b) {\n            apply(id+1,p.lazy_a,p.lazy_b);\n\
    \            apply(p.right,p.lazy_a,p.lazy_b);\n            p.lazy_a = p.lazy_b\
    \ = 0;\n        }\n        if (lo < m) edit(id+1,l,m,lo,hi,a,b,overwrite);\n \
    \       if (hi > m) edit(p.right,m,r,lo,hi,a,b,overwrite);\n        bridge(id,m);\n\
    \    }\n    Answer query(Cursor c,int l,int r,int lo,int hi,Wide slope) const\
    \ {\n        if (lo <= l && r <= hi) {\n            while (tree_[c.id].right >=\
    \ 0) {\n                const auto& p = tree_[c.id];\n                c = below(c,p.yr-p.yl+(slope+c.a)*(p.xr-p.xl)\
    \ < 0);\n            }\n            int i = tree_[c.id].xl;\n            return\
    \ {left_y(c)+slope*i,i};\n        }\n        int m = l+(r-l)/2;\n        if (hi\
    \ <= m) return query(below(c,false),l,m,lo,hi,slope);\n        if (lo >= m) return\
    \ query(below(c,true),m,r,lo,hi,slope);\n        auto x = query(below(c,false),l,m,lo,hi,slope);\n\
    \        auto y = query(below(c,true),m,r,lo,hi,slope);\n        return x.value\
    \ <= y.value ? x : y;\n    }\n\npublic:\n    explicit RangeLinearMin(const std::vector<long\
    \ long>& values) {\n        if (values.size() > std::size_t(std::numeric_limits<int>::max()/4))\n\
    \            throw std::length_error(\"too many positions\");\n        n_ = int(values.size());\n\
    \        Wide d = std::max(1,n_);\n        budget_ = (Wide(1)<<124)/(d*d)-(Wide(1)<<63);\n\
    \        if (n_) {\n            tree_.resize(2*n_-1);\n            build(0,0,n_,values);\n\
    \        }\n    }\n    int size() const { return n_; }\n    Wide remaining_budget()\
    \ const { return budget_; }\n\n    void add(int l,int r,long long slope,long long\
    \ intercept) {\n        check(l,r);\n        if (l == r) return;\n        Wide\
    \ fee = std::max(magnitude(intercept),magnitude(Wide(slope)*(n_-1)+intercept));\n\
    \        if (fee > budget_) throw std::overflow_error(\"linear update budget exceeded\"\
    );\n        budget_ -= fee;\n        edit(0,0,n_,l,r,slope,intercept,false);\n\
    \    }\n    void set(int i,long long value) {\n        if (i < 0 || i >= n_) throw\
    \ std::out_of_range(\"position\");\n        edit(0,0,n_,i,i+1,0,value,true);\n\
    \    }\n    std::optional<Answer> minimum(int l,int r,long long slope = 0) const\
    \ {\n        check(l,r);\n        if (l == r) return std::nullopt;\n        return\
    \ query({0},0,n_,l,r,slope);\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/RangeLinearMin.hpp
  requiredBy:
  - tests/range_linear_min.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-ds/yosupo-range-linear-add-range-min.test.cpp
documentation_of: fast/data-structure/RangeLinearMin.hpp
layout: document
title: "\u533A\u9593\u4E00\u6B21\u5F0F\u52A0\u7B97\u30FB\u50BE\u304D\u4ED8\u304D\u533A\
  \u9593\u6700\u5C0F\u5024\u3068 argmin"
---

整数配列に対し、任意区間に一次式を加え、区間内の
`value[i] + slope*i` の最小値と最左の添字を求める。
更新時と照会時の傾きは独立。添字の座標は固定の0始まりなので、
区間の左端からの相対位置ではなく、常に元の添字 `i` を使う。

## API

`#include "fast/data-structure/RangeLinearMin.hpp"`、
型は `eez::fast::RangeLinearMin`。

- `RangeLinearMin(const std::vector<long long>& values)`: 初期配列。空も可。
  `size()` は長さ。
- `add(l,r,a,b)`: `[l,r)` の各値に `a*i+b` を加える。
  空区間は何もしない。
- `set(i,x)`: 一点の値を符号付き64ビットの `x` に上書き。
- `minimum(l,r,slope=0)`: `std::optional<Answer>`。
  `Answer{value,index}` の値は `Wide = __int128_t`、添字は最小値を
  とる最も左の位置。空区間は `std::nullopt`。
- `remaining_budget()`: 後述の累計加算予算の残り（符号付き128ビット）。
  範囲外の位置・区間は `std::out_of_range`、
  `n > INT_MAX/4` は `std::length_error`。

```cpp
#include "fast/data-structure/RangeLinearMin.hpp"
#include <cassert>

int main() {
    eez::fast::RangeLinearMin a({9,4,1,0});
    a.add(1,4,2,-1); // 値は [9,5,4,5]。
    auto best = a.minimum(0,4,2);
    assert(best && best->value == 7 && best->index == 1);
    a.set(0,4);
    assert(a.minimum(0,4)->index == 0); // 位置2も4なので最左を選ぶ。
}
```

## 仕組み

添字順の平衡二分木を作り、各内部ノードで左右の下凸包をつなぐ
下側の共通接線の両端だけを持つ。一般的な動的凸包の背景は
Mark H. Overmars and Jan van Leeuwen,
[Maintenance of configurations in the plane](https://www.sciencedirect.com/science/article/pii/002200008190012X)。
この実装は整数添字に特化し、範囲内を同じ一次式で持ち上げる
遅延更新もできる。全点に `a*i+b` を足しても、そのノード内の
接線の端点は変わらず、傾きだけ `a` 増えるためである。

### 接線を求める手順

左右の分割座標を `m` とし、各側の接線候補の高さを
`F_L(k)=min_left(y[i]+k*(m-i))`、右も同様に `F_R(k)` とする。
左は厳密増加、右は非増加で、差は負から正へ変わるため交点の傾きが一意。
子ノードで保存した橋の傾きが `kL,kR` なら、そのときの高さ
`hL=F_L(kL), hR=F_R(kR)` を有理数として比較できる。
交点の傾きが子の橋より大きければ、より右の点が最小化する側へ降りる。

| 比較 | 高さ | 捨てる半分を決める根拠 |
| --- | --- | --- |
| `kL >= kR` | `hL < hR` | `F_L(kR) < F_R(kR)`、右の右子へ |
| `kL >= kR` | `hL >= hR` | `F_L(kL) >= F_R(kL)`、左の左子へ |
| `kL < kR` | `hL < hR` | `F_L(kL) < F_R(kL)`、左の右子へ |
| `kL < kR` | `hL >= hR` | `F_L(kR) >= F_R(kR)`、右の左子へ |

片側が葉なら、その点の高さを他方の橋の傾きで評価するだけ。
等号で橋の両端が条件を満たすときは左側を採る。
高々両側の木の高さの和だけ降りると接線の両端が決まる。
照会では傾きと橋の関係で降り、橋や別部分との同値は左を選ぶ。

## 数値範囲と計算量

`d=max(1,n)`、`L=floor(2^124/d²)`。
加算予算は最初 `L-2^63`。空でない各加算は
`max(|b|,|a*(n-1)+b|)` を差し引く。
**更新区間が狭くても全添字で見積もる**保守的な料金で、
逆更新をしても払い戻さない。上書きは64ビット値へのリセットなので
料金なし。 `n=1` では座標が0だけのため、傾き `a` 自体は料金に入らない。
予算を超える更新は `std::overflow_error` を投げ、適用しない。

料金はその一次式の全域における絶対値を抑えるので、点の高さは絶対値
`L` 以下。傾きを有理数として比較する橋の分子は高々 `2L`、
高さの分子は高々 `3nL`。分母は正の添字差で高々 `n` なので、
交差積でも `3n²L <= 3*2^124`。遅延の和・座標を掛けた値も
累計料金で抑えられ、照会傾きの64ビット全域を含めて符号付き128ビット内で計算する。

長さ `k` のノードの接線再計算は `O(log k)`。
構築で同じ深さのサイズがほぼ半減し、節点数が倍になるため
`Σ_h O(2^h log(n/2^h+1)) = O(n)`。
領域は `O(n)`（非空なら2n−1ノード）。
更新で橋を作り直すのは毎深さ高々二つの境界ノードなので
`add,set` は `O(log² n)`。
`minimum` も `O(log n)` 個の完全区間で各1回樹を降り、
`O(log² n)`。

## 実測

Linux GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、3シード中央値。
傾き付き・左端優先の照会、区間加算と一点上書きを混ぜた。
比較は独立な平方分割＋ブロック凸包、および全点走査。
表は構築を除く全操作で、比較した結果は値・添字とも一致。

| 条件 | 本実装 | 平方分割 | 走査 |
| --- | ---: | ---: | ---: |
| 32点 / 3万操作 | 10.6 ms | 5.35 ms | 0.790 ms |
| 1万点 / 9千操作、乱数初期値 | 26.1 ms | 35.0 ms | 25.1 ms |
| 13万点 / 3万混合操作、凸な初期値 | 0.181 s | 0.153 s | 未計測 |
| 21万点 / 4.5万混合操作、凸な初期値 | 0.361 s | 0.246 s | 未計測 |
| 21万点 / 4.5万操作、広い傾き照会中心・狭い更新 | 0.149 s | 0.401 s | 未計測 |

最後の例は構築約20.3 ms、入力を含むピークRSS約39.6 MiB。
小サイズや更新中心では単純な走査や平方分割の方が速いことがある。
13万点で正負交互の最大級傾きの全域加算を1,049回行い、予算超過の
次回が状態を変えず拒否されることも照合した。

Library Checker の `range_linear_add_range_min` の公式生成29ケースを
ローカル公式チェッカーで確認した。上書き・傾き付き照会・最左タイと
数値境界は独立テストで確認した。オンライン提出はしていない。

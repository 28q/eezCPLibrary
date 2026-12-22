---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_walk_and_ring.cpp
    title: tests/daily_exact_walk_and_ring.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/PowerOfTwoLinearSystem.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PowerOfTwoLinearSystem.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/PowerOfTwoLinearSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PowerOfTwoLinearSystem.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PowerOfTwoSolution {\n    struct Axis {\n   \
    \     std::vector<std::uint64_t> direction;\n        unsigned order_log2;\n  \
    \  };\n    std::vector<std::uint64_t> particular;\n    std::vector<Axis> kernel;\n\
    };\n\n// Solve A*x == b (mod 2^bits). Each axis coefficient is in [0,2^order_log2).\n\
    inline std::optional<PowerOfTwoSolution> power_of_two_linear_solve(\n    unsigned\
    \ bits,std::size_t cols,std::vector<std::vector<std::uint64_t>> a,\n    std::vector<std::uint64_t>\
    \ b) {\n    using U=std::uint64_t;\n    if(bits>64 || a.size()!=b.size()) throw\
    \ std::invalid_argument(\"invalid congruence dimensions\");\n    const auto mask=bits==64\
    \ ? ~U{0} : (U{1}<<bits)-1;\n    for(auto& row:a) {\n        if(row.size()!=cols)\
    \ throw std::invalid_argument(\"ragged coefficient matrix\");\n        for(auto&\
    \ x:row) x&=mask;\n    }\n    for(auto& x:b) x&=mask;\n    PowerOfTwoSolution\
    \ result{std::vector<U>(cols),{}};\n    if(!bits || !cols) {\n        for(auto\
    \ x:b) if(x) return std::nullopt;\n        return result;\n    }\n    std::vector<std::vector<U>>\
    \ v(cols,std::vector<U>(cols));\n    for(std::size_t i=0;i<cols;++i) v[i][i]=1;\n\
    \    std::vector<unsigned> valuations;\n    const auto rows=a.size();\n    std::size_t\
    \ r=0;\n    for(;r<std::min(rows,cols);++r) {\n        auto p=r,q=r;\n       \
    \ unsigned best=bits;\n        for(auto i=r;i<rows && best!=0;++i)\n         \
    \   for(auto j=r;j<cols;++j) {\n                const auto s=static_cast<unsigned>(std::countr_zero(a[i][j]));\n\
    \                if(s<best) { best=s;p=i;q=j; }\n                if(!best) break;\n\
    \            }\n        if(best==bits) break;\n        std::swap(a[r],a[p]);std::swap(b[r],b[p]);\n\
    \        for(auto& row:a) std::swap(row[r],row[q]);\n        std::swap(v[r],v[q]);\
    \ // Each row of v stores an entire transformation column.\n        const U odd=a[r][r]>>best;\n\
    \        U inv=1;\n        for(int i=0;i<6;++i) inv*=2-odd*inv;\n        for(auto\
    \ j=r;j<cols;++j) a[r][j]=(a[r][j]*inv)&mask;\n        b[r]=(b[r]*inv)&mask;\n\
    \        for(auto i=r+1;i<rows;++i) {\n            const auto c=a[i][r]>>best;\n\
    \            a[i][r]=0;\n            if(!c) continue;\n            b[i]=(b[i]-c*b[r])&mask;\n\
    \            for(auto j=r+1;j<cols;++j) a[i][j]=(a[i][j]-c*a[r][j])&mask;\n  \
    \      }\n        for(auto j=r+1;j<cols;++j) {\n            const auto c=a[r][j]>>best;\n\
    \            a[r][j]=0;\n            if(c) for(std::size_t i=0;i<cols;++i) v[j][i]=(v[j][i]-c*v[r][i])&mask;\n\
    \        }\n        valuations.push_back(best);\n    }\n    for(auto j=r;j<rows;++j)\
    \ if(b[j]) return std::nullopt;\n    for(std::size_t j=0;j<r;++j) {\n        const\
    \ auto s=valuations[j];\n        const auto low=(U{1}<<s)-1;\n        if(b[j]&low)\
    \ return std::nullopt;\n        const auto x=b[j]>>s;\n        for(std::size_t\
    \ i=0;i<cols;++i) result.particular[i]=(result.particular[i]+v[j][i]*x)&mask;\n\
    \        if(s) {\n            for(auto& t:v[j]) t=(t<<(bits-s))&mask;\n      \
    \      result.kernel.push_back({std::move(v[j]),s});\n        }\n    }\n    for(auto\
    \ j=r;j<cols;++j) result.kernel.push_back({std::move(v[j]),bits});\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PowerOfTwoLinearSystem.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/PowerOfTwoLinearSystem.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct PowerOfTwoSolution {\n    struct Axis {\n   \
    \     std::vector<std::uint64_t> direction;\n        unsigned order_log2;\n  \
    \  };\n    std::vector<std::uint64_t> particular;\n    std::vector<Axis> kernel;\n\
    };\n\n// Solve A*x == b (mod 2^bits). Each axis coefficient is in [0,2^order_log2).\n\
    inline std::optional<PowerOfTwoSolution> power_of_two_linear_solve(\n    unsigned\
    \ bits,std::size_t cols,std::vector<std::vector<std::uint64_t>> a,\n    std::vector<std::uint64_t>\
    \ b) {\n    using U=std::uint64_t;\n    if(bits>64 || a.size()!=b.size()) throw\
    \ std::invalid_argument(\"invalid congruence dimensions\");\n    const auto mask=bits==64\
    \ ? ~U{0} : (U{1}<<bits)-1;\n    for(auto& row:a) {\n        if(row.size()!=cols)\
    \ throw std::invalid_argument(\"ragged coefficient matrix\");\n        for(auto&\
    \ x:row) x&=mask;\n    }\n    for(auto& x:b) x&=mask;\n    PowerOfTwoSolution\
    \ result{std::vector<U>(cols),{}};\n    if(!bits || !cols) {\n        for(auto\
    \ x:b) if(x) return std::nullopt;\n        return result;\n    }\n    std::vector<std::vector<U>>\
    \ v(cols,std::vector<U>(cols));\n    for(std::size_t i=0;i<cols;++i) v[i][i]=1;\n\
    \    std::vector<unsigned> valuations;\n    const auto rows=a.size();\n    std::size_t\
    \ r=0;\n    for(;r<std::min(rows,cols);++r) {\n        auto p=r,q=r;\n       \
    \ unsigned best=bits;\n        for(auto i=r;i<rows && best!=0;++i)\n         \
    \   for(auto j=r;j<cols;++j) {\n                const auto s=static_cast<unsigned>(std::countr_zero(a[i][j]));\n\
    \                if(s<best) { best=s;p=i;q=j; }\n                if(!best) break;\n\
    \            }\n        if(best==bits) break;\n        std::swap(a[r],a[p]);std::swap(b[r],b[p]);\n\
    \        for(auto& row:a) std::swap(row[r],row[q]);\n        std::swap(v[r],v[q]);\
    \ // Each row of v stores an entire transformation column.\n        const U odd=a[r][r]>>best;\n\
    \        U inv=1;\n        for(int i=0;i<6;++i) inv*=2-odd*inv;\n        for(auto\
    \ j=r;j<cols;++j) a[r][j]=(a[r][j]*inv)&mask;\n        b[r]=(b[r]*inv)&mask;\n\
    \        for(auto i=r+1;i<rows;++i) {\n            const auto c=a[i][r]>>best;\n\
    \            a[i][r]=0;\n            if(!c) continue;\n            b[i]=(b[i]-c*b[r])&mask;\n\
    \            for(auto j=r+1;j<cols;++j) a[i][j]=(a[i][j]-c*a[r][j])&mask;\n  \
    \      }\n        for(auto j=r+1;j<cols;++j) {\n            const auto c=a[r][j]>>best;\n\
    \            a[r][j]=0;\n            if(c) for(std::size_t i=0;i<cols;++i) v[j][i]=(v[j][i]-c*v[r][i])&mask;\n\
    \        }\n        valuations.push_back(best);\n    }\n    for(auto j=r;j<rows;++j)\
    \ if(b[j]) return std::nullopt;\n    for(std::size_t j=0;j<r;++j) {\n        const\
    \ auto s=valuations[j];\n        const auto low=(U{1}<<s)-1;\n        if(b[j]&low)\
    \ return std::nullopt;\n        const auto x=b[j]>>s;\n        for(std::size_t\
    \ i=0;i<cols;++i) result.particular[i]=(result.particular[i]+v[j][i]*x)&mask;\n\
    \        if(s) {\n            for(auto& t:v[j]) t=(t<<(bits-s))&mask;\n      \
    \      result.kernel.push_back({std::move(v[j]),s});\n        }\n    }\n    for(auto\
    \ j=r;j<cols;++j) result.kernel.push_back({std::move(v[j]),bits});\n    return\
    \ result;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/PowerOfTwoLinearSystem.hpp
  requiredBy:
  - tests/daily_exact_walk_and_ring.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/PowerOfTwoLinearSystem.hpp
layout: document
title: "2 \u306E\u51AA\u3092\u6CD5\u3068\u3059\u308B\u9023\u7ACB\u5408\u540C\u5F0F"
---

## 問題

ビット幅 $B$ と行列 $A$・右辺 $b$ に対して、$Ax\equiv b\pmod{2^B}$ の解全体を、特解と独立な巡回成分で求める。

## API

`eez::daily::power_of_two_linear_solve(bits,cols,A,b)`

- $m\times n$ の `A` と $m$ 個の `b` を `uint64_t` 要素で渡す。`cols` は $n$、`bits` は0～64。入力の上位ビットは法で切り落とす。次元の不一致や `bits>64` は `invalid_argument`。
- 解なしなら `nullopt`。解があれば長さ $n$ の `particular` と、`{direction,order_log2}` の列 `kernel` を返す。`direction` も長さ $n$。
各成分の係数 $t_i$ は $0\le t_i<2^{\text{order_log2}_i}$。
特解に $$\sum_i t_i\,\text{direction}_i$$ を足した式が、すべての解を重複なく表す。
式の各成分は法 $2^B$ の剰余として解釈する。$B=0$ なら法1で、全成分0の1解のみ。$B=64$ なら法は型で表せない $2^{64}$ だが、通常の `uint64_t` の折り返しで計算できる。
`order_log2=64` の係数は `uint64_t` の全域。$2^{64}$ を64ビットシフトで作らない。

## 計算量

行・列の可逆変形で得られる非零ピボット数を $R\le\min(m,n)$ とする。$B,m,n>0$ で時間 $O((R+1)(mn+n^2))$、結果を含む領域 $O(mn+n^2)$。
$m=0,B>0$ では $n$ 個の基底方向を返すため $O(n^2)$ 時間・領域。$B=0$ または $n=0$ なら行列の検査と特解の初期化のみで、時間の上界は $O(1+m+n+mn)$。

## 使用例

~~~cpp
#include "daily/linear-algebra/PowerOfTwoLinearSystem.hpp"
#include <cassert>
int main() {
    const auto s=eez::daily::power_of_two_linear_solve(3,1,{ {2} },{4});
    assert(s && s->particular[0]==2 && s->kernel[0].direction[0]==4);
}
~~~

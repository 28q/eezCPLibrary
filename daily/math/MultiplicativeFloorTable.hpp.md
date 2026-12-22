---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiplicative_floor_table.cpp
    title: tests/multiplicative_floor_table.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
    title: verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/MultiplicativeFloorTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultiplicativeFloorTable.hpp
  bundledCode: "#line 2 \"daily/math/MultiplicativeFloorTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/MultiplicativeFloorTable.hpp.html\n\
    // Summatory multiplicative functions on every floor quotient of a fixed N.\n\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass MultiplicativeFloorTable\
    \ {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n    U n_, root_,\
    \ high_;\n    T zero_;\n    std::vector<T> sum_;\n\n    static U isqrt(U n) {\n\
    \        U lo=0, hi=U(1)<<32;\n        while (hi-lo>1) {\n            const U\
    \ mid=lo+(hi-lo)/2;\n            if (mid<=n/mid) lo=mid;\n            else hi=mid;\n\
    \        }\n        return lo;\n    }\n\npublic:\n    // prime_power(p,e,p^e)\
    \ is f(p^e); prime_prefix(v) is sum_{p<=v} f(p).\n    template<class Power, class\
    \ Prefix>\n    MultiplicativeFloorTable(U n,T zero,T one,Power prime_power,Prefix\
    \ prime_prefix,\n                             Size max_entries=4'000'000)\n  \
    \      : n_(n),root_(isqrt(n)),high_(n/(root_+1)),zero_(std::move(zero)) {\n \
    \       const U total=high_+root_;\n        if (total>max_entries || total>sum_.max_size())\n\
    \            throw std::length_error(\"multiplicative floor table budget exceeded\"\
    );\n        sum_.reserve(Size(total));\n        for (U i=1;i<=high_;++i) sum_.push_back(prime_prefix(n_/i));\n\
    \        for (U v=root_;v;--v) sum_.push_back(v==1 ? zero_ : prime_prefix(v));\n\
    \        if (root_<2) {\n            for (auto& x:sum_) x=x+one;\n           \
    \ return;\n        }\n\n        std::vector<bool> composite(Size(root_)+1);\n\
    \        std::vector<U> primes;\n        for (U p=2;p<=root_;++p) if (!composite[p])\
    \ {\n            primes.push_back(p);\n            if (p<=root_/p)\n         \
    \       for (U x=p*p;x<=root_;x+=p) composite[x]=true;\n        }\n\n        std::vector<U>\
    \ powers;\n        std::vector<T> values;\n        for (auto it=primes.rbegin();it!=primes.rend();++it)\
    \ {\n            const U p=*it, square=p*p;\n            const T prefix=prime_prefix(p);\n\
    \            powers.clear();\n            values.clear();\n            for (U\
    \ w=p, e=1;;w*=p,++e) {\n                powers.push_back(w);\n              \
    \  values.push_back(prime_power(p,e,w));\n                if (w>n_/p) break;\n\
    \            }\n            const auto contribution=[&](U v,U i) {\n         \
    \       T change=zero_;\n                for (Size e=0;e+1<powers.size() && powers[e+1]<=v;++e)\
    \ {\n                    const U q=v/powers[e];\n                    // For v=floor(N/i),\
    \ a high q inherits denominator i*p^e.\n                    const T& tail = q<=root_\
    \ ? sum_[total-q] : sum_[i*powers[e]-1];\n                    change=change+values[e]*(tail-prefix)+values[e+1];\n\
    \                }\n                return change;\n            };\n         \
    \   // Only smaller keys are read; descending order keeps their old values.\n\
    \            const U last=n_/square;\n            for (U i=1;i<=high_ && i<=last;++i)\n\
    \                sum_[i-1]=sum_[i-1]+contribution(n_/i,i);\n            for (U\
    \ v=root_;v>=square;--v)\n                sum_[total-v]=sum_[total-v]+contribution(v,0);\n\
    \        }\n        for (auto& x:sum_) x=x+one;\n    }\n\n    Size size() const\
    \ { return sum_.size(); }\n\n    U quotient_at(Size i) const {\n        if (i>=size())\
    \ throw std::out_of_range(\"multiplicative floor table index out of range\");\n\
    \        return i<high_ ? n_/(i+1) : high_+root_-i;\n    }\n\n    T at(U v) const\
    \ {\n        if (v==0) return zero_;\n        if (v<=root_) return sum_[high_+root_-v];\n\
    \        const U i=n_/v;\n        if (i==0 || i>high_ || n_/i!=v)\n          \
    \  throw std::out_of_range(\"value is not a multiplicative floor table quotient\"\
    );\n        return sum_[i-1];\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/MultiplicativeFloorTable.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/MultiplicativeFloorTable.hpp.html\n\
    // Summatory multiplicative functions on every floor quotient of a fixed N.\n\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nclass MultiplicativeFloorTable\
    \ {\n    using U = std::uint64_t;\n    using Size = std::size_t;\n    U n_, root_,\
    \ high_;\n    T zero_;\n    std::vector<T> sum_;\n\n    static U isqrt(U n) {\n\
    \        U lo=0, hi=U(1)<<32;\n        while (hi-lo>1) {\n            const U\
    \ mid=lo+(hi-lo)/2;\n            if (mid<=n/mid) lo=mid;\n            else hi=mid;\n\
    \        }\n        return lo;\n    }\n\npublic:\n    // prime_power(p,e,p^e)\
    \ is f(p^e); prime_prefix(v) is sum_{p<=v} f(p).\n    template<class Power, class\
    \ Prefix>\n    MultiplicativeFloorTable(U n,T zero,T one,Power prime_power,Prefix\
    \ prime_prefix,\n                             Size max_entries=4'000'000)\n  \
    \      : n_(n),root_(isqrt(n)),high_(n/(root_+1)),zero_(std::move(zero)) {\n \
    \       const U total=high_+root_;\n        if (total>max_entries || total>sum_.max_size())\n\
    \            throw std::length_error(\"multiplicative floor table budget exceeded\"\
    );\n        sum_.reserve(Size(total));\n        for (U i=1;i<=high_;++i) sum_.push_back(prime_prefix(n_/i));\n\
    \        for (U v=root_;v;--v) sum_.push_back(v==1 ? zero_ : prime_prefix(v));\n\
    \        if (root_<2) {\n            for (auto& x:sum_) x=x+one;\n           \
    \ return;\n        }\n\n        std::vector<bool> composite(Size(root_)+1);\n\
    \        std::vector<U> primes;\n        for (U p=2;p<=root_;++p) if (!composite[p])\
    \ {\n            primes.push_back(p);\n            if (p<=root_/p)\n         \
    \       for (U x=p*p;x<=root_;x+=p) composite[x]=true;\n        }\n\n        std::vector<U>\
    \ powers;\n        std::vector<T> values;\n        for (auto it=primes.rbegin();it!=primes.rend();++it)\
    \ {\n            const U p=*it, square=p*p;\n            const T prefix=prime_prefix(p);\n\
    \            powers.clear();\n            values.clear();\n            for (U\
    \ w=p, e=1;;w*=p,++e) {\n                powers.push_back(w);\n              \
    \  values.push_back(prime_power(p,e,w));\n                if (w>n_/p) break;\n\
    \            }\n            const auto contribution=[&](U v,U i) {\n         \
    \       T change=zero_;\n                for (Size e=0;e+1<powers.size() && powers[e+1]<=v;++e)\
    \ {\n                    const U q=v/powers[e];\n                    // For v=floor(N/i),\
    \ a high q inherits denominator i*p^e.\n                    const T& tail = q<=root_\
    \ ? sum_[total-q] : sum_[i*powers[e]-1];\n                    change=change+values[e]*(tail-prefix)+values[e+1];\n\
    \                }\n                return change;\n            };\n         \
    \   // Only smaller keys are read; descending order keeps their old values.\n\
    \            const U last=n_/square;\n            for (U i=1;i<=high_ && i<=last;++i)\n\
    \                sum_[i-1]=sum_[i-1]+contribution(n_/i,i);\n            for (U\
    \ v=root_;v>=square;--v)\n                sum_[total-v]=sum_[total-v]+contribution(v,0);\n\
    \        }\n        for (auto& x:sum_) x=x+one;\n    }\n\n    Size size() const\
    \ { return sum_.size(); }\n\n    U quotient_at(Size i) const {\n        if (i>=size())\
    \ throw std::out_of_range(\"multiplicative floor table index out of range\");\n\
    \        return i<high_ ? n_/(i+1) : high_+root_-i;\n    }\n\n    T at(U v) const\
    \ {\n        if (v==0) return zero_;\n        if (v<=root_) return sum_[high_+root_-v];\n\
    \        const U i=n_/v;\n        if (i==0 || i>high_ || n_/i!=v)\n          \
    \  throw std::out_of_range(\"value is not a multiplicative floor table quotient\"\
    );\n        return sum_[i-1];\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/MultiplicativeFloorTable.hpp
  requiredBy:
  - tests/multiplicative_floor_table.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/sum_of_multiplicative_function.test.cpp
documentation_of: daily/math/MultiplicativeFloorTable.hpp
layout: document
title: "\u4E57\u6CD5\u7684\u95A2\u6570\u306E\u5546\u5217\u7D2F\u7A4D\u548C"
---

## 問題

整数 $N\ge0$ と乗法的関数 $f$ に対して、相異なる正の商 $v=\lfloor N/i\rfloor$ ごとに $\sum_{m=1}^{v} f(m)$ を求める。
乗法性が必要なのは互いに素な引数同士だけです。素数冪の値は自由に指定できます。

## API

- `MultiplicativeFloorTable<T>(N, zero, one, prime_power, prime_prefix, max_entries)`：
  `prime_power(p,e,power)` は f(p^e)（`power=p^e`）、
  `prime_prefix(v)` は v 以下の素数 p についての Σf(p) を返します。
  f(1)=`one` とします。係数型は可換環で、割り算や逆元は不要です。
  N・商・素数冪は符号なし64ビット。商数の上限は既定で400万、
  上限超過は `length_error`。N=0 の表は空です。
- `size()`：表の件数。`quotient_at(i)`：0始まり・降順の第 i の商。
  添字の範囲外は `std::out_of_range`。
- `at(v)`：1から v までの累積和。`at(0)` は `zero`。
  0でも表の商でもない $v$ は `std::out_of_range`。
  `prime_prefix` の計算はライブラリが行うのではなく、呼び出し側で用意します。両コールバックの $p$ について `prime_power(p,1,p)` と `prime_prefix` の項が同じ重みを表す必要があります。

先に素数だけの和を並べ、最小素因子を大きい方から順に加えます。
素数冪と、より大きな素因子だけを持つ余因子を組み合わせるので、各合成数は1回だけ加わります。
コールバックの内部計算を除き、前処理は O(N^(3/4)) 回以下の環演算、
領域は O(√N)、参照は O(1) です。

```cpp
#include <cassert>
#include <cstdint>
#include "daily/math/MultiplicativeFloorTable.hpp"

int main() {
    using U = std::uint64_t;
    // f(n) = number of divisors, so f(p^e) = e+1 and f(p) = 2.
    const eez::daily::MultiplicativeFloorTable<int> table(
        10, 0, 1, [](U, U e, U) { return int(e)+1; },
        [](U x) { return 2*((x>=2)+(x>=3)+(x>=5)+(x>=7)); });
    assert(table.at(10) == 27 && table.at(5) == 10);
}
```

素数上で同じ値をとる完全乗法的な重みが用意できる場合は、同じ $N$ の
[`PrimeFloorTable`](https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html) を作り、`prime_prefix(v)` に `table.at(v)` を渡せます。
このとき完全乗法性を課すのは `PrimeFloorTable` 側の補助重みだけで、`prime_power` 側には課しません。

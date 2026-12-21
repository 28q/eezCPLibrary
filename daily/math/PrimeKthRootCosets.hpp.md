---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/prime_kth_root_cosets.cpp
    title: tests/prime_kth_root_cosets.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/kth_root_mod.test.cpp
    title: verify/verify-yosupo-math/kth_root_mod.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PrimeKthRootCosets.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeKthRootCosets.hpp
  bundledCode: "#line 2 \"daily/math/PrimeKthRootCosets.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeKthRootCosets.hpp.html\n\
    // Compressed exact k-th-root solution sets in a 64-bit prime field.\n\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n#line 2 \"daily/math/Factor64.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/Factor64.hpp.html\n#line 4\
    \ \"daily/math/Factor64.hpp\"\n#include <array>\n#include <bit>\n#include <cstddef>\n\
    #line 11 \"daily/math/Factor64.hpp\"\n\nnamespace eez::daily {\n\nnamespace factor64_detail\
    \ {\nusing U = std::uint64_t;\ninline constexpr std::array<U, 12> bases{2, 3,\
    \ 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};\ninline constexpr U default_seed = 0xabcdef9286147339ULL;\n\
    \ninline U mul(U a, U b, U n) { return static_cast<U>(__uint128_t(a) * b % n);\
    \ }\n\ninline U pow(U a, U b, U n) {\n    U r = 1;\n    for (; b; b >>= 1, a =\
    \ mul(a, a, n))\n        if (b & 1) r = mul(r, a, n);\n    return r;\n}\n\ninline\
    \ U random(U& s) {\n    U z = (s += 0x9e3779b97f4a7c15ULL);\n    z = (z ^ (z >>\
    \ 30)) * 0xbf58476d1ce4e5b9ULL;\n    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;\n\
    \    return z ^ (z >> 31);\n}\n\ninline U difference(U a, U b) { return a < b\
    \ ? b - a : a - b; }\n\ninline U split(U n, U& state) {\n    constexpr U batch\
    \ = 128, limit = U(1) << 19;\n    for (;;) {\n        const U c = 1 + random(state)\
    \ % (n - 1);\n        U y = 1 + random(state) % (n - 1);\n        const auto step\
    \ = [&](U x) {\n            const U z = mul(x, x, n);\n            return z <\
    \ n - c ? z + c : z - (n - c);\n        };\n        U g = 1, x = 0, last = 0,\
    \ len = 0;\n        for (U r = 1; r <= limit && g == 1; r *= 2) {\n          \
    \  x = y;\n            for (U i = 0; i < r; ++i) y = step(y);\n            for\
    \ (U i = 0; i < r && g == 1; i += len) {\n                last = y;\n        \
    \        len = std::min(batch, r - i);\n                U product = 1;\n     \
    \           for (U j = 0; j < len; ++j) {\n                    y = step(y);\n\
    \                    product = mul(product, difference(x, y), n);\n          \
    \      }\n                g = std::gcd(product, n);\n            }\n        }\n\
    \        if (g == n) {\n            for (U j = 0; j < len; ++j) {\n          \
    \      last = step(last);\n                g = std::gcd(difference(x, last), n);\n\
    \                if (g > 1 && g < n) return g;\n            }\n        } else\
    \ if (g > 1) return g;\n    }\n}\n\n} // namespace factor64_detail\n\ninline bool\
    \ is_prime_64(std::uint64_t n) {\n    using namespace factor64_detail;\n    if\
    \ (n < 2) return false;\n    for (U p : bases) if (n % p == 0) return n == p;\n\
    \    const int s = std::countr_zero(n - 1);\n    const U d = (n - 1) >> s;\n \
    \   for (U a : bases) {\n        U x = pow(a, d, n);\n        if (x == 1 || x\
    \ == n - 1) continue;\n        for (int k = 1; k < s && x != n - 1; ++k) x = mul(x,\
    \ x, n);\n        if (x != n - 1) return false;\n    }\n    return true;\n}\n\n\
    inline std::vector<std::uint64_t> factorize_64(\n    std::uint64_t n, std::uint64_t\
    \ seed = factor64_detail::default_seed) {\n    using namespace factor64_detail;\n\
    \    if (!n) throw std::invalid_argument(\"zero has no finite prime factorization\"\
    );\n    U state = seed ^ n;\n    std::vector<U> factors;\n    for (U p : bases)\n\
    \        for (; n % p == 0; n /= p) factors.push_back(p);\n    const auto visit\
    \ = [&](const auto& self, U x) -> void {\n        if (x == 1) return;\n      \
    \  if (is_prime_64(x)) { factors.push_back(x); return; }\n        const U d =\
    \ split(x, state);\n        self(self, d);\n        self(self, x / d);\n    };\n\
    \    visit(visit, n);\n    std::sort(factors.begin(), factors.end());\n    return\
    \ factors;\n}\n\ninline std::vector<std::uint64_t> divisors_64(\n    std::uint64_t\
    \ n, std::uint64_t seed = factor64_detail::default_seed) {\n    const auto p =\
    \ factorize_64(n, seed);\n    std::vector<std::uint64_t> result{1};\n    for (std::size_t\
    \ l = 0, r; l < p.size(); l = r) {\n        r = l;\n        const std::size_t\
    \ old = result.size();\n        std::uint64_t power = 1;\n        for (; r < p.size()\
    \ && p[r] == p[l]; ++r) {\n            power *= p[l];\n            for (std::size_t\
    \ j = 0; j < old; ++j) {\n                const auto d = result[j] * power; //\
    \ A divisor of n.\n                result.push_back(d);\n            }\n     \
    \   }\n    }\n    std::sort(result.begin(), result.end());\n    return result;\n\
    }\n} // namespace eez::daily\n#line 13 \"daily/math/PrimeKthRootCosets.hpp\"\n\
    \nnamespace eez::daily {\n\nclass PrimeKthRootCosets {\npublic:\n    using Word=std::uint64_t;\n\
    \n    class Coset {\n        friend class PrimeKthRootCosets;\n        Word p_,\
    \ rep_, step_, count_;\n        bool all_;\n        Coset(Word p,Word rep,Word\
    \ step,Word count,bool all=false)\n            : p_(p),rep_(rep),step_(step),count_(count),all_(all)\
    \ {}\n\n    public:\n        Word representative() const { return rep_; }\n  \
    \      Word step() const { return step_; }\n        Word count() const { return\
    \ count_; }\n        bool all_residues() const { return all_; }\n        [[nodiscard]]\
    \ std::optional<Word> at(Word i) const {\n            if (i>=count_) return std::nullopt;\n\
    \            if (all_) return i;\n            return mul(rep_,power(step_,i,p_),p_);\n\
    \        }\n    };\n\n    explicit PrimeKthRootCosets(Word prime) : p_(prime)\
    \ {\n        if (!is_prime_64(prime)) throw std::invalid_argument(\"k-th root\
    \ modulus must be prime\");\n        const Word order=p_-1;\n        const auto\
    \ factors=factorize_64(order);\n        for (std::size_t i=0;i<factors.size();)\
    \ {\n            const Word ell=factors[i];\n            Word q=1;\n         \
    \   do { q*=ell; } while (++i<factors.size() && factors[i]==ell);\n          \
    \  const Word other=order/q;\n            parts_.push_back({ell,q,other*inverse(other%q,q)});\n\
    \        }\n\n        if (p_==2) return;\n        for (g_=2;g_<p_;++g_) {\n  \
    \          bool primitive=true;\n            for (const auto& part:parts_)\n \
    \               if (power(g_,order/part.ell,p_)==1) { primitive=false; break;\
    \ }\n            if (primitive) return;\n        }\n        throw std::logic_error(\"\
    no primitive root found in prime field\");\n    }\n\n    Word modulus() const\
    \ { return p_; }\n\n    [[nodiscard]] std::optional<Coset> roots(Word k,Word a)\
    \ const {\n        a%=p_;\n        if (k==0) {\n            if (a!=1) return std::nullopt;\n\
    \            return Coset(p_,0,1,p_,true);\n        }\n        if (a==0) return\
    \ Coset(p_,0,1,1);\n        const Word order=p_-1, d=std::gcd(k,order);\n    \
    \    if (power(a,order/d,p_)!=1) return std::nullopt;\n        Word root=1;\n\
    \        for (const auto& [ell,q,projector]:parts_) {\n            const Word\
    \ f=std::gcd(k,q);\n            if (f==q) continue;\n            const Word target=power(a,projector,p_);\n\
    \            if (f==1) {\n                root=mul(root,power(target,inverse(k%q,q),p_),p_);\n\
    \            } else if (target!=1) {\n                const Word Q=q/f, h=power(g_,order/q,p_),\
    \ z=power(h,f,p_);\n                const Word log=prime_power_log(target,z,Q,ell);\n\
    \                const Word exp=mul(log,inverse((k/f)%Q,Q),Q);\n             \
    \   root=mul(root,power(h,exp,p_),p_);\n            }\n        }\n        return\
    \ Coset(p_,root,power(g_,order/d,p_),d);\n    }\n\nprivate:\n    using Wide=__uint128_t;\n\
    \    struct Part { Word ell,q,projector; };\n    Word p_, g_=1;\n    std::vector<Part>\
    \ parts_;\n\n    static Word mul(Word a,Word b,Word m) { return Word(Wide(a)*b%m);\
    \ }\n\n    static Word power(Word a,Word n,Word m) {\n        Word r=1;\n    \
    \    while (n) {\n            if (n&1) r=mul(r,a,m);\n            n>>=1;\n   \
    \         if (n) a=mul(a,a,m);\n        }\n        return r;\n    }\n\n    static\
    \ Word inverse(Word a,Word m) {\n        Word r=m,s=a,u=0,v=1;\n        while\
    \ (s) {\n            const Word w=mul(r/s,v,m);\n            const Word next=u>=w\
    \ ? u-w : m-(w-u);\n            r%=s;\n            std::swap(r,s);\n         \
    \   u=v;\n            v=next;\n        }\n        return u;\n    }\n\n    Word\
    \ prime_power_log(Word target,Word z,Word Q,Word ell) const {\n        // Mixed\
    \ case only: ell^2 <= q <= p-1, hence width <= 65536.\n        Word lo=0,hi=65536;\n\
    \        while (hi-lo>1) {\n            const Word mid=lo+(hi-lo)/2;\n       \
    \     if (mid*mid>=ell) hi=mid;\n            else lo=mid;\n        }\n       \
    \ const Word width=hi, gamma=power(z,Q/ell,p_);\n        std::vector<std::pair<Word,Word>>\
    \ baby;\n        baby.reserve(width);\n        Word v=1;\n        for (Word j=0;j<width;++j)\
    \ {\n            baby.emplace_back(v,j);\n            v=mul(v,gamma,p_);\n   \
    \     }\n        std::sort(baby.begin(),baby.end());\n        const Word giant=power(gamma,ell-(width%ell),p_);\n\
    \        const auto digit=[&](Word x) {\n            for (Word b=0;b*width<ell;++b,x=mul(x,giant,p_))\
    \ {\n                const auto it=std::lower_bound(baby.begin(),baby.end(),std::pair<Word,Word>{x,0});\n\
    \                if (it!=baby.end() && it->first==x && b*width+it->second<ell)\n\
    \                    return b*width+it->second;\n            }\n            throw\
    \ std::logic_error(\"missing discrete-log digit in k-th root\");\n        };\n\
    \n        Word result=0;\n        for (Word place=1;place<Q;place*=ell) {\n  \
    \          const Word a=digit(power(target,Q/(place*ell),p_))*place;\n       \
    \     result+=a;\n            if (a) target=mul(target,power(z,Q-a,p_),p_);\n\
    \        }\n        if (target!=1) throw std::logic_error(\"incorrect discrete-log\
    \ lift in k-th root\");\n        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeKthRootCosets.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PrimeKthRootCosets.hpp.html\n\
    // Compressed exact k-th-root solution sets in a 64-bit prime field.\n\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n#include \"Factor64.hpp\"\
    \n\nnamespace eez::daily {\n\nclass PrimeKthRootCosets {\npublic:\n    using Word=std::uint64_t;\n\
    \n    class Coset {\n        friend class PrimeKthRootCosets;\n        Word p_,\
    \ rep_, step_, count_;\n        bool all_;\n        Coset(Word p,Word rep,Word\
    \ step,Word count,bool all=false)\n            : p_(p),rep_(rep),step_(step),count_(count),all_(all)\
    \ {}\n\n    public:\n        Word representative() const { return rep_; }\n  \
    \      Word step() const { return step_; }\n        Word count() const { return\
    \ count_; }\n        bool all_residues() const { return all_; }\n        [[nodiscard]]\
    \ std::optional<Word> at(Word i) const {\n            if (i>=count_) return std::nullopt;\n\
    \            if (all_) return i;\n            return mul(rep_,power(step_,i,p_),p_);\n\
    \        }\n    };\n\n    explicit PrimeKthRootCosets(Word prime) : p_(prime)\
    \ {\n        if (!is_prime_64(prime)) throw std::invalid_argument(\"k-th root\
    \ modulus must be prime\");\n        const Word order=p_-1;\n        const auto\
    \ factors=factorize_64(order);\n        for (std::size_t i=0;i<factors.size();)\
    \ {\n            const Word ell=factors[i];\n            Word q=1;\n         \
    \   do { q*=ell; } while (++i<factors.size() && factors[i]==ell);\n          \
    \  const Word other=order/q;\n            parts_.push_back({ell,q,other*inverse(other%q,q)});\n\
    \        }\n\n        if (p_==2) return;\n        for (g_=2;g_<p_;++g_) {\n  \
    \          bool primitive=true;\n            for (const auto& part:parts_)\n \
    \               if (power(g_,order/part.ell,p_)==1) { primitive=false; break;\
    \ }\n            if (primitive) return;\n        }\n        throw std::logic_error(\"\
    no primitive root found in prime field\");\n    }\n\n    Word modulus() const\
    \ { return p_; }\n\n    [[nodiscard]] std::optional<Coset> roots(Word k,Word a)\
    \ const {\n        a%=p_;\n        if (k==0) {\n            if (a!=1) return std::nullopt;\n\
    \            return Coset(p_,0,1,p_,true);\n        }\n        if (a==0) return\
    \ Coset(p_,0,1,1);\n        const Word order=p_-1, d=std::gcd(k,order);\n    \
    \    if (power(a,order/d,p_)!=1) return std::nullopt;\n        Word root=1;\n\
    \        for (const auto& [ell,q,projector]:parts_) {\n            const Word\
    \ f=std::gcd(k,q);\n            if (f==q) continue;\n            const Word target=power(a,projector,p_);\n\
    \            if (f==1) {\n                root=mul(root,power(target,inverse(k%q,q),p_),p_);\n\
    \            } else if (target!=1) {\n                const Word Q=q/f, h=power(g_,order/q,p_),\
    \ z=power(h,f,p_);\n                const Word log=prime_power_log(target,z,Q,ell);\n\
    \                const Word exp=mul(log,inverse((k/f)%Q,Q),Q);\n             \
    \   root=mul(root,power(h,exp,p_),p_);\n            }\n        }\n        return\
    \ Coset(p_,root,power(g_,order/d,p_),d);\n    }\n\nprivate:\n    using Wide=__uint128_t;\n\
    \    struct Part { Word ell,q,projector; };\n    Word p_, g_=1;\n    std::vector<Part>\
    \ parts_;\n\n    static Word mul(Word a,Word b,Word m) { return Word(Wide(a)*b%m);\
    \ }\n\n    static Word power(Word a,Word n,Word m) {\n        Word r=1;\n    \
    \    while (n) {\n            if (n&1) r=mul(r,a,m);\n            n>>=1;\n   \
    \         if (n) a=mul(a,a,m);\n        }\n        return r;\n    }\n\n    static\
    \ Word inverse(Word a,Word m) {\n        Word r=m,s=a,u=0,v=1;\n        while\
    \ (s) {\n            const Word w=mul(r/s,v,m);\n            const Word next=u>=w\
    \ ? u-w : m-(w-u);\n            r%=s;\n            std::swap(r,s);\n         \
    \   u=v;\n            v=next;\n        }\n        return u;\n    }\n\n    Word\
    \ prime_power_log(Word target,Word z,Word Q,Word ell) const {\n        // Mixed\
    \ case only: ell^2 <= q <= p-1, hence width <= 65536.\n        Word lo=0,hi=65536;\n\
    \        while (hi-lo>1) {\n            const Word mid=lo+(hi-lo)/2;\n       \
    \     if (mid*mid>=ell) hi=mid;\n            else lo=mid;\n        }\n       \
    \ const Word width=hi, gamma=power(z,Q/ell,p_);\n        std::vector<std::pair<Word,Word>>\
    \ baby;\n        baby.reserve(width);\n        Word v=1;\n        for (Word j=0;j<width;++j)\
    \ {\n            baby.emplace_back(v,j);\n            v=mul(v,gamma,p_);\n   \
    \     }\n        std::sort(baby.begin(),baby.end());\n        const Word giant=power(gamma,ell-(width%ell),p_);\n\
    \        const auto digit=[&](Word x) {\n            for (Word b=0;b*width<ell;++b,x=mul(x,giant,p_))\
    \ {\n                const auto it=std::lower_bound(baby.begin(),baby.end(),std::pair<Word,Word>{x,0});\n\
    \                if (it!=baby.end() && it->first==x && b*width+it->second<ell)\n\
    \                    return b*width+it->second;\n            }\n            throw\
    \ std::logic_error(\"missing discrete-log digit in k-th root\");\n        };\n\
    \n        Word result=0;\n        for (Word place=1;place<Q;place*=ell) {\n  \
    \          const Word a=digit(power(target,Q/(place*ell),p_))*place;\n       \
    \     result+=a;\n            if (a) target=mul(target,power(z,Q-a,p_),p_);\n\
    \        }\n        if (target!=1) throw std::logic_error(\"incorrect discrete-log\
    \ lift in k-th root\");\n        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/Factor64.hpp
  isVerificationFile: false
  path: daily/math/PrimeKthRootCosets.hpp
  requiredBy:
  - tests/prime_kth_root_cosets.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/kth_root_mod.test.cpp
documentation_of: daily/math/PrimeKthRootCosets.hpp
layout: document
title: "\u7D20\u6570\u6CD5\u306E k \u4E57\u6839\u96C6\u5408"
---

## 問題

素数 $p$、非負整数 $k,a$ に対して、$x^k\equiv a\pmod p$ を満たす全剰余を列挙せずに表す。入力と剰余は符号なし64ビット。

## API

- `PrimeKthRootCosets(p)`：法 p を固定します。素数でなければ `invalid_argument`。
  p−1 の素因数分解と原始根の探索を行います。`modulus()` は p を返します。
- `roots(k,a)`：a を p で正規化し、解なしなら `nullopt`。
  解があれば `Coset` から `representative()`、`step()`、`count()` を取得できます。
  `at(i)` は0始まりの i 番目の解（範囲外なら `nullopt`）です。
  通常は `representative() * step()^i mod p` の順で、値の昇順ではありません。
- `0^0=1` とします。k=0 かつ a=1 の全剰余解なら
  `all_residues()` が真で、`at(i)=i` です。この場合に乗法ステップは使いません。
  $k>0$ かつ $a\equiv0$ では0だけが解。$a\not\equiv0$ なら非零解は存在する場合にちょうど $\gcd(k,p-1)$ 個。

p−1 の互いに素な素数冪ごとに解を求めて合成します。
指数 k と互いに素な成分はべき乗だけで解けます。そうでない成分で
`1 < gcd(k,ℓ^e) < ℓ^e` のときだけ Pohlig–Hellman 法で ℓ 進の桁を求めます。
桁探索表の構築を含む上界は1桁あたり $O(\sqrt{\ell}\log\ell+\log p)$ 回の演算、作業領域 $O(\sqrt{\ell})$。
混合する成分は ℓ²≤p−1 なので、各桁で共有する探索表は高々65,536件です。
その他の成分はそれぞれ O(log p)、`at(i)` は通常 $O(1+\log(i+1))$ 回の演算、範囲外や全剰余の場合は定数時間。
前処理時間は `Factor64` の素因数分解と、原始根の探索で試した候補数にも依存します。
解の個数に比例する割り当てはありません。

```cpp
#include <cassert>
#include "daily/math/PrimeKthRootCosets.hpp"

int main() {
    const eez::daily::PrimeKthRootCosets plan(13);
    const auto roots = plan.roots(2,4);
    assert(roots && roots->count() == 2);
    const auto x = *roots->at(1);
    assert(x*x % 13 == 4);
}
```

Library Checker の [Kth Root (Mod)](https://judge.yosupo.jp/problem/kth_root_mod) は
解の有無と代表元を検証します。解集合全体は別の全列挙テストでも比較しています。

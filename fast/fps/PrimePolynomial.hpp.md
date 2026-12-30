---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/prime_polynomial.cpp
    title: tests/prime_polynomial.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-factorization-of-polynomials.test.cpp
    title: verify/verify-yosupo-fps/yosupo-factorization-of-polynomials.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/PrimePolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/PrimePolynomial.hpp
  bundledCode: "#line 2 \"fast/fps/PrimePolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/PrimePolynomial.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <random>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n// Runtime prime field. Monic inputs and factors, low coefficients first.\n\
    // Only discovery of equal-degree splits is randomized; verification is exact.\n\
    class PrimePolynomial {\npublic:\n    using Poly = std::vector<int>;\n    struct\
    \ Factor { Poly factor; int multiplicity; };\n\nprivate:\n    int p_;\n    using\
    \ I = std::int64_t;\n    static int deg(const Poly& f) { return int(f.size())\
    \ - 1; }\n    static void trim(Poly& f) {\n        while (!f.empty() && !f.back())\
    \ f.pop_back();\n    }\n    bool valid(const Poly& f) const {\n        return\
    \ !f.empty() && f.size() <= 4097 && f.back() == 1 &&\n               std::all_of(f.begin(),\
    \ f.end(), [&](int x){ return 0 <= x && x < p_; });\n    }\n    void check(const\
    \ Poly& f) const {\n        if (f.size() > 4097) throw std::length_error(\"polynomial\
    \ degree\");\n        if (!valid(f)) throw std::invalid_argument(\"expected a\
    \ monic prime-field polynomial\");\n    }\n    int sub(int x, int y) const { return\
    \ x < y ? x + (p_ - y) : x - y; }\n    int mul(int x, int y) const { return int(I(x)*y\
    \ % p_); }\n    Poly monic(Poly f) const {\n        if (f.empty() || f.back()\
    \ == 1) return f;\n        int x = f.back(), scale = 1;\n        for (int k =\
    \ p_-2; k; k /= 2, x = mul(x,x))\n            if (k & 1) scale = mul(scale,x);\n\
    \        for (int& c : f) c = mul(c,scale);\n        return f;\n    }\n    //\
    \ g is monic and nonzero. The quotient is requested only for exact divisions.\n\
    \    Poly divide(Poly a, const Poly& g, bool quotient = false) const {\n     \
    \   int d = deg(g);\n        if (deg(a) < d) return quotient ? Poly{} : std::move(a);\n\
    \        Poly q;\n        if (quotient) q.resize(a.size()-d);\n        for (int\
    \ i = deg(a)-d; i >= 0; --i) {\n            int x = a[i+d];\n            if (quotient)\
    \ q[i] = x;\n            if (x) for (int j = 0; j < d; ++j)\n                a[i+j]\
    \ = sub(a[i+j],mul(x,g[j]));\n        }\n        if (quotient) return q;\n   \
    \     a.resize(d);\n        trim(a);\n        return a;\n    }\n    Poly gcd(Poly\
    \ f, Poly g) const {\n        g = monic(std::move(g));\n        while (!g.empty())\
    \ {\n            Poly r = divide(std::move(f),g);\n            f = std::move(g);\n\
    \            g = monic(std::move(r));\n        }\n        return monic(std::move(f));\n\
    \    }\n    Poly product(const Poly& f, const Poly& g) const {\n        if (f.empty()\
    \ || g.empty()) return {};\n        Poly h(f.size()+g.size()-1);\n        for\
    \ (int i = 0; i <= deg(f); ++i) if (f[i])\n            for (int j = 0; j <= deg(g);\
    \ ++j)\n                h[i+j] = int((h[i+j]+I(f[i])*g[j])%p_);\n        return\
    \ h;\n    }\n    Poly power(Poly a, int k, const Poly& f) const {\n        Poly\
    \ b{1};\n        while (k) {\n            if (k & 1) b = divide(product(b,a),f);\n\
    \            k /= 2;\n            if (k) a = divide(product(a,a),f);\n       \
    \ }\n        return b;\n    }\n    Poly minus_term(Poly a, int j) const {\n  \
    \      if (deg(a) < j) a.resize(j+1);\n        a[j] = sub(a[j],1);\n        trim(a);\n\
    \        return a;\n    }\n\n    // Repeated Frobenius modulo a fixed f is linear\
    \ over F_p.  A table\n    // built before removing factors of f also works on\
    \ a later divisor\n    // after a final projection. Discard the table if the divisor\
    \ halves.\n    Poly frobenius(Poly x, const Poly& f, std::vector<Poly>& table)\
    \ const {\n        int n = deg(f);\n        if (n < 24 || p_ < 257) return power(std::move(x),p_,f);\n\
    \        if (table.empty() || int(table.size()) > 2*n) {\n            table.clear();\n\
    \            table.emplace_back(n,0);\n            table[0][0] = 1;\n        \
    \    Poly b = power({0,1},p_,f);\n            table.push_back(b);\n          \
    \  for (int j = 2; j < n; ++j)\n                table.push_back(divide(product(table.back(),b),f));\n\
    \            for (auto& col : table) col.resize(n);\n        }\n        int m\
    \ = int(table.size());\n        std::vector<std::uint64_t> sum(m);\n        for\
    \ (int i = 0; i <= deg(x); ++i) {\n            std::uint64_t coeff = x[i];\n \
    \           for (int j = 0; j < m; ++j) sum[j] += coeff*table[i][j];\n       \
    \     // (p-1) + 4(p-1)^2 < 2^64 for every allowed p.\n            if ((i&3) ==\
    \ 3) for (auto& a : sum) a %= p_;\n        }\n        Poly y(m);\n        for\
    \ (int j = 0; j < m; ++j) y[j] = int(sum[j]%p_);\n        trim(y);\n        if\
    \ (m == n) return y;\n        return divide(std::move(y),f);\n    }\n\n    //\
    \ The trace of a uniform residue is independent and uniform in F_p on\n    //\
    \ each degree-d component, even when p divides d.\n    bool split(const Poly&\
    \ f, int d, int mult, int attempts, std::mt19937_64& rng,\n               std::vector<Factor>&\
    \ out) const {\n        std::uniform_int_distribution<int> draw(0,p_-1);\n   \
    \     std::vector<Poly> stack{f};\n        while (!stack.empty()) {\n        \
    \    Poly a = std::move(stack.back());\n            stack.pop_back();\n      \
    \      int n = deg(a);\n            if (n == d) {\n                out.push_back({std::move(a),mult});\n\
    \                continue;\n            }\n            bool found = false;\n \
    \           for (int trial = 0; trial < attempts; ++trial) {\n               \
    \ Poly x(n), trace(n);\n                for (int& y : x) y = draw(rng);\n    \
    \            trim(x);\n                for (int j = 0; j < d; ++j) {\n       \
    \             if (j) x = power(std::move(x),p_,a);\n                    for (int\
    \ i = 0; i <= deg(x); ++i)\n                        trace[i] = int((I(trace[i])+x[i])%p_);\n\
    \                }\n                trim(trace);\n                if (p_ != 2)\
    \ trace = minus_term(power(std::move(trace),(p_-1)/2,a),0);\n                Poly\
    \ b = gcd(a,std::move(trace));\n                if (deg(b) == 0 || deg(b) == n)\
    \ continue;\n                stack.push_back(divide(std::move(a),b,true));\n \
    \               stack.push_back(std::move(b));\n                found = true;\n\
    \                break;\n            }\n            if (!found) return false;\n\
    \        }\n        return true;\n    }\n    bool distinct(Poly f, int mult, int\
    \ attempts, std::mt19937_64& rng,\n                  std::vector<Factor>& out)\
    \ const {\n        Poly x{0,1};\n        std::vector<Poly> table;\n        for\
    \ (int d = 1; 2*d <= deg(f); ++d) {\n            if (d < 4) x = power(std::move(x),p_,f);\n\
    \            else x = frobenius(std::move(x),f,table);\n            Poly g = gcd(f,minus_term(x,1));\n\
    \            if (deg(g) == 0) continue;\n            if (!split(g,d,mult,attempts,rng,out))\
    \ return false;\n            f = divide(std::move(f),g,true);\n            x =\
    \ divide(std::move(x),f);\n        }\n        if (deg(f) > 0) out.push_back({std::move(f),mult});\n\
    \        return true;\n    }\n\npublic:\n    explicit PrimePolynomial(int prime)\
    \ : p_(prime) {\n        if (p_ < 2) throw std::invalid_argument(\"prime\");\n\
    \        for (int d = 2; I(d)*d <= p_; ++d)\n            if (p_%d == 0) throw\
    \ std::invalid_argument(\"composite modulus\");\n    }\n\n    bool irreducible(const\
    \ Poly& f) const {\n        check(f);\n        int n = deg(f);\n        if (n\
    \ <= 1) return n == 1;\n        std::vector<bool> test(n+1);\n        int r =\
    \ n;\n        for (int d = 2; d*d <= r; ++d) if (r%d == 0) {\n            test[n/d]\
    \ = true;\n            do r /= d; while (r%d == 0);\n        }\n        if (r\
    \ > 1) test[n/r] = true;\n        Poly x{0,1};\n        std::vector<Poly> table;\n\
    \        for (int i = 1; i <= n; ++i) {\n            x = frobenius(std::move(x),f,table);\n\
    \            if (test[i] && deg(gcd(f,minus_term(x,1))) > 0) return false;\n \
    \       }\n        return x == Poly{0,1};\n    }\n\n    // Distinct factors in\
    \ degree then coefficient order. nullopt means only\n    // that the attempt budget\
    \ at one nontrivial split was exhausted.\n    std::optional<std::vector<Factor>>\
    \ factor(const Poly& input,\n            std::uint64_t seed = 0x88642064ca17581bULL,\
    \ int attempts = 64) const {\n        check(input);\n        if (attempts < 0)\
    \ throw std::invalid_argument(\"negative split budget\");\n        std::mt19937_64\
    \ rng(seed);\n        std::vector<Factor> out;\n        Poly f = input;\n    \
    \    int scale = 1;\n        while (deg(f) > 0) {\n            Poly derivative(deg(f));\n\
    \            for (int j = 1; j <= deg(f); ++j) derivative[j-1] = mul(j,f[j]);\n\
    \            trim(derivative);\n            Poly c = gcd(f,std::move(derivative));\n\
    \            Poly w = divide(std::move(f),c,true);\n            for (int i = 1;\
    \ deg(w) > 0; ++i) {\n                Poly y = gcd(w,c);\n                Poly\
    \ z = divide(std::move(w),y,true);\n                if (deg(z) > 0 && !distinct(std::move(z),i*scale,attempts,rng,out))\n\
    \                    return std::nullopt;\n                w = std::move(y);\n\
    \                c = divide(std::move(c),w,true);\n            }\n           \
    \ if (deg(c) == 0) break;\n            // The remaining factors have multiplicities\
    \ divisible by p.\n            f.resize(deg(c)/p_ + 1);\n            for (int\
    \ j = 0; j <= deg(f); ++j) f[j] = c[j*p_];\n            scale *= p_;\n       \
    \ }\n        std::sort(out.begin(),out.end(),[](const Factor& a, const Factor&\
    \ b) {\n            int i = deg(a.factor), j = deg(b.factor);\n            return\
    \ i != j ? i < j : a.factor < b.factor;\n        });\n        return out;\n  \
    \  }\n\n    // Order-independent deterministic check; no use of the random splitter.\n\
    \    bool verify(const Poly& f, const std::vector<Factor>& factors) const {\n\
    \        check(f);\n        if (factors.size() > std::size_t(deg(f))) return false;\n\
    \        Poly left = f;\n        for (std::size_t i = 0; i < factors.size(); ++i)\
    \ {\n            const auto& [a,m] = factors[i];\n            if (!valid(a) ||\
    \ deg(a) == 0 || m <= 0 || m > deg(left)/deg(a))\n                return false;\n\
    \            for (std::size_t j = 0; j < i; ++j)\n                if (a == factors[j].factor)\
    \ return false;\n            if (!irreducible(a)) return false;\n            for\
    \ (int k = 0; k < m; ++k) {\n                if (!divide(left,a).empty()) return\
    \ false;\n                left = divide(std::move(left),a,true);\n           \
    \ }\n        }\n        return deg(left) == 0;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/PrimePolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/PrimePolynomial.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#include <optional>\n#include <random>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    // Runtime prime field. Monic inputs and factors, low coefficients first.\n//\
    \ Only discovery of equal-degree splits is randomized; verification is exact.\n\
    class PrimePolynomial {\npublic:\n    using Poly = std::vector<int>;\n    struct\
    \ Factor { Poly factor; int multiplicity; };\n\nprivate:\n    int p_;\n    using\
    \ I = std::int64_t;\n    static int deg(const Poly& f) { return int(f.size())\
    \ - 1; }\n    static void trim(Poly& f) {\n        while (!f.empty() && !f.back())\
    \ f.pop_back();\n    }\n    bool valid(const Poly& f) const {\n        return\
    \ !f.empty() && f.size() <= 4097 && f.back() == 1 &&\n               std::all_of(f.begin(),\
    \ f.end(), [&](int x){ return 0 <= x && x < p_; });\n    }\n    void check(const\
    \ Poly& f) const {\n        if (f.size() > 4097) throw std::length_error(\"polynomial\
    \ degree\");\n        if (!valid(f)) throw std::invalid_argument(\"expected a\
    \ monic prime-field polynomial\");\n    }\n    int sub(int x, int y) const { return\
    \ x < y ? x + (p_ - y) : x - y; }\n    int mul(int x, int y) const { return int(I(x)*y\
    \ % p_); }\n    Poly monic(Poly f) const {\n        if (f.empty() || f.back()\
    \ == 1) return f;\n        int x = f.back(), scale = 1;\n        for (int k =\
    \ p_-2; k; k /= 2, x = mul(x,x))\n            if (k & 1) scale = mul(scale,x);\n\
    \        for (int& c : f) c = mul(c,scale);\n        return f;\n    }\n    //\
    \ g is monic and nonzero. The quotient is requested only for exact divisions.\n\
    \    Poly divide(Poly a, const Poly& g, bool quotient = false) const {\n     \
    \   int d = deg(g);\n        if (deg(a) < d) return quotient ? Poly{} : std::move(a);\n\
    \        Poly q;\n        if (quotient) q.resize(a.size()-d);\n        for (int\
    \ i = deg(a)-d; i >= 0; --i) {\n            int x = a[i+d];\n            if (quotient)\
    \ q[i] = x;\n            if (x) for (int j = 0; j < d; ++j)\n                a[i+j]\
    \ = sub(a[i+j],mul(x,g[j]));\n        }\n        if (quotient) return q;\n   \
    \     a.resize(d);\n        trim(a);\n        return a;\n    }\n    Poly gcd(Poly\
    \ f, Poly g) const {\n        g = monic(std::move(g));\n        while (!g.empty())\
    \ {\n            Poly r = divide(std::move(f),g);\n            f = std::move(g);\n\
    \            g = monic(std::move(r));\n        }\n        return monic(std::move(f));\n\
    \    }\n    Poly product(const Poly& f, const Poly& g) const {\n        if (f.empty()\
    \ || g.empty()) return {};\n        Poly h(f.size()+g.size()-1);\n        for\
    \ (int i = 0; i <= deg(f); ++i) if (f[i])\n            for (int j = 0; j <= deg(g);\
    \ ++j)\n                h[i+j] = int((h[i+j]+I(f[i])*g[j])%p_);\n        return\
    \ h;\n    }\n    Poly power(Poly a, int k, const Poly& f) const {\n        Poly\
    \ b{1};\n        while (k) {\n            if (k & 1) b = divide(product(b,a),f);\n\
    \            k /= 2;\n            if (k) a = divide(product(a,a),f);\n       \
    \ }\n        return b;\n    }\n    Poly minus_term(Poly a, int j) const {\n  \
    \      if (deg(a) < j) a.resize(j+1);\n        a[j] = sub(a[j],1);\n        trim(a);\n\
    \        return a;\n    }\n\n    // Repeated Frobenius modulo a fixed f is linear\
    \ over F_p.  A table\n    // built before removing factors of f also works on\
    \ a later divisor\n    // after a final projection. Discard the table if the divisor\
    \ halves.\n    Poly frobenius(Poly x, const Poly& f, std::vector<Poly>& table)\
    \ const {\n        int n = deg(f);\n        if (n < 24 || p_ < 257) return power(std::move(x),p_,f);\n\
    \        if (table.empty() || int(table.size()) > 2*n) {\n            table.clear();\n\
    \            table.emplace_back(n,0);\n            table[0][0] = 1;\n        \
    \    Poly b = power({0,1},p_,f);\n            table.push_back(b);\n          \
    \  for (int j = 2; j < n; ++j)\n                table.push_back(divide(product(table.back(),b),f));\n\
    \            for (auto& col : table) col.resize(n);\n        }\n        int m\
    \ = int(table.size());\n        std::vector<std::uint64_t> sum(m);\n        for\
    \ (int i = 0; i <= deg(x); ++i) {\n            std::uint64_t coeff = x[i];\n \
    \           for (int j = 0; j < m; ++j) sum[j] += coeff*table[i][j];\n       \
    \     // (p-1) + 4(p-1)^2 < 2^64 for every allowed p.\n            if ((i&3) ==\
    \ 3) for (auto& a : sum) a %= p_;\n        }\n        Poly y(m);\n        for\
    \ (int j = 0; j < m; ++j) y[j] = int(sum[j]%p_);\n        trim(y);\n        if\
    \ (m == n) return y;\n        return divide(std::move(y),f);\n    }\n\n    //\
    \ The trace of a uniform residue is independent and uniform in F_p on\n    //\
    \ each degree-d component, even when p divides d.\n    bool split(const Poly&\
    \ f, int d, int mult, int attempts, std::mt19937_64& rng,\n               std::vector<Factor>&\
    \ out) const {\n        std::uniform_int_distribution<int> draw(0,p_-1);\n   \
    \     std::vector<Poly> stack{f};\n        while (!stack.empty()) {\n        \
    \    Poly a = std::move(stack.back());\n            stack.pop_back();\n      \
    \      int n = deg(a);\n            if (n == d) {\n                out.push_back({std::move(a),mult});\n\
    \                continue;\n            }\n            bool found = false;\n \
    \           for (int trial = 0; trial < attempts; ++trial) {\n               \
    \ Poly x(n), trace(n);\n                for (int& y : x) y = draw(rng);\n    \
    \            trim(x);\n                for (int j = 0; j < d; ++j) {\n       \
    \             if (j) x = power(std::move(x),p_,a);\n                    for (int\
    \ i = 0; i <= deg(x); ++i)\n                        trace[i] = int((I(trace[i])+x[i])%p_);\n\
    \                }\n                trim(trace);\n                if (p_ != 2)\
    \ trace = minus_term(power(std::move(trace),(p_-1)/2,a),0);\n                Poly\
    \ b = gcd(a,std::move(trace));\n                if (deg(b) == 0 || deg(b) == n)\
    \ continue;\n                stack.push_back(divide(std::move(a),b,true));\n \
    \               stack.push_back(std::move(b));\n                found = true;\n\
    \                break;\n            }\n            if (!found) return false;\n\
    \        }\n        return true;\n    }\n    bool distinct(Poly f, int mult, int\
    \ attempts, std::mt19937_64& rng,\n                  std::vector<Factor>& out)\
    \ const {\n        Poly x{0,1};\n        std::vector<Poly> table;\n        for\
    \ (int d = 1; 2*d <= deg(f); ++d) {\n            if (d < 4) x = power(std::move(x),p_,f);\n\
    \            else x = frobenius(std::move(x),f,table);\n            Poly g = gcd(f,minus_term(x,1));\n\
    \            if (deg(g) == 0) continue;\n            if (!split(g,d,mult,attempts,rng,out))\
    \ return false;\n            f = divide(std::move(f),g,true);\n            x =\
    \ divide(std::move(x),f);\n        }\n        if (deg(f) > 0) out.push_back({std::move(f),mult});\n\
    \        return true;\n    }\n\npublic:\n    explicit PrimePolynomial(int prime)\
    \ : p_(prime) {\n        if (p_ < 2) throw std::invalid_argument(\"prime\");\n\
    \        for (int d = 2; I(d)*d <= p_; ++d)\n            if (p_%d == 0) throw\
    \ std::invalid_argument(\"composite modulus\");\n    }\n\n    bool irreducible(const\
    \ Poly& f) const {\n        check(f);\n        int n = deg(f);\n        if (n\
    \ <= 1) return n == 1;\n        std::vector<bool> test(n+1);\n        int r =\
    \ n;\n        for (int d = 2; d*d <= r; ++d) if (r%d == 0) {\n            test[n/d]\
    \ = true;\n            do r /= d; while (r%d == 0);\n        }\n        if (r\
    \ > 1) test[n/r] = true;\n        Poly x{0,1};\n        std::vector<Poly> table;\n\
    \        for (int i = 1; i <= n; ++i) {\n            x = frobenius(std::move(x),f,table);\n\
    \            if (test[i] && deg(gcd(f,minus_term(x,1))) > 0) return false;\n \
    \       }\n        return x == Poly{0,1};\n    }\n\n    // Distinct factors in\
    \ degree then coefficient order. nullopt means only\n    // that the attempt budget\
    \ at one nontrivial split was exhausted.\n    std::optional<std::vector<Factor>>\
    \ factor(const Poly& input,\n            std::uint64_t seed = 0x88642064ca17581bULL,\
    \ int attempts = 64) const {\n        check(input);\n        if (attempts < 0)\
    \ throw std::invalid_argument(\"negative split budget\");\n        std::mt19937_64\
    \ rng(seed);\n        std::vector<Factor> out;\n        Poly f = input;\n    \
    \    int scale = 1;\n        while (deg(f) > 0) {\n            Poly derivative(deg(f));\n\
    \            for (int j = 1; j <= deg(f); ++j) derivative[j-1] = mul(j,f[j]);\n\
    \            trim(derivative);\n            Poly c = gcd(f,std::move(derivative));\n\
    \            Poly w = divide(std::move(f),c,true);\n            for (int i = 1;\
    \ deg(w) > 0; ++i) {\n                Poly y = gcd(w,c);\n                Poly\
    \ z = divide(std::move(w),y,true);\n                if (deg(z) > 0 && !distinct(std::move(z),i*scale,attempts,rng,out))\n\
    \                    return std::nullopt;\n                w = std::move(y);\n\
    \                c = divide(std::move(c),w,true);\n            }\n           \
    \ if (deg(c) == 0) break;\n            // The remaining factors have multiplicities\
    \ divisible by p.\n            f.resize(deg(c)/p_ + 1);\n            for (int\
    \ j = 0; j <= deg(f); ++j) f[j] = c[j*p_];\n            scale *= p_;\n       \
    \ }\n        std::sort(out.begin(),out.end(),[](const Factor& a, const Factor&\
    \ b) {\n            int i = deg(a.factor), j = deg(b.factor);\n            return\
    \ i != j ? i < j : a.factor < b.factor;\n        });\n        return out;\n  \
    \  }\n\n    // Order-independent deterministic check; no use of the random splitter.\n\
    \    bool verify(const Poly& f, const std::vector<Factor>& factors) const {\n\
    \        check(f);\n        if (factors.size() > std::size_t(deg(f))) return false;\n\
    \        Poly left = f;\n        for (std::size_t i = 0; i < factors.size(); ++i)\
    \ {\n            const auto& [a,m] = factors[i];\n            if (!valid(a) ||\
    \ deg(a) == 0 || m <= 0 || m > deg(left)/deg(a))\n                return false;\n\
    \            for (std::size_t j = 0; j < i; ++j)\n                if (a == factors[j].factor)\
    \ return false;\n            if (!irreducible(a)) return false;\n            for\
    \ (int k = 0; k < m; ++k) {\n                if (!divide(left,a).empty()) return\
    \ false;\n                left = divide(std::move(left),a,true);\n           \
    \ }\n        }\n        return deg(left) == 0;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/PrimePolynomial.hpp
  requiredBy:
  - tests/prime_polynomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-factorization-of-polynomials.test.cpp
documentation_of: fast/fps/PrimePolynomial.hpp
layout: document
title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u65E2\u7D04\u5224\u5B9A\u30FB\
  \u56E0\u6570\u5206\u89E3"
---

実行時に指定する素数法で、モニック多項式を重複度付きで既約因子分解する。既約判定と、与えられた分解の決定的検証も使える。

## API

`eez::fast::PrimePolynomial(p)`。試し割りで $$2\le p\le\texttt{INT_MAX}$$ の素数であることを確認する。多項式は `Poly=std::vector<int>`、定数項から順に $$[0,p)$$ の正規化係数を並べ、最高次係数は 1。次数 4096 は**表現上の上限**であり、その次数での実用時間は保証しない。零多項式、負の試行上限、不正な係数、非モニック入力は `std::invalid_argument`。次数上限の超過は `std::length_error`。

- `factor(f,seed=0x88642064ca17581bULL,attempts=64)`: 相異なる `Factor{factor,multiplicity}` の配列を次数、次に係数の辞書順で返す。1 の分解は空配列。乱数種は分割候補にだけ使い、各非自明分割に最大 `attempts` 回を割り当てる。見つからなければ `std::nullopt`（部分結果を返さない）。予算0でも乱数分割を要しない入力なら成功し得る。
- `irreducible(f)`: Rabin の既約判定。1 は false。
- `verify(f,factors)`: 各因子の正の重複度、既約性、相異性、積の一致を決定的に確認する。因子の順序は問わない。分解候補が不正なら `false`、元の多項式 `f` が不正なら上記の例外。検証は乱数も分解の成否も使わない。

```cpp
#include "fast/fps/PrimePolynomial.hpp"
#include <cassert>
int main(){
    eez::fast::PrimePolynomial p(2);
    std::vector<int> f{1,0,1,0,1}; // (1+x+x^2)^2
    auto result=p.factor(f);
    assert(result && result->size()==1 && result->front().multiplicity==2);
    assert(p.verify(f,*result) && p.irreducible({1,1,1}));
}
```

## 仕組み

微分との gcd で重複度の異なる平方因子なし部分を取り出す。残った微分 0 の部分は全ての指数が $$p$$ の倍数で、素体では係数の $$p$$ 乗根は同じ値。指数を $$p$$ で割って続け、最終の重複度に $$p$$ を掛け戻す。

平方因子なしになった部分は、$$x^{p^d}-x$$ との gcd を $$d$$ の昇順に取って同次数の因子群へ分ける。各群を割るには乱数多項式を取り、各既約因子の剰余体から素体への trace を求める。理想的な独立一様乱数なら、中国剰余定理と全射の trace により、成分ごとの値が独立に素体を一様に動く。実装は固定種からの擬似乱数なので、種を固定しても無条件に分割が成功する保証はない。標数 2 では trace 自体、奇素数では平方剰余の指示式から gcd で群を分割する。各分割を正確な多項式割り算で追うため、乱数で誤った因子を受理しない。

同じ剰余環で $$p$$ 乗を繰り返すとき、$$x^{ip}$$ の剰余を列に持つ Frobenius 行列を用意する。$$p$$ 乗は素体上で線形なので、以降は係数との行列積になる。分母から因子を除いた後も、旧剰余環から新しい因子部分への射影は $$p$$ 乗と交換する。半分未満になるまで旧表を使い、結果だけ新しい分母で割る。小次数・小素数では二分累乗に戻し、次数分離の早い段階は表を作らない。各行列積は 4 積ごとに剰余を取り、$$(p-1)+4(p-1)^2<2^{64}$$ なので符号なし 64 bit で保持できる。Rabin 判定は次数 $$n$$ の素因数 $$q$$ ごとに $$\gcd(f,x^{p^{n/q}}-x)=1$$ を調べ、最後に $$x^{p^n}\equiv x$$ を確認する。

素数確認 $$O(\sqrt p)$$。次数 $$n$$ の素朴な積・剰余は $$O(n^2)$$。次数分離・既約性検査は保守的に $$O(n^3\log p)$$。分割一試行の費用は同次数 $$d$$、節サイズ $$s$$ で $$O(ds^2\log p)$$。成功した分割では子サイズ $$a,b\ge d$$ なので $$ds^2\le s^3-a^3-b^3$$。分割木で望遠和になり、上限 $$A$$ を含め全体では $$O((A+1)n^3\log p)$$ の保守的上界（失敗節の費用も含む）。作業領域は Frobenius 表を含め $$O(n^2)$$。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。法 998244353 の乱数 200 次×3 は表あり 0.485 秒、二分累乗のみ 2.086 秒。決定的検証は 0.128 秒対 3.236 秒。ランダムな 500 次を一問ずつでは表あり分解 1.848 秒、検証 0.485 秒（約 3.4 MiB）。二分累乗のみは一例で 13.60 秒＋7.92 秒、別試行は 30 秒の上限に到達したため中央値は取っていない。200 個の線形因子を持つ入力×3 は 0.132 秒対 0.102 秒で差があるが、次数分離は表の作成前に終わるので、ここでの差を最適化の効果とみなさない。

標数 2 の 8 次×1,000 では 1.87 ms 対、直接の因子列挙 1.52 ms（直接が有利）。法 5 の 12 次×40 では 0.502 ms 対 22.5 ms。標数 2 の重複度が大きい 2,000 次×2 は基準実装で分解 0.960 ms、検証 5.75 ms。

[Library Checker: Factorization of Polynomials](https://judge.yosupo.jp/problem/factorization_of_polynomials) の 67 ケースをローカルで照合。独立検証では 4,250 件を因子列挙と比較し、さらに 72 件で最適化版と基準版を照合した（法 `INT_MAX` を含む）。同梱テストでは 1,500 件をモニック因子の列挙で照合する。乱数種と試行上限付きの公式結果は、一般入力で不明を返さない保証ではない。

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/RookPolynomial.hpp
    title: "Rook \u591A\u9805\u5F0F\uFF08\u884C\u30FB\u5217\u3092\u5171\u6709\u3057\
      \u306A\u3044\u30BB\u30EB\u9078\u629E\u306E\u500B\u6570\u5225\u91CD\u307F\u548C\
      \uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/math/ModInt.hpp
    title: "\u56FA\u5B9A\u6CD5\u306E\u5270\u4F59\u578B"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/RookPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/RookPolynomial.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Coefficient k is the total product of weights over placements of k nonattacking\
    \ rooks.\n// Semiring multiplication must be commutative (the board may be transposed).\n\
    template<class Weight>\nstd::vector<Weight> rook_polynomial(std::span<const Weight>\
    \ board,std::size_t rows,\n                                    std::size_t cols,std::size_t\
    \ max_states=1048576) {\n    if (cols&&rows>std::numeric_limits<std::size_t>::max()/cols)\n\
    \        throw std::length_error(\"rook board size\");\n    if (board.size()!=rows*cols)\
    \ throw std::invalid_argument(\"rook board shape\");\n    const auto width=std::min(rows,cols),height=std::max(rows,cols);\n\
    \    if (!width) return {Weight{1}};\n    if (width>=std::numeric_limits<std::size_t>::digits)\n\
    \        throw std::length_error(\"rook board mask width\");\n    const auto states=std::size_t{1}<<width,full=states-1;\n\
    \    if (states>max_states) throw std::length_error(\"rook state budget\");\n\
    \    const bool transpose=rows<cols;\n    std::vector<Weight> dp(states),row(width);\n\
    \    dp[0]=Weight{1};\n    for (std::size_t r=0;r<height;++r) {\n        for (std::size_t\
    \ c=0;c<width;++c)\n            row[c]=transpose?board[c*cols+r]:board[r*cols+c];\n\
    \        for (std::size_t mask=states;mask-->0;) {\n            for (auto free=full^mask;free;free&=free-1)\
    \ {\n                const auto c=std::countr_zero(free);\n                const\
    \ auto next=mask|(std::size_t{1}<<c);\n                dp[next]=dp[next]+dp[mask]*row[c];\n\
    \            }\n        }\n    }\n    std::vector<Weight> out(width+1);\n    for\
    \ (std::size_t mask=0;mask<states;++mask) {\n        const auto k=std::popcount(mask);\n\
    \        out[k]=out[k]+dp[mask];\n    }\n    return out;\n}\n\n// Unweighted Ferrers\
    \ board: row i contains the prefix [0,row_lengths[i]).\ntemplate<class Count>\n\
    std::vector<Count> ferrers_rook_polynomial(std::vector<std::size_t> row_lengths)\
    \ {\n    std::sort(row_lengths.begin(),row_lengths.end());\n    const auto cap=row_lengths.empty()?0:std::min(row_lengths.size(),row_lengths.back());\n\
    \    std::vector<Count> dp(cap+1);\n    dp[0]=Count{1};\n    for (std::size_t\
    \ i=0;i<row_lengths.size();++i)\n        for (auto k=std::min({i+1,cap,row_lengths[i]});k>0;--k)\n\
    \            dp[k]=dp[k]+dp[k-1]*Count(row_lengths[i]-(k-1));\n    return dp;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
    \n#line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#line 6 \"daily/math/ExtendedGcd.hpp\"\n#include <optional>\n\
    #line 8 \"daily/math/ExtendedGcd.hpp\"\n\nnamespace eez::daily {\n\nstruct Bezout64\
    \ { std::int64_t gcd, x, y; };\n\ninline Bezout64 extended_gcd(std::int64_t a,\
    \ std::int64_t b) {\n    using I = std::int64_t;\n    constexpr I min = std::numeric_limits<I>::min();\n\
    \    if (a == min || b == min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\"\
    );\n    I r = a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0,\
    \ v = 1;\n    while (s) {\n        const I q = r / s, rem = r % s;\n        const\
    \ I nx = x - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u\
    \ = nx;\n        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ?\
    \ -y : y};\n}\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t\
    \ a, std::int64_t m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive\
    \ modulus\");\n    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] =\
    \ extended_gcd(a, m);\n    if (g != 1) return std::nullopt;\n    return x < 0\
    \ ? x + m : x;\n}\n\n}  // namespace eez::daily\n#line 5 \"daily/math/ModInt.hpp\"\
    \n#include <concepts>\n#line 7 \"daily/math/ModInt.hpp\"\n#include <istream>\n\
    #include <ostream>\n#line 10 \"daily/math/ModInt.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<std::uint32_t P>\nclass ModInt {\n    static_assert(P >= 2);\n\
    \    std::uint32_t v_ = 0;\n\npublic:\n    constexpr ModInt() = default;\n   \
    \ template<std::integral I>\n    constexpr ModInt(I x) {\n        if constexpr\
    \ (std::signed_integral<I>) {\n            auto r = static_cast<std::int64_t>(x)\
    \ % static_cast<std::int64_t>(P);\n            v_ = static_cast<std::uint32_t>(r\
    \ < 0 ? r + P : r);\n        } else {\n            v_ = static_cast<std::uint64_t>(x)\
    \ % P;\n        }\n    }\n    static constexpr std::uint32_t modulus() { return\
    \ P; }\n    constexpr std::uint32_t value() const { return v_; }\n    constexpr\
    \ ModInt& operator+=(ModInt b) {\n        const auto s = std::uint64_t(v_) + b.v_;\n\
    \        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);\n        return *this;\n\
    \    }\n    constexpr ModInt& operator-=(ModInt b) {\n        v_ = v_ >= b.v_\
    \ ? v_ - b.v_ : P - (b.v_ - v_);\n        return *this;\n    }\n    constexpr\
    \ ModInt& operator*=(ModInt b) {\n        v_ = static_cast<std::uint32_t>(std::uint64_t(v_)\
    \ * b.v_ % P);\n        return *this;\n    }\n    constexpr ModInt pow(std::uint64_t\
    \ k) const {\n        ModInt a = *this, r = 1;\n        for (; k; k >>= 1, a *=\
    \ a) if (k & 1) r *= a;\n        return r;\n    }\n    ModInt inv() const {\n\
    \        auto r = modular_inverse(v_, P);\n        if (!r) throw std::domain_error(\"\
    noninvertible residue\");\n        return *r;\n    }\n    ModInt& operator/=(ModInt\
    \ b) { return *this *= b.inv(); }\n    constexpr ModInt operator-() const { return\
    \ ModInt{} - *this; }\n\n    friend constexpr bool operator==(ModInt, ModInt)\
    \ = default;\n    friend constexpr ModInt operator+(ModInt a, ModInt b) { return\
    \ a += b; }\n    friend constexpr ModInt operator-(ModInt a, ModInt b) { return\
    \ a -= b; }\n    friend constexpr ModInt operator*(ModInt a, ModInt b) { return\
    \ a *= b; }\n    friend ModInt operator/(ModInt a, ModInt b) { return a /= b;\
    \ }\n    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return\
    \ out << a.v_; }\n    friend std::istream& operator>>(std::istream& in, ModInt&\
    \ a) {\n        std::int64_t x;\n        if (in >> x) a = x;\n        return in;\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_rook_polynomial.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ F=ModInt<998244353>;\n\ntemplate<class T>\nstatic std::vector<T> brute(const\
    \ std::vector<T>& a,unsigned n,unsigned m) {\n    std::vector<T> count(std::min(n,m)+1);\n\
    \    std::vector<bool> used(m);\n    const auto go=[&](const auto& self,unsigned\
    \ row,unsigned k,T weight)->void {\n        if (row==n) { count[k]+=weight;return;\
    \ }\n        self(self,row+1,k,weight);\n        for (unsigned col=0;col<m;++col)\
    \ if (!used[col]&&a[row*m+col]!=T{}) {\n            used[col]=true;\n        \
    \    self(self,row+1,k+1,weight*a[row*m+col]);\n            used[col]=false;\n\
    \        }\n    };\n    go(go,0,0,T{1});\n    return count;\n}\n\nstatic F binom(std::size_t\
    \ n,unsigned k) {\n    F x{1};\n    for (unsigned j=0;j<k;++j) x=x*F(n-j)/F(j+1);\n\
    \    return x;\n}\n\nint main() {\n    std::mt19937 rng(486569);\n    for (unsigned\
    \ trial=0;trial<2000;++trial) {\n        const unsigned n=rng()%8,m=rng()%8;\n\
    \        std::vector<F> board(n*m);\n        for (auto& w:board) w=F(int(rng()%11)-5);\n\
    \        const auto expected=brute(board,n,m);\n        assert(rook_polynomial<F>(board,n,m)==expected);\n\
    \        std::vector<F> transposed(n*m);\n        for (unsigned r=0;r<n;++r)\n\
    \            for (unsigned c=0;c<m;++c) transposed[c*n+r]=board[r*m+c];\n    \
    \    assert(rook_polynomial<F>(transposed,m,n)==expected);\n    }\n    for (unsigned\
    \ trial=0;trial<1600;++trial) {\n        std::vector<std::size_t> lengths(rng()%9);\n\
    \        std::size_t m=0;\n        for (auto& w:lengths) { w=rng()%9;m=std::max(m,w);\
    \ }\n        std::vector<F> board(lengths.size()*m);\n        for (std::size_t\
    \ i=0;i<lengths.size();++i)\n            for (auto j=std::size_t{0};j<lengths[i];++j)\
    \ board[i*m+j]=1;\n        assert(ferrers_rook_polynomial<F>(lengths)==brute(board,lengths.size(),m));\n\
    \    }\n    const auto extended=ferrers_rook_polynomial<F>(std::vector<std::size_t>(100000,7));\n\
    \    F fact=1;\n    for (unsigned k=0;k<=7;++k) {\n        if (k) fact*=F(k);\n\
    \        assert(extended[k]==binom(100000,k)*binom(7,k)*fact);\n    }\n    const\
    \ auto max=std::numeric_limits<std::size_t>::max();\n    const auto huge=ferrers_rook_polynomial<F>({max,max});\n\
    \    assert(huge[0]==F(1)&&huge[1]==F(max)+F(max)&&huge[2]==F(max)*F(max-1));\n\
    \    assert((rook_polynomial<ModInt<8>>(std::vector<ModInt<8>>(9,1),3,3)==\n \
    \           std::vector<ModInt<8>>{1,1,2,6}));\n    assert((rook_polynomial<int>({},0,200)==std::vector<int>{1}));\n\
    \    try { (void)rook_polynomial<int>({},1,1);assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    try { (void)rook_polynomial<int>({},max,2);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)rook_polynomial<int>(std::vector<int>(16,1),4,4,8);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n}\n"
  code: "#include \"../daily/dp/RookPolynomial.hpp\"\n#include \"../daily/math/ModInt.hpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ F=ModInt<998244353>;\n\ntemplate<class T>\nstatic std::vector<T> brute(const\
    \ std::vector<T>& a,unsigned n,unsigned m) {\n    std::vector<T> count(std::min(n,m)+1);\n\
    \    std::vector<bool> used(m);\n    const auto go=[&](const auto& self,unsigned\
    \ row,unsigned k,T weight)->void {\n        if (row==n) { count[k]+=weight;return;\
    \ }\n        self(self,row+1,k,weight);\n        for (unsigned col=0;col<m;++col)\
    \ if (!used[col]&&a[row*m+col]!=T{}) {\n            used[col]=true;\n        \
    \    self(self,row+1,k+1,weight*a[row*m+col]);\n            used[col]=false;\n\
    \        }\n    };\n    go(go,0,0,T{1});\n    return count;\n}\n\nstatic F binom(std::size_t\
    \ n,unsigned k) {\n    F x{1};\n    for (unsigned j=0;j<k;++j) x=x*F(n-j)/F(j+1);\n\
    \    return x;\n}\n\nint main() {\n    std::mt19937 rng(486569);\n    for (unsigned\
    \ trial=0;trial<2000;++trial) {\n        const unsigned n=rng()%8,m=rng()%8;\n\
    \        std::vector<F> board(n*m);\n        for (auto& w:board) w=F(int(rng()%11)-5);\n\
    \        const auto expected=brute(board,n,m);\n        assert(rook_polynomial<F>(board,n,m)==expected);\n\
    \        std::vector<F> transposed(n*m);\n        for (unsigned r=0;r<n;++r)\n\
    \            for (unsigned c=0;c<m;++c) transposed[c*n+r]=board[r*m+c];\n    \
    \    assert(rook_polynomial<F>(transposed,m,n)==expected);\n    }\n    for (unsigned\
    \ trial=0;trial<1600;++trial) {\n        std::vector<std::size_t> lengths(rng()%9);\n\
    \        std::size_t m=0;\n        for (auto& w:lengths) { w=rng()%9;m=std::max(m,w);\
    \ }\n        std::vector<F> board(lengths.size()*m);\n        for (std::size_t\
    \ i=0;i<lengths.size();++i)\n            for (auto j=std::size_t{0};j<lengths[i];++j)\
    \ board[i*m+j]=1;\n        assert(ferrers_rook_polynomial<F>(lengths)==brute(board,lengths.size(),m));\n\
    \    }\n    const auto extended=ferrers_rook_polynomial<F>(std::vector<std::size_t>(100000,7));\n\
    \    F fact=1;\n    for (unsigned k=0;k<=7;++k) {\n        if (k) fact*=F(k);\n\
    \        assert(extended[k]==binom(100000,k)*binom(7,k)*fact);\n    }\n    const\
    \ auto max=std::numeric_limits<std::size_t>::max();\n    const auto huge=ferrers_rook_polynomial<F>({max,max});\n\
    \    assert(huge[0]==F(1)&&huge[1]==F(max)+F(max)&&huge[2]==F(max)*F(max-1));\n\
    \    assert((rook_polynomial<ModInt<8>>(std::vector<ModInt<8>>(9,1),3,3)==\n \
    \           std::vector<ModInt<8>>{1,1,2,6}));\n    assert((rook_polynomial<int>({},0,200)==std::vector<int>{1}));\n\
    \    try { (void)rook_polynomial<int>({},1,1);assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    try { (void)rook_polynomial<int>({},max,2);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n    try { (void)rook_polynomial<int>(std::vector<int>(16,1),4,4,8);assert(false);\
    \ }\n    catch (const std::length_error&) {}\n}\n"
  dependsOn:
  - daily/dp/RookPolynomial.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: tests/daily_rook_polynomial.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rook_polynomial.cpp
layout: document
redirect_from:
- /library/tests/daily_rook_polynomial.cpp
- /library/tests/daily_rook_polynomial.cpp.html
title: tests/daily_rook_polynomial.cpp
---

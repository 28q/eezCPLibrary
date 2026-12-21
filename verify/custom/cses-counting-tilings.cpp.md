---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/GridDimerCover.hpp
    title: "\u969C\u5BB3\u7269\u4ED8\u304D\u683C\u5B50\u306E\u91CD\u307F\u4ED8\u304D\
      \u30C9\u30DF\u30CE\u88AB\u8986"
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
    links:
    - https://cses.fi/problemset/task/2181/
  bundledCode: "#line 1 \"verify/custom/cses-counting-tilings.cpp\"\n// Local sample\
    \ verifier for https://cses.fi/problemset/task/2181/\n#line 2 \"daily/dp/GridDimerCover.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/dp/GridDimerCover.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <string>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nenum class GridDimerPlacement { Monomer,\
    \ Horizontal, Vertical };\n\n// Blocked cells are '#'; all other cells must be\
    \ covered by a weighted piece.\ntemplate<class T,class Weight>\nT weighted_grid_dimer_cover(const\
    \ std::vector<std::string>& grid,Weight weight,\n                            const\
    \ T& zero=T{0},const T& one=T{1},\n                            std::size_t state_budget=1<<20)\
    \ {\n    using I=std::size_t;\n    if(grid.empty()) return one;\n    const auto\
    \ h=grid.size(),w=grid.front().size();\n    for(const auto& row:grid) {\n    \
    \    if(row.size()!=w) throw std::invalid_argument(\"ragged dimer grid\");\n \
    \       for(auto x:row) if(x!='.' && x!='#') throw std::invalid_argument(\"invalid\
    \ dimer cell\");\n    }\n    if(!w) return one;\n    if(w>=std::numeric_limits<I>::digits\
    \ || (I{1}<<w)>state_budget)\n        throw std::length_error(\"dimer frontier\
    \ budget exceeded\");\n    const auto count=I{1}<<w,high=count/2;\n    std::vector<T>\
    \ dp(count,zero),next(count,zero);\n    dp[0]=one;\n    using P=GridDimerPlacement;\n\
    \    for(I i=0;i<h;++i) for(I j=0;j<w;++j) {\n        const bool free=grid[i][j]=='.';\n\
    \        const auto a=free?weight(i,j,P::Monomer):zero;\n        const auto b=free\
    \ && j+1<w && grid[i][j+1]=='.'?weight(i,j,P::Horizontal):zero;\n        const\
    \ auto c=free && i+1<h && grid[i+1][j]=='.'?weight(i,j,P::Vertical):zero;\n  \
    \      const bool monomer=!(a==zero),horizontal=!(b==zero),vertical=!(c==zero);\n\
    \        for(auto& x:next) x=zero;\n        for(I mask=0;mask<count;++mask) {\n\
    \            if(dp[mask]==zero) continue;\n            const auto shift=mask>>1;\n\
    \            if(mask&1) { if(free) next[shift]=next[shift]+dp[mask]; }\n     \
    \       else if(!free) next[shift]=next[shift]+dp[mask];\n            else {\n\
    \                if(monomer) next[shift]=next[shift]+dp[mask]*a;\n           \
    \     if(horizontal && !(mask&2)) next[shift|1]=next[shift|1]+dp[mask]*b;\n  \
    \              if(vertical) next[shift|high]=next[shift|high]+dp[mask]*c;\n  \
    \          }\n        }\n        dp.swap(next);\n    }\n    return dp[0];\n}\n\
    \ntemplate<class T>\nT count_domino_tilings(const std::vector<std::string>& grid,std::size_t\
    \ state_budget=1<<20) {\n    return weighted_grid_dimer_cover<T>(grid,[](std::size_t,std::size_t,GridDimerPlacement\
    \ p) {\n        return p==GridDimerPlacement::Monomer?T{0}:T{1};\n    },T{0},T{1},state_budget);\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/ModInt.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html\n\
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
    \    }\n};\n\n}  // namespace eez::daily\n#line 4 \"verify/custom/cses-counting-tilings.cpp\"\
    \n#include <algorithm>\n#line 6 \"verify/custom/cses-counting-tilings.cpp\"\n\
    #include <iostream>\n#line 9 \"verify/custom/cses-counting-tilings.cpp\"\n\nint\
    \ main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    std::size_t n,m;\n    if(!(std::cin>>n>>m)) return 0;\n    if(n<m) std::swap(n,m);\n\
    \    using F=eez::daily::ModInt<1000000007>;\n    std::cout<<eez::daily::count_domino_tilings<F>(std::vector<std::string>(n,std::string(m,'.')))\
    \ << '\\n';\n}\n"
  code: "// Local sample verifier for https://cses.fi/problemset/task/2181/\n#include\
    \ \"../../daily/dp/GridDimerCover.hpp\"\n#include \"../../daily/math/ModInt.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <iostream>\n#include <string>\n\
    #include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    std::size_t n,m;\n    if(!(std::cin>>n>>m)) return\
    \ 0;\n    if(n<m) std::swap(n,m);\n    using F=eez::daily::ModInt<1000000007>;\n\
    \    std::cout<<eez::daily::count_domino_tilings<F>(std::vector<std::string>(n,std::string(m,'.')))\
    \ << '\\n';\n}\n"
  dependsOn:
  - daily/dp/GridDimerCover.hpp
  - daily/math/ModInt.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: verify/custom/cses-counting-tilings.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: verify/custom/cses-counting-tilings.cpp
layout: document
redirect_from:
- /library/verify/custom/cses-counting-tilings.cpp
- /library/verify/custom/cses-counting-tilings.cpp.html
title: verify/custom/cses-counting-tilings.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/linear-algebra/CongruenceSystem.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u4EFB\u610F\u6CD5\u306E\u9023\u7ACB\
      \u4E00\u6B21\u5408\u540C\u5F0F\u30FB\u89E3\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod
    links:
    - https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod
  bundledCode: "#line 1 \"verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod\"\
    \n#line 2 \"fast/linear-algebra/CongruenceSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/CongruenceSystem.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Integer linear systems A x = b modulo M, with arbitrary positive M.\n\
    // Keep U A V = D diagonal, not necessarily in Smith divisibility order.\n// All\
    \ row and column operations are unimodular; no factorization is needed.\nclass\
    \ CongruenceSystem {\n    using I = long long;\n    using Wide = __int128_t;\n\
    \    using Row = std::vector<I>;\n    using Matrix = std::vector<Row>;\n    struct\
    \ Triple { I gcd,u,v; };\n    struct Pivot { I g,inv; };\n    I mod_, det_;\n\
    \    int n_, m_;\n    Matrix u_, vt_;\n    std::vector<Pivot> diag_;\n\n    static\
    \ Triple bezout(I a,I b) {\n        Wide s = 1, t = 0, u = 0, v = 1;\n       \
    \ while (b) {\n            I q = a/b;\n            a = std::exchange(b,a%b);\n\
    \            s = std::exchange(u,s-q*u);\n            t = std::exchange(v,t-q*v);\n\
    \        }\n        return {a,I(s),I(t)};\n    }\n    I reduce(Wide x) const {\n\
    \        I r = mod_ <= std::numeric_limits<int>::max() ? I(x)%mod_ : I(x%mod_);\n\
    \        return r < 0 ? r+mod_ : r;\n    }\n    Pivot info(I a) const {\n    \
    \    auto [g,u,v] = bezout(a,mod_);\n        return {g,reduce(u)};\n    }\n  \
    \  I quotient(I b,Pivot a) const {\n        // gcd divides b; inv * pivot = gcd\
    \ (mod M).\n        return reduce(Wide(b/a.g)*a.inv);\n    }\n    void subtract(Row&\
    \ target,const Row& pivot,I q,int start = 0) const {\n        for (int j = start;\
    \ j < int(target.size()); ++j)\n            target[j] = reduce(target[j]-Wide(q)*pivot[j]);\n\
    \    }\n    struct PairOp { I u,v,s,t; };\n    static PairOp gcd_op(I a,I b) {\n\
    \        auto [d,u,v] = bezout(a,b);\n        return {u,v,-b/d,a/d}; // determinant\
    \ 1\n    }\n    void transform(I& a,I& b,PairOp f) const {\n        I x = reduce(Wide(f.u)*a+Wide(f.v)*b);\n\
    \        b = reduce(Wide(f.s)*a+Wide(f.t)*b);\n        a = x;\n    }\n    void\
    \ transform(Row& a,Row& b,PairOp f,int start = 0) const {\n        for (int j\
    \ = start; j < int(a.size()); ++j) transform(a[j],b[j],f);\n    }\n    void negate_det()\
    \ {\n        if (det_) det_ = mod_-det_;\n    }\n\n    void diagonalize(Matrix&\
    \ a) {\n        for (int k = 0; k < int(diag_.size()); ++k) {\n            int\
    \ x = k, y = k;\n            while (x < n_) {\n                for (y = k; y <\
    \ m_ && !a[x][y]; ++y) {}\n                if (y < m_) break;\n              \
    \  ++x;\n            }\n            if (x == n_) {\n                det_ = 0;\n\
    \                break;\n            }\n            if (x != k) {\n          \
    \      std::swap(a[k],a[x]);\n                std::swap(u_[k],u_[x]);\n      \
    \          negate_det();\n            }\n            if (y != k) {\n         \
    \       for (int i = k; i < n_; ++i) std::swap(a[i][k],a[i][y]);\n           \
    \     std::swap(vt_[k],vt_[y]);\n                negate_det();\n            }\n\
    \            Pivot p = info(a[k][k]);\n            while (true) {\n          \
    \      for (int i = k+1; i < n_; ++i) {\n                    I b = a[i][k];\n\
    \                    if (!b) continue;\n                    if (b%p.g == 0) {\n\
    \                        I q = quotient(b,p);\n                        subtract(a[i],a[k],q,k);\n\
    \                        subtract(u_[i],u_[k],q);\n                    } else\
    \ {\n                        auto f = gcd_op(a[k][k],b);\n                   \
    \     transform(a[k],a[i],f,k);\n                        transform(u_[k],u_[i],f);\n\
    \                        p = info(a[k][k]);\n                    }\n         \
    \       }\n                // The pivot column is clear. A nondivisible entry\
    \ forces\n                // another pass, but strictly decreases gcd(pivot,M).\n\
    \                int j = k+1;\n                while (j < m_ && a[k][j]%p.g ==\
    \ 0) ++j;\n                if (j == m_) break;\n                auto f = gcd_op(a[k][k],a[k][j]);\n\
    \                for (int i = k; i < n_; ++i) transform(a[i][k],a[i][j],f);\n\
    \                transform(vt_[k],vt_[j],f);\n                p = info(a[k][k]);\n\
    \            }\n            // Only row k of A would change. Record the column\
    \ operations\n            // in V and omit updating the discarded part of A.\n\
    \            for (int j = k+1; j < m_; ++j) if (a[k][j])\n                subtract(vt_[j],vt_[k],quotient(a[k][j],p));\n\
    \            diag_[k] = p;\n            det_ = reduce(Wide(det_)*a[k][k]);\n \
    \       }\n    }\n    I order(int i) const { return i < int(diag_.size()) ? diag_[i].g\
    \ : mod_; }\n\npublic:\n    struct Outcome {\n        bool feasible;\n       \
    \ std::vector<long long> solution, obstruction;\n    };\n    struct Generator\
    \ {\n        long long order;\n        std::vector<long long> direction;\n   \
    \ };\n\n    CongruenceSystem(int variables,long long modulus,const Matrix& matrix)\n\
    \        : mod_(modulus), det_(0), n_(0), m_(variables) {\n        if (mod_ <=\
    \ 0 || m_ < 0) throw std::invalid_argument(\"modulus or variables\");\n      \
    \  if (matrix.size() > std::size_t(std::numeric_limits<int>::max()))\n       \
    \     throw std::length_error(\"too many rows\");\n        n_ = int(matrix.size());\n\
    \        for (const auto& row : matrix) if (row.size() != std::size_t(m_))\n \
    \           throw std::invalid_argument(\"row length\");\n        Matrix a = matrix;\n\
    \        for (auto& row : a) for (auto& x : row) x = reduce(x);\n        det_\
    \ = 1%mod_;\n        u_.assign(n_,Row(n_));\n        vt_.assign(m_,Row(m_));\n\
    \        for (int i = 0; i < n_; ++i) u_[i][i] = det_;\n        for (int j = 0;\
    \ j < m_; ++j) vt_[j][j] = det_;\n        diag_.assign(std::min(n_,m_),Pivot{mod_,0});\n\
    \        diagonalize(a);\n    }\n\n    Outcome solve(const Row& rhs) const {\n\
    \        if (rhs.size() != std::size_t(n_)) throw std::invalid_argument(\"rhs\
    \ length\");\n        Row b = rhs, ans(m_);\n        for (auto& x : b) x = reduce(x);\n\
    \        for (int i = 0; i < n_; ++i) {\n            I c = 0;\n            for\
    \ (int j = 0; j < n_; ++j) if (u_[i][j])\n                c = reduce(c+Wide(u_[i][j])*b[j]);\n\
    \            I g = order(i);\n            if (c%g) {\n                Row witness\
    \ = u_[i];\n                for (auto& x : witness) x = reduce(Wide(x)*(mod_/g));\n\
    \                return {false,{},std::move(witness)};\n            }\n      \
    \      if (!c) continue;\n            I y = quotient(c,diag_[i]);\n          \
    \  for (int j = 0; j < m_; ++j)\n                ans[j] = reduce(ans[j]+Wide(y)*vt_[i][j]);\n\
    \        }\n        return {true,std::move(ans),{}};\n    }\n    std::vector<Generator>\
    \ kernel() const {\n        std::vector<Generator> result;\n        for (int j\
    \ = 0; j < m_; ++j) {\n            I g = order(j);\n            if (g == 1) continue;\n\
    \            Row dir = vt_[j];\n            for (auto& x : dir) x = reduce(Wide(x)*(mod_/g));\n\
    \            result.push_back({g,std::move(dir)});\n        }\n        return\
    \ result;\n    }\n    long long kernel_size_mod(long long q) const {\n       \
    \ if (q <= 0) throw std::invalid_argument(\"count modulus\");\n        I ans =\
    \ 1%q;\n        for (int j = 0; j < m_; ++j) ans = I(Wide(ans)*order(j)%q);\n\
    \        return ans;\n    }\n    long long determinant() const {\n        if (n_\
    \ != m_) throw std::invalid_argument(\"nonsquare\");\n        return det_;\n \
    \   }\n};\n} // namespace eez::fast\n#line 3 \"verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp\"\
    \n#include <iostream>\nint main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n\
    \ int n;long long m;if(!(std::cin>>n>>m))return 0;\n std::vector<std::vector<long\
    \ long>> a(n,std::vector<long long>(n));\n for(auto& row:a)for(auto& x:row)std::cin>>x;\n\
    \ std::cout<<eez::fast::CongruenceSystem(n,m,a).determinant()<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/matrix_det_arbitrary_mod\"\
    \n#include \"../../fast/linear-algebra/CongruenceSystem.hpp\"\n#include <iostream>\n\
    int main(){\n std::cin.tie(nullptr)->sync_with_stdio(false);\n int n;long long\
    \ m;if(!(std::cin>>n>>m))return 0;\n std::vector<std::vector<long long>> a(n,std::vector<long\
    \ long>(n));\n for(auto& row:a)for(auto& x:row)std::cin>>x;\n std::cout<<eez::fast::CongruenceSystem(n,m,a).determinant()<<'\\\
    n';\n}\n"
  dependsOn:
  - fast/linear-algebra/CongruenceSystem.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp
- /verify/verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp.html
title: verify/verify-yosupo-math/yosupo-matrix-det-arbitrary-mod.test.cpp
---

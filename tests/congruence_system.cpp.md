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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/linear-algebra/CongruenceSystem.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/linear-algebra/CongruenceSystem.hpp.html\n\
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
    \   }\n};\n} // namespace eez::fast\n#line 2 \"tests/congruence_system.cpp\"\n\
    #include <cassert>\n#include <climits>\n#include <numeric>\n#include <random>\n\
    #include <set>\n\nusing I = long long;\nusing Wide = __int128_t;\nusing V = std::vector<I>;\n\
    using Matrix = std::vector<V>;\nusing System = eez::fast::CongruenceSystem;\n\
    static I mod(Wide x,I m) { I a = x%m; return a < 0 ? a+m : a; }\nstatic V product(const\
    \ Matrix& a,const V& x,I m) {\n    V out(a.size());\n    for (std::size_t i =\
    \ 0; i < a.size(); ++i)\n        for (std::size_t j = 0; j < x.size(); ++j)\n\
    \            out[i] = mod(out[i]+Wide(a[i][j])*x[j],m);\n    return out;\n}\n\
    static void outcome(const Matrix& a,const V& b,int n,I m,const System::Outcome&\
    \ z) {\n    if (z.feasible) {\n        assert(int(z.solution.size()) == n && z.obstruction.empty());\n\
    \        V expect = b;\n        for (I& v : expect) v = mod(v,m);\n        assert(product(a,z.solution,m)\
    \ == expect);\n    } else {\n        assert(z.solution.empty() && z.obstruction.size()\
    \ == b.size());\n        I val = 0;\n        for (std::size_t i = 0; i < b.size();\
    \ ++i) val = mod(val+Wide(z.obstruction[i])*b[i],m);\n        assert(val);\n \
    \       for (int j = 0; j < n; ++j) {\n            I z0 = 0;\n            for\
    \ (std::size_t i = 0; i < b.size(); ++i) z0 = mod(z0+Wide(z.obstruction[i])*a[i][j],m);\n\
    \            assert(!z0);\n        }\n    }\n}\nstatic I determinant(const Matrix&\
    \ a,I m) {\n    const int n = int(a.size());\n    std::vector<int> p(n);\n   \
    \ std::iota(p.begin(),p.end(),0);\n    I ans = 0;\n    do {\n        int sign\
    \ = 1;\n        I z = 1%m;\n        for (int i = 0; i < n; ++i) {\n          \
    \  z = mod(Wide(z)*a[i][p[i]],m);\n            for (int j = i+1; j < n; ++j) if\
    \ (p[i] > p[j]) sign = -sign;\n        }\n        ans = mod(ans+Wide(sign)*z,m);\n\
    \    } while (std::next_permutation(p.begin(),p.end()));\n    return ans;\n}\n\
    template<class E,class F> static void rejects(F f) {\n    try { f(); } catch (const\
    \ E&) { return; }\n    assert(false);\n}\nint main() {\n    std::mt19937 r(47826);\n\
    \    for (int t = 0; t < 670; ++t) {\n        const int n = int(r()%4), h = int(r()%5);\n\
    \        const I m = 1+r()%8;\n        Matrix a(h,V(n));\n        for (auto& row\
    \ : a) for (I& v : row) v = int(r()%23)-11;\n        System s(n,m,a);\n      \
    \  if (n == h) assert(s.determinant() == determinant(a,m));\n        std::set<V>\
    \ null, images;\n        int count = 1;\n        for (int i = 0; i < n; ++i) count\
    \ *= int(m);\n        for (int p = 0; p < count; ++p) {\n            int state\
    \ = p;\n            V x(n);\n            for (I& v : x) {v = state%m; state /=\
    \ int(m);}\n            auto y = product(a,x,m);\n            if (y == V(h)) null.insert(x);\n\
    \            images.insert(y);\n        }\n        const auto g = s.kernel();\n\
    \        std::set<V> span;\n        auto add = [&](auto&& self,std::size_t i,V\
    \ x)->void {\n            if (i == g.size()) { assert(span.insert(x).second);\
    \ return; }\n            assert(int(g[i].direction.size()) == n && g[i].order\
    \ > 1);\n            for (I z = 0; z < g[i].order; ++z) {\n                self(self,i+1,x);\n\
    \                for (int j = 0; j < n; ++j) x[j] = mod(x[j]+g[i].direction[j],m);\n\
    \            }\n        };\n        add(add,0,V(n));\n        assert(span == null\
    \ && s.kernel_size_mod(LLONG_MAX) == I(span.size()));\n        assert(s.kernel_size_mod(1)\
    \ == 0 && s.kernel_size_mod(13) == I(span.size()%13));\n        for (int i = 0;\
    \ i < 14; ++i) {\n            V b(h);\n            for (I& v : b) v = int(r()%31)-15;\n\
    \            auto z = s.solve(b);\n            outcome(a,b,n,m,z);\n         \
    \   for (I& v : b) v = mod(v,m);\n            assert(z.feasible == images.contains(b));\n\
    \        }\n    }\n    for (I m : {I(INT_MAX),I(INT_MAX)+1,LLONG_MAX,LLONG_MAX-1})\
    \ {\n        Matrix a{{LLONG_MIN,LLONG_MAX},{LLONG_MAX-1,LLONG_MIN+3}};\n    \
    \    System d(2,m,a);\n        assert(d.determinant() == determinant(a,m));\n\
    \        for (auto b : {V{LLONG_MIN,LLONG_MAX},V{1,-1},V{0,0}})\n            outcome(a,b,2,m,d.solve(b));\n\
    \        for (const auto& g : d.kernel()) {\n            assert(product(a,g.direction,m)\
    \ == V(2));\n            I q = m;\n            for (I v : g.direction) q = std::gcd(q,v);\n\
    \            assert(g.order == m/q);\n        }\n    }\n    System free(3,LLONG_MAX,{});\n\
    \    assert(free.solve({}).feasible && free.kernel().size() == 3);\n    assert(free.kernel_size_mod(LLONG_MAX-1)\
    \ == 1);\n    rejects<std::invalid_argument>([]{System(1,0,{});});\n    rejects<std::invalid_argument>([]{System(-1,1,{});});\n\
    \    rejects<std::invalid_argument>([]{System(2,7,{{1}});});\n    rejects<std::invalid_argument>([&]{free.solve({0});});\n\
    \    rejects<std::invalid_argument>([&]{free.kernel_size_mod(0);});\n    rejects<std::invalid_argument>([&]{free.determinant();});\n\
    }\n"
  code: "#include \"../fast/linear-algebra/CongruenceSystem.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <numeric>\n#include <random>\n#include <set>\n\n\
    using I = long long;\nusing Wide = __int128_t;\nusing V = std::vector<I>;\nusing\
    \ Matrix = std::vector<V>;\nusing System = eez::fast::CongruenceSystem;\nstatic\
    \ I mod(Wide x,I m) { I a = x%m; return a < 0 ? a+m : a; }\nstatic V product(const\
    \ Matrix& a,const V& x,I m) {\n    V out(a.size());\n    for (std::size_t i =\
    \ 0; i < a.size(); ++i)\n        for (std::size_t j = 0; j < x.size(); ++j)\n\
    \            out[i] = mod(out[i]+Wide(a[i][j])*x[j],m);\n    return out;\n}\n\
    static void outcome(const Matrix& a,const V& b,int n,I m,const System::Outcome&\
    \ z) {\n    if (z.feasible) {\n        assert(int(z.solution.size()) == n && z.obstruction.empty());\n\
    \        V expect = b;\n        for (I& v : expect) v = mod(v,m);\n        assert(product(a,z.solution,m)\
    \ == expect);\n    } else {\n        assert(z.solution.empty() && z.obstruction.size()\
    \ == b.size());\n        I val = 0;\n        for (std::size_t i = 0; i < b.size();\
    \ ++i) val = mod(val+Wide(z.obstruction[i])*b[i],m);\n        assert(val);\n \
    \       for (int j = 0; j < n; ++j) {\n            I z0 = 0;\n            for\
    \ (std::size_t i = 0; i < b.size(); ++i) z0 = mod(z0+Wide(z.obstruction[i])*a[i][j],m);\n\
    \            assert(!z0);\n        }\n    }\n}\nstatic I determinant(const Matrix&\
    \ a,I m) {\n    const int n = int(a.size());\n    std::vector<int> p(n);\n   \
    \ std::iota(p.begin(),p.end(),0);\n    I ans = 0;\n    do {\n        int sign\
    \ = 1;\n        I z = 1%m;\n        for (int i = 0; i < n; ++i) {\n          \
    \  z = mod(Wide(z)*a[i][p[i]],m);\n            for (int j = i+1; j < n; ++j) if\
    \ (p[i] > p[j]) sign = -sign;\n        }\n        ans = mod(ans+Wide(sign)*z,m);\n\
    \    } while (std::next_permutation(p.begin(),p.end()));\n    return ans;\n}\n\
    template<class E,class F> static void rejects(F f) {\n    try { f(); } catch (const\
    \ E&) { return; }\n    assert(false);\n}\nint main() {\n    std::mt19937 r(47826);\n\
    \    for (int t = 0; t < 670; ++t) {\n        const int n = int(r()%4), h = int(r()%5);\n\
    \        const I m = 1+r()%8;\n        Matrix a(h,V(n));\n        for (auto& row\
    \ : a) for (I& v : row) v = int(r()%23)-11;\n        System s(n,m,a);\n      \
    \  if (n == h) assert(s.determinant() == determinant(a,m));\n        std::set<V>\
    \ null, images;\n        int count = 1;\n        for (int i = 0; i < n; ++i) count\
    \ *= int(m);\n        for (int p = 0; p < count; ++p) {\n            int state\
    \ = p;\n            V x(n);\n            for (I& v : x) {v = state%m; state /=\
    \ int(m);}\n            auto y = product(a,x,m);\n            if (y == V(h)) null.insert(x);\n\
    \            images.insert(y);\n        }\n        const auto g = s.kernel();\n\
    \        std::set<V> span;\n        auto add = [&](auto&& self,std::size_t i,V\
    \ x)->void {\n            if (i == g.size()) { assert(span.insert(x).second);\
    \ return; }\n            assert(int(g[i].direction.size()) == n && g[i].order\
    \ > 1);\n            for (I z = 0; z < g[i].order; ++z) {\n                self(self,i+1,x);\n\
    \                for (int j = 0; j < n; ++j) x[j] = mod(x[j]+g[i].direction[j],m);\n\
    \            }\n        };\n        add(add,0,V(n));\n        assert(span == null\
    \ && s.kernel_size_mod(LLONG_MAX) == I(span.size()));\n        assert(s.kernel_size_mod(1)\
    \ == 0 && s.kernel_size_mod(13) == I(span.size()%13));\n        for (int i = 0;\
    \ i < 14; ++i) {\n            V b(h);\n            for (I& v : b) v = int(r()%31)-15;\n\
    \            auto z = s.solve(b);\n            outcome(a,b,n,m,z);\n         \
    \   for (I& v : b) v = mod(v,m);\n            assert(z.feasible == images.contains(b));\n\
    \        }\n    }\n    for (I m : {I(INT_MAX),I(INT_MAX)+1,LLONG_MAX,LLONG_MAX-1})\
    \ {\n        Matrix a{{LLONG_MIN,LLONG_MAX},{LLONG_MAX-1,LLONG_MIN+3}};\n    \
    \    System d(2,m,a);\n        assert(d.determinant() == determinant(a,m));\n\
    \        for (auto b : {V{LLONG_MIN,LLONG_MAX},V{1,-1},V{0,0}})\n            outcome(a,b,2,m,d.solve(b));\n\
    \        for (const auto& g : d.kernel()) {\n            assert(product(a,g.direction,m)\
    \ == V(2));\n            I q = m;\n            for (I v : g.direction) q = std::gcd(q,v);\n\
    \            assert(g.order == m/q);\n        }\n    }\n    System free(3,LLONG_MAX,{});\n\
    \    assert(free.solve({}).feasible && free.kernel().size() == 3);\n    assert(free.kernel_size_mod(LLONG_MAX-1)\
    \ == 1);\n    rejects<std::invalid_argument>([]{System(1,0,{});});\n    rejects<std::invalid_argument>([]{System(-1,1,{});});\n\
    \    rejects<std::invalid_argument>([]{System(2,7,{{1}});});\n    rejects<std::invalid_argument>([&]{free.solve({0});});\n\
    \    rejects<std::invalid_argument>([&]{free.kernel_size_mod(0);});\n    rejects<std::invalid_argument>([&]{free.determinant();});\n\
    }\n"
  dependsOn:
  - fast/linear-algebra/CongruenceSystem.hpp
  isVerificationFile: false
  path: tests/congruence_system.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/congruence_system.cpp
layout: document
redirect_from:
- /library/tests/congruence_system.cpp
- /library/tests/congruence_system.cpp.html
title: tests/congruence_system.cpp
---

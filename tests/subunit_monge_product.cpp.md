---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/dp/SubunitMongeProduct.hpp
    title: "Subunit Monge \u884C\u5217\u306E min-plus \u7A4D\uFF08\u90E8\u5206\u7F6E\
      \u63DB\u8868\u73FE\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/dp/SubunitMongeProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/dp/SubunitMongeProduct.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::fast {\nnamespace subunit_monge_detail\
    \ {\nusing V = std::vector<int>;\n\n// For permutations split the inner coordinate,\
    \ recurse, then trace the\n// frontier where the two minimization ranges exchange\
    \ dominance.\ninline V product(const V& p, const V& q) {\n    const int n = int(p.size());\n\
    \    if (n <= 1) return p;\n    if (n <= 16) {\n        // A reduced word for\
    \ q by sorting its inverse permutation.\n        // Multiplication by an adjacent\
    \ transposition exchanges its two\n        // labels only if this adds an inversion\
    \ to the running permutation.\n        std::array<int,16> a{}, b{};\n        std::array<int,120>\
    \ swaps{};\n        int count = 0;\n        for (int i = 0; i < n; ++i) {\n  \
    \          a[p[i]] = i;\n            b[q[i]] = i;\n        }\n        for (int\
    \ i = 1; i < n; ++i)\n            for (int j = i; j > 0 && b[j] < b[j-1]; --j)\
    \ {\n                std::swap(b[j],b[j-1]);\n                swaps[count++] =\
    \ j;\n            }\n        while (count) {\n            const int j = swaps[--count];\n\
    \            if (a[j-1] < a[j]) std::swap(a[j-1],a[j]);\n        }\n        V\
    \ answer(n);\n        for (int i = 0; i < n; ++i) answer[a[i]] = i;\n        return\
    \ answer;\n    }\n    const int m = n/2;\n    V pl(m), pr(n-m), ql(m), qr(n-m),\
    \ cols(n), inverse(n), result(n);\n    int l = 0, r = 0;\n    for (int x : p)\
    \ {\n        if (x < m) pl[l++] = x;\n        else pr[r++] = x-m;\n    }\n   \
    \ for (int i = 0; i < n; ++i) inverse[q[i]] = i;\n    l = r = 0;\n    for (int\
    \ j = 0; j < n; ++j) {\n        const int i = inverse[j];\n        if (i < m)\
    \ {\n            ql[i] = l;\n            cols[l++] = j;\n        } else {\n  \
    \          qr[i-m] = r;\n            cols[m+r++] = j;\n        }\n    }\n    const\
    \ auto a = product(pl,ql), b = product(pr,qr);\n    l = r = 0;\n    for (int i\
    \ = 0; i < n; ++i) {\n        const int col = p[i] < m ? cols[a[l++]] : cols[m+b[r++]];\n\
    \        result[i] = col;\n        inverse[col] = i;\n    }\n    // diff = #right\
    \ points (row < i, col < z)\n    //      - #left  points (row >= i, col >= z).\n\
    \    // It is monotone in both coordinates. Find the first z with diff >= 0.\n\
    \    int z = n, diff = 0;\n    for (int i = 0; i < n; ++i) {\n        while (z\
    \ > 0) {\n            const int u = inverse[z-1];\n            const int loss\
    \ = (u < i) == (p[u] >= m);\n            if (diff < loss) break;\n           \
    \ diff -= loss;\n            --z;\n        }\n        const int j = result[i];\n\
    \        if (p[i] < m) {\n            result[i] = std::min(j,z-1);\n         \
    \   diff += j >= z;\n        } else {\n            result[i] = std::max(j,z-1);\n\
    \            diff += j < z;\n        }\n    }\n    return result;\n}\n} // namespace\
    \ subunit_monge_detail\n\n// The density vector p represents M(i,j) = #{r >= i\
    \ : 0 <= p[r] < j}.\n// Return the density of the min-plus product of M_p and\
    \ M_q. Unmatched\n// rows are -1; columns is the number of columns of the density\
    \ of q.\ninline std::vector<int> subunit_monge_product(const std::vector<int>&\
    \ p,\n                                              const std::vector<int>& q,\
    \ int columns) {\n    using V = std::vector<int>;\n    if (columns < 0) throw\
    \ std::invalid_argument(\"negative column count\");\n    const auto limit = std::size_t(std::numeric_limits<int>::max());\n\
    \    if (p.size() > limit || q.size() > limit) throw std::length_error(\"density\
    \ too large\");\n    const int n = int(p.size()), m = int(q.size());\n    V rows(m,-1),\
    \ col_owner(columns,-1);\n    for (int i = 0; i < n; ++i) {\n        const int\
    \ j = p[i];\n        if (j == -1) continue;\n        if (j < 0 || j >= m || rows[j]\
    \ >= 0) throw std::invalid_argument(\"invalid left density\");\n        rows[j]\
    \ = i;\n    }\n    for (int i = 0; i < m; ++i) {\n        const int j = q[i];\n\
    \        if (j == -1) continue;\n        if (j < 0 || j >= columns || col_owner[j]\
    \ >= 0)\n            throw std::invalid_argument(\"invalid right density\");\n\
    \        col_owner[j] = i;\n    }\n    // Drop empty outer rows/columns, then\
    \ place dummy left rows first and\n    // dummy right columns last. Neither contributes\
    \ at any real boundary.\n    V a, b(m), cols;\n    a.reserve(m);\n    for (int\
    \ j = 0; j < m; ++j) if (rows[j] < 0) a.push_back(j);\n    int first = int(a.size());\n\
    \    for (int j : p) if (j >= 0) a.push_back(j);\n    for (int j = 0; j < columns;\
    \ ++j) if (col_owner[j] >= 0) {\n        b[col_owner[j]] = int(cols.size());\n\
    \        cols.push_back(j);\n    }\n    int k = int(cols.size());\n    for (int\
    \ i = 0; i < m; ++i) if (q[i] < 0) b[i] = k++;\n    const auto c = subunit_monge_detail::product(a,b);\n\
    \    V result(n,-1);\n    for (int i = 0; i < n; ++i) if (p[i] >= 0) {\n     \
    \   const int j = c[first++];\n        if (j < int(cols.size())) result[i] = cols[j];\n\
    \    }\n    return result;\n}\n} // namespace eez::fast\n#line 2 \"tests/subunit_monge_product.cpp\"\
    \n#include <cassert>\n#include <numeric>\n#include <random>\n\nusing V = std::vector<int>;\n\
    using M = std::vector<V>;\nusing eez::fast::subunit_monge_product;\n\nM explicit_matrix(const\
    \ V& density, int columns) {\n    M a(density.size()+1,V(columns+1));\n    for(int\
    \ i=int(density.size());i-->0;)\n        for(int j=0;j<=columns;++j)\n       \
    \     a[i][j]=a[i+1][j]+(0<=density[i] && density[i]<j);\n    return a;\n}\n\n\
    void check(const V& p,const V& q,int columns) {\n    const int n=p.size(), m=q.size();\n\
    \    const M a=explicit_matrix(p,m),b=explicit_matrix(q,columns);\n    const V\
    \ product=subunit_monge_product(p,q,columns);\n    assert(product.size()==p.size());\n\
    \    V used(columns);\n    for(int j:product) {\n        assert(-1<=j && j<columns);\n\
    \        if(j>=0)assert(!used[j]++);\n    }\n    const M got=explicit_matrix(product,columns);\n\
    \    for(int i=0;i<=n;++i) for(int j=0;j<=columns;++j) {\n        int value=n+m+columns+1;\n\
    \        for(int t=0;t<=m;++t)value=std::min(value,a[i][t]+b[t][j]);\n       \
    \ assert(got[i][j]==value);\n    }\n}\n\nstd::vector<V> all(int rows, int cols)\
    \ {\n    std::vector<V> result;\n    V p(rows,-1);\n    auto visit=[&](auto&&\
    \ self,int i,unsigned mask)->void {\n        if(i==rows){result.push_back(p);return;}\n\
    \        p[i]=-1;\n        self(self,i+1,mask);\n        for(int j=0;j<cols;++j)if(!((mask>>j)&1)){\n\
    \            p[i]=j;\n            self(self,i+1,mask | (1u<<j));\n        }\n\
    \    };\n    visit(visit,0,0);\n    return result;\n}\n\nint main() {\n    for(int\
    \ n=0;n<=3;++n)for(int m=0;m<=3;++m)for(int c=0;c<=3;++c)\n        for(const auto&\
    \ p:all(n,m))for(const auto& q:all(m,c))check(p,q,c);\n\n    std::mt19937 rng(901393);\n\
    \    auto random=[&](int rows,int cols,int holes) {\n        V r(rows), v(cols),\
    \ p(rows,-1);\n        std::iota(r.begin(),r.end(),0);\n        std::iota(v.begin(),v.end(),0);\n\
    \        std::shuffle(r.begin(),r.end(),rng);\n        std::shuffle(v.begin(),v.end(),rng);\n\
    \        for(int i=0;i<std::min(rows,cols);++i)\n            if(int(rng()%100)>=holes)p[r[i]]=v[i];\n\
    \        return p;\n    };\n    for(int t=0;t<540;++t) {\n        const int n=rng()%66,m=rng()%80,c=rng()%67;\n\
    \        const int holes=t%5*20;\n        check(random(n,m,holes),random(m,c,holes),c);\n\
    \    }\n    for(int n:{15,16,17,31,32,33,63,64,65}) {\n        V p(n),q(n);\n\
    \        std::iota(p.begin(),p.end(),0);\n        q=p;\n        std::reverse(q.begin(),q.end());\n\
    \        check(p,q,n);\n        check(q,q,n);\n        check(q,p,n);\n       \
    \ check({-1,-1},q,n+6);\n        check(q,V(n,-1),0);\n    }\n    assert(subunit_monge_product({1,0},{1,0},2)==V({1,0}));\n\
    \    assert(subunit_monge_product({1,-1,0},{0,1},2)==V({1,-1,0}));\n\n    auto\
    \ fail=[](auto f) {\n        try {f();} catch(const std::invalid_argument&) {return;}\n\
    \        assert(false);\n    };\n    fail([] { subunit_monge_product({},{},-1);\
    \ });\n    fail([] { subunit_monge_product({-2},{0},1); });\n    fail([] { subunit_monge_product({1},{0},1);\
    \ });\n    fail([] { subunit_monge_product({0,0},{0},1); });\n    fail([] { subunit_monge_product({0},{0,0},1);\
    \ });\n    fail([] { subunit_monge_product({0},{0},0); });\n    fail([] { subunit_monge_product({},{-2},1);\
    \ });\n}\n"
  code: "#include \"../fast/dp/SubunitMongeProduct.hpp\"\n#include <cassert>\n#include\
    \ <numeric>\n#include <random>\n\nusing V = std::vector<int>;\nusing M = std::vector<V>;\n\
    using eez::fast::subunit_monge_product;\n\nM explicit_matrix(const V& density,\
    \ int columns) {\n    M a(density.size()+1,V(columns+1));\n    for(int i=int(density.size());i-->0;)\n\
    \        for(int j=0;j<=columns;++j)\n            a[i][j]=a[i+1][j]+(0<=density[i]\
    \ && density[i]<j);\n    return a;\n}\n\nvoid check(const V& p,const V& q,int\
    \ columns) {\n    const int n=p.size(), m=q.size();\n    const M a=explicit_matrix(p,m),b=explicit_matrix(q,columns);\n\
    \    const V product=subunit_monge_product(p,q,columns);\n    assert(product.size()==p.size());\n\
    \    V used(columns);\n    for(int j:product) {\n        assert(-1<=j && j<columns);\n\
    \        if(j>=0)assert(!used[j]++);\n    }\n    const M got=explicit_matrix(product,columns);\n\
    \    for(int i=0;i<=n;++i) for(int j=0;j<=columns;++j) {\n        int value=n+m+columns+1;\n\
    \        for(int t=0;t<=m;++t)value=std::min(value,a[i][t]+b[t][j]);\n       \
    \ assert(got[i][j]==value);\n    }\n}\n\nstd::vector<V> all(int rows, int cols)\
    \ {\n    std::vector<V> result;\n    V p(rows,-1);\n    auto visit=[&](auto&&\
    \ self,int i,unsigned mask)->void {\n        if(i==rows){result.push_back(p);return;}\n\
    \        p[i]=-1;\n        self(self,i+1,mask);\n        for(int j=0;j<cols;++j)if(!((mask>>j)&1)){\n\
    \            p[i]=j;\n            self(self,i+1,mask | (1u<<j));\n        }\n\
    \    };\n    visit(visit,0,0);\n    return result;\n}\n\nint main() {\n    for(int\
    \ n=0;n<=3;++n)for(int m=0;m<=3;++m)for(int c=0;c<=3;++c)\n        for(const auto&\
    \ p:all(n,m))for(const auto& q:all(m,c))check(p,q,c);\n\n    std::mt19937 rng(901393);\n\
    \    auto random=[&](int rows,int cols,int holes) {\n        V r(rows), v(cols),\
    \ p(rows,-1);\n        std::iota(r.begin(),r.end(),0);\n        std::iota(v.begin(),v.end(),0);\n\
    \        std::shuffle(r.begin(),r.end(),rng);\n        std::shuffle(v.begin(),v.end(),rng);\n\
    \        for(int i=0;i<std::min(rows,cols);++i)\n            if(int(rng()%100)>=holes)p[r[i]]=v[i];\n\
    \        return p;\n    };\n    for(int t=0;t<540;++t) {\n        const int n=rng()%66,m=rng()%80,c=rng()%67;\n\
    \        const int holes=t%5*20;\n        check(random(n,m,holes),random(m,c,holes),c);\n\
    \    }\n    for(int n:{15,16,17,31,32,33,63,64,65}) {\n        V p(n),q(n);\n\
    \        std::iota(p.begin(),p.end(),0);\n        q=p;\n        std::reverse(q.begin(),q.end());\n\
    \        check(p,q,n);\n        check(q,q,n);\n        check(q,p,n);\n       \
    \ check({-1,-1},q,n+6);\n        check(q,V(n,-1),0);\n    }\n    assert(subunit_monge_product({1,0},{1,0},2)==V({1,0}));\n\
    \    assert(subunit_monge_product({1,-1,0},{0,1},2)==V({1,-1,0}));\n\n    auto\
    \ fail=[](auto f) {\n        try {f();} catch(const std::invalid_argument&) {return;}\n\
    \        assert(false);\n    };\n    fail([] { subunit_monge_product({},{},-1);\
    \ });\n    fail([] { subunit_monge_product({-2},{0},1); });\n    fail([] { subunit_monge_product({1},{0},1);\
    \ });\n    fail([] { subunit_monge_product({0,0},{0},1); });\n    fail([] { subunit_monge_product({0},{0,0},1);\
    \ });\n    fail([] { subunit_monge_product({0},{0},0); });\n    fail([] { subunit_monge_product({},{-2},1);\
    \ });\n}\n"
  dependsOn:
  - fast/dp/SubunitMongeProduct.hpp
  isVerificationFile: false
  path: tests/subunit_monge_product.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/subunit_monge_product.cpp
layout: document
redirect_from:
- /library/tests/subunit_monge_product.cpp
- /library/tests/subunit_monge_product.cpp.html
title: tests/subunit_monge_product.cpp
---

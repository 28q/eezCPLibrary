---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/SparseObstaclePaths.hpp
    title: "\u758E\u306A\u901A\u884C\u7981\u6B62\u70B9\u3092\u907F\u3051\u308B\u683C\
      \u5B50\u7D4C\u8DEF\u6570"
  - icon: ':warning:'
    path: daily/linear-algebra/RowHermiteNormalForm.hpp
    title: "\u884C\u30A8\u30EB\u30DF\u30FC\u30C8\u6A19\u6E96\u5F62"
  - icon: ':warning:'
    path: daily/math/GaussLegendreQuadrature.hpp
    title: "Gauss\u2013Legendre \u6C42\u7A4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/SparseObstaclePaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SparseObstaclePaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Count up/right paths from (0,0) to goal with some lattice vertices forbidden.\n\
    template<class Count, class Choose>\nCount sparse_obstacle_paths(std::pair<std::uint64_t,std::uint64_t>\
    \ goal,\n        std::vector<std::pair<std::uint64_t,std::uint64_t>> blocked,\
    \ Choose choose) {\n    using Point = std::pair<std::uint64_t,std::uint64_t>;\n\
    \    const auto [x,y] = goal;\n    if (x > std::numeric_limits<std::uint64_t>::max()\
    \ - y)\n        throw std::overflow_error(\"path length\");\n    blocked.erase(std::remove_if(blocked.begin(),blocked.end(),[&](Point\
    \ p) {\n        return p.first > x || p.second > y;\n    }),blocked.end());\n\
    \    std::sort(blocked.begin(),blocked.end());\n    blocked.erase(std::unique(blocked.begin(),blocked.end()),blocked.end());\n\
    \    if (!blocked.empty() && (blocked.front() == Point{} || blocked.back() ==\
    \ goal))\n        return Count{};\n    blocked.push_back(goal);\n    const auto\
    \ paths = [&](Point a,Point b) -> Count {\n        const auto dx = b.first - a.first,\
    \ dy = b.second - a.second;\n        return choose(dx+dy,dx);\n    };\n    std::vector<Count>\
    \ dp(blocked.size());\n    for (std::size_t i=0;i<blocked.size();++i) {\n    \
    \    dp[i]=paths(Point{},blocked[i]);\n        for (std::size_t j=0;j<i;++j)\n\
    \            if (blocked[j].second <= blocked[i].second)\n                dp[i]-=dp[j]*paths(blocked[j],blocked[i]);\n\
    \    }\n    return dp.back();\n}\n\n} // namespace eez::daily\n#line 2 \"daily/linear-algebra/RowHermiteNormalForm.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RowHermiteNormalForm.hpp.html\n\
    #line 4 \"daily/linear-algebra/RowHermiteNormalForm.hpp\"\n#include <optional>\n\
    #line 7 \"daily/linear-algebra/RowHermiteNormalForm.hpp\"\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Int>\nstruct RowHermiteNormalForm {\n    std::vector<std::vector<Int>>\
    \ form;\n    std::vector<std::size_t> pivot_columns;\n    std::optional<std::vector<std::vector<Int>>>\
    \ left;\n};\n\n// Nonzero rows are at the top, with positive pivots and reduced\
    \ entries above them.\ntemplate<class Int>\nRowHermiteNormalForm<Int> row_hermite_normal_form(\n\
    \        std::vector<std::vector<Int>> a, std::size_t cols, bool witness=false)\
    \ {\n    const auto n=a.size();\n    for (const auto& row:a)\n        if (row.size()!=cols)\
    \ throw std::invalid_argument(\"Hermite matrix shape\");\n    RowHermiteNormalForm<Int>\
    \ out;\n    out.form.swap(a);\n    auto& h=out.form;\n    if (witness) {\n   \
    \     out.left.emplace(n,std::vector<Int>(n));\n        for (std::size_t i=0;i<n;++i)\
    \ (*out.left)[i][i]=1;\n    }\n    const auto swap_rows=[&](std::size_t i,std::size_t\
    \ j) {\n        h[i].swap(h[j]);\n        if (witness) (*out.left)[i].swap((*out.left)[j]);\n\
    \    };\n    const auto subtract=[&](std::size_t i,std::size_t j,std::size_t begin,const\
    \ Int& q) {\n        for (std::size_t c=begin;c<cols;++c) h[i][c]-=q*h[j][c];\n\
    \        if (witness)\n            for (std::size_t c=0;c<n;++c) (*out.left)[i][c]-=q*(*out.left)[j][c];\n\
    \    };\n    std::size_t rank=0;\n    for (std::size_t c=0;c<cols&&rank<n;++c)\
    \ {\n        std::size_t p=rank;\n        while (p<n&&h[p][c]==0) ++p;\n     \
    \   if (p==n) continue;\n        swap_rows(p,rank);\n        for (std::size_t\
    \ i=rank+1;i<n;++i) {\n            while (h[i][c]!=0) {\n                const\
    \ Int q=h[rank][c]/h[i][c];\n                subtract(rank,i,c,q);\n         \
    \       swap_rows(rank,i);\n            }\n        }\n        if (h[rank][c]<0)\
    \ {\n            for (std::size_t j=c;j<cols;++j) h[rank][j]=-h[rank][j];\n  \
    \          if (witness) for (auto& z:(*out.left)[rank]) z=-z;\n        }\n   \
    \     for (std::size_t i=0;i<rank;++i) {\n            Int q=h[i][c]/h[rank][c];\n\
    \            if (h[i][c]%h[rank][c]<0) --q;\n            if (q!=0) subtract(i,rank,c,q);\n\
    \        }\n        out.pivot_columns.push_back(c);\n        ++rank;\n    }\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/math/GaussLegendreQuadrature.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/GaussLegendreQuadrature.hpp.html\n\
    #include <cmath>\n#line 6 \"daily/math/GaussLegendreQuadrature.hpp\"\n#include\
    \ <numbers>\n#include <numeric>\n#line 11 \"daily/math/GaussLegendreQuadrature.hpp\"\
    \n\nnamespace eez::daily {\n\nclass GaussLegendreQuadrature {\n    std::vector<std::pair<long\
    \ double,long double>> points_;\n\npublic:\n    // Ordered (node, weight) pairs\
    \ for the interval [-1,1].\n    explicit GaussLegendreQuadrature(std::size_t order)\
    \ {\n        if (order==0 || order>512) throw std::invalid_argument(\"quadrature\
    \ order\");\n        points_.resize(order);\n        auto eval=[&](long double\
    \ x) {\n            long double prev=1, curr=x;\n            for (std::size_t\
    \ k=2;k<=order;++k) {\n                const auto next=((2*k-1)*x*curr-(k-1)*prev)/k;\n\
    \                prev=curr;\n                curr=next;\n            }\n     \
    \       return std::pair{curr,order*(prev-x*curr)/(1-x*x)};\n        };\n    \
    \    for (std::size_t i=0;i<(order+1)/2;++i) {\n            const bool center=i==order-1-i;\n\
    \            auto x=center?0.L:std::cos(std::numbers::pi_v<long double>*(i+0.75L)/(order+0.5L));\n\
    \            if (!center) {\n                bool stable=false;\n            \
    \    for (int iter=0;iter<64;++iter) {\n                    const auto [p,dp]=eval(x);\n\
    \                    const auto d=p/dp;\n                    x-=d;\n         \
    \           if (std::abs(d)<=4*std::numeric_limits<long double>::epsilon()) {\n\
    \                        stable=true;\n                        break;\n      \
    \              }\n                }\n                if (!stable || !(x>0 && x<1))\
    \ throw std::runtime_error(\"quadrature root\");\n            }\n            const\
    \ auto d=eval(x).second;\n            const auto w=2/((1-x*x)*d*d);\n        \
    \    points_[i]={-x,w};\n            points_[order-1-i]={x,w};\n        }\n  \
    \  }\n\n    const auto& points() const noexcept { return points_; }\n\n    template<class\
    \ Function>\n    long double integrate(long double a,long double b,Function&&\
    \ f) const {\n        if (!std::isfinite(a) || !std::isfinite(b)) throw std::invalid_argument(\"\
    quadrature interval\");\n        if (a==b) return 0;\n        const auto half=std::midpoint(-a,b);\n\
    \        long double sum=0, correction=0;\n        for (const auto& [x,w]:points_)\
    \ {\n            // lerp avoids forming b-a and keeps the transformed node between\
    \ a and b.\n            const auto term=w*f(std::lerp(a,b,(x+1)/2))-correction;\n\
    \            const auto next=sum+term;\n            correction=(next-sum)-term;\n\
    \            sum=next;\n        }\n        return half*sum;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 4 \"tests/daily_quadrature_hermite_obstacles.cpp\"\
    \n#include <cassert>\n#line 7 \"tests/daily_quadrature_hermite_obstacles.cpp\"\
    \n#include <random>\n\nusing namespace eez::daily;\nusing L=long long;\nusing\
    \ Mat=std::vector<std::vector<L>>;\nusing U=std::uint64_t;\nusing Point=std::pair<U,U>;\n\
    \nstatic Mat product(const Mat& u,const Mat& a) {\n    Mat p(u.size(),std::vector<L>(a.empty()?0:a.front().size()));\n\
    \    for (std::size_t i=0;i<p.size();++i)\n        for (std::size_t j=0;j<p[i].size();++j)\n\
    \            for (std::size_t k=0;k<a.size();++k) p[i][j]+=u[i][k]*a[k][j];\n\
    \    return p;\n}\n\nstatic L det(const Mat& a) {\n    if (a.empty()) return 1;\n\
    \    L d=0;\n    for (std::size_t c=0;c<a.size();++c) {\n        Mat b(a.begin()+1,a.end());\n\
    \        for (auto& r:b) r.erase(r.begin()+c);\n        d+=(c%2?-1:1)*a[0][c]*det(b);\n\
    \    }\n    return d;\n}\n\nint main() {\n    std::mt19937 rng(20261219);\n  \
    \  const auto choose=[](U n,U k) {\n        k=std::min(k,n-k);\n        L x=1;\n\
    \        for (U i=1;i<=k;++i) x=x*L(n+1-i)/L(i);\n        return x;\n    };\n\
    \    for (int z=0;z<3500;++z) {\n        U h=rng()%9,w=rng()%9;\n        Mat direct(h+1,std::vector<L>(w+1));\n\
    \        std::vector<std::vector<bool>> mask(h+1,std::vector<bool>(w+1));\n  \
    \      std::vector<Point> blocked;\n        const auto k=rng()%20;\n        for\
    \ (unsigned j=0;j<k;++j) {\n            U x=rng()%(h+3),y=rng()%(w+3);\n     \
    \       blocked.emplace_back(x,y);\n            if (x<=h&&y<=w) mask[x][y]=true;\n\
    \        }\n        for (U i=0;i<=h;++i) for (U j=0;j<=w;++j) if (!mask[i][j])\n\
    \            direct[i][j]=i||j?(i?direct[i-1][j]:0)+(j?direct[i][j-1]:0):1;\n\
    \        assert(sparse_obstacle_paths<L>({h,w},blocked,choose)==direct[h][w]);\n\
    \    }\n    const U max=std::numeric_limits<U>::max();\n    assert(sparse_obstacle_paths<L>({max,0},{},[](U\
    \ n,U k){assert(n==k);return 1;})==1);\n    try { (void)sparse_obstacle_paths<L>({max,1},{},choose);\
    \ assert(false); }\n    catch (const std::overflow_error&) {}\n\n    for (std::size_t\
    \ q=1;q<=512;++q) {\n        if (q>80 && q!=127 && q!=256 && q!=511 && q!=512)\
    \ continue;\n        const GaussLegendreQuadrature g(q);\n        const auto&\
    \ nodes=g.points();\n        assert(nodes.size()==q);\n        for (std::size_t\
    \ i=0;i<q;++i) {\n            assert(nodes[i].first>-1&&nodes[i].first<1&&nodes[i].second>0);\n\
    \            if (i) assert(nodes[i-1].first<nodes[i].first);\n        }\n    \
    \    for (std::size_t d=0;d<2*q;d+=q<=80?1:7) {\n            const auto v=g.integrate(-1,1,[&](long\
    \ double x){return std::pow(x,static_cast<int>(d));});\n            assert(std::abs(v-(d%2?0.L:2.L/(d+1)))<2e-13L);\n\
    \        }\n        const auto sin=[](long double x){return std::sin(x);};\n \
    \       if (q>=12)\n            assert(std::abs(g.integrate(3,1,sin)-(std::cos(3.L)-std::cos(1.L)))<2e-13L);\n\
    \        assert(g.integrate(1,1,[](long double){assert(false);return 0;})==0);\n\
    \    }\n    try { (void)GaussLegendreQuadrature(0); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n\n    for (int z=0;z<3000;++z) {\n      \
    \  const auto n=rng()%6,m=rng()%8;\n        std::size_t row=0;\n        Mat h(n,std::vector<L>(m));\n\
    \        std::vector<std::size_t> pivots;\n        for (std::size_t j=0;j<m &&\
    \ row<n;++j) {\n            if (rng()%3==0) continue;\n            h[row][j]=1+rng()%6;\n\
    \            for (std::size_t i=0;i<row;++i) h[i][j]=rng()%h[row][j];\n      \
    \      for (std::size_t l=j+1;l<m;++l) h[row][l]=L(rng()%13)-6;\n            ++row;\n\
    \            pivots.push_back(j);\n        }\n        Mat a=h;\n        for (int\
    \ q=0;q<8&&n;++q) {\n            const auto i=rng()%n,j=rng()%n;\n           \
    \ if (i==j) for (auto& v:a[i]) v=-v;\n            else if (rng()%2) a[i].swap(a[j]);\n\
    \            else {\n                const L sign=rng()%2?1:-1;\n            \
    \    for (std::size_t k=0;k<m;++k) a[i][k]+=a[j][k]*sign;\n            }\n   \
    \     }\n        const auto out=row_hermite_normal_form(a,m,true);\n        assert(out.form==h&&out.pivot_columns==pivots&&out.left);\n\
    \        const auto d=det(*out.left);\n        assert((d==-1||d==1)&&product(*out.left,a)==h);\n\
    \        const auto compact=row_hermite_normal_form(a,m);\n        assert(compact.form==h\
    \ && !compact.left);\n    }\n    try { (void)row_hermite_normal_form(Mat{{1,2}},1);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/dp/SparseObstaclePaths.hpp\"\n#include \"../daily/linear-algebra/RowHermiteNormalForm.hpp\"\
    \n#include \"../daily/math/GaussLegendreQuadrature.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using L=long long;\nusing Mat=std::vector<std::vector<L>>;\nusing U=std::uint64_t;\n\
    using Point=std::pair<U,U>;\n\nstatic Mat product(const Mat& u,const Mat& a) {\n\
    \    Mat p(u.size(),std::vector<L>(a.empty()?0:a.front().size()));\n    for (std::size_t\
    \ i=0;i<p.size();++i)\n        for (std::size_t j=0;j<p[i].size();++j)\n     \
    \       for (std::size_t k=0;k<a.size();++k) p[i][j]+=u[i][k]*a[k][j];\n    return\
    \ p;\n}\n\nstatic L det(const Mat& a) {\n    if (a.empty()) return 1;\n    L d=0;\n\
    \    for (std::size_t c=0;c<a.size();++c) {\n        Mat b(a.begin()+1,a.end());\n\
    \        for (auto& r:b) r.erase(r.begin()+c);\n        d+=(c%2?-1:1)*a[0][c]*det(b);\n\
    \    }\n    return d;\n}\n\nint main() {\n    std::mt19937 rng(20261219);\n  \
    \  const auto choose=[](U n,U k) {\n        k=std::min(k,n-k);\n        L x=1;\n\
    \        for (U i=1;i<=k;++i) x=x*L(n+1-i)/L(i);\n        return x;\n    };\n\
    \    for (int z=0;z<3500;++z) {\n        U h=rng()%9,w=rng()%9;\n        Mat direct(h+1,std::vector<L>(w+1));\n\
    \        std::vector<std::vector<bool>> mask(h+1,std::vector<bool>(w+1));\n  \
    \      std::vector<Point> blocked;\n        const auto k=rng()%20;\n        for\
    \ (unsigned j=0;j<k;++j) {\n            U x=rng()%(h+3),y=rng()%(w+3);\n     \
    \       blocked.emplace_back(x,y);\n            if (x<=h&&y<=w) mask[x][y]=true;\n\
    \        }\n        for (U i=0;i<=h;++i) for (U j=0;j<=w;++j) if (!mask[i][j])\n\
    \            direct[i][j]=i||j?(i?direct[i-1][j]:0)+(j?direct[i][j-1]:0):1;\n\
    \        assert(sparse_obstacle_paths<L>({h,w},blocked,choose)==direct[h][w]);\n\
    \    }\n    const U max=std::numeric_limits<U>::max();\n    assert(sparse_obstacle_paths<L>({max,0},{},[](U\
    \ n,U k){assert(n==k);return 1;})==1);\n    try { (void)sparse_obstacle_paths<L>({max,1},{},choose);\
    \ assert(false); }\n    catch (const std::overflow_error&) {}\n\n    for (std::size_t\
    \ q=1;q<=512;++q) {\n        if (q>80 && q!=127 && q!=256 && q!=511 && q!=512)\
    \ continue;\n        const GaussLegendreQuadrature g(q);\n        const auto&\
    \ nodes=g.points();\n        assert(nodes.size()==q);\n        for (std::size_t\
    \ i=0;i<q;++i) {\n            assert(nodes[i].first>-1&&nodes[i].first<1&&nodes[i].second>0);\n\
    \            if (i) assert(nodes[i-1].first<nodes[i].first);\n        }\n    \
    \    for (std::size_t d=0;d<2*q;d+=q<=80?1:7) {\n            const auto v=g.integrate(-1,1,[&](long\
    \ double x){return std::pow(x,static_cast<int>(d));});\n            assert(std::abs(v-(d%2?0.L:2.L/(d+1)))<2e-13L);\n\
    \        }\n        const auto sin=[](long double x){return std::sin(x);};\n \
    \       if (q>=12)\n            assert(std::abs(g.integrate(3,1,sin)-(std::cos(3.L)-std::cos(1.L)))<2e-13L);\n\
    \        assert(g.integrate(1,1,[](long double){assert(false);return 0;})==0);\n\
    \    }\n    try { (void)GaussLegendreQuadrature(0); assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n\n    for (int z=0;z<3000;++z) {\n      \
    \  const auto n=rng()%6,m=rng()%8;\n        std::size_t row=0;\n        Mat h(n,std::vector<L>(m));\n\
    \        std::vector<std::size_t> pivots;\n        for (std::size_t j=0;j<m &&\
    \ row<n;++j) {\n            if (rng()%3==0) continue;\n            h[row][j]=1+rng()%6;\n\
    \            for (std::size_t i=0;i<row;++i) h[i][j]=rng()%h[row][j];\n      \
    \      for (std::size_t l=j+1;l<m;++l) h[row][l]=L(rng()%13)-6;\n            ++row;\n\
    \            pivots.push_back(j);\n        }\n        Mat a=h;\n        for (int\
    \ q=0;q<8&&n;++q) {\n            const auto i=rng()%n,j=rng()%n;\n           \
    \ if (i==j) for (auto& v:a[i]) v=-v;\n            else if (rng()%2) a[i].swap(a[j]);\n\
    \            else {\n                const L sign=rng()%2?1:-1;\n            \
    \    for (std::size_t k=0;k<m;++k) a[i][k]+=a[j][k]*sign;\n            }\n   \
    \     }\n        const auto out=row_hermite_normal_form(a,m,true);\n        assert(out.form==h&&out.pivot_columns==pivots&&out.left);\n\
    \        const auto d=det(*out.left);\n        assert((d==-1||d==1)&&product(*out.left,a)==h);\n\
    \        const auto compact=row_hermite_normal_form(a,m);\n        assert(compact.form==h\
    \ && !compact.left);\n    }\n    try { (void)row_hermite_normal_form(Mat{{1,2}},1);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/dp/SparseObstaclePaths.hpp
  - daily/linear-algebra/RowHermiteNormalForm.hpp
  - daily/math/GaussLegendreQuadrature.hpp
  isVerificationFile: false
  path: tests/daily_quadrature_hermite_obstacles.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_quadrature_hermite_obstacles.cpp
layout: document
redirect_from:
- /library/tests/daily_quadrature_hermite_obstacles.cpp
- /library/tests/daily_quadrature_hermite_obstacles.cpp.html
title: tests/daily_quadrature_hermite_obstacles.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/QuadraticSurdFloorMoments.hpp
    title: "\u4E8C\u6B21\u7121\u7406\u6570\u306E\u5E8A\u95A2\u6570\u30E2\u30FC\u30E1\
      \u30F3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/convex_surd_lattice_index.cpp
    title: tests/convex_surd_lattice_index.cpp
  - icon: ':warning:'
    path: verify/custom/convex_surd_lattice_index.cpp
    title: verify/custom/convex_surd_lattice_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ConvexSurdLatticeIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexSurdLatticeIndex.hpp
  bundledCode: "#line 2 \"daily/geometry/ConvexSurdLatticeIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexSurdLatticeIndex.hpp.html\n\
    \n#line 2 \"daily/math/QuadraticSurdFloorMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSurdFloorMoments.hpp.html\n\
    // Exact non-modular floor moments over Q(sqrt(D)) with caller-chosen integer\
    \ storage.\n\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Int>\nclass QuadraticSurdFloorMoments {\npublic:\n    struct Surd { Int a,b,c;\
    \ };\n    struct Result { Int sum,index_weighted,binomial,squares; };\n\n    explicit\
    \ QuadraticSurdFloorMoments(Int radicand) : d_(std::move(radicand)), root_(0)\
    \ {\n        if (d_<0) throw std::invalid_argument(\"negative quadratic radicand\"\
    );\n        root_=isqrt(d_);\n        rational_=root_*root_==d_;\n    }\n\n  \
    \  [[nodiscard]] Int floor(const Surd& x) const { return floor_normal(input(x));\
    \ }\n\n    [[nodiscard]] Result moments(std::uint64_t n,const Surd& alpha,const\
    \ Surd& beta) const {\n        const Surd a=input(alpha), b=input(beta);\n   \
    \     const Three t=recurse(n,a,b);\n        return {t.sum,t.weighted,t.binomial,2*t.binomial+t.sum};\n\
    \    }\n\nprivate:\n    struct Three { Int sum,weighted,binomial; };\n    Int\
    \ d_,root_;\n    bool rational_;\n\n    static Int gcd(Int a,Int b) {\n      \
    \  if (a<0) a=-a;\n        if (b<0) b=-b;\n        while (b!=0) {\n          \
    \  Int r=a%b;\n            a=std::move(b);\n            b=std::move(r);\n    \
    \    }\n        return a;\n    }\n\n    static Int isqrt(const Int& x) {\n   \
    \     if (x<2) return x;\n        // Locate the bit length with logarithmically\
    \ many exact shifts.\n        std::size_t lo=0,hi=1;\n        while ((x>>hi)!=0)\
    \ {\n            if (hi>std::numeric_limits<std::size_t>::max()/2)\n         \
    \       throw std::length_error(\"quadratic integer bit length\");\n         \
    \   hi*=2;\n        }\n        while (hi-lo>1) {\n            const auto m=lo+(hi-lo)/2;\n\
    \            if ((x>>m)!=0) lo=m;\n            else hi=m;\n        }\n       \
    \ Int r=Int(1)<<((hi/2)+(hi%2));\n        for (;;) {\n            Int s=(r+x/r)/2;\n\
    \            if (s>=r) return r;\n            r=std::move(s);\n        }\n   \
    \ }\n\n    Surd input(Surd x) const {\n        if (x.c<=0) throw std::invalid_argument(\"\
    nonpositive quadratic denominator\");\n        if (rational_) {\n            x.a+=x.b*root_;\n\
    \            x.b=0;\n        }\n        return reduce(std::move(x));\n    }\n\n\
    \    static Surd reduce(Surd x) {\n        if (x.c<0) { x.a=-x.a; x.b=-x.b; x.c=-x.c;\
    \ }\n        const Int div=gcd(gcd(x.a,x.b),x.c);\n        x.a/=div;\n       \
    \ x.b/=div;\n        x.c/=div;\n        return x;\n    }\n\n    Int floor_normal(const\
    \ Surd& x) const {\n        Int a=x.a;\n        if (x.b!=0) {\n            const\
    \ Int rad=x.b*x.b*d_, r=isqrt(rad);\n            if (x.b>0) a+=r;\n          \
    \  else {\n                a-=r;\n                if (r*r!=rad) --a;\n       \
    \     }\n        }\n        Int q=a/x.c;\n        if (a%x.c<0) --q;\n        return\
    \ q;\n    }\n\n    Surd inverse(const Surd& x) const {\n        if (x.b==0) return\
    \ reduce({x.c,0,x.a});\n        return reduce({x.c*x.a,-x.c*x.b,x.a*x.a-d_*x.b*x.b});\n\
    \    }\n\n    Surd product(const Surd& x,const Surd& y) const {\n        return\
    \ reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});\n    }\n\n    static Int\
    \ choose2(const Int& x) { return x*(x-1)/2; }\n\n    Three recurse(std::uint64_t\
    \ n,Surd a,Surd b) const {\n        if (!n) return {0,0,0};\n        const Int\
    \ A=floor_normal(a), B=floor_normal(b);\n        a.a-=A*a.c;\n        b.a-=B*b.c;\n\
    \        const Int nn=n, last=n-1;\n        const Int H=floor_normal({a.a*last*b.c+b.a*a.c,a.b*last*b.c+b.b*a.c,a.c*b.c});\n\
    \        const Int n2=choose2(nn);\n        Three y{0,0,0};\n        if (H!=0)\
    \ {\n            // z_j is the negative first index reaching layer H-j.\n    \
    \        const Surd inv=inverse(a);\n            b.a-=H*b.c;\n            const\
    \ Three z=recurse(static_cast<std::uint64_t>(H),inv,product(b,inv));\n       \
    \     y={nn*H+z.sum,H*n2-z.binomial-z.sum,nn*choose2(H)+(H-1)*z.sum-z.weighted};\n\
    \        }\n        if (A==0 && B==0) return y;\n        const Int n3=n2*(nn-2)/3;\n\
    \        return {\n            y.sum+A*n2+B*nn,\n            y.weighted+A*(2*n3+n2)+B*n2,\n\
    \            y.binomial+A*y.weighted+B*y.sum+A*A*n3+(choose2(A)+A*B)*n2+nn*choose2(B)\n\
    \        };\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/geometry/ConvexSurdLatticeIndex.hpp\"\
    \n\n#include <algorithm>\n#line 10 \"daily/geometry/ConvexSurdLatticeIndex.hpp\"\
    \n#include <span>\n#line 13 \"daily/geometry/ConvexSurdLatticeIndex.hpp\"\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Exact integer backend (e.g. boost::multiprecision::cpp_int).\n\
    template<class Int>\nclass ConvexSurdLatticeIndex {\n    using Moments = QuadraticSurdFloorMoments<Int>;\n\
    public:\n    using Surd = typename Moments::Surd;\n    struct Vertex { Surd x,\
    \ y; };\n    struct Point { std::int64_t x; Int y; };\n    struct Totals { Int\
    \ count = 0, xsum = 0, ysum = 0; };\n\n    ConvexSurdLatticeIndex(Int radicand,\
    \ std::span<const Vertex> polygon,\n        std::int64_t xmin = std::numeric_limits<std::int64_t>::min(),\n\
    \        std::int64_t xmax = std::numeric_limits<std::int64_t>::max())\n     \
    \   : moments_(radicand), d_(std::move(radicand)) {\n        if (xmin > xmax)\
    \ throw std::invalid_argument(\"reversed lattice x clip\");\n        const Int\
    \ r = moments_.floor({0,1,1});\n        const bool square = r*r == d_;\n     \
    \   std::vector<Vertex> v;\n        v.reserve(polygon.size());\n        for (auto\
    \ p : polygon) {\n            if (p.x.c <= 0 || p.y.c <= 0) throw std::invalid_argument(\"\
    nonpositive surd denominator\");\n            if (square) {\n                p.x.a\
    \ += r*p.x.b; p.x.b = 0;\n                p.y.a += r*p.y.b; p.y.b = 0;\n     \
    \       }\n            p.x = reduce(std::move(p.x));\n            p.y = reduce(std::move(p.y));\n\
    \            if (v.empty() || compare(v.back(),p) != 0) v.push_back(std::move(p));\n\
    \        }\n        if (v.size() > 1 && compare(v.front(),v.back()) == 0) v.pop_back();\n\
    \        if (v.size() < 3) invalid_polygon();\n        const auto cmp = [&](const\
    \ Vertex& a, const Vertex& b) { return compare(a,b) < 0; };\n        const auto\
    \ [a,b] = std::minmax_element(v.begin(),v.end(),cmp);\n        if (compare(a->x,b->x)\
    \ == 0) invalid_polygon();\n        const auto lo = static_cast<std::size_t>(a-v.begin());\n\
    \        const auto hi = static_cast<std::size_t>(b-v.begin());\n        auto\
    \ one = chain(v,lo,hi,true);\n        auto two = chain(v,lo,hi,false);\n     \
    \   // At least one sample distinguishes the two piecewise-linear graphs.\n  \
    \      // Validate every union breakpoint before relying on their order.\n   \
    \     int order = 0;\n        walk(one,two,[&](const Piece& p, const Piece& q,\
    \ const Surd& l, const Surd& rr, bool) {\n            for (const Surd* x : {&l,&rr})\
    \ {\n                const int cmp_y = compare(at(p.line,*x),at(q.line,*x));\n\
    \                if (!cmp_y) continue;\n                if (order && cmp_y !=\
    \ order) invalid_polygon();\n                order = cmp_y;\n            }\n \
    \       });\n        if (!order) invalid_polygon();\n        if (order > 0) one.swap(two);\n\
    \        if (compare(at(one.front().line,a->x),a->y)!=0 ||\n            compare(at(two.back().line,b->x),b->y)!=0)\
    \ invalid_polygon();\n        for (std::size_t i=1; i<one.size(); ++i)\n     \
    \       if (compare(one[i-1].line.slope,one[i].line.slope) > 0) invalid_polygon();\n\
    \        for (std::size_t i=1; i<two.size(); ++i)\n            if (compare(two[i-1].line.slope,two[i].line.slope)\
    \ < 0) invalid_polygon();\n\n        walk(one,two,[&](const Piece& low, const\
    \ Piece& up, const Surd& l, const Surd& rr, bool final) {\n            Int first\
    \ = ceil(l), last = final ? moments_.floor(rr) : Int(ceil(rr)-1);\n          \
    \  if (first < xmin) first = xmin;\n            if (last > xmax) last = xmax;\n\
    \            if (first > last) return;\n            Slice s{std::move(first),std::move(last),up.line,\n\
    \                    {negate(low.line.slope),negate(low.line.intercept)},totals_.count,0};\n\
    \            const auto t = rows(s,s.last);\n            totals_.count += t.count;\n\
    \            totals_.xsum += t.xsum;\n            totals_.ysum += t.ysum;\n  \
    \          s.end_count = totals_.count;\n            slices_.push_back(std::move(s));\n\
    \        });\n    }\n\n    [[nodiscard]] const Totals& totals() const { return\
    \ totals_; }\n\n    [[nodiscard]] Int rank_less(std::int64_t x, const Int& y)\
    \ const {\n        const Int xx = x;\n        auto it = std::lower_bound(slices_.begin(),slices_.end(),xx,\n\
    \            [](const Slice& s, const Int& key) { return s.last < key; });\n \
    \       if (it == slices_.end()) return totals_.count;\n        if (xx < it->first)\
    \ return it->prefix;\n        Int ans = it->prefix;\n        if (it->first < xx)\
    \ ans += rows(*it,Int(xx-1)).count;\n        const Surd sx{xx,0,1};\n        const\
    \ Int v = moments_.floor(at(it->negative_lower,sx));\n        const Int count\
    \ = moments_.floor(at(it->upper,sx))+v+1;\n        const Int k = y+v;\n      \
    \  return ans+(k<0 ? Int(0) : std::min(k,count));\n    }\n\n    // Throws on a\
    \ negative or unavailable zero-based index.\n    [[nodiscard]] Point kth(const\
    \ Int& k) const {\n        if (k < 0 || k >= totals_.count) throw std::out_of_range(\"\
    lattice point rank\");\n        const auto it = std::upper_bound(slices_.begin(),slices_.end(),k,\n\
    \            [](const Int& key, const Slice& s) { return key < s.end_count; });\n\
    \        const Int target = k-it->prefix;\n        Int l = it->first, r = it->last;\n\
    \        // below is the count through l-1.\n        Int below = 0;\n        while\
    \ (l < r) {\n            const Int mid = l+(r-l)/2;\n            const Int pref\
    \ = rows(*it,mid).count;\n            if (pref > target) r = mid;\n          \
    \  else { l = mid+1; below = pref; }\n        }\n        return {static_cast<std::int64_t>(l),target-below-moments_.floor(at(it->negative_lower,{l,0,1}))};\n\
    \    }\n\nprivate:\n    struct Line { Surd slope, intercept; };\n    struct Piece\
    \ { Surd left,right; Line line; };\n    struct Slice { Int first,last; Line upper,negative_lower;\
    \ Int prefix,end_count; };\n    Moments moments_;\n    Int d_;\n    Totals totals_;\n\
    \    std::vector<Slice> slices_;\n\n    [[noreturn]] static void invalid_polygon()\
    \ { throw std::invalid_argument(\"not a positive-area cyclic convex polygon\"\
    ); }\n    static Int gcd(Int a,Int b) {\n        if (a<0) a=-a;\n        if (b<0)\
    \ b=-b;\n        while (b!=0) { Int r=a%b; a=std::move(b); b=std::move(r); }\n\
    \        return a;\n    }\n    static Surd reduce(Surd x) {\n        if (x.c<0)\
    \ { x.a=-x.a; x.b=-x.b; x.c=-x.c; }\n        const Int g=gcd(gcd(x.a,x.b),x.c);\n\
    \        return {x.a/g,x.b/g,x.c/g};\n    }\n    static Surd negate(const Surd&\
    \ x) { return {-x.a,-x.b,x.c}; }\n    static Surd add(const Surd& x,const Surd&\
    \ y) {\n        return reduce({x.a*y.c+y.a*x.c,x.b*y.c+y.b*x.c,x.c*y.c});\n  \
    \  }\n    static Surd difference(const Surd& x,const Surd& y) { return add(x,negate(y));\
    \ }\n    Surd product(const Surd& x,const Surd& y) const {\n        return reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});\n\
    \    }\n    Surd inverse(const Surd& x) const {\n        return reduce({x.a*x.c,-x.b*x.c,x.a*x.a-d_*x.b*x.b});\n\
    \    }\n    int compare(const Surd& x,const Surd& y) const {\n        const Int\
    \ a=x.a*y.c-y.a*x.c, b=x.b*y.c-y.b*x.c;\n        const int sa=(a>0)-(a<0), sb=(b>0)-(b<0);\n\
    \        if (!sa) return sb;\n        if (!sb || sa==sb) return sa;\n        const\
    \ Int aa=a*a, bb=b*b*d_;\n        return aa==bb ? 0 : aa>bb ? sa : sb;\n    }\n\
    \    int compare(const Vertex& x,const Vertex& y) const {\n        const int c=compare(x.x,y.x);\n\
    \        return c ? c : compare(x.y,y.y);\n    }\n    Surd at(const Line& line,const\
    \ Surd& x) const {\n        return add(product(line.slope,x),line.intercept);\n\
    \    }\n    Int ceil(const Surd& x) const { return -moments_.floor(negate(x));\
    \ }\n\n    std::vector<Piece> chain(const std::vector<Vertex>& v,std::size_t i,std::size_t\
    \ j,bool fwd) const {\n        const Surd& left=v[i].x;\n        const Surd& right=v[j].x;\n\
    \        std::vector<Piece> out;\n        int vertical_direction=0;\n        while\
    \ (i!=j) {\n            const auto next=fwd ? (i+1==v.size()?0:i+1) : (i?i-1:v.size()-1);\n\
    \            const auto& a=v[i];\n            const auto& b=v[next];\n       \
    \     const int dx=compare(a.x,b.x);\n            if (dx>0) invalid_polygon();\n\
    \            if (!dx) {\n                if (compare(a.x,left)!=0 && compare(a.x,right)!=0)\
    \ invalid_polygon();\n                const int dy=compare(a.y,b.y);\n       \
    \         if (vertical_direction && dy!=vertical_direction) invalid_polygon();\n\
    \                vertical_direction=dy;\n            } else {\n              \
    \  vertical_direction=0;\n                auto slope=product(difference(b.y,a.y),inverse(difference(b.x,a.x)));\n\
    \                auto intercept=difference(a.y,product(slope,a.x));\n        \
    \        out.push_back({a.x,b.x,{std::move(slope),std::move(intercept)}});\n \
    \           }\n            i=next;\n        }\n        return out;\n    }\n  \
    \  template<class Emit>\n    void walk(const std::vector<Piece>& a,const std::vector<Piece>&\
    \ b,Emit emit) const {\n        std::size_t i=0,j=0;\n        while (i<a.size()\
    \ && j<b.size()) {\n            const auto& p=a[i];\n            const auto& q=b[j];\n\
    \            const Surd& l=compare(p.left,q.left)>0 ? p.left : q.left;\n     \
    \       const int c=compare(p.right,q.right);\n            const Surd& r=c<0 ?\
    \ p.right : q.right;\n            emit(p,q,l,r,i+1==a.size() && j+1==b.size());\n\
    \            if (c<=0) ++i;\n            if (c>=0) ++j;\n        }\n    }\n  \
    \  Totals small_run(const Slice& s,const Int& first,std::uint64_t n) const {\n\
    \        const Surd x{first,0,1};\n        const auto u=moments_.moments(n,s.upper.slope,at(s.upper,x));\n\
    \        const auto v=moments_.moments(n,s.negative_lower.slope,at(s.negative_lower,x));\n\
    \        const Int nn=n, count=u.sum+v.sum+nn;\n        return {count,first*count+u.index_weighted+v.index_weighted+nn*(nn-1)/2,\n\
    \                u.binomial+u.sum-v.binomial-v.sum};\n    }\n    Totals rows(const\
    \ Slice& s,const Int& last) const {\n        const Int n=last-s.first+1;\n   \
    \     constexpr auto max=std::numeric_limits<std::uint64_t>::max();\n        if\
    \ (n<=max) return small_run(s,s.first,static_cast<std::uint64_t>(n));\n      \
    \  auto a=small_run(s,s.first,max);\n        const auto b=small_run(s,last,1);\n\
    \        return {a.count+b.count,a.xsum+b.xsum,a.ysum+b.ysum};\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ConvexSurdLatticeIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ConvexSurdLatticeIndex.hpp.html\n\
    \n#include \"../math/QuadraticSurdFloorMoments.hpp\"\n\n#include <algorithm>\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Exact integer backend (e.g. boost::multiprecision::cpp_int).\ntemplate<class\
    \ Int>\nclass ConvexSurdLatticeIndex {\n    using Moments = QuadraticSurdFloorMoments<Int>;\n\
    public:\n    using Surd = typename Moments::Surd;\n    struct Vertex { Surd x,\
    \ y; };\n    struct Point { std::int64_t x; Int y; };\n    struct Totals { Int\
    \ count = 0, xsum = 0, ysum = 0; };\n\n    ConvexSurdLatticeIndex(Int radicand,\
    \ std::span<const Vertex> polygon,\n        std::int64_t xmin = std::numeric_limits<std::int64_t>::min(),\n\
    \        std::int64_t xmax = std::numeric_limits<std::int64_t>::max())\n     \
    \   : moments_(radicand), d_(std::move(radicand)) {\n        if (xmin > xmax)\
    \ throw std::invalid_argument(\"reversed lattice x clip\");\n        const Int\
    \ r = moments_.floor({0,1,1});\n        const bool square = r*r == d_;\n     \
    \   std::vector<Vertex> v;\n        v.reserve(polygon.size());\n        for (auto\
    \ p : polygon) {\n            if (p.x.c <= 0 || p.y.c <= 0) throw std::invalid_argument(\"\
    nonpositive surd denominator\");\n            if (square) {\n                p.x.a\
    \ += r*p.x.b; p.x.b = 0;\n                p.y.a += r*p.y.b; p.y.b = 0;\n     \
    \       }\n            p.x = reduce(std::move(p.x));\n            p.y = reduce(std::move(p.y));\n\
    \            if (v.empty() || compare(v.back(),p) != 0) v.push_back(std::move(p));\n\
    \        }\n        if (v.size() > 1 && compare(v.front(),v.back()) == 0) v.pop_back();\n\
    \        if (v.size() < 3) invalid_polygon();\n        const auto cmp = [&](const\
    \ Vertex& a, const Vertex& b) { return compare(a,b) < 0; };\n        const auto\
    \ [a,b] = std::minmax_element(v.begin(),v.end(),cmp);\n        if (compare(a->x,b->x)\
    \ == 0) invalid_polygon();\n        const auto lo = static_cast<std::size_t>(a-v.begin());\n\
    \        const auto hi = static_cast<std::size_t>(b-v.begin());\n        auto\
    \ one = chain(v,lo,hi,true);\n        auto two = chain(v,lo,hi,false);\n     \
    \   // At least one sample distinguishes the two piecewise-linear graphs.\n  \
    \      // Validate every union breakpoint before relying on their order.\n   \
    \     int order = 0;\n        walk(one,two,[&](const Piece& p, const Piece& q,\
    \ const Surd& l, const Surd& rr, bool) {\n            for (const Surd* x : {&l,&rr})\
    \ {\n                const int cmp_y = compare(at(p.line,*x),at(q.line,*x));\n\
    \                if (!cmp_y) continue;\n                if (order && cmp_y !=\
    \ order) invalid_polygon();\n                order = cmp_y;\n            }\n \
    \       });\n        if (!order) invalid_polygon();\n        if (order > 0) one.swap(two);\n\
    \        if (compare(at(one.front().line,a->x),a->y)!=0 ||\n            compare(at(two.back().line,b->x),b->y)!=0)\
    \ invalid_polygon();\n        for (std::size_t i=1; i<one.size(); ++i)\n     \
    \       if (compare(one[i-1].line.slope,one[i].line.slope) > 0) invalid_polygon();\n\
    \        for (std::size_t i=1; i<two.size(); ++i)\n            if (compare(two[i-1].line.slope,two[i].line.slope)\
    \ < 0) invalid_polygon();\n\n        walk(one,two,[&](const Piece& low, const\
    \ Piece& up, const Surd& l, const Surd& rr, bool final) {\n            Int first\
    \ = ceil(l), last = final ? moments_.floor(rr) : Int(ceil(rr)-1);\n          \
    \  if (first < xmin) first = xmin;\n            if (last > xmax) last = xmax;\n\
    \            if (first > last) return;\n            Slice s{std::move(first),std::move(last),up.line,\n\
    \                    {negate(low.line.slope),negate(low.line.intercept)},totals_.count,0};\n\
    \            const auto t = rows(s,s.last);\n            totals_.count += t.count;\n\
    \            totals_.xsum += t.xsum;\n            totals_.ysum += t.ysum;\n  \
    \          s.end_count = totals_.count;\n            slices_.push_back(std::move(s));\n\
    \        });\n    }\n\n    [[nodiscard]] const Totals& totals() const { return\
    \ totals_; }\n\n    [[nodiscard]] Int rank_less(std::int64_t x, const Int& y)\
    \ const {\n        const Int xx = x;\n        auto it = std::lower_bound(slices_.begin(),slices_.end(),xx,\n\
    \            [](const Slice& s, const Int& key) { return s.last < key; });\n \
    \       if (it == slices_.end()) return totals_.count;\n        if (xx < it->first)\
    \ return it->prefix;\n        Int ans = it->prefix;\n        if (it->first < xx)\
    \ ans += rows(*it,Int(xx-1)).count;\n        const Surd sx{xx,0,1};\n        const\
    \ Int v = moments_.floor(at(it->negative_lower,sx));\n        const Int count\
    \ = moments_.floor(at(it->upper,sx))+v+1;\n        const Int k = y+v;\n      \
    \  return ans+(k<0 ? Int(0) : std::min(k,count));\n    }\n\n    // Throws on a\
    \ negative or unavailable zero-based index.\n    [[nodiscard]] Point kth(const\
    \ Int& k) const {\n        if (k < 0 || k >= totals_.count) throw std::out_of_range(\"\
    lattice point rank\");\n        const auto it = std::upper_bound(slices_.begin(),slices_.end(),k,\n\
    \            [](const Int& key, const Slice& s) { return key < s.end_count; });\n\
    \        const Int target = k-it->prefix;\n        Int l = it->first, r = it->last;\n\
    \        // below is the count through l-1.\n        Int below = 0;\n        while\
    \ (l < r) {\n            const Int mid = l+(r-l)/2;\n            const Int pref\
    \ = rows(*it,mid).count;\n            if (pref > target) r = mid;\n          \
    \  else { l = mid+1; below = pref; }\n        }\n        return {static_cast<std::int64_t>(l),target-below-moments_.floor(at(it->negative_lower,{l,0,1}))};\n\
    \    }\n\nprivate:\n    struct Line { Surd slope, intercept; };\n    struct Piece\
    \ { Surd left,right; Line line; };\n    struct Slice { Int first,last; Line upper,negative_lower;\
    \ Int prefix,end_count; };\n    Moments moments_;\n    Int d_;\n    Totals totals_;\n\
    \    std::vector<Slice> slices_;\n\n    [[noreturn]] static void invalid_polygon()\
    \ { throw std::invalid_argument(\"not a positive-area cyclic convex polygon\"\
    ); }\n    static Int gcd(Int a,Int b) {\n        if (a<0) a=-a;\n        if (b<0)\
    \ b=-b;\n        while (b!=0) { Int r=a%b; a=std::move(b); b=std::move(r); }\n\
    \        return a;\n    }\n    static Surd reduce(Surd x) {\n        if (x.c<0)\
    \ { x.a=-x.a; x.b=-x.b; x.c=-x.c; }\n        const Int g=gcd(gcd(x.a,x.b),x.c);\n\
    \        return {x.a/g,x.b/g,x.c/g};\n    }\n    static Surd negate(const Surd&\
    \ x) { return {-x.a,-x.b,x.c}; }\n    static Surd add(const Surd& x,const Surd&\
    \ y) {\n        return reduce({x.a*y.c+y.a*x.c,x.b*y.c+y.b*x.c,x.c*y.c});\n  \
    \  }\n    static Surd difference(const Surd& x,const Surd& y) { return add(x,negate(y));\
    \ }\n    Surd product(const Surd& x,const Surd& y) const {\n        return reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});\n\
    \    }\n    Surd inverse(const Surd& x) const {\n        return reduce({x.a*x.c,-x.b*x.c,x.a*x.a-d_*x.b*x.b});\n\
    \    }\n    int compare(const Surd& x,const Surd& y) const {\n        const Int\
    \ a=x.a*y.c-y.a*x.c, b=x.b*y.c-y.b*x.c;\n        const int sa=(a>0)-(a<0), sb=(b>0)-(b<0);\n\
    \        if (!sa) return sb;\n        if (!sb || sa==sb) return sa;\n        const\
    \ Int aa=a*a, bb=b*b*d_;\n        return aa==bb ? 0 : aa>bb ? sa : sb;\n    }\n\
    \    int compare(const Vertex& x,const Vertex& y) const {\n        const int c=compare(x.x,y.x);\n\
    \        return c ? c : compare(x.y,y.y);\n    }\n    Surd at(const Line& line,const\
    \ Surd& x) const {\n        return add(product(line.slope,x),line.intercept);\n\
    \    }\n    Int ceil(const Surd& x) const { return -moments_.floor(negate(x));\
    \ }\n\n    std::vector<Piece> chain(const std::vector<Vertex>& v,std::size_t i,std::size_t\
    \ j,bool fwd) const {\n        const Surd& left=v[i].x;\n        const Surd& right=v[j].x;\n\
    \        std::vector<Piece> out;\n        int vertical_direction=0;\n        while\
    \ (i!=j) {\n            const auto next=fwd ? (i+1==v.size()?0:i+1) : (i?i-1:v.size()-1);\n\
    \            const auto& a=v[i];\n            const auto& b=v[next];\n       \
    \     const int dx=compare(a.x,b.x);\n            if (dx>0) invalid_polygon();\n\
    \            if (!dx) {\n                if (compare(a.x,left)!=0 && compare(a.x,right)!=0)\
    \ invalid_polygon();\n                const int dy=compare(a.y,b.y);\n       \
    \         if (vertical_direction && dy!=vertical_direction) invalid_polygon();\n\
    \                vertical_direction=dy;\n            } else {\n              \
    \  vertical_direction=0;\n                auto slope=product(difference(b.y,a.y),inverse(difference(b.x,a.x)));\n\
    \                auto intercept=difference(a.y,product(slope,a.x));\n        \
    \        out.push_back({a.x,b.x,{std::move(slope),std::move(intercept)}});\n \
    \           }\n            i=next;\n        }\n        return out;\n    }\n  \
    \  template<class Emit>\n    void walk(const std::vector<Piece>& a,const std::vector<Piece>&\
    \ b,Emit emit) const {\n        std::size_t i=0,j=0;\n        while (i<a.size()\
    \ && j<b.size()) {\n            const auto& p=a[i];\n            const auto& q=b[j];\n\
    \            const Surd& l=compare(p.left,q.left)>0 ? p.left : q.left;\n     \
    \       const int c=compare(p.right,q.right);\n            const Surd& r=c<0 ?\
    \ p.right : q.right;\n            emit(p,q,l,r,i+1==a.size() && j+1==b.size());\n\
    \            if (c<=0) ++i;\n            if (c>=0) ++j;\n        }\n    }\n  \
    \  Totals small_run(const Slice& s,const Int& first,std::uint64_t n) const {\n\
    \        const Surd x{first,0,1};\n        const auto u=moments_.moments(n,s.upper.slope,at(s.upper,x));\n\
    \        const auto v=moments_.moments(n,s.negative_lower.slope,at(s.negative_lower,x));\n\
    \        const Int nn=n, count=u.sum+v.sum+nn;\n        return {count,first*count+u.index_weighted+v.index_weighted+nn*(nn-1)/2,\n\
    \                u.binomial+u.sum-v.binomial-v.sum};\n    }\n    Totals rows(const\
    \ Slice& s,const Int& last) const {\n        const Int n=last-s.first+1;\n   \
    \     constexpr auto max=std::numeric_limits<std::uint64_t>::max();\n        if\
    \ (n<=max) return small_run(s,s.first,static_cast<std::uint64_t>(n));\n      \
    \  auto a=small_run(s,s.first,max);\n        const auto b=small_run(s,last,1);\n\
    \        return {a.count+b.count,a.xsum+b.xsum,a.ysum+b.ysum};\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/math/QuadraticSurdFloorMoments.hpp
  isVerificationFile: false
  path: daily/geometry/ConvexSurdLatticeIndex.hpp
  requiredBy:
  - verify/custom/convex_surd_lattice_index.cpp
  - tests/convex_surd_lattice_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ConvexSurdLatticeIndex.hpp
layout: document
title: "\u4E8C\u6B21\u4F53\uFF08\u6709\u7406\u6570\u30FB\u4E8C\u6B21\u7121\u7406\u6570\
  \uFF09\u5EA7\u6A19\u306E\u51F8\u591A\u89D2\u5F62\u5185\u683C\u5B50\u70B9\u6570\u30FB\
  \u5EA7\u6A19\u548C\u30FB\u9806\u4F4D"
---

同じ二次体に頂点を持つ閉凸多角形の格子点を列挙せずに数えます。
座標和に加え、辞書順の順位と逆引きを求められます。
負座標、境界上の点、整数でない左右端にも対応します。

## API

- `ConvexSurdLatticeIndex<Int>::Surd{a,b,c}` は $(a+b\sqrt D)/c$。
  $D\ge 0$、$c>0$。平方数の $D$ は有理数として処理します。
  `Int` に符号付き任意精度整数（例：`boost::multiprecision::cpp_int`）を使用してください。
  固定幅整数のオーバーフローは検査しません。
- `ConvexSurdLatticeIndex<Int>(D, polygon, xmin, xmax)`：
  `Vertex{x,y}` を時計回りまたは反時計回りに渡します。
  **面積が正**の凸多角形に限ります。連続する重複頂点、先頭の再掲、辺上の冗長頂点は許可します。
  自己交差、非凸、退化した多角形、反転したクリップは `std::invalid_argument`。
  `xmin,xmax` は両端を含む符号付き 64 ビットの x 範囲で、省略時は全域。
  多角形が範囲外なら結果は空です。 y に固定幅の制約はありません。
- `totals()` は `{count,xsum,ysum}`（いずれも `Int`）への const 参照。
- `rank_less(x,y)` は点 `(x,y)` より辞書順で小さい格子点の個数。
  点自身が多角形内にある必要はありません。
- `kth(k)` は 0 始まりの順位から `{x,y}` を返し、範囲外なら `std::out_of_range`。

左右端からの二つの連鎖を走査して上下境界を確認し、頂点の x 座標で区間を分けます。
各縦列の整数 y 範囲は `[-floor(-lower), floor(upper)]`。
上下境界がそれぞれ一次式の区間では二次無理数の床関数モーメントを使い、
個数と座標和を同時に得ます。2^64 列が一つの区間に入る場合も二回に分けて処理します。

頂点数 $v$、クリップの幅 $W$ とすると、構築 $O(v\log W)$、
順位 $O(\log v+\log W)$、逆引き $O(\log v+\log^2 W)$ の算術ステップ。
空区間や幅 1 の処理は定数回です。保存する区間数は $O(v)$。
整数のビット長に依存する比較・約分・平方根などのコストと一時領域は別です。

```cpp
#include "daily/geometry/ConvexSurdLatticeIndex.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <cassert>
#include <vector>
int main() {
    using Index = eez::daily::ConvexSurdLatticeIndex<boost::multiprecision::cpp_int>;
    Index::Surd zero{0,0,1}, root2{0,1,1};
    std::vector<Index::Vertex> box = { {zero,zero}, {root2,zero}, {root2,root2}, {zero,root2} };
    Index grid(2,box);
    assert(grid.totals().count==4);
    assert(grid.rank_less(1,0)==2);
}
```

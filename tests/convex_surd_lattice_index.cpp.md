---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/ConvexSurdLatticeIndex.hpp
    title: "\u4E8C\u6B21\u4F53\uFF08\u6709\u7406\u6570\u30FB\u4E8C\u6B21\u7121\u7406\
      \u6570\uFF09\u5EA7\u6A19\u306E\u51F8\u591A\u89D2\u5F62\u5185\u683C\u5B50\u70B9\
      \u6570\u30FB\u5EA7\u6A19\u548C\u30FB\u9806\u4F4D"
  - icon: ':warning:'
    path: daily/math/QuadraticSurdFloorMoments.hpp
    title: "\u4E8C\u6B21\u7121\u7406\u6570\u306E\u5E8A\u95A2\u6570\u30E2\u30FC\u30E1\
      \u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    } // namespace eez::daily\n#line 2 \"tests/convex_surd_lattice_index.cpp\"\n#include\
    \ <boost/multiprecision/cpp_int.hpp>\n#include <cassert>\n#include <iostream>\n\
    #include <random>\n\nusing I=boost::multiprecision::cpp_int;\nusing Index=eez::daily::ConvexSurdLatticeIndex<I>;\n\
    using S=Index::Surd;\nusing V=Index::Vertex;\nstatic S z(I value) { return {std::move(value),0,1};\
    \ }\n\nstruct Pair { I a,b; };\nstatic Pair minus(Pair a,Pair b) { return {a.a-b.a,a.b-b.b};\
    \ }\nstatic Pair mul(Pair a,Pair b,int d) { return {a.a*b.a+d*a.b*b.b,a.a*b.b+a.b*b.a};\
    \ }\nstatic int sign(const Pair& p,int d) {\n    if (d==0 || p.b==0) return (p.a>0)-(p.a<0);\n\
    \    if (p.a>=0 && p.b>=0) return 1;\n    if (p.a<=0 && p.b<=0) return -1;\n \
    \   const I c=p.a*p.a-d*p.b*p.b;\n    return ((c>0)-(c<0))*(p.a>0 ? 1 : -1);\n\
    }\nstatic bool inside(const std::vector<V>& v,int d,int x,int y) {\n    int orientation=0;\n\
    \    for (std::size_t i=0;i<v.size();++i) {\n        const auto& a=v[i];\n   \
    \     const auto& b=v[(i+1)%v.size()];\n        assert(a.x.c==b.x.c && a.x.c==a.y.c\
    \ && a.y.c==b.y.c);\n        const Pair dx{b.x.a-a.x.a,b.x.b-a.x.b}, dy{b.y.a-a.y.a,b.y.b-a.y.b};\n\
    \        const Pair px{x*a.x.c-a.x.a,-a.x.b}, py{y*a.y.c-a.y.a,-a.y.b};\n    \
    \    const int side=sign(minus(mul(dx,py,d),mul(dy,px,d)),d);\n        if (!side)\
    \ continue;\n        if (orientation && side!=orientation) return false;\n   \
    \     orientation=side;\n    }\n    return true;\n}\n\nint main() {\n    std::mt19937\
    \ rng(10842);\n    const std::vector<std::pair<int,int>> shapes[]={\n        {{0,0},{3,0},{3,3},{0,3}},\n\
    \        {{0,0},{2,-1},{4,0},{5,2},{2,4},{-1,2}},\n        {{0,0},{4,0},{0,4}},\n\
    \        {{0,0},{1,0},{3,0},{3,1},{3,3},{0,3},{0,2}}\n    };\n    std::size_t\
    \ membership=0, ranks=0;\n    for (int t=0;t<1300;++t) {\n        auto poly=shapes[rng()%4];\n\
    \        int d=std::vector<int>{0,1,2,3,5,9}[rng()%6];\n        int x0=int(rng()%7)-3,\
    \ y0=int(rng()%7)-3, den=1+rng()%4;\n        int a=rng()%5,b=int(rng()%5)-2,c=int(rng()%5)-2,f=1+rng()%3;\n\
    \        if (a*f-b*c==0) { a=2; b=c=0; }\n        int irr=int(rng()%3)-1;\n  \
    \      // Irrational triangular shear x -> x+i sqrt(d) y preserves orientation.\n\
    \        std::vector<V> v;\n        for (auto [x,y]:poly) {\n            I xx=a*x+b*y,\
    \ yy=c*x+f*y;\n            v.push_back({{xx+x0,irr*yy,den},{yy+y0,1,den}});\n\
    \        }\n        std::rotate(v.begin(),v.begin()+rng()%v.size(),v.end());\n\
    \        if (rng()%2) std::reverse(v.begin(),v.end());\n        if (rng()%2) v.push_back(v.front());\n\
    \        if (rng()%2) { auto a0=v.front(); v.insert(v.begin()+1,std::move(a0));\
    \ }\n        int xmin=int(rng()%15)-12,xmax=xmin+rng()%28;\n        Index index(d,v,xmin,xmax);\n\
    \        std::vector<std::pair<int,int>> expected;\n        I sx=0,sy=0;\n   \
    \     for (int x=xmin;x<=xmax;++x) for (int y=-40;y<=40;++y) {\n            ++membership;\n\
    \            if (!inside(v,d,x,y)) continue;\n            expected.emplace_back(x,y);\n\
    \            sx+=x; sy+=y;\n        }\n        const auto& total=index.totals();\n\
    \        assert(total.count==expected.size() && total.xsum==sx && total.ysum==sy);\n\
    \        for (std::size_t i=0;i<expected.size();++i) {\n            auto p=index.kth(i);\n\
    \            assert(p.x==expected[i].first && p.y==expected[i].second);\n    \
    \        assert(index.rank_less(p.x,p.y)==i);\n            ++ranks;\n        }\n\
    \        for (int i=0;i<16;++i) {\n            const std::pair<int,int> key{int(rng()%38)-19,int(rng()%90)-45};\n\
    \            assert(index.rank_less(key.first,key.second)==\n                \
    \   std::lower_bound(expected.begin(),expected.end(),key)-expected.begin());\n\
    \            ++ranks;\n        }\n    }\n\n    const I low=INT64_MIN, high=INT64_MAX,\
    \ width=I(1)<<64, full=I(1)<<128;\n    const std::vector<V> rect={ {z(low),z(low)},\
    \ {z(high),z(low)}, {z(high),z(high)}, {z(low),z(high)} };\n    Index wide(13,rect);\n\
    \    assert(wide.totals().count==full);\n    assert(wide.totals().xsum==-(full/2)\
    \ && wide.totals().ysum==-(full/2));\n    assert(wide.rank_less(INT64_MAX,high)==full-1);\n\
    \    assert(wide.rank_less(0,0)==(full+width)/2);\n    auto p=wide.kth(full-1);\n\
    \    assert(p.x==INT64_MAX && p.y==high);\n    p=wide.kth(width);\n    assert(p.x==INT64_MIN+1\
    \ && p.y==low);\n    p=wide.kth(0);\n    assert(p.x==INT64_MIN && p.y==low);\n\
    \    bool rejected=false;\n    try { (void)wide.kth(full); } catch (const std::out_of_range&)\
    \ {rejected=true;}\n    assert(rejected);\n\n    // Pell near-cancellation: (1+sqrt(2))^150\
    \ is huge, its conjugate positive tiny.\n    Pair pell{1,0};\n    for (int i=0;i<150;++i)\
    \ pell=mul(pell,{1,1},2);\n    const S tiny{pell.a,-pell.b,1};\n    const std::vector<V>\
    \ skinny={ {z(low),tiny}, {z(high),tiny},\n        {z(high),{tiny.a+1,tiny.b,1}},\
    \ {z(low),{tiny.a+1,tiny.b,1}} };\n    Index thin(2,skinny);\n    assert(thin.totals().count==width\
    \ && thin.totals().xsum==-(width/2) && thin.totals().ysum==width);\n    assert(thin.kth(width-1).x==INT64_MAX\
    \ && thin.kth(width-1).y==1);\n\n    const std::vector<std::vector<std::pair<int,int>>>\
    \ invalid = {\n        {{0,0},{1,1},{2,2}}, {{0,0},{2,2},{0,2},{2,0}},\n     \
    \   {{0,0},{1,0},{1,1},{0,1},{0,0},{1,0},{1,1},{0,1}},\n        {{0,0},{0,1},{2,0},{2,3},{0,3},{0,2}},\n\
    \        {{0,0},{2,0},{2,2},{1,1},{0,2}},\n        {{0,0},{2,0},{2,1},{1,1},{1,2},{0,2}}\n\
    \    };\n    for (const auto& vertices:invalid) {\n        std::vector<V> v;\n\
    \        for (auto [x,y]:vertices) v.push_back({z(x),z(y)});\n        bool bad=false;\n\
    \        try { (void)Index(2,v); } catch (const std::invalid_argument&) {bad=true;}\n\
    \        assert(bad);\n    }\n    Index empty(2,rect,0,0);\n    assert(empty.totals().count==width);\n\
    \    Index clipped(2,skinny,0,0);\n    assert(clipped.rank_less(-1,2)==0 && clipped.rank_less(1,-9999)==1);\n\
    \    std::cout<<membership<<\" exact halfplane membership checks, \"<<ranks<<\"\
    \ ranks\\n\";\n}\n"
  code: "#include \"../daily/geometry/ConvexSurdLatticeIndex.hpp\"\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #include <cassert>\n#include <iostream>\n#include <random>\n\nusing I=boost::multiprecision::cpp_int;\n\
    using Index=eez::daily::ConvexSurdLatticeIndex<I>;\nusing S=Index::Surd;\nusing\
    \ V=Index::Vertex;\nstatic S z(I value) { return {std::move(value),0,1}; }\n\n\
    struct Pair { I a,b; };\nstatic Pair minus(Pair a,Pair b) { return {a.a-b.a,a.b-b.b};\
    \ }\nstatic Pair mul(Pair a,Pair b,int d) { return {a.a*b.a+d*a.b*b.b,a.a*b.b+a.b*b.a};\
    \ }\nstatic int sign(const Pair& p,int d) {\n    if (d==0 || p.b==0) return (p.a>0)-(p.a<0);\n\
    \    if (p.a>=0 && p.b>=0) return 1;\n    if (p.a<=0 && p.b<=0) return -1;\n \
    \   const I c=p.a*p.a-d*p.b*p.b;\n    return ((c>0)-(c<0))*(p.a>0 ? 1 : -1);\n\
    }\nstatic bool inside(const std::vector<V>& v,int d,int x,int y) {\n    int orientation=0;\n\
    \    for (std::size_t i=0;i<v.size();++i) {\n        const auto& a=v[i];\n   \
    \     const auto& b=v[(i+1)%v.size()];\n        assert(a.x.c==b.x.c && a.x.c==a.y.c\
    \ && a.y.c==b.y.c);\n        const Pair dx{b.x.a-a.x.a,b.x.b-a.x.b}, dy{b.y.a-a.y.a,b.y.b-a.y.b};\n\
    \        const Pair px{x*a.x.c-a.x.a,-a.x.b}, py{y*a.y.c-a.y.a,-a.y.b};\n    \
    \    const int side=sign(minus(mul(dx,py,d),mul(dy,px,d)),d);\n        if (!side)\
    \ continue;\n        if (orientation && side!=orientation) return false;\n   \
    \     orientation=side;\n    }\n    return true;\n}\n\nint main() {\n    std::mt19937\
    \ rng(10842);\n    const std::vector<std::pair<int,int>> shapes[]={\n        {{0,0},{3,0},{3,3},{0,3}},\n\
    \        {{0,0},{2,-1},{4,0},{5,2},{2,4},{-1,2}},\n        {{0,0},{4,0},{0,4}},\n\
    \        {{0,0},{1,0},{3,0},{3,1},{3,3},{0,3},{0,2}}\n    };\n    std::size_t\
    \ membership=0, ranks=0;\n    for (int t=0;t<1300;++t) {\n        auto poly=shapes[rng()%4];\n\
    \        int d=std::vector<int>{0,1,2,3,5,9}[rng()%6];\n        int x0=int(rng()%7)-3,\
    \ y0=int(rng()%7)-3, den=1+rng()%4;\n        int a=rng()%5,b=int(rng()%5)-2,c=int(rng()%5)-2,f=1+rng()%3;\n\
    \        if (a*f-b*c==0) { a=2; b=c=0; }\n        int irr=int(rng()%3)-1;\n  \
    \      // Irrational triangular shear x -> x+i sqrt(d) y preserves orientation.\n\
    \        std::vector<V> v;\n        for (auto [x,y]:poly) {\n            I xx=a*x+b*y,\
    \ yy=c*x+f*y;\n            v.push_back({{xx+x0,irr*yy,den},{yy+y0,1,den}});\n\
    \        }\n        std::rotate(v.begin(),v.begin()+rng()%v.size(),v.end());\n\
    \        if (rng()%2) std::reverse(v.begin(),v.end());\n        if (rng()%2) v.push_back(v.front());\n\
    \        if (rng()%2) { auto a0=v.front(); v.insert(v.begin()+1,std::move(a0));\
    \ }\n        int xmin=int(rng()%15)-12,xmax=xmin+rng()%28;\n        Index index(d,v,xmin,xmax);\n\
    \        std::vector<std::pair<int,int>> expected;\n        I sx=0,sy=0;\n   \
    \     for (int x=xmin;x<=xmax;++x) for (int y=-40;y<=40;++y) {\n            ++membership;\n\
    \            if (!inside(v,d,x,y)) continue;\n            expected.emplace_back(x,y);\n\
    \            sx+=x; sy+=y;\n        }\n        const auto& total=index.totals();\n\
    \        assert(total.count==expected.size() && total.xsum==sx && total.ysum==sy);\n\
    \        for (std::size_t i=0;i<expected.size();++i) {\n            auto p=index.kth(i);\n\
    \            assert(p.x==expected[i].first && p.y==expected[i].second);\n    \
    \        assert(index.rank_less(p.x,p.y)==i);\n            ++ranks;\n        }\n\
    \        for (int i=0;i<16;++i) {\n            const std::pair<int,int> key{int(rng()%38)-19,int(rng()%90)-45};\n\
    \            assert(index.rank_less(key.first,key.second)==\n                \
    \   std::lower_bound(expected.begin(),expected.end(),key)-expected.begin());\n\
    \            ++ranks;\n        }\n    }\n\n    const I low=INT64_MIN, high=INT64_MAX,\
    \ width=I(1)<<64, full=I(1)<<128;\n    const std::vector<V> rect={ {z(low),z(low)},\
    \ {z(high),z(low)}, {z(high),z(high)}, {z(low),z(high)} };\n    Index wide(13,rect);\n\
    \    assert(wide.totals().count==full);\n    assert(wide.totals().xsum==-(full/2)\
    \ && wide.totals().ysum==-(full/2));\n    assert(wide.rank_less(INT64_MAX,high)==full-1);\n\
    \    assert(wide.rank_less(0,0)==(full+width)/2);\n    auto p=wide.kth(full-1);\n\
    \    assert(p.x==INT64_MAX && p.y==high);\n    p=wide.kth(width);\n    assert(p.x==INT64_MIN+1\
    \ && p.y==low);\n    p=wide.kth(0);\n    assert(p.x==INT64_MIN && p.y==low);\n\
    \    bool rejected=false;\n    try { (void)wide.kth(full); } catch (const std::out_of_range&)\
    \ {rejected=true;}\n    assert(rejected);\n\n    // Pell near-cancellation: (1+sqrt(2))^150\
    \ is huge, its conjugate positive tiny.\n    Pair pell{1,0};\n    for (int i=0;i<150;++i)\
    \ pell=mul(pell,{1,1},2);\n    const S tiny{pell.a,-pell.b,1};\n    const std::vector<V>\
    \ skinny={ {z(low),tiny}, {z(high),tiny},\n        {z(high),{tiny.a+1,tiny.b,1}},\
    \ {z(low),{tiny.a+1,tiny.b,1}} };\n    Index thin(2,skinny);\n    assert(thin.totals().count==width\
    \ && thin.totals().xsum==-(width/2) && thin.totals().ysum==width);\n    assert(thin.kth(width-1).x==INT64_MAX\
    \ && thin.kth(width-1).y==1);\n\n    const std::vector<std::vector<std::pair<int,int>>>\
    \ invalid = {\n        {{0,0},{1,1},{2,2}}, {{0,0},{2,2},{0,2},{2,0}},\n     \
    \   {{0,0},{1,0},{1,1},{0,1},{0,0},{1,0},{1,1},{0,1}},\n        {{0,0},{0,1},{2,0},{2,3},{0,3},{0,2}},\n\
    \        {{0,0},{2,0},{2,2},{1,1},{0,2}},\n        {{0,0},{2,0},{2,1},{1,1},{1,2},{0,2}}\n\
    \    };\n    for (const auto& vertices:invalid) {\n        std::vector<V> v;\n\
    \        for (auto [x,y]:vertices) v.push_back({z(x),z(y)});\n        bool bad=false;\n\
    \        try { (void)Index(2,v); } catch (const std::invalid_argument&) {bad=true;}\n\
    \        assert(bad);\n    }\n    Index empty(2,rect,0,0);\n    assert(empty.totals().count==width);\n\
    \    Index clipped(2,skinny,0,0);\n    assert(clipped.rank_less(-1,2)==0 && clipped.rank_less(1,-9999)==1);\n\
    \    std::cout<<membership<<\" exact halfplane membership checks, \"<<ranks<<\"\
    \ ranks\\n\";\n}\n"
  dependsOn:
  - daily/geometry/ConvexSurdLatticeIndex.hpp
  - daily/math/QuadraticSurdFloorMoments.hpp
  isVerificationFile: false
  path: tests/convex_surd_lattice_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/convex_surd_lattice_index.cpp
layout: document
redirect_from:
- /library/tests/convex_surd_lattice_index.cpp
- /library/tests/convex_surd_lattice_index.cpp.html
title: tests/convex_surd_lattice_index.cpp
---

---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/RadicalGrid.hpp
    title: "\u6839\u53F7\u4FC2\u6570\u306E\u4E00\u6B21\u4E0D\u7B49\u5F0F\u7CFB\u3092\
      \u6E80\u305F\u3059\u683C\u5B50\u70B9\u306E\u500B\u6570\u30FB\u5EA7\u6A19\u548C"
  - icon: ':warning:'
    path: fast/optimization/BoundedILP2.hpp
    title: "\u6709\u754C2\u5909\u6570\u6574\u6570\u7DDA\u5F62\u8A08\u753B\uFF08ILP\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/RadicalGrid.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/geometry/RadicalGrid.hpp.html\n\
    #line 2 \"fast/optimization/BoundedILP2.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/BoundedILP2.hpp.html\n\
    #include <algorithm>\n#include <boost/multiprecision/cpp_int.hpp>\n#include <cstddef>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::ilp2 {\nusing Integer = boost::multiprecision::number<boost::multiprecision::cpp_int_backend<>,\n\
    \                                               boost::multiprecision::et_off>;\n\
    struct Box { long long xl, xr, yl, yr; };       // Inclusive.\nstruct Constraint\
    \ { long long a, b, c; };        // a*x + b*y <= c.\nstruct Solution { long long\
    \ x, y; Integer value; };\n\nnamespace detail {\nusing Z = Integer;\n\ninline\
    \ Z floor_div(const Z& x, const Z& d) {\n    Z q = x / d; // d > 0\n    if (x\
    \ < 0 && q*d != x) --q;\n    return q;\n}\ninline Z ceil_div(const Z& x, const\
    \ Z& d) { return -floor_div(-x, d); }\n\n// Restrict [l, r] by a*t <= c.\ninline\
    \ bool clip(const Z& a, const Z& c, Z& l, Z& r) {\n    if (a > 0) r = std::min(r,\
    \ floor_div(c, a));\n    else if (a < 0) l = std::max(l, ceil_div(-c, -a));\n\
    \    else if (c < 0) return false;\n    return l <= r;\n}\n\n// Rational affine\
    \ function (m*t+c)/d, d > 0.\nstruct Line {\n    Z m, c, d;\n    Z eval(const\
    \ Z& t) const { return floor_div(m*t+c, d); }\n\n    Z sum(const Z& l, const Z&\
    \ r) const {\n        // Sum floors over [l,r] by Euclidean descent. First normalize\
    \ signs.\n        Z a=m, b=m*l+c, mod=d, n=r-l+1;\n        Z q=floor_div(a,mod),\
    \ w=floor_div(b,mod);\n        Z z=(n-1)*n/2*q + n*w;\n        a -= q*mod;\n \
    \       b -= w*mod;\n        for (;;) {\n            Z y=a*n+b;\n            if\
    \ (y < mod) return z;\n            n=y/mod;\n            b=y%mod;\n          \
    \  std::swap(a,mod);\n            if (a >= mod) { z += (n-1)*n/2*(a/mod); a %=\
    \ mod; }\n            if (b >= mod) { z += n*(b/mod); b %= mod; }\n        }\n\
    \    }\n};\n\nstruct Piece { Z start; Line line; };\n\n// Lower envelope on integer\
    \ abscissae. Each new line has a smaller slope.\ninline std::vector<Piece> envelope(std::vector<Line>\
    \ lines, const Z& l, const Z& r) {\n    std::sort(lines.begin(), lines.end(),\
    \ [](const Line& x, const Line& y) {\n        Z diff=x.m*y.d-y.m*x.d;\n      \
    \  if (diff != 0) return diff > 0;\n        return x.c*y.d < y.c*x.d;\n    });\n\
    \    std::vector<Piece> hull;\n    hull.reserve(lines.size());\n    for (auto&\
    \ x : lines) {\n        Z start=l;\n        while (!hull.empty()) {\n        \
    \    const auto& y=hull.back().line;\n            Z den=y.m*x.d-x.m*y.d;\n   \
    \         if (den == 0) { start=r+1; break; }\n            start=ceil_div(x.c*y.d-y.c*x.d,\
    \ den);\n            if (start > hull.back().start) break;\n            hull.pop_back();\n\
    \        }\n        if (hull.empty()) start=l;\n        if (start <= r) hull.push_back({std::move(start),\
    \ std::move(x)});\n    }\n    return hull;\n}\n\n// For coprime (p,q), return\
    \ u,v such that p*u+q*v=1.\ninline std::pair<Z,Z> bezout(Z p, Z q) {\n    bool\
    \ pneg=p<0, qneg=q<0;\n    if (pneg) p=-p;\n    if (qneg) q=-q;\n    Z a=1, b=0,\
    \ c=0, d=1;\n    while (q != 0) {\n        Z k=p/q;\n        Z u=p-k*q; p=q; q=u;\n\
    \        u=a-k*c; a=c; c=u;\n        u=b-k*d; b=d; d=u;\n    }\n    return {pneg\
    \ ? -a : a, qneg ? -b : b};\n}\n\n// Find the first integer column with some integer\
    \ s in [-V(t), U(t)].\ninline std::optional<Z> first(const Line& U, const Line&\
    \ V, Z l, Z r) {\n    Z slope=U.m*V.d+V.m*U.d, constant=U.c*V.d+V.c*U.d;\n   \
    \ if (!clip(-slope,constant,l,r)) return std::nullopt;\n    if (slope == 0 &&\
    \ constant == 0) {\n        // Equality on the entire piece: solve m*t == -c (mod\
    \ d).\n        Z g=boost::multiprecision::gcd(U.m,U.d);\n        if (U.c%g !=\
    \ 0) return std::nullopt;\n        Z period=U.d/g;\n        Z inverse=bezout(U.m/g,period).first;\n\
    \        Z offset=(-(U.c/g)*inverse-l)%period;\n        if (offset < 0) offset+=period;\n\
    \        if (l+offset > r) return std::nullopt;\n        return l+offset;\n  \
    \  }\n    if (U.eval(l)+V.eval(l) >= 0) return l;\n    // Clipping before summing\
    \ ensures each column count is nonnegative.\n    auto prefix=[&](const Z& k) {\
    \ return U.sum(l,k)+V.sum(l,k)+k-l+1; };\n    if (l == r || prefix(r) == 0) return\
    \ std::nullopt;\n    Z lo=l, hi=r;\n    while (hi-lo > 1) {\n        Z mid=lo+(hi-lo)/2;\n\
    \        if (prefix(mid) > 0) hi=mid;\n        else lo=mid;\n    }\n    return\
    \ hi;\n}\n} // namespace detail\n\n// Minimize (px*x+py*y, x, y) lexicographically\
    \ over the integer points.\ninline std::optional<Solution> minimize(Box box, const\
    \ std::vector<Constraint>& constraints,\n                                    \
    \    long long px, long long py) {\n    using namespace detail;\n    if (box.xl\
    \ > box.xr || box.yl > box.yr) return std::nullopt;\n    Z p=px, q=py;\n    if\
    \ (p == 0 && q == 0) p=1; // Lexicographic tie-break.\n    Z g=boost::multiprecision::gcd(p,q);\n\
    \    p/=g;\n    q/=g;\n    auto [u,v]=bezout(p,q);\n    // Unimodular transform:\
    \ t=p*x+q*y, s=-v*x+u*y.\n    // Inverse: x=u*t-q*s, y=v*t+p*s.\n    Z L=p*(p<0\
    \ ? box.xr : box.xl) + q*(q<0 ? box.yr : box.yl);\n    Z R=p*(p<0 ? box.xl : box.xr)\
    \ + q*(q<0 ? box.yl : box.yr);\n    std::vector<Line> plus, minus;\n    auto insert=[&](Z\
    \ a, Z b, Z c) {\n        Z A=a*u+b*v, B=b*p-a*q;\n        if (B == 0) return\
    \ clip(A,c,L,R);\n        if (B > 0) plus.push_back({-A,c,B});\n        else minus.push_back({-A,c,-B});\n\
    \        return true;\n    };\n    if (!insert(1,0,box.xr) || !insert(-1,0,-Z(box.xl))\
    \ ||\n        !insert(0,1,box.yr) || !insert(0,-1,-Z(box.yl))) return std::nullopt;\n\
    \    for (auto [a,b,c] : constraints) if (!insert(a,b,c)) return std::nullopt;\n\
    \    auto hi=envelope(std::move(plus),L,R), neg=envelope(std::move(minus),L,R);\n\
    \    std::size_t i=0, j=0;\n    while (i < hi.size() && j < neg.size()) {\n  \
    \      Z l=std::max(hi[i].start,neg[j].start);\n        Z a=i+1 < hi.size() ?\
    \ hi[i+1].start : R+1;\n        Z b=j+1 < neg.size() ? neg[j+1].start : R+1;\n\
    \        const Line& U=hi[i].line;\n        const Line& V=neg[j].line;\n     \
    \   if (a <= b) ++i;\n        if (a >= b) ++j;\n        auto t=first(U,V,l,std::min(a,b)-1);\n\
    \        if (!t) continue;\n        // At fixed t, one endpoint minimizes x, breaking\
    \ any ties by y.\n        Z s=(q<0 || (q==0 && p>0)) ? -V.eval(*t) : U.eval(*t);\n\
    \        Z x=u*(*t)-q*s, y=v*(*t)+p*s;\n        if (x<box.xl || x>box.xr || y<box.yl\
    \ || y>box.yr)\n            throw std::logic_error(\"BoundedILP2: invalid witness\"\
    );\n        for (auto h : constraints) if (h.a*x+h.b*y > h.c)\n            throw\
    \ std::logic_error(\"BoundedILP2: invalid witness\");\n        return Solution{static_cast<long\
    \ long>(x), static_cast<long long>(y), x*px+y*py};\n    }\n    return std::nullopt;\n\
    }\n} // namespace eez::fast::ilp2\n#line 6 \"fast/geometry/RadicalGrid.hpp\"\n\
    #include <cstdint>\n#include <numeric>\n#line 12 \"fast/geometry/RadicalGrid.hpp\"\
    \n\nnamespace eez::fast {\n\n// Intersections of radical-affine half-planes on\
    \ a finite integer box.\n// All approximate square roots are integer floors with\
    \ proven error bands.\nclass RadicalGrid {\npublic:\n    using Box = ilp2::Box;\n\
    \    using Z = ilp2::Integer;\n    struct Term { long long a,b,c; std::uint64_t\
    \ d; }; // (a*x+b*y+c)*sqrt(d)\n    enum class Op { LE, LT, EQ, GE, GT };\n  \
    \  struct Row { std::vector<Term> terms; Op op; };\n    struct Stats { Z count\
    \ = 0, sum_x = 0, sum_y = 0; };\n    struct Form {\n        Box box;\n       \
    \ Z a,b,c,error;\n        int bits;\n        int sign(long long x,long long y)\
    \ const {\n            if (x < box.xl || x > box.xr || y < box.yl || y > box.yr)\n\
    \                throw std::out_of_range(\"RadicalGrid: point\");\n          \
    \  Z v = a*x+b*y+c;\n            return int(v > error)-int(v < -error);\n    \
    \    }\n    };\n\nprivate:\n    using U = std::uint64_t;\n    using Line = ilp2::detail::Line;\n\
    \    struct Affine {\n        Z a = 0, b = 0, c = 0;\n        Z bound(Box box)\
    \ const {\n            Z hi = a*(a > 0 ? box.xr : box.xl)+b*(b > 0 ? box.yr :\
    \ box.yl)+c;\n            Z lo = a*(a > 0 ? box.xl : box.xr)+b*(b > 0 ? box.yl\
    \ : box.yr)+c;\n            return std::max(hi,-lo);\n        }\n    };\n    struct\
    \ Radical { Affine f; U d; };\n    struct Strip { Z l,r; Line up,neg; };\n   \
    \ Stats stats_;\n    std::vector<Strip> strips_;\n\n    static U root(U v) {\n\
    \        U a = 0;\n        for (U bit = U(1)<<31; bit; bit >>= 1) {\n        \
    \    U b = a+bit;\n            if (b*b <= v) a = b;\n        }\n        return\
    \ a;\n    }\n    static Z dyadic(U d,int bits) {\n        Z v = Z(d)<<(2*bits);\n\
    \        Z a = Z(1)<<((boost::multiprecision::msb(v)+2)/2);\n        for (;;)\
    \ {\n            Z b = (a+v/a)>>1;\n            if (b >= a) return a;\n      \
    \      a = std::move(b);\n        }\n    }\n    static bool empty(Box b) { return\
    \ b.xl > b.xr || b.yl > b.yr; }\n\n    static Form make(Box box,const std::vector<Term>&\
    \ terms,std::size_t budget) {\n        if (terms.size() > 1024) throw std::length_error(\"\
    RadicalGrid: row terms\");\n        std::vector<Radical> irr;\n        Affine\
    \ sum;\n        for (auto [a,b,c,d] : terms) {\n            if (!d || (!a && !b\
    \ && !c)) continue;\n            U r = root(d);\n            if (r*r == d) {\n\
    \                sum.a += Z(a)*r;\n                sum.b += Z(b)*r;\n        \
    \        sum.c += Z(c)*r;\n                continue;\n            }\n        \
    \    // Group equal square classes without factoring the radicands.\n        \
    \    bool found = false;\n            for (auto& t : irr) {\n                U\
    \ g = std::gcd(t.d,d), p = root(t.d/g), q = root(d/g);\n                if (p*p\
    \ != t.d/g || q*q != d/g) continue;\n                t.f.a = t.f.a*p+Z(a)*q;\n\
    \                t.f.b = t.f.b*p+Z(b)*q;\n                t.f.c = t.f.c*p+Z(c)*q;\n\
    \                t.d = g;\n                found = true;\n                break;\n\
    \            }\n            if (!found) {\n                if (irr.size() == 8)\
    \ throw std::length_error(\"RadicalGrid: radical classes\");\n               \
    \ irr.push_back({{a,b,c},d});\n            }\n        }\n        Z err = 0, h\
    \ = sum.bound(box);\n        int k = 0;\n        for (auto& t : irr) {\n     \
    \       Z v = t.f.bound(box);\n            if (v == 0) continue;\n           \
    \ ++k;\n            err += v;\n            h += v*(root(t.d)+1);\n        }\n\
    \        // The nonzero roots of the monic product over all sign choices\n   \
    \     // have product of modulus >= 1, even if some conjugates vanish.\n     \
    \   int bits = k ? 1+int(boost::multiprecision::msb(err)+1)+\n               \
    \            ((1<<k)-1)*int(boost::multiprecision::msb(h)+1) : 0;\n        if\
    \ (std::size_t(bits) > budget) throw std::length_error(\"RadicalGrid: precision\"\
    );\n        Z scale = Z(1)<<bits;\n        Form out{box,sum.a*scale,sum.b*scale,sum.c*scale,err,bits};\n\
    \        for (auto& t : irr) if (t.f.bound(box) != 0) {\n            Z a = dyadic(t.d,bits);\n\
    \            out.a += t.f.a*a;\n            out.b += t.f.b*a;\n            out.c\
    \ += t.f.c*a;\n        }\n        return out;\n    }\n\n    // Sum z_i, i*z_i\
    \ and z_i^2 where z_i=floor((a*i+b)/m).\n    struct Moments { Z s,w,q; };\n  \
    \  static Moments moments(const Z& n,Z a,Z b,const Z& m) {\n        Z u = ilp2::detail::floor_div(a,m),\
    \ v = ilp2::detail::floor_div(b,m);\n        a -= u*m;\n        b -= v*m;\n  \
    \      Z h = (a*(n-1)+b)/m, s1 = n*(n-1)/2, s2 = s1*(2*n-1)/3;\n        Z s =\
    \ 0,w = 0,q = 0;\n        if (h > 0) {\n            auto t = moments(h,m,m-b+a-1,a);\n\
    \            s = n*h-t.s;\n            w = s1*h-(t.q-t.s)/2;\n            q =\
    \ n*h*h-2*t.w-t.s;\n        }\n        return {s+u*s1+v*n, w+u*s2+v*s1,\n    \
    \            q+2*(u*w+v*s)+u*u*s2+2*u*v*s1+v*v*n};\n    }\n    void append(Z l,Z\
    \ r,const Line& u,const Line& v) {\n        if (!ilp2::detail::clip(-u.m*v.d-v.m*u.d,u.c*v.d+v.c*u.d,l,r))\
    \ return;\n        Z n = r-l+1;\n        auto a = moments(n,u.m,u.m*l+u.c,u.d);\n\
    \        auto b = moments(n,v.m,v.m*l+v.c,v.d);\n        Z total = a.s+b.s+n;\n\
    \        if (!total) return;\n        stats_.count += total;\n        stats_.sum_x\
    \ += l*total+a.w+b.w+n*(n-1)/2;\n        stats_.sum_y += (a.q+a.s-b.q-b.s)/2;\n\
    \        strips_.push_back({l,r,u,v});\n    }\n\npublic:\n    static Form compile(Box\
    \ box,const std::vector<Term>& terms) {\n        if (empty(box)) throw std::invalid_argument(\"\
    RadicalGrid: empty domain\");\n        return make(box,terms,1'000'000);\n   \
    \ }\n    RadicalGrid(Box box,const std::vector<Row>& rows,std::size_t budget =\
    \ 1'000'000) {\n        if (empty(box)) return;\n        Z l = box.xl, r = box.xr;\n\
    \        std::vector<Line> up{Line{0,box.yr,1}}, neg{Line{0,-Z(box.yl),1}};\n\
    \        auto add = [&](Z a,Z b,Z c) {\n            // a*x+b*y <= c; reduce the\
    \ integer normal before enveloping.\n            if (b == 0) {\n             \
    \   if (!ilp2::detail::clip(a,c,l,r)) l = 1, r = 0;\n                return;\n\
    \            }\n            Z g = boost::multiprecision::gcd(a,b);\n         \
    \   if (g > 1) {\n                a /= g;\n                b /= g;\n         \
    \       c = ilp2::detail::floor_div(c,g);\n            }\n            if (b >\
    \ 0) up.push_back({-a,c,b});\n            else neg.push_back({-a,c,-b});\n   \
    \     };\n        for (const auto& row : rows) {\n            auto f = make(box,row.terms,budget);\n\
    \            budget -= f.bits;\n            switch (row.op) {\n              \
    \  case Op::LE: add(f.a,f.b,f.error-f.c); break;\n                case Op::LT:\
    \ add(f.a,f.b,-f.error-1-f.c); break;\n                case Op::GE: add(-f.a,-f.b,f.error+f.c);\
    \ break;\n                case Op::GT: add(-f.a,-f.b,-f.error-1+f.c); break;\n\
    \                case Op::EQ:\n                    add(f.a,f.b,f.error-f.c);\n\
    \                    add(-f.a,-f.b,f.error+f.c);\n                    break;\n\
    \                default: throw std::invalid_argument(\"RadicalGrid: comparison\"\
    );\n            }\n        }\n        if (l > r) return;\n        auto a = ilp2::detail::envelope(std::move(up),l,r);\n\
    \        auto b = ilp2::detail::envelope(std::move(neg),l,r);\n        std::size_t\
    \ i = 0,j = 0;\n        while (i < a.size() && j < b.size()) {\n            Z\
    \ e = i+1 == a.size() ? r+1 : a[i+1].start;\n            Z f = j+1 == b.size()\
    \ ? r+1 : b[j+1].start;\n            append(std::max(a[i].start,b[j].start),std::min(e,f)-1,a[i].line,b[j].line);\n\
    \            if (e <= f) ++i;\n            if (f <= e) ++j;\n        }\n    }\n\
    \    Stats stats() const { return stats_; }\n    std::optional<std::pair<long\
    \ long,long long>> column(long long x) const {\n        auto it = std::lower_bound(strips_.begin(),strips_.end(),x,\n\
    \            [](const Strip& s,long long q) { return s.r < q; });\n        if\
    \ (it == strips_.end() || it->l > x) return std::nullopt;\n        Z lo = -it->neg.eval(x),\
    \ hi = it->up.eval(x);\n        if (lo > hi) return std::nullopt;\n        return\
    \ std::pair{static_cast<long long>(lo),static_cast<long long>(hi)};\n    }\n};\n\
    } // namespace eez::fast\n#line 3 \"tests/radical_grid.cpp\"\n#include <array>\n\
    #include <cassert>\n#include <climits>\n#include <iostream>\n#include <random>\n\
    using R=eez::fast::RadicalGrid;using Z=boost::multiprecision::cpp_int;\nint s(const\
    \ Z&a){return (a>0)-(a<0);}\nint quad(Z a,Z b){if(!a||!b||s(a)==s(b))return a?s(a):s(b);return\
    \ s(a)*s(a*a-2*b*b);}\nint sign(std::array<Z,4> z){\n auto [a,b,c,d]=z;int x=quad(a,b),y=quad(c,d);\n\
    \ if(!x||!y||x==y)return x?x:y;\n return x*quad(a*a+2*b*b-3*(c*c+2*d*d),2*a*b-6*c*d);\n\
    }\nint exact(const std::vector<R::Term>&t,long long x,long long y){\n std::array<Z,4>a{};\n\
    \ for(auto e:t){\n  Z w=Z(e.a)*x+Z(e.b)*y+e.c;\n  switch(e.d){case 0:break;case\
    \ 1:a[0]+=w;break;case 4:a[0]+=2*w;break;case 2:a[1]+=w;break;case 8:a[1]+=2*w;break;case\
    \ 3:a[2]+=w;break;case 12:a[2]+=2*w;break;case 6:a[3]+=w;break;case 24:a[3]+=2*w;break;default:assert(false);}\n\
    \ }\n return sign(a);\n}\nbool accept(int k,R::Op o){switch(o){case R::Op::LE:return\
    \ k<=0;case R::Op::LT:return k<0;case R::Op::EQ:return !k;case R::Op::GE:return\
    \ k>=0;case R::Op::GT:return k>0;}assert(false);return false;}\nvoid test(R::Box\
    \ box,const std::vector<R::Row>& rows){\n R r(box,rows);Z count=0,sx=0,sy=0;\n\
    \ for(auto x=box.xl;x<=box.xr;++x){\n  std::optional<std::pair<long long,long\
    \ long>> col;\n  for(auto y=box.yl;y<=box.yr;++y){\n   bool good=true;for(auto&\
    \ row:rows)good &= accept(exact(row.terms,x,y),row.op);\n   if(good){++count;sx+=x;sy+=y;if(!col)col={{y,y}};else\
    \ col->second=y;}\n  }\n  assert(r.column(x)==col);\n }\n auto a=r.stats();assert(a.count==count&&a.sum_x==sx&&a.sum_y==sy);\n\
    }\nint main(){\n std::mt19937_64 g(647202);long long rad[]{0,1,2,3,4,6,8,12,24};\n\
    \ for(int j=0;j<3500;++j){\n  R::Box box{-4,5,-6,4};std::vector<R::Row>rows;\n\
    \  for(int i=g()%6;i--;){\n   R::Row row{{},R::Op(g()%5)};\n   auto sample=[&]()->long\
    \ long{return (j%5)?(long long)(g()%19)-9:(long long)g();};\n   for(int k=g()%8;k--;)row.terms.push_back({sample(),sample(),sample(),(uint64_t)rad[g()%9]});\n\
    \   auto c=R::compile(box,row.terms);\n   for(long long x=-4;x<=5;++x)for(long\
    \ long y=-6;y<=4;++y)assert(c.sign(x,y)==exact(row.terms,x,y));\n   rows.push_back(row);\n\
    \  }\n  test(box,rows);\n }\n const R::Box full{LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX};\n\
    \ auto f=R(full,{}).stats();assert(f.count==(Z(1)<<128)&&f.sum_x==-(Z(1)<<127)&&f.sum_y==f.sum_x);\n\
    \ auto d=R(full,{{{{1,-1,0,2}},R::Op::EQ}}).stats();assert(d.count==(Z(1)<<64)&&d.sum_x==-(Z(1)<<63)&&d.sum_y==d.sum_x);\n\
    \ auto e=R(full,{{{{1,-1,0,2},{-2,2,0,8},{3,-3,0,2}},R::Op::EQ}}).stats();assert(e.count==f.count);\n\
    \ long long p=1,q=1;\n for(int j=0;j<48;++j){\n  std::vector<R::Term> t{{0,0,p,1},{0,0,-q,2}};\n\
    \  auto c=R::compile(full,t);assert(c.sign(0,0)==exact(t,0,0));\n  if(q>LLONG_MAX/4\
    \ || p>LLONG_MAX/4)break;\n  const auto pp=p+2*q;q=p+q;p=pp;\n }\n auto fail=[]<class\
    \ E>(auto fn){try{fn();assert(false);}catch(const E&){}};\n auto c=R::compile({0,1,0,1},{{0,0,1,2}});\n\
    \ fail.operator()<std::out_of_range>([&]{(void)c.sign(2,0);});\n fail.operator()<std::invalid_argument>([]{(void)R::compile({2,1,0,1},{});});\n\
    \ fail.operator()<std::length_error>([]{R r({0,1,0,1},{{{{1,1,1,2},{1,1,1,3},{1,1,1,5},{1,1,1,7},{1,1,1,11},{1,1,1,13},{1,1,1,17},{1,1,1,19},{1,1,1,23}},R::Op::LT}});});\n\
    \ fail.operator()<std::length_error>([]{R r({0,1,0,1},{{std::vector<R::Term>(1025,{0,0,0,0}),R::Op::LT}});});\n\
    \ std::vector<R::Term> repeat(12,{1,1,1,2});repeat.push_back({-6,-6,-6,8});\n\
    \ assert(R::compile(full,repeat).bits==0);\n assert(R::compile(full,{{1,1,1,4}}).bits==0);\n\
    \ std::vector<R::Row> rr(2,R::Row{{{1,1,1,2},{1,0,0,3}},R::Op::LE});\n auto bits=R::compile(full,rr.front().terms).bits;\n\
    \ assert(bits>0);\n fail.operator()<std::length_error>([&]{R r(full,rr,2*bits-1);});\n\
    \ (void)R(full,rr,2*bits).stats();\n assert(R({1,0,0,1},{{std::vector<R::Term>(1025,{0,0,0,0}),R::Op::LT}},0).stats().count==0);\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  code: "#include \"../fast/geometry/RadicalGrid.hpp\"\n#include <boost/multiprecision/cpp_int.hpp>\n\
    #include <array>\n#include <cassert>\n#include <climits>\n#include <iostream>\n\
    #include <random>\nusing R=eez::fast::RadicalGrid;using Z=boost::multiprecision::cpp_int;\n\
    int s(const Z&a){return (a>0)-(a<0);}\nint quad(Z a,Z b){if(!a||!b||s(a)==s(b))return\
    \ a?s(a):s(b);return s(a)*s(a*a-2*b*b);}\nint sign(std::array<Z,4> z){\n auto\
    \ [a,b,c,d]=z;int x=quad(a,b),y=quad(c,d);\n if(!x||!y||x==y)return x?x:y;\n return\
    \ x*quad(a*a+2*b*b-3*(c*c+2*d*d),2*a*b-6*c*d);\n}\nint exact(const std::vector<R::Term>&t,long\
    \ long x,long long y){\n std::array<Z,4>a{};\n for(auto e:t){\n  Z w=Z(e.a)*x+Z(e.b)*y+e.c;\n\
    \  switch(e.d){case 0:break;case 1:a[0]+=w;break;case 4:a[0]+=2*w;break;case 2:a[1]+=w;break;case\
    \ 8:a[1]+=2*w;break;case 3:a[2]+=w;break;case 12:a[2]+=2*w;break;case 6:a[3]+=w;break;case\
    \ 24:a[3]+=2*w;break;default:assert(false);}\n }\n return sign(a);\n}\nbool accept(int\
    \ k,R::Op o){switch(o){case R::Op::LE:return k<=0;case R::Op::LT:return k<0;case\
    \ R::Op::EQ:return !k;case R::Op::GE:return k>=0;case R::Op::GT:return k>0;}assert(false);return\
    \ false;}\nvoid test(R::Box box,const std::vector<R::Row>& rows){\n R r(box,rows);Z\
    \ count=0,sx=0,sy=0;\n for(auto x=box.xl;x<=box.xr;++x){\n  std::optional<std::pair<long\
    \ long,long long>> col;\n  for(auto y=box.yl;y<=box.yr;++y){\n   bool good=true;for(auto&\
    \ row:rows)good &= accept(exact(row.terms,x,y),row.op);\n   if(good){++count;sx+=x;sy+=y;if(!col)col={{y,y}};else\
    \ col->second=y;}\n  }\n  assert(r.column(x)==col);\n }\n auto a=r.stats();assert(a.count==count&&a.sum_x==sx&&a.sum_y==sy);\n\
    }\nint main(){\n std::mt19937_64 g(647202);long long rad[]{0,1,2,3,4,6,8,12,24};\n\
    \ for(int j=0;j<3500;++j){\n  R::Box box{-4,5,-6,4};std::vector<R::Row>rows;\n\
    \  for(int i=g()%6;i--;){\n   R::Row row{{},R::Op(g()%5)};\n   auto sample=[&]()->long\
    \ long{return (j%5)?(long long)(g()%19)-9:(long long)g();};\n   for(int k=g()%8;k--;)row.terms.push_back({sample(),sample(),sample(),(uint64_t)rad[g()%9]});\n\
    \   auto c=R::compile(box,row.terms);\n   for(long long x=-4;x<=5;++x)for(long\
    \ long y=-6;y<=4;++y)assert(c.sign(x,y)==exact(row.terms,x,y));\n   rows.push_back(row);\n\
    \  }\n  test(box,rows);\n }\n const R::Box full{LLONG_MIN,LLONG_MAX,LLONG_MIN,LLONG_MAX};\n\
    \ auto f=R(full,{}).stats();assert(f.count==(Z(1)<<128)&&f.sum_x==-(Z(1)<<127)&&f.sum_y==f.sum_x);\n\
    \ auto d=R(full,{{{{1,-1,0,2}},R::Op::EQ}}).stats();assert(d.count==(Z(1)<<64)&&d.sum_x==-(Z(1)<<63)&&d.sum_y==d.sum_x);\n\
    \ auto e=R(full,{{{{1,-1,0,2},{-2,2,0,8},{3,-3,0,2}},R::Op::EQ}}).stats();assert(e.count==f.count);\n\
    \ long long p=1,q=1;\n for(int j=0;j<48;++j){\n  std::vector<R::Term> t{{0,0,p,1},{0,0,-q,2}};\n\
    \  auto c=R::compile(full,t);assert(c.sign(0,0)==exact(t,0,0));\n  if(q>LLONG_MAX/4\
    \ || p>LLONG_MAX/4)break;\n  const auto pp=p+2*q;q=p+q;p=pp;\n }\n auto fail=[]<class\
    \ E>(auto fn){try{fn();assert(false);}catch(const E&){}};\n auto c=R::compile({0,1,0,1},{{0,0,1,2}});\n\
    \ fail.operator()<std::out_of_range>([&]{(void)c.sign(2,0);});\n fail.operator()<std::invalid_argument>([]{(void)R::compile({2,1,0,1},{});});\n\
    \ fail.operator()<std::length_error>([]{R r({0,1,0,1},{{{{1,1,1,2},{1,1,1,3},{1,1,1,5},{1,1,1,7},{1,1,1,11},{1,1,1,13},{1,1,1,17},{1,1,1,19},{1,1,1,23}},R::Op::LT}});});\n\
    \ fail.operator()<std::length_error>([]{R r({0,1,0,1},{{std::vector<R::Term>(1025,{0,0,0,0}),R::Op::LT}});});\n\
    \ std::vector<R::Term> repeat(12,{1,1,1,2});repeat.push_back({-6,-6,-6,8});\n\
    \ assert(R::compile(full,repeat).bits==0);\n assert(R::compile(full,{{1,1,1,4}}).bits==0);\n\
    \ std::vector<R::Row> rr(2,R::Row{{{1,1,1,2},{1,0,0,3}},R::Op::LE});\n auto bits=R::compile(full,rr.front().terms).bits;\n\
    \ assert(bits>0);\n fail.operator()<std::length_error>([&]{R r(full,rr,2*bits-1);});\n\
    \ (void)R(full,rr,2*bits).stats();\n assert(R({1,0,0,1},{{std::vector<R::Term>(1025,{0,0,0,0}),R::Op::LT}},0).stats().count==0);\n\
    \ std::cout<<\"passed\\n\";\n}\n"
  dependsOn:
  - fast/geometry/RadicalGrid.hpp
  - fast/optimization/BoundedILP2.hpp
  isVerificationFile: false
  path: tests/radical_grid.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/radical_grid.cpp
layout: document
redirect_from:
- /library/tests/radical_grid.cpp
- /library/tests/radical_grid.cpp.html
title: tests/radical_grid.cpp
---

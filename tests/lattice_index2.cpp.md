---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/optimization/BoundedILP2.hpp
    title: "\u6709\u754C2\u5909\u6570\u6574\u6570\u7DDA\u5F62\u8A08\u753B\uFF08ILP\uFF09"
  - icon: ':warning:'
    path: fast/optimization/LatticeIndex2.hpp
    title: "2\u5909\u6570\u6574\u6570\u7DDA\u5F62\u8A08\u753B\u306E\u76EE\u7684\u5024\
      \u9806\u4F4D\u30FB\u5C0F\u3055\u3044\u65B9\u304B\u3089 k \u70B9\u306E\u76EE\u7684\
      \u5024\u548C"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/LatticeIndex2.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/LatticeIndex2.hpp.html\n\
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
    }\n} // namespace eez::fast::ilp2\n#line 9 \"fast/optimization/LatticeIndex2.hpp\"\
    \n\nnamespace eez::fast::ilp2 {\n// Index all feasible integer points by the tuple\
    \ (px*x + py*y, x, y).\n// No enumeration, including for a full signed 64-bit\
    \ box.\nclass LatticeIndex2 {\n    using Z = Integer;\n    using Line = detail::Line;\n\
    \    struct Moments { Z sum, weighted, square; };\n    struct Slab {\n       \
    \ Z left, right, before, after, sum_before;\n        Line upper, neg_lower;\n\
    \        Z step = 0, a = 0, b = 0, error = 0;\n        // Number of points strictly\
    \ before t, assuming left <= t <= right+1.\n        Z count(const Z& t) const\
    \ {\n            if (t == left) return before;\n            if (step != 0) return\
    \ before+(t-left+step-1)/step;\n            return before+(t-left)+upper.sum(left,t-1)+neg_lower.sum(left,t-1);\n\
    \        }\n    };\n    Z p_, q_, u_, v_, scale_, total_ = 0, sum_ = 0;\n    std::vector<Slab>\
    \ slabs_;\n\n    // f[i] = floor((a*i+b)/m), i=0..n-1. Compute the sums of\n \
    \   // f, i*f and f^2 jointly. After removing the affine part,\n    // transpose\
    \ the remaining staircase using the first index at each height.\n    static Moments\
    \ moments(const Z& n,Z a,Z b,const Z& m) {\n        const Z A = detail::floor_div(a,m),\
    \ B = detail::floor_div(b,m);\n        a -= A*m;\n        b -= B*m;\n        const\
    \ Z h = (a*(n-1)+b)/m, s1 = n*(n-1)/2, s2 = (2*n-1)*s1/3;\n        Z f = 0, w\
    \ = 0, sq = 0;\n        if (h != 0) {\n            const auto r = moments(h,m,m-b+a-1,a);\n\
    \            f = n*h-r.sum;\n            w = h*s1-(r.square-r.sum)/2;\n      \
    \      sq = n*h*h-2*r.weighted-r.sum;\n        }\n        return {f+A*s1+B*n,\
    \ w+A*s2+B*s1,\n                sq+2*(A*w+B*f)+A*A*s2+2*A*B*s1+B*B*n};\n    }\n\
    \n    // Sum of normalized coordinates t with multiplicities in [l,r).\n    static\
    \ Z weighted(const Line& upper,const Line& neg_lower,const Z& l,const Z& r) {\n\
    \        if (l == r) return 0;\n        const Z n = r-l;\n        const auto a\
    \ = moments(n,upper.m,upper.m*l+upper.c,upper.d);\n        const auto b = moments(n,neg_lower.m,neg_lower.m*l+neg_lower.c,neg_lower.d);\n\
    \        return l*(a.sum+b.sum+n)+a.weighted+b.weighted+n*(n-1)/2;\n    }\n\n\
    \    // For f(t)=(a*t+c)/d, subtract the exact mean fractional part\n    // (d-g+2r)/(2d),\
    \ where g=gcd(a,d), r=c mod g. Each full period is\n    // then exact. A q-block\
    \ for a convergent p/q differs from the q-grid\n    // by <1 in total (one-sided\
    \ drift <1/q, at most one wrap), hence\n    // from q times the mean by <=2. Greedy\
    \ blocks in the remainder are\n    // bounded in number by the sum of the Euclidean\
    \ quotients.\n    static Z correction(const Line& f,Z& error) {\n        Z x =\
    \ f.d, y = f.m%f.d;\n        if (y < 0) y += x;\n        while (y != 0) {\n  \
    \          error += 2*(x/y);\n            x %= y;\n            std::swap(x,y);\n\
    \        }\n        Z r = f.c%x;\n        if (r < 0) r += x;\n        return x-2*r;\n\
    \    }\n\n    void add(const Line& upper,const Line& neg_lower,Z l,Z r) {\n  \
    \      const Z slope = upper.m*neg_lower.d + neg_lower.m*upper.d;\n        const\
    \ Z base = upper.c*neg_lower.d + neg_lower.c*upper.d;\n        if (!detail::clip(-slope,base,l,r))\
    \ return;\n        if (slope == 0 && base == 0) {\n            // A line rather\
    \ than a strip: one point every \"step\" columns.\n            auto t = detail::first(upper,neg_lower,l,r);\n\
    \            if (!t) return;\n            Z step = upper.d/boost::multiprecision::gcd(upper.m,upper.d);\n\
    \            Z size = 1+(r-*t)/step;\n            slabs_.push_back({*t,r,total_,total_+size,sum_,upper,neg_lower,step});\n\
    \            total_ += size;\n            sum_ += scale_*size*(2*(*t)+(size-1)*step)/2;\n\
    \            return;\n        }\n        const Z size = upper.sum(l,r)+neg_lower.sum(l,r)+r-l+1;\n\
    \        if (size == 0) return;\n        slabs_.push_back({l,r,total_,total_+size,sum_,upper,neg_lower});\n\
    \        auto& s = slabs_.back();\n        s.a = slope;\n        s.b = (2*l-1)*slope+2*base;\n\
    \        s.b += correction(upper,s.error)*neg_lower.d;\n        s.b += correction(neg_lower,s.error)*upper.d;\n\
    \        total_ += size;\n        if (scale_ != 0) sum_ += scale_*weighted(upper,neg_lower,l,r+1);\n\
    \    }\n\n    auto covering(const Z& t) const {\n        return std::lower_bound(slabs_.begin(),slabs_.end(),t,\n\
    \                                [](const Slab& s,const Z& a) { return s.right\
    \ < a; });\n    }\n    // First column whose cumulative point count is greater\
    \ than k.\n    struct Position { const Slab& slab; Z t, offset; };\n    Position\
    \ locate(const Z& k) const {\n        const auto& s = *std::upper_bound(slabs_.begin(),slabs_.end(),k,\n\
    \                                [](const Z& a,const Slab& x) { return a < x.after;\
    \ });\n        const Z local = k-s.before;\n        if (s.step != 0) return {s,s.left+local*s.step,0};\n\
    \        if (s.left == s.right) return {s,s.left,local};\n        const Z denom\
    \ = 2*s.upper.d*s.neg_lower.d;\n        const Z low = (local-s.error)*denom, high\
    \ = (local+s.error)*denom;\n        Z l = s.left, r = s.right;\n        while\
    \ (l < r) {\n            const Z mid = l+(r-l+1)/2, n = mid-s.left;\n        \
    \    // Fast exact decision away from the uncertainty interval.\n            const\
    \ Z guess = n*(n*s.a+s.b);\n            if (guess <= low || (guess <= high &&\
    \ s.count(mid) <= k)) l = mid;\n            else r = mid-1;\n        }\n     \
    \   return {s,l,k-s.count(l)};\n    }\n    bool ascending() const { return q_\
    \ < 0 || (q_ == 0 && p_ > 0); }\n\npublic:\n    LatticeIndex2(Box box,const std::vector<Constraint>&\
    \ rows,long long px,long long py)\n        : p_(px), q_(py), scale_(boost::multiprecision::gcd(p_,q_))\
    \ {\n        if (box.xl > box.xr || box.yl > box.yr) return;\n        if (scale_\
    \ == 0) p_ = 1;\n        else { p_ /= scale_; q_ /= scale_; }\n        const auto\
    \ uv = detail::bezout(p_,q_);\n        u_ = uv.first;\n        v_ = uv.second;\n\
    \        // t=p*x+q*y, s=-v*x+u*y. Inverse x=u*t-q*s, y=v*t+p*s.\n        Z L\
    \ = p_*(p_<0 ? box.xr : box.xl) + q_*(q_<0 ? box.yr : box.yl);\n        Z R =\
    \ p_*(p_<0 ? box.xl : box.xr) + q_*(q_<0 ? box.yl : box.yr);\n        std::vector<Line>\
    \ up, neg;\n        auto insert = [&](Z a,Z b,Z c) {\n            Z A = a*u_+b*v_,\
    \ B = b*p_-a*q_;\n            if (B == 0) return detail::clip(A,c,L,R);\n    \
    \        if (B > 0) up.push_back({-A,c,B});\n            else neg.push_back({-A,c,-B});\n\
    \            return true;\n        };\n        if (!insert(1,0,box.xr) || !insert(-1,0,-Z(box.xl))\
    \ ||\n            !insert(0,1,box.yr) || !insert(0,-1,-Z(box.yl))) return;\n \
    \       for (auto [a,b,c] : rows) if (!insert(a,b,c)) return;\n        auto hi\
    \ = detail::envelope(std::move(up),L,R);\n        auto lo = detail::envelope(std::move(neg),L,R);\n\
    \        std::size_t i = 0, j = 0;\n        while (i < hi.size() && j < lo.size())\
    \ {\n            Z a = i+1 < hi.size() ? hi[i+1].start : R+1;\n            Z b\
    \ = j+1 < lo.size() ? lo[j+1].start : R+1;\n            add(hi[i].line,lo[j].line,std::max(hi[i].start,lo[j].start),std::min(a,b)-1);\n\
    \            if (a <= b) ++i;\n            if (a >= b) ++j;\n        }\n    }\n\
    \n    Integer size() const { return total_; }\n\n    std::optional<Solution> select(const\
    \ Integer& k) const {\n        if (k < 0 || k >= total_) return std::nullopt;\n\
    \        auto [slab,t,d] = locate(k);\n        Z s = ascending() ? d-slab.neg_lower.eval(t)\
    \ : slab.upper.eval(t)-d;\n        return Solution{static_cast<long long>(u_*t-q_*s),\n\
    \                        static_cast<long long>(v_*t+p_*s),scale_*t};\n    }\n\
    \n    std::optional<Integer> rank(long long x,long long y) const {\n        const\
    \ Z t = p_*x+q_*y;\n        auto it = covering(t);\n        if (it == slabs_.end()\
    \ || t < it->left) return std::nullopt;\n        const Z s = u_*y-v_*x, lo = -it->neg_lower.eval(t),\
    \ hi = it->upper.eval(t);\n        if (s < lo || s > hi) return std::nullopt;\n\
    \        return it->count(t)+(ascending() ? s-lo : hi-s);\n    }\n\n    Integer\
    \ count_less(const Integer& z) const {\n        if (scale_ == 0) return z > 0\
    \ ? total_ : Z(0);\n        const Z t = detail::ceil_div(z,scale_);\n        auto\
    \ it = covering(t);\n        if (it == slabs_.end()) return total_;\n        return\
    \ t <= it->left ? it->before : it->count(t);\n    }\n\n    Integer prefix_sum(const\
    \ Integer& k) const {\n        if (k < 0 || k > total_) throw std::out_of_range(\"\
    invalid prefix length\");\n        if (k == 0 || scale_ == 0) return 0;\n    \
    \    if (k == total_) return sum_;\n        auto [s,t,d] = locate(k);\n      \
    \  if (s.step != 0) {\n            const Z n = k-s.before;\n            return\
    \ s.sum_before+scale_*n*(2*s.left+(n-1)*s.step)/2;\n        }\n        return\
    \ s.sum_before+scale_*(weighted(s.upper,s.neg_lower,s.left,t)+d*t);\n    }\n};\n\
    } // namespace eez::fast::ilp2\n#line 2 \"tests/lattice_index2.cpp\"\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n#include <tuple>\n\nusing namespace\
    \ eez::fast::ilp2;\nusing Z=Integer;\nusing I=long long;\n\nvoid compare(const\
    \ Box& box,const std::vector<Constraint>& rows,I p,I q) {\n    const LatticeIndex2\
    \ idx(box,rows,p,q);\n    std::vector<std::tuple<Z,I,I>> pts;\n    if (box.xl<=box.xr\
    \ && box.yl<=box.yr)\n        for (I x=box.xl;;++x) {\n            for (I y=box.yl;;++y)\
    \ {\n                bool ok=true;\n                for (auto [a,b,c]:rows) if(Z(a)*x+Z(b)*y>c)ok=false;\n\
    \                if(ok)pts.emplace_back(Z(p)*x+Z(q)*y,x,y);\n                else\
    \ assert(!idx.rank(x,y));\n                if(y==box.yr)break;\n            }\n\
    \            if(x==box.xr)break;\n        }\n    std::sort(pts.begin(),pts.end());\n\
    \    assert(idx.size()==pts.size());\n    Z sum=0;\n    for(std::size_t i=0;i<pts.size();++i)\
    \ {\n        const auto& [value,x,y]=pts[i];\n        const auto got=idx.select(Z(i));\n\
    \        assert(got && got->value==value && got->x==x && got->y==y);\n       \
    \ assert(idx.rank(x,y)==Integer(i));\n        assert(idx.prefix_sum(Z(i))==sum);\n\
    \        sum+=value;\n        const auto before=std::lower_bound(pts.begin(),pts.end(),value,\n\
    \            [](const auto& a,const Z& b){return std::get<0>(a)<b;});\n      \
    \  const auto after=std::upper_bound(pts.begin(),pts.end(),value,\n          \
    \  [](const Z& b,const auto& a){return b<std::get<0>(a);});\n        assert(idx.count_less(value)==before-pts.begin());\n\
    \        assert(idx.count_less(value+1)==after-pts.begin());\n    }\n    assert(idx.prefix_sum(idx.size())==sum);\n\
    \    assert(!idx.select(-1) && !idx.select(idx.size()));\n    assert(idx.count_less(-(Z(1)<<240))==0);\n\
    \    assert(idx.count_less(Z(1)<<240)==idx.size());\n}\n\nint main() {\n    constexpr\
    \ I low=std::numeric_limits<I>::min(),high=std::numeric_limits<I>::max();\n  \
    \  compare({1,0,0,2},{},1,2);\n    compare({-4,4,-7,7},{{0,0,-1}},0,0);\n    compare({-4,4,1,3},{{0,1,2},{0,-1,-2}},1,-1);\n\
    \    compare({-10,10,-12,10},{{3,-2,0},{-3,2,0}},-5,2);\n    compare({-4,4,-4,4},{{4,-6,1},{-4,6,-1}},2,1);\n\
    \    compare({low,low+5,high-5,high},{{low,low,-1}},low,high);\n    compare({high-4,high,low,low+4},{{0,1,low+1}},high,low);\n\
    \    compare({low,low+4,low,low+4},{},0,0);\n\n    std::mt19937 rng(642218);\n\
    \    for(int i=0;i<1500;++i){\n        I xl=int(rng()%11)-5,yl=int(rng()%11)-5;\n\
    \        I xr=xl+int(rng()%9)-1,yr=yl+int(rng()%9)-1;\n        std::vector<Constraint>\
    \ rows;\n        for(int r=rng()%8;r>0;--r)\n            rows.push_back({int(rng()%17)-8,int(rng()%17)-8,int(rng()%43)-21});\n\
    \        if(i%3==0)rows={{3,-2,4},{-3,2,-4}};\n        I p=int(rng()%37)-18,q=int(rng()%37)-18;\n\
    \        if(i%5==0)p=0;\n        if(i%7==0)q=0;\n        compare({xl,xr,yl,yr},rows,p,q);\n\
    \    }\n\n    const Box full{low,high,low,high};\n    const Z span=Z(1)<<64,half=Z(1)<<63,total=span*span;\n\
    \    const LatticeIndex2 huge(full,{},high,0);\n    assert(huge.size()==total);\n\
    \    const auto a=huge.select(0),b=huge.select(total-1);\n    assert(a && a->x==low\
    \ && a->y==low && a->value==Z(high)*low);\n    assert(b && b->x==high && b->y==high\
    \ && b->value==Z(high)*high);\n    assert(huge.rank(0,high)==half*span+span-1);\n\
    \    assert(huge.rank(high,low)==total-span);\n    assert(huge.count_less(0)==half*span);\n\
    \    assert(huge.count_less(1)==(half+1)*span);\n    assert(huge.prefix_sum(half*span)==-Z(high)*span*half*(half+1)/2);\n\
    \    assert(huge.prefix_sum(total)==-Z(high)*span*half);\n\n    const LatticeIndex2\
    \ reverse(full,{},low,0);\n    const auto first=reverse.select(0);\n    assert(first\
    \ && first->x==high && first->y==low && first->value==Z(low)*high);\n    assert(reverse.rank(0,low)==(half-1)*span);\n\
    \    const LatticeIndex2 flat(full,{},0,0);\n    assert(flat.size()==total &&\
    \ flat.count_less(0)==0 && flat.count_less(1)==total);\n    assert(flat.prefix_sum(total-1)==0\
    \ && flat.rank(low,high)==span-1);\n    const auto mid=flat.select(half*span);\n\
    \    assert(mid && mid->x==0 && mid->y==low && mid->value==0);\n\n    // For [0,hi]^2\
    \ and x+y, the increasing half has triangular\n    // counts. Reflection through\
    \ the box center reverses the entire order.\n    const LatticeIndex2 diagonals({0,high,0,high},{},1,1);\n\
    \    const Z kside=half, cut=half/3;\n    const Z triangular=cut*(cut+1)/2;\n\
    \    assert(diagonals.size()==kside*kside);\n    assert(diagonals.count_less(cut)==triangular);\n\
    \    assert(diagonals.count_less(Z(2)*high-cut+1)==kside*kside-triangular);\n\
    \    assert(diagonals.prefix_sum(triangular)==cut*(cut-1)*(cut+1)/3);\n    const\
    \ auto last_in_tie=diagonals.select(triangular+cut);\n    assert(last_in_tie &&\
    \ last_in_tie->x==cut && last_in_tie->y==0 && last_in_tie->value==cut);\n    const\
    \ I sx=cut.convert_to<I>();\n    assert(diagonals.rank(0,sx)==triangular);\n \
    \   assert(!diagonals.rank(-1,0));\n    const auto reflect=diagonals.select(diagonals.size()-1-(triangular+cut));\n\
    \    assert(reflect && reflect->x==high-sx && reflect->y==high);\n\n    // 3x=2y\
    \ forces (x,y)=(2t,3t); the objective is -4t.\n    constexpr I T=(1LL<<60)-1;\n\
    \    const LatticeIndex2 thin({-2*T,2*T,-3*T,3*T},{{3,-2,0},{-3,2,0}},-5,2);\n\
    \    assert(thin.size()==Z(2)*T+1 && thin.count_less(0)==T);\n    assert(thin.prefix_sum(T)==-Z(4)*T*(T+1)/2);\n\
    \    const auto f=thin.select(T);\n    assert(f && f->x==0 && f->y==0 && f->value==0);\n\
    \    assert(thin.rank(-2*T,-3*T)==Z(2)*T);\n    assert(!thin.rank(1,1));\n\n \
    \   auto prefix_out_of_range=[](auto fn){\n        try { fn(); } catch(const std::out_of_range&)\
    \ {return;}\n        assert(false);\n    };\n    prefix_out_of_range([&]{huge.prefix_sum(-1);});\n\
    \    prefix_out_of_range([&]{huge.prefix_sum(total+1);});\n    const LatticeIndex2\
    \ none({2,1,0,2},{},0,0);\n    assert(none.size()==0 && none.prefix_sum(0)==0\
    \ && !none.rank(1,0));\n    prefix_out_of_range([&]{none.prefix_sum(1);});\n}\n"
  code: "#include \"../fast/optimization/LatticeIndex2.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n#include <tuple>\n\nusing namespace eez::fast::ilp2;\n\
    using Z=Integer;\nusing I=long long;\n\nvoid compare(const Box& box,const std::vector<Constraint>&\
    \ rows,I p,I q) {\n    const LatticeIndex2 idx(box,rows,p,q);\n    std::vector<std::tuple<Z,I,I>>\
    \ pts;\n    if (box.xl<=box.xr && box.yl<=box.yr)\n        for (I x=box.xl;;++x)\
    \ {\n            for (I y=box.yl;;++y) {\n                bool ok=true;\n    \
    \            for (auto [a,b,c]:rows) if(Z(a)*x+Z(b)*y>c)ok=false;\n          \
    \      if(ok)pts.emplace_back(Z(p)*x+Z(q)*y,x,y);\n                else assert(!idx.rank(x,y));\n\
    \                if(y==box.yr)break;\n            }\n            if(x==box.xr)break;\n\
    \        }\n    std::sort(pts.begin(),pts.end());\n    assert(idx.size()==pts.size());\n\
    \    Z sum=0;\n    for(std::size_t i=0;i<pts.size();++i) {\n        const auto&\
    \ [value,x,y]=pts[i];\n        const auto got=idx.select(Z(i));\n        assert(got\
    \ && got->value==value && got->x==x && got->y==y);\n        assert(idx.rank(x,y)==Integer(i));\n\
    \        assert(idx.prefix_sum(Z(i))==sum);\n        sum+=value;\n        const\
    \ auto before=std::lower_bound(pts.begin(),pts.end(),value,\n            [](const\
    \ auto& a,const Z& b){return std::get<0>(a)<b;});\n        const auto after=std::upper_bound(pts.begin(),pts.end(),value,\n\
    \            [](const Z& b,const auto& a){return b<std::get<0>(a);});\n      \
    \  assert(idx.count_less(value)==before-pts.begin());\n        assert(idx.count_less(value+1)==after-pts.begin());\n\
    \    }\n    assert(idx.prefix_sum(idx.size())==sum);\n    assert(!idx.select(-1)\
    \ && !idx.select(idx.size()));\n    assert(idx.count_less(-(Z(1)<<240))==0);\n\
    \    assert(idx.count_less(Z(1)<<240)==idx.size());\n}\n\nint main() {\n    constexpr\
    \ I low=std::numeric_limits<I>::min(),high=std::numeric_limits<I>::max();\n  \
    \  compare({1,0,0,2},{},1,2);\n    compare({-4,4,-7,7},{{0,0,-1}},0,0);\n    compare({-4,4,1,3},{{0,1,2},{0,-1,-2}},1,-1);\n\
    \    compare({-10,10,-12,10},{{3,-2,0},{-3,2,0}},-5,2);\n    compare({-4,4,-4,4},{{4,-6,1},{-4,6,-1}},2,1);\n\
    \    compare({low,low+5,high-5,high},{{low,low,-1}},low,high);\n    compare({high-4,high,low,low+4},{{0,1,low+1}},high,low);\n\
    \    compare({low,low+4,low,low+4},{},0,0);\n\n    std::mt19937 rng(642218);\n\
    \    for(int i=0;i<1500;++i){\n        I xl=int(rng()%11)-5,yl=int(rng()%11)-5;\n\
    \        I xr=xl+int(rng()%9)-1,yr=yl+int(rng()%9)-1;\n        std::vector<Constraint>\
    \ rows;\n        for(int r=rng()%8;r>0;--r)\n            rows.push_back({int(rng()%17)-8,int(rng()%17)-8,int(rng()%43)-21});\n\
    \        if(i%3==0)rows={{3,-2,4},{-3,2,-4}};\n        I p=int(rng()%37)-18,q=int(rng()%37)-18;\n\
    \        if(i%5==0)p=0;\n        if(i%7==0)q=0;\n        compare({xl,xr,yl,yr},rows,p,q);\n\
    \    }\n\n    const Box full{low,high,low,high};\n    const Z span=Z(1)<<64,half=Z(1)<<63,total=span*span;\n\
    \    const LatticeIndex2 huge(full,{},high,0);\n    assert(huge.size()==total);\n\
    \    const auto a=huge.select(0),b=huge.select(total-1);\n    assert(a && a->x==low\
    \ && a->y==low && a->value==Z(high)*low);\n    assert(b && b->x==high && b->y==high\
    \ && b->value==Z(high)*high);\n    assert(huge.rank(0,high)==half*span+span-1);\n\
    \    assert(huge.rank(high,low)==total-span);\n    assert(huge.count_less(0)==half*span);\n\
    \    assert(huge.count_less(1)==(half+1)*span);\n    assert(huge.prefix_sum(half*span)==-Z(high)*span*half*(half+1)/2);\n\
    \    assert(huge.prefix_sum(total)==-Z(high)*span*half);\n\n    const LatticeIndex2\
    \ reverse(full,{},low,0);\n    const auto first=reverse.select(0);\n    assert(first\
    \ && first->x==high && first->y==low && first->value==Z(low)*high);\n    assert(reverse.rank(0,low)==(half-1)*span);\n\
    \    const LatticeIndex2 flat(full,{},0,0);\n    assert(flat.size()==total &&\
    \ flat.count_less(0)==0 && flat.count_less(1)==total);\n    assert(flat.prefix_sum(total-1)==0\
    \ && flat.rank(low,high)==span-1);\n    const auto mid=flat.select(half*span);\n\
    \    assert(mid && mid->x==0 && mid->y==low && mid->value==0);\n\n    // For [0,hi]^2\
    \ and x+y, the increasing half has triangular\n    // counts. Reflection through\
    \ the box center reverses the entire order.\n    const LatticeIndex2 diagonals({0,high,0,high},{},1,1);\n\
    \    const Z kside=half, cut=half/3;\n    const Z triangular=cut*(cut+1)/2;\n\
    \    assert(diagonals.size()==kside*kside);\n    assert(diagonals.count_less(cut)==triangular);\n\
    \    assert(diagonals.count_less(Z(2)*high-cut+1)==kside*kside-triangular);\n\
    \    assert(diagonals.prefix_sum(triangular)==cut*(cut-1)*(cut+1)/3);\n    const\
    \ auto last_in_tie=diagonals.select(triangular+cut);\n    assert(last_in_tie &&\
    \ last_in_tie->x==cut && last_in_tie->y==0 && last_in_tie->value==cut);\n    const\
    \ I sx=cut.convert_to<I>();\n    assert(diagonals.rank(0,sx)==triangular);\n \
    \   assert(!diagonals.rank(-1,0));\n    const auto reflect=diagonals.select(diagonals.size()-1-(triangular+cut));\n\
    \    assert(reflect && reflect->x==high-sx && reflect->y==high);\n\n    // 3x=2y\
    \ forces (x,y)=(2t,3t); the objective is -4t.\n    constexpr I T=(1LL<<60)-1;\n\
    \    const LatticeIndex2 thin({-2*T,2*T,-3*T,3*T},{{3,-2,0},{-3,2,0}},-5,2);\n\
    \    assert(thin.size()==Z(2)*T+1 && thin.count_less(0)==T);\n    assert(thin.prefix_sum(T)==-Z(4)*T*(T+1)/2);\n\
    \    const auto f=thin.select(T);\n    assert(f && f->x==0 && f->y==0 && f->value==0);\n\
    \    assert(thin.rank(-2*T,-3*T)==Z(2)*T);\n    assert(!thin.rank(1,1));\n\n \
    \   auto prefix_out_of_range=[](auto fn){\n        try { fn(); } catch(const std::out_of_range&)\
    \ {return;}\n        assert(false);\n    };\n    prefix_out_of_range([&]{huge.prefix_sum(-1);});\n\
    \    prefix_out_of_range([&]{huge.prefix_sum(total+1);});\n    const LatticeIndex2\
    \ none({2,1,0,2},{},0,0);\n    assert(none.size()==0 && none.prefix_sum(0)==0\
    \ && !none.rank(1,0));\n    prefix_out_of_range([&]{none.prefix_sum(1);});\n}\n"
  dependsOn:
  - fast/optimization/LatticeIndex2.hpp
  - fast/optimization/BoundedILP2.hpp
  isVerificationFile: false
  path: tests/lattice_index2.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/lattice_index2.cpp
layout: document
redirect_from:
- /library/tests/lattice_index2.cpp
- /library/tests/lattice_index2.cpp.html
title: tests/lattice_index2.cpp
---

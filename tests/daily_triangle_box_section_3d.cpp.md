---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/SegmentTriangleSection3D.hpp
    title: "3\u6B21\u5143\u7DDA\u5206\u3068\u9589\u4E09\u89D2\u5F62\u306E\u53B3\u5BC6\
      \u306A\u5171\u901A\u90E8\u5206"
  - icon: ':warning:'
    path: daily/geometry/TriangleBoxSection3D.hpp
    title: "3\u6B21\u5143\u306E\u4E09\u89D2\u5F62\u3068\u8EF8\u5E73\u884C\u306A\u76F4\
      \u65B9\u4F53\u306E\u5171\u901A\u90E8\u5206"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/TriangleBoxSection3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/TriangleBoxSection3D.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/geometry/SegmentTriangleSection3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentTriangleSection3D.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#line 7 \"daily/geometry/SegmentTriangleSection3D.hpp\"\
    \n#include <numeric>\n#include <optional>\n#line 10 \"daily/geometry/SegmentTriangleSection3D.hpp\"\
    \n\nnamespace eez::daily::geo3d {\n\nstruct IntegerPoint3D { std::int64_t x,y,z;\
    \ };\nstruct SectionParameter3D { std::uint64_t numerator,denominator; };\nstruct\
    \ SegmentTriangleInterval3D { SectionParameter3D first,last; };\n\nnamespace segment_triangle_detail\
    \ {\nusing I=std::int64_t;\nusing U=std::uint64_t;\nusing V=std::array<I,3>;\n\
    inline V sub(V a,V b) { return {a[0]-b[0],a[1]-b[1],a[2]-b[2]}; }\ninline V cross(V\
    \ a,V b) {\n    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};\n\
    }\ninline I dot(V a,V b) { return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }\ninline std::size_t\
    \ axis(V d) { return d[0]?0:d[1]?1:2; }\ninline SectionParameter3D fraction(I\
    \ n,I d) {\n    const auto g=std::gcd(n,d);\n    return {U(n/g),U(d/g)};\n}\n\
    inline bool less(SectionParameter3D a,SectionParameter3D b) {\n    bool flip=false;\n\
    \    for (;;) {\n        const auto x=a.numerator/a.denominator,y=b.numerator/b.denominator;\n\
    \        if (x!=y) return flip?x>y:x<y;\n        const auto r=a.numerator%a.denominator,s=b.numerator%b.denominator;\n\
    \        if (!r || !s) return flip?r>s:r<s;\n        a={a.denominator,r}; b={b.denominator,s};\n\
    \        flip=!flip;\n    }\n}\n} // namespace segment_triangle_detail\n\ninline\
    \ std::optional<SegmentTriangleInterval3D> segment_triangle_section_3d(\n    IntegerPoint3D\
    \ start,IntegerPoint3D finish,IntegerPoint3D a,IntegerPoint3D b,IntegerPoint3D\
    \ c) {\n    using namespace segment_triangle_detail;\n    auto checked=[](IntegerPoint3D\
    \ p) {\n        const V a{p.x,p.y,p.z};\n        for (auto x:a) if (x < -500000\
    \ || x > 500000)\n            throw std::out_of_range(\"integer 3D section coordinate\
    \ out of range\");\n        return a;\n    };\n    const V p=checked(start),q=checked(finish),x=checked(a),y=checked(b),z=checked(c);\n\
    \    const auto d=sub(q,p),n=cross(sub(y,x),sub(z,x));\n    SegmentTriangleInterval3D\
    \ result{{0,1},{1,1}};\n    auto clip=[&](I u,I v) {\n        if (u<0 && v<0)\
    \ return false;\n        if (u<0) {\n            const auto t=fraction(-u,v-u);\n\
    \            if (less(result.first,t)) result.first=t;\n        }\n        if\
    \ (v<0) {\n            const auto t=fraction(u,u-v);\n            if (less(t,result.last))\
    \ result.last=t;\n        }\n        return !less(result.last,result.first);\n\
    \    };\n    if (n!=V{}) {\n        const auto f=dot(n,sub(p,x)),g=dot(n,sub(q,x));\n\
    \        if (!clip(f,g) || !clip(-f,-g)) return std::nullopt;\n        const auto\
    \ k=axis(n);\n        const I sign=n[k]>0?1:-1;\n        const std::array<V,3>\
    \ tri{x,y,z};\n        for (std::size_t i=0;i<3;++i) {\n            const auto\
    \ u=tri[i],e=sub(tri[(i+1)%3],u);\n            if (!clip(sign*cross(e,sub(p,u))[k],sign*cross(e,sub(q,u))[k]))\
    \ return std::nullopt;\n        }\n        return result;\n    }\n\n    const\
    \ auto lo=std::min({x,y,z}),hi=std::max({x,y,z});\n    const auto e=sub(hi,lo),w=sub(lo,p);\n\
    \    if (d==V{}) return lo<=p && p<=hi && cross(e,w)==V{}?std::optional(result):std::nullopt;\n\
    \    const auto normal=cross(d,e);\n    if (normal==V{}) {\n        if (cross(d,w)!=V{})\
    \ return std::nullopt;\n        const auto k=axis(d);\n        const auto low=std::min(lo[k],hi[k]),high=std::max(lo[k],hi[k]);\n\
    \        if (!clip(p[k]-low,q[k]-low) || !clip(high-p[k],high-q[k])) return std::nullopt;\n\
    \        return result;\n    }\n    if (dot(normal,w)!=0) return std::nullopt;\n\
    \    const auto k=axis(normal);\n    const I sign=normal[k]>0?1:-1,den=sign*normal[k];\n\
    \    const I t=sign*cross(w,e)[k],s=sign*cross(w,d)[k];\n    if (t<0 || t>den\
    \ || s<0 || s>den) return std::nullopt;\n    const auto f=fraction(t,den);\n \
    \   return SegmentTriangleInterval3D{f,f};\n}\n\n} // namespace eez::daily::geo3d\n\
    #line 11 \"daily/geometry/TriangleBoxSection3D.hpp\"\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily::geo3d {\n\nstruct RationalSectionPoint3D {\n\
    \    IntegerPoint3D numerator;\n    std::int64_t denominator;\n};\nstruct TriangleBoxSection3D\
    \ {\n    std::vector<RationalSectionPoint3D> vertices;\n    bool meets_box_interior=false;\n\
    };\n\ninline TriangleBoxSection3D triangle_box_section_3d(IntegerPoint3D a,IntegerPoint3D\
    \ b,\n    IntegerPoint3D c,IntegerPoint3D low,IntegerPoint3D high) {\n    using\
    \ I=std::int64_t;\n    using Id=std::size_t;\n    using Vec=std::array<I,3>;\n\
    \    const auto checked=[](IntegerPoint3D x)->Vec {\n        const Vec p{x.x,x.y,x.z};\n\
    \        for (auto v:p) if (v < -500000 || v > 500000)\n            throw std::invalid_argument(\"\
    triangle-box section coordinate outside [-500000,500000]\");\n        return p;\n\
    \    };\n    const auto p=checked(a),q=checked(b),r=checked(c),l=checked(low),h=checked(high);\n\
    \    struct Limit { I a,b,c; }; // a*s+b*t <= c in barycentric coordinates\n \
    \   std::array<Limit,9> bounds{ Limit{-1,0,0}, Limit{0,-1,0}, Limit{1,1,1} };\n\
    \    Vec u{},v{};\n    for (Id d=0;d<3;++d) {\n        if (l[d]>h[d]) throw std::invalid_argument(\"\
    triangle-box section reversed bounds\");\n        u[d]=q[d]-p[d]; v[d]=r[d]-p[d];\n\
    \        bounds[3+2*d]={u[d],v[d],h[d]-p[d]};\n        bounds[4+2*d]={-u[d],-v[d],p[d]-l[d]};\n\
    \    }\n    struct Vertex { I s,t,den; unsigned edge_mask; };\n    std::vector<Vertex>\
    \ param;\n    constexpr unsigned box_mask=((1U<<9)-1) & ~7U;\n    unsigned always_tight=box_mask;\n\
    \    for (Id i=0;i<bounds.size();++i) for (Id j=i+1;j<bounds.size();++j) {\n \
    \       const auto f=bounds[i],g=bounds[j];\n        I den=f.a*g.b-f.b*g.a;\n\
    \        if (!den) continue;\n        I s=f.c*g.b-f.b*g.c,t=f.a*g.c-f.c*g.a;\n\
    \        if (den<0) {den=-den;s=-s;t=-t;}\n        unsigned active=0,tight=0;\n\
    \        bool feasible=true;\n        for (Id k=0;k<bounds.size();++k) {\n   \
    \         const auto bnd=bounds[k];\n            const I x=bnd.a*s+bnd.b*t,y=bnd.c*den;\n\
    \            if (x>y) {feasible=false;break;}\n            if (x==y) {\n     \
    \           tight|=1U<<k;\n                if (bnd.a || bnd.b) active|=1U<<k;\n\
    \            }\n        }\n        if (!feasible) continue;\n        always_tight&=tight;\n\
    \        const I d=std::gcd(std::gcd(s,t),den);\n        s/=d;t/=d;den/=d;\n \
    \       if (std::none_of(param.begin(),param.end(),[&](const Vertex& x) {\n  \
    \          return x.s==s && x.t==t && x.den==den;\n        })) param.push_back({s,t,den,active});\n\
    \    }\n    TriangleBoxSection3D out;\n    if (param.empty()) return out;\n  \
    \  out.meets_box_interior=always_tight==0;\n    const auto project=[&](Vertex\
    \ x) {\n        Vec y{};\n        for (Id d=0;d<3;++d) y[d]=p[d]*x.den+u[d]*x.s+v[d]*x.t;\n\
    \        const I g=std::gcd(std::gcd(std::gcd(y[0],y[1]),y[2]),x.den);\n     \
    \   return RationalSectionPoint3D{ {y[0]/g,y[1]/g,y[2]/g},x.den/g };\n    };\n\
    \    const bool triangle_rank_two=u[0]*v[1]!=u[1]*v[0] ||\n        u[0]*v[2]!=u[2]*v[0]\
    \ || u[1]*v[2]!=u[2]*v[1];\n    if (!triangle_rank_two) {\n        const auto\
    \ less=[](const RationalSectionPoint3D& a,const RationalSectionPoint3D& b) {\n\
    \            const auto p=a.numerator,q=b.numerator;\n            for (const auto&\
    \ [x,y]:std::array{std::pair{p.x,q.x},std::pair{p.y,q.y},std::pair{p.z,q.z}})\
    \ {\n                const int k=rational_compare(x,a.denominator,y,b.denominator);\n\
    \                if (k) return k<0;\n            }\n            return false;\n\
    \        };\n        auto min=project(param.front()),max=min;\n        for (const\
    \ auto vtx:param) {\n            const auto x=project(vtx);\n            if (less(x,min))\
    \ min=x;\n            if (less(max,x)) max=x;\n        }\n        out.vertices.push_back(min);\n\
    \        if (less(min,max)) out.vertices.push_back(max);\n    } else if (param.size()<3)\
    \ {\n        for (const auto vtx:param) out.vertices.push_back(project(vtx));\n\
    \    } else {\n        // Two distinct vertices on the same active boundary are\
    \ neighbors.\n        Id prev=param.size(),cur=0;\n        for (Id k=0;k<param.size();++k)\
    \ {\n            out.vertices.push_back(project(param[cur]));\n            Id\
    \ next=0;\n            while (next<param.size() &&\n                   (next==prev\
    \ || next==cur || !(param[next].edge_mask&param[cur].edge_mask))) ++next;\n  \
    \          if (next==param.size()) throw std::logic_error(\"triangle-box section\
    \ adjacency\");\n            prev=cur;cur=next;\n        }\n    }\n    return\
    \ out;\n}\n\n} // namespace eez::daily::geo3d\n#line 2 \"tests/daily_triangle_box_section_3d.cpp\"\
    \n#include <cassert>\n#include <cmath>\n#include <random>\n\nusing namespace eez::daily::geo3d;\n\
    using I=std::int64_t;\nusing Id=std::size_t;\nusing V=std::array<I,3>;\nusing\
    \ F=std::array<long double,3>;\nusing P=IntegerPoint3D;\n\nstatic V arr(P p) {return\
    \ {p.x,p.y,p.z};}\ntemplate<class T>\nstatic std::array<T,3> sub(std::array<T,3>\
    \ a,std::array<T,3> b) {\n    return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};\n}\ntemplate<class\
    \ T>\nstatic std::array<T,3> cross(std::array<T,3> a,std::array<T,3> b) {\n  \
    \  return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};\n}\n\
    template<class T>\nstatic T dot(std::array<T,3> a,std::array<T,3> b) {\n    return\
    \ a[0]*b[0]+a[1]*b[1]+a[2]*b[2];\n}\nstatic int sat(P a,P b,P c,P l,P h) {\n \
    \   const auto p=arr(a),q=arr(b),r=arr(c),lo=arr(l),hi=arr(h);\n    const std::array<V,3>\
    \ axes{V{1,0,0},V{0,1,0},V{0,0,1}};\n    std::vector<V> normals(axes.begin(),axes.end());\n\
    \    const auto u=sub(q,p),v=sub(r,p),w=sub(r,q);\n    normals.push_back(cross(u,v));\n\
    \    for (auto e : {u,v,w}) for (auto d:axes) normals.push_back(cross(e,d));\n\
    \    bool strict=lo[0]<hi[0] && lo[1]<hi[1] && lo[2]<hi[2];\n    for (auto d:normals)\
    \ {\n        if (d==V{}) continue;\n        const I x=dot(p,d),y=dot(q,d),z=dot(r,d);\n\
    \        const auto tmin=std::min({x,y,z}),tmax=std::max({x,y,z});\n        I\
    \ bmin=0,bmax=0;\n        for (Id i=0;i<3;++i) {\n            const auto a=lo[i]*d[i],b=hi[i]*d[i];\n\
    \            bmin+=std::min(a,b);bmax+=std::max(a,b);\n        }\n        if (tmax<bmin\
    \ || bmax<tmin) return 0;\n        if (tmax==bmin || bmax==tmin) strict=false;\n\
    \    }\n    return strict ? 2 : 1;\n}\n\nstatic F float_point(P p) {return {static_cast<long\
    \ double>(p.x),static_cast<long double>(p.y),static_cast<long double>(p.z)};}\n\
    static long double norm(F a) {return std::sqrt(dot(a,a));}\nstatic std::vector<F>\
    \ clip(P a,P b,P c,P low,P high) {\n    std::vector<F> u{float_point(a),float_point(b),float_point(c)};\n\
    \    const auto l=float_point(low),h=float_point(high);\n    for (Id k=0;k<3;++k)\
    \ for(const int sign:{-1,1}) {\n        const auto limit=sign<0 ? l[k] : h[k];\n\
    \        if (u.empty()) break;\n        std::vector<F> out;\n        auto p=u.back();\n\
    \        for (const auto q:u) {\n            const bool x=(p[k]-limit)*sign<=1e-10L,y=(q[k]-limit)*sign<=1e-10L;\n\
    \            if (x!=y) {\n                const auto t=(limit-p[k])/(q[k]-p[k]);\n\
    \                F z{};\n                for (Id j=0;j<3;++j) z[j]=p[j]+(q[j]-p[j])*t;\n\
    \                z[k]=limit;\n                out.push_back(z);\n            }\n\
    \            if (y) out.push_back(q);\n            p=q;\n        }\n        u=std::move(out);\n\
    \    }\n    return u;\n}\n\nstatic long double area2(const std::vector<F>& p)\
    \ {\n    if (p.empty()) return 0;\n    F a{};\n    for (Id i=1;i+1<p.size();++i)\
    \ {\n        const auto v=cross(sub(p[i],p[0]),sub(p[i+1],p[0]));\n        for\
    \ (Id k=0;k<3;++k) a[k]+=v[k];\n    }\n    return norm(a);\n}\n\nstatic void verify(P\
    \ a,P b,P c,P l,P h) {\n    const auto got=triangle_box_section_3d(a,b,c,l,h);\n\
    \    const int classification=sat(a,b,c,l,h);\n    assert(!got.vertices.empty()==(classification!=0));\n\
    \    assert(got.meets_box_interior==(classification==2));\n    const auto ref=clip(a,b,c,l,h);\n\
    \    assert(ref.empty()==got.vertices.empty());\n    std::vector<F> out;\n   \
    \ for (const auto r:got.vertices) {\n        const auto q=float_point(r.numerator);\n\
    \        assert(r.denominator>0);\n        assert(std::gcd(std::gcd(std::gcd(r.numerator.x,r.numerator.y),r.numerator.z),r.denominator)==1);\n\
    \        const F x{q[0]/r.denominator,q[1]/r.denominator,q[2]/r.denominator};\n\
    \        assert(std::any_of(ref.begin(),ref.end(),[&](const auto& y){return norm(sub(x,y))<1e-7L;}));\n\
    \        for (const auto y:out) assert(norm(sub(x,y))>1e-10L);\n        out.push_back(x);\n\
    \    }\n    if (out.empty()) return;\n    const auto want=area2(ref),actual=area2(out);\n\
    \    assert(std::abs(want-actual)<1e-7L+1e-12L*want);\n    if (out.size()==1)\
    \ {\n        for (const auto p:ref) assert(norm(sub(p,out[0]))<1e-7L);\n    }\n\
    \    if (out.size()==2) {\n        const auto d=sub(out[1],out[0]);\n        for\
    \ (const auto p:ref) {\n            const auto x=sub(p,out[0]);\n            const\
    \ auto t=dot(x,d)/dot(d,d);\n            assert(t>=-1e-8L && t<=1+1e-8L && norm(cross(x,d))<1e-7L*norm(d));\n\
    \        }\n    }\n}\n\nint main() {\n    const auto a=triangle_box_section_3d({0,0,0},{4,0,0},{0,4,0},{1,1,-1},{2,2,1});\n\
    \    assert(a.vertices.size()==4 && a.meets_box_interior);\n    verify({0,0,0},{4,0,0},{0,4,0},{1,1,0},{2,2,1});\n\
    \    verify({0,0,2},{4,0,2},{0,4,0},{1,1,0},{1,2,2});\n    verify({0,0,0},{4,4,4},{2,2,2},{1,0,0},{3,3,3});\n\
    \    verify({1,1,1},{1,1,1},{1,1,1},{-1,-1,-1},{1,1,1});\n    verify({-500000,-500000,500000},{500000,-500000,-500000},{-500000,500000,500000},\n\
    \           {-400000,-500000,-500000},{500000,500000,500000});\n    bool threw=false;\n\
    \    try { (void)triangle_box_section_3d({0,0,0},{0,0,0},{0,0,0},{2,0,0},{1,0,0});\
    \ }\n    catch(const std::invalid_argument&) { threw=true; }\n    assert(threw);\n\
    \n    std::mt19937 rng(68274);\n    for (int t=0;t<18400;++t) {\n        const\
    \ auto f=[&](){return (I(rng()%9)-4)*(t%3==0 ? 125000 : 1);};\n        const auto\
    \ point=[&]()->P{return {f(),f(),f()};};\n        const auto x=point(),y=point();\n\
    \        P lo{std::min(x.x,y.x),std::min(x.y,y.y),std::min(x.z,y.z)};\n      \
    \  P hi{std::max(x.x,y.x),std::max(x.y,y.y),std::max(x.z,y.z)};\n        auto\
    \ a=point(),b=point(),c=point();\n        if (t%6==0) hi.x=lo.x;\n        if (t%11==0)\
    \ c=b;\n        if (t%15==0) a=b=c;\n        if (t%7==0) a.z=b.z=c.z=lo.z;\n \
    \       verify(a,b,c,lo,hi);\n    }\n}\n"
  code: "#include \"../daily/geometry/TriangleBoxSection3D.hpp\"\n#include <cassert>\n\
    #include <cmath>\n#include <random>\n\nusing namespace eez::daily::geo3d;\nusing\
    \ I=std::int64_t;\nusing Id=std::size_t;\nusing V=std::array<I,3>;\nusing F=std::array<long\
    \ double,3>;\nusing P=IntegerPoint3D;\n\nstatic V arr(P p) {return {p.x,p.y,p.z};}\n\
    template<class T>\nstatic std::array<T,3> sub(std::array<T,3> a,std::array<T,3>\
    \ b) {\n    return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};\n}\ntemplate<class T>\nstatic\
    \ std::array<T,3> cross(std::array<T,3> a,std::array<T,3> b) {\n    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};\n\
    }\ntemplate<class T>\nstatic T dot(std::array<T,3> a,std::array<T,3> b) {\n  \
    \  return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];\n}\nstatic int sat(P a,P b,P c,P l,P\
    \ h) {\n    const auto p=arr(a),q=arr(b),r=arr(c),lo=arr(l),hi=arr(h);\n    const\
    \ std::array<V,3> axes{V{1,0,0},V{0,1,0},V{0,0,1}};\n    std::vector<V> normals(axes.begin(),axes.end());\n\
    \    const auto u=sub(q,p),v=sub(r,p),w=sub(r,q);\n    normals.push_back(cross(u,v));\n\
    \    for (auto e : {u,v,w}) for (auto d:axes) normals.push_back(cross(e,d));\n\
    \    bool strict=lo[0]<hi[0] && lo[1]<hi[1] && lo[2]<hi[2];\n    for (auto d:normals)\
    \ {\n        if (d==V{}) continue;\n        const I x=dot(p,d),y=dot(q,d),z=dot(r,d);\n\
    \        const auto tmin=std::min({x,y,z}),tmax=std::max({x,y,z});\n        I\
    \ bmin=0,bmax=0;\n        for (Id i=0;i<3;++i) {\n            const auto a=lo[i]*d[i],b=hi[i]*d[i];\n\
    \            bmin+=std::min(a,b);bmax+=std::max(a,b);\n        }\n        if (tmax<bmin\
    \ || bmax<tmin) return 0;\n        if (tmax==bmin || bmax==tmin) strict=false;\n\
    \    }\n    return strict ? 2 : 1;\n}\n\nstatic F float_point(P p) {return {static_cast<long\
    \ double>(p.x),static_cast<long double>(p.y),static_cast<long double>(p.z)};}\n\
    static long double norm(F a) {return std::sqrt(dot(a,a));}\nstatic std::vector<F>\
    \ clip(P a,P b,P c,P low,P high) {\n    std::vector<F> u{float_point(a),float_point(b),float_point(c)};\n\
    \    const auto l=float_point(low),h=float_point(high);\n    for (Id k=0;k<3;++k)\
    \ for(const int sign:{-1,1}) {\n        const auto limit=sign<0 ? l[k] : h[k];\n\
    \        if (u.empty()) break;\n        std::vector<F> out;\n        auto p=u.back();\n\
    \        for (const auto q:u) {\n            const bool x=(p[k]-limit)*sign<=1e-10L,y=(q[k]-limit)*sign<=1e-10L;\n\
    \            if (x!=y) {\n                const auto t=(limit-p[k])/(q[k]-p[k]);\n\
    \                F z{};\n                for (Id j=0;j<3;++j) z[j]=p[j]+(q[j]-p[j])*t;\n\
    \                z[k]=limit;\n                out.push_back(z);\n            }\n\
    \            if (y) out.push_back(q);\n            p=q;\n        }\n        u=std::move(out);\n\
    \    }\n    return u;\n}\n\nstatic long double area2(const std::vector<F>& p)\
    \ {\n    if (p.empty()) return 0;\n    F a{};\n    for (Id i=1;i+1<p.size();++i)\
    \ {\n        const auto v=cross(sub(p[i],p[0]),sub(p[i+1],p[0]));\n        for\
    \ (Id k=0;k<3;++k) a[k]+=v[k];\n    }\n    return norm(a);\n}\n\nstatic void verify(P\
    \ a,P b,P c,P l,P h) {\n    const auto got=triangle_box_section_3d(a,b,c,l,h);\n\
    \    const int classification=sat(a,b,c,l,h);\n    assert(!got.vertices.empty()==(classification!=0));\n\
    \    assert(got.meets_box_interior==(classification==2));\n    const auto ref=clip(a,b,c,l,h);\n\
    \    assert(ref.empty()==got.vertices.empty());\n    std::vector<F> out;\n   \
    \ for (const auto r:got.vertices) {\n        const auto q=float_point(r.numerator);\n\
    \        assert(r.denominator>0);\n        assert(std::gcd(std::gcd(std::gcd(r.numerator.x,r.numerator.y),r.numerator.z),r.denominator)==1);\n\
    \        const F x{q[0]/r.denominator,q[1]/r.denominator,q[2]/r.denominator};\n\
    \        assert(std::any_of(ref.begin(),ref.end(),[&](const auto& y){return norm(sub(x,y))<1e-7L;}));\n\
    \        for (const auto y:out) assert(norm(sub(x,y))>1e-10L);\n        out.push_back(x);\n\
    \    }\n    if (out.empty()) return;\n    const auto want=area2(ref),actual=area2(out);\n\
    \    assert(std::abs(want-actual)<1e-7L+1e-12L*want);\n    if (out.size()==1)\
    \ {\n        for (const auto p:ref) assert(norm(sub(p,out[0]))<1e-7L);\n    }\n\
    \    if (out.size()==2) {\n        const auto d=sub(out[1],out[0]);\n        for\
    \ (const auto p:ref) {\n            const auto x=sub(p,out[0]);\n            const\
    \ auto t=dot(x,d)/dot(d,d);\n            assert(t>=-1e-8L && t<=1+1e-8L && norm(cross(x,d))<1e-7L*norm(d));\n\
    \        }\n    }\n}\n\nint main() {\n    const auto a=triangle_box_section_3d({0,0,0},{4,0,0},{0,4,0},{1,1,-1},{2,2,1});\n\
    \    assert(a.vertices.size()==4 && a.meets_box_interior);\n    verify({0,0,0},{4,0,0},{0,4,0},{1,1,0},{2,2,1});\n\
    \    verify({0,0,2},{4,0,2},{0,4,0},{1,1,0},{1,2,2});\n    verify({0,0,0},{4,4,4},{2,2,2},{1,0,0},{3,3,3});\n\
    \    verify({1,1,1},{1,1,1},{1,1,1},{-1,-1,-1},{1,1,1});\n    verify({-500000,-500000,500000},{500000,-500000,-500000},{-500000,500000,500000},\n\
    \           {-400000,-500000,-500000},{500000,500000,500000});\n    bool threw=false;\n\
    \    try { (void)triangle_box_section_3d({0,0,0},{0,0,0},{0,0,0},{2,0,0},{1,0,0});\
    \ }\n    catch(const std::invalid_argument&) { threw=true; }\n    assert(threw);\n\
    \n    std::mt19937 rng(68274);\n    for (int t=0;t<18400;++t) {\n        const\
    \ auto f=[&](){return (I(rng()%9)-4)*(t%3==0 ? 125000 : 1);};\n        const auto\
    \ point=[&]()->P{return {f(),f(),f()};};\n        const auto x=point(),y=point();\n\
    \        P lo{std::min(x.x,y.x),std::min(x.y,y.y),std::min(x.z,y.z)};\n      \
    \  P hi{std::max(x.x,y.x),std::max(x.y,y.y),std::max(x.z,y.z)};\n        auto\
    \ a=point(),b=point(),c=point();\n        if (t%6==0) hi.x=lo.x;\n        if (t%11==0)\
    \ c=b;\n        if (t%15==0) a=b=c;\n        if (t%7==0) a.z=b.z=c.z=lo.z;\n \
    \       verify(a,b,c,lo,hi);\n    }\n}\n"
  dependsOn:
  - daily/geometry/TriangleBoxSection3D.hpp
  - daily/math/RationalCompare.hpp
  - daily/geometry/SegmentTriangleSection3D.hpp
  isVerificationFile: false
  path: tests/daily_triangle_box_section_3d.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_triangle_box_section_3d.cpp
layout: document
redirect_from:
- /library/tests/daily_triangle_box_section_3d.cpp
- /library/tests/daily_triangle_box_section_3d.cpp.html
title: tests/daily_triangle_box_section_3d.cpp
---

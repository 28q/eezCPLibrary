---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/WaveletMatrix.hpp
    title: "\u9759\u7684 Wavelet Matrix\uFF08\u533A\u9593\u9806\u4F4D\u30FB\u5EA6\u6570\
      \uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ArgumentSort.hpp
    title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PolarSectorIndex.hpp
    title: "\u6247\u5F62\u5185\u306E\u70B9\u6570\u3068\u8DDD\u96E2\u306E\u9806\u4F4D\
      \u9078\u629E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/PolarSectorIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolarSectorIndex.hpp.html\n\
    #line 2 \"daily/data-structure/WaveletMatrix.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/WaveletMatrix.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstddef>\n\
    #include <optional>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass WaveletMatrix {\n    struct Level {\n        std::vector<std::size_t>\
    \ zeros;\n        std::size_t split;\n    };\n    std::vector<T> values_;\n  \
    \  std::vector<Level> levels_;\n    std::size_t n_;\n\n    std::size_t id(const\
    \ T& x) const {\n        return std::lower_bound(values_.begin(), values_.end(),\
    \ x) - values_.begin();\n    }\n\n    void validate(std::size_t l, std::size_t\
    \ r) const {\n        assert(l <= r && r <= n_);\n        (void)l;\n        (void)r;\n\
    \    }\n\npublic:\n    explicit WaveletMatrix(const std::vector<T>& a) : values_(a),\
    \ n_(a.size()) {\n        std::sort(values_.begin(), values_.end());\n       \
    \ values_.erase(std::unique(values_.begin(), values_.end(),\n                \
    \                  [](const T& x, const T& y) { return !(x < y) && !(y < x); }),\n\
    \                      values_.end());\n        if (values_.size() <= 1) return;\n\
    \        std::vector<std::size_t> ids(n_), next(n_);\n        for (std::size_t\
    \ i = 0; i < n_; ++i) ids[i] = id(a[i]);\n        for (auto bit = std::bit_width(values_.size()\
    \ - 1); bit-- > 0;) {\n            std::vector<std::size_t> z(n_ + 1);\n     \
    \       for (std::size_t i = 0; i < n_; ++i)\n                z[i + 1] = z[i]\
    \ + (((ids[i] >> bit) & 1) == 0);\n            const auto split = z.back();\n\
    \            std::size_t lo = 0, hi = split;\n            for (auto x : ids) next[((x\
    \ >> bit) & 1) ? hi++ : lo++] = x;\n            ids.swap(next);\n            levels_.push_back({std::move(z),\
    \ split});\n        }\n    }\n\n    std::size_t size() const noexcept { return\
    \ n_; }\n\n    T kth(std::size_t l, std::size_t r, std::size_t k) const {\n  \
    \      validate(l, r);\n        assert(k < r - l);\n        std::size_t code =\
    \ 0;\n        for (const auto& [z, split] : levels_) {\n            const auto\
    \ zl = z[l], zr = z[r], count = zr - zl;\n            code <<= 1;\n          \
    \  if (k < count) {\n                l = zl;\n                r = zr;\n      \
    \      } else {\n                k -= count;\n                code |= 1;\n   \
    \             l = split + (l - zl);\n                r = split + (r - zr);\n \
    \           }\n        }\n        return values_[code];\n    }\n\nprivate:\n \
    \   std::size_t less_id(std::size_t l, std::size_t r, std::size_t bound) const\
    \ {\n        if (bound >= values_.size()) return r - l;\n        std::size_t answer\
    \ = 0, bit = levels_.size();\n        for (const auto& [z, split] : levels_) {\n\
    \            const auto zl = z[l], zr = z[r];\n            if ((bound >> --bit)\
    \ & 1) {\n                answer += zr - zl;\n                l = split + (l -\
    \ zl);\n                r = split + (r - zr);\n            } else {\n        \
    \        l = zl;\n                r = zr;\n            }\n        }\n        return\
    \ answer;\n    }\n\npublic:\n    std::size_t count_less(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        validate(l, r);\n        return less_id(l, r,\
    \ id(x));\n    }\n\n    std::size_t count(std::size_t l, std::size_t r, const\
    \ T& x) const {\n        validate(l, r);\n        const auto b = id(x);\n    \
    \    if (b == values_.size() || x < values_[b]) return 0;\n        return less_id(l,\
    \ r, b + 1) - less_id(l, r, b);\n    }\n\n    std::size_t count(std::size_t l,\
    \ std::size_t r, const T& lo, const T& hi) const {\n        validate(l, r);\n\
    \        assert(!(hi < lo));\n        return less_id(l, r, id(hi)) - less_id(l,\
    \ r, id(lo));\n    }\n\n    std::optional<T> predecessor(std::size_t l, std::size_t\
    \ r, const T& x) const {\n        const auto k = count_less(l, r, x);\n      \
    \  return k ? std::optional<T>(kth(l, r, k - 1)) : std::nullopt;\n    }\n\n  \
    \  std::optional<T> successor(std::size_t l, std::size_t r, const T& x) const\
    \ {\n        const auto k = count_less(l, r, x);\n        return k < r - l ? std::optional<T>(kth(l,\
    \ r, k)) : std::nullopt;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/ArgumentSort.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html\n\
    #line 4 \"daily/geometry/ArgumentSort.hpp\"\n#include <cstdint>\n#line 6 \"daily/geometry/ArgumentSort.hpp\"\
    \n\nnamespace eez::daily {\n\n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi],\
    \ and the origin has angle zero.\nstruct ArgumentLess {\n    template<class Point>\n\
    \    constexpr bool operator()(const Point& a, const Point& b) const {\n     \
    \   auto sector = [](const auto& p) {\n            if (p.y < 0) return 0;\n  \
    \          if (p.y > 0) return 2;\n            return p.x < 0 ? 3 : 1;\n     \
    \   };\n        const int x = sector(a), y = sector(b);\n        if (x != y) return\
    \ x < y;\n        return std::int64_t(a.x) * std::int64_t(b.y) > std::int64_t(a.y)\
    \ * std::int64_t(b.x);\n    }\n};\n\ntemplate<class Point>\nvoid sort_by_argument(std::vector<Point>&\
    \ p) {\n    std::stable_sort(p.begin(), p.end(), ArgumentLess{});\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#line 6 \"\
    daily/geometry/IntegerGeometry.hpp\"\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 9 \"daily/geometry/PolarSectorIndex.hpp\"\n#include <limits>\n#line 11 \"\
    daily/geometry/PolarSectorIndex.hpp\"\n#include <span>\n#include <stdexcept>\n\
    #line 15 \"daily/geometry/PolarSectorIndex.hpp\"\n\nnamespace eez::daily {\n\n\
    class PolarSectorIndex {\npublic:\n    using U=std::uint64_t;\n    struct Sector\
    \ { IntPoint first,last; bool full_circle=false; };\nprivate:\n    using I=std::int64_t;\n\
    \    using Z=std::size_t;\n    struct Ranges { Z l,r,a,b; };\n    std::vector<IntPoint>\
    \ rays_;\n    std::vector<U> distances_;\n    std::optional<WaveletMatrix<U>>\
    \ bands_;\n    Z center_=0;\n\n    static void check(IntPoint p,I bound) {\n \
    \       if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)\n    \
    \        throw std::out_of_range(\"polar coordinate out of range\");\n    }\n\
    \    Ranges sectors(Sector s) const {\n        if (s.full_circle) return {0,rays_.size(),0,0};\n\
    \        check(s.first,2000000000); check(s.last,2000000000);\n        if (s.first==IntPoint{}\
    \ || s.last==IntPoint{})\n            throw std::invalid_argument(\"zero polar\
    \ sector direction\");\n        ArgumentLess less;\n        const Z l=std::lower_bound(rays_.begin(),rays_.end(),s.first,less)-rays_.begin();\n\
    \        const Z r=std::upper_bound(rays_.begin(),rays_.end(),s.last,less)-rays_.begin();\n\
    \        if (less(s.last,s.first)) return {l,rays_.size(),0,r};\n        return\
    \ {l,r,0,0};\n    }\n    Z count(Ranges s,U lo,U hi) const {\n        const auto\
    \ central=lo==0 && hi>0?center_:0;\n        return central+bands_->count(s.l,s.r,lo,hi)+bands_->count(s.a,s.b,lo,hi);\n\
    \    }\n\npublic:\n    PolarSectorIndex(IntPoint origin,std::span<const IntPoint>\
    \ points) {\n        check(origin,1000000000);\n        rays_.reserve(points.size());\n\
    \        for (auto p:points) {\n            check(p,1000000000);\n           \
    \ if (p==origin) ++center_;\n            else rays_.push_back({p.x-origin.x,p.y-origin.y});\n\
    \        }\n        std::sort(rays_.begin(),rays_.end(),ArgumentLess{});\n   \
    \     std::vector<U> radii;\n        radii.reserve(rays_.size());\n        for\
    \ (auto d:rays_) radii.push_back(U(d.x*d.x)+U(d.y*d.y));\n        bands_.emplace(radii);\n\
    \        distances_=std::move(radii);\n        if (center_) distances_.push_back(0);\n\
    \        std::sort(distances_.begin(),distances_.end());\n        distances_.erase(std::unique(distances_.begin(),distances_.end()),distances_.end());\n\
    \    }\n    Z count(Sector sector,U lower_squared,U upper_squared) const {\n \
    \       if (lower_squared>upper_squared) throw std::invalid_argument(\"inverted\
    \ polar radius interval\");\n        return count(sectors(sector),lower_squared,upper_squared);\n\
    \    }\n    std::optional<U> kth_squared_distance(Sector sector,Z k) const {\n\
    \        const auto s=sectors(sector);\n        if (k>=count(s,0,std::numeric_limits<U>::max()))\
    \ return std::nullopt;\n        Z l=0,r=distances_.size()-1;\n        while (l<r)\
    \ {\n            const auto m=l+(r-l)/2;\n            if (count(s,0,distances_[m]+1)>k)\
    \ r=m;\n            else l=m+1;\n        }\n        return distances_[l];\n  \
    \  }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_polar_sector_index.cpp\"\
    \n#include <cmath>\n#include <numbers>\n#include <random>\nusing namespace eez::daily;\n\
    using P=PolarSectorIndex;\nusing U=P::U;\nusing Z=std::size_t;\n\nbool oracle(P::Sector\
    \ s,IntPoint d) {\n    if (s.full_circle || d==IntPoint{}) return true;\n    constexpr\
    \ auto tau=2*std::numbers::pi_v<long double>;\n    auto angle=[](IntPoint a){return\
    \ std::atan2(static_cast<long double>(a.y),static_cast<long double>(a.x));};\n\
    \    auto ccw=[&](IntPoint a,IntPoint b) {\n        auto x=std::fmod(angle(b)-angle(a)+tau,tau);\n\
    \        return x>tau-1e-12L?0:x;\n    };\n    return ccw(s.first,d)<=ccw(s.first,s.last)+1e-12L;\n\
    }\nint main() {\n    std::mt19937 rng(85100);\n    auto p=[&](){return IntPoint{int(rng()%27)-13,int(rng()%27)-13};};\n\
    \    for (int t=0;t<3450;++t) {\n        auto o=p();\n        std::vector<IntPoint>\
    \ points(rng()%44);\n        for (auto& d:points) d=rng()%7?p():o;\n        const\
    \ P index(o,points);\n        for (int i=0;i<35;++i) {\n            auto a=p(),b=(i%9?p():a);\n\
    \            if (a==IntPoint{}) a={1,0};\n            if (b==IntPoint{}) b={0,1};\n\
    \            P::Sector s{a,b,i%11==0};\n            U l=rng()%500,r=l+rng()%700;\n\
    \            std::vector<U> distances;\n            Z count=0;\n            for\
    \ (auto d:points) {\n                d={d.x-o.x,d.y-o.y};\n                if\
    \ (oracle(s,d)) {\n                    const auto square=U(d.x*d.x+d.y*d.y);\n\
    \                    distances.push_back(square);\n                    count+=(l<=square\
    \ && square<r);\n                }\n            }\n            std::sort(distances.begin(),distances.end());\n\
    \            assert(index.count(s,l,r)==count);\n            assert(!index.kth_squared_distance(s,distances.size()));\n\
    \            if (!distances.empty()) {\n                auto j=rng()%distances.size();\n\
    \                assert(index.kth_squared_distance(s,j)==distances[j]);\n    \
    \        }\n        }\n    }\n    constexpr std::int64_t c=1000000000;\n    const\
    \ IntPoint corners[]={{-c,-c},{-c,c},{c,-c},{c,c},{c,c}};\n    const P extreme({-c,-c},corners);\n\
    \    const P::Sector diagonal{{2*c,2*c},{1,1}};\n    assert(extreme.count(diagonal,0,std::numeric_limits<U>::max())==3);\n\
    \    assert(extreme.kth_squared_distance(diagonal,2)==8*U(c)*c);\n    assert(extreme.count(diagonal,1,8*U(c)*c)==0);\n\
    \    const P::Sector wrap{{0,1},{0,-1}};\n    assert(extreme.count(wrap,0,std::numeric_limits<U>::max())==2);\n\
    \    std::vector<IntPoint> big(120000);\n    for (int i=0;i<120000;++i) big[i]={i-60000,0};\n\
    \    const P axis({0,0},big);\n    const P::Sector ray{{1,0},{2,0}};\n    assert(axis.count(ray,0,std::numeric_limits<U>::max())==60000);\n\
    \    assert(axis.kth_squared_distance(ray,59999)==59999ULL*59999);\n}\n"
  code: "#include \"../daily/geometry/PolarSectorIndex.hpp\"\n#include <cassert>\n\
    #include <cmath>\n#include <numbers>\n#include <random>\nusing namespace eez::daily;\n\
    using P=PolarSectorIndex;\nusing U=P::U;\nusing Z=std::size_t;\n\nbool oracle(P::Sector\
    \ s,IntPoint d) {\n    if (s.full_circle || d==IntPoint{}) return true;\n    constexpr\
    \ auto tau=2*std::numbers::pi_v<long double>;\n    auto angle=[](IntPoint a){return\
    \ std::atan2(static_cast<long double>(a.y),static_cast<long double>(a.x));};\n\
    \    auto ccw=[&](IntPoint a,IntPoint b) {\n        auto x=std::fmod(angle(b)-angle(a)+tau,tau);\n\
    \        return x>tau-1e-12L?0:x;\n    };\n    return ccw(s.first,d)<=ccw(s.first,s.last)+1e-12L;\n\
    }\nint main() {\n    std::mt19937 rng(85100);\n    auto p=[&](){return IntPoint{int(rng()%27)-13,int(rng()%27)-13};};\n\
    \    for (int t=0;t<3450;++t) {\n        auto o=p();\n        std::vector<IntPoint>\
    \ points(rng()%44);\n        for (auto& d:points) d=rng()%7?p():o;\n        const\
    \ P index(o,points);\n        for (int i=0;i<35;++i) {\n            auto a=p(),b=(i%9?p():a);\n\
    \            if (a==IntPoint{}) a={1,0};\n            if (b==IntPoint{}) b={0,1};\n\
    \            P::Sector s{a,b,i%11==0};\n            U l=rng()%500,r=l+rng()%700;\n\
    \            std::vector<U> distances;\n            Z count=0;\n            for\
    \ (auto d:points) {\n                d={d.x-o.x,d.y-o.y};\n                if\
    \ (oracle(s,d)) {\n                    const auto square=U(d.x*d.x+d.y*d.y);\n\
    \                    distances.push_back(square);\n                    count+=(l<=square\
    \ && square<r);\n                }\n            }\n            std::sort(distances.begin(),distances.end());\n\
    \            assert(index.count(s,l,r)==count);\n            assert(!index.kth_squared_distance(s,distances.size()));\n\
    \            if (!distances.empty()) {\n                auto j=rng()%distances.size();\n\
    \                assert(index.kth_squared_distance(s,j)==distances[j]);\n    \
    \        }\n        }\n    }\n    constexpr std::int64_t c=1000000000;\n    const\
    \ IntPoint corners[]={{-c,-c},{-c,c},{c,-c},{c,c},{c,c}};\n    const P extreme({-c,-c},corners);\n\
    \    const P::Sector diagonal{{2*c,2*c},{1,1}};\n    assert(extreme.count(diagonal,0,std::numeric_limits<U>::max())==3);\n\
    \    assert(extreme.kth_squared_distance(diagonal,2)==8*U(c)*c);\n    assert(extreme.count(diagonal,1,8*U(c)*c)==0);\n\
    \    const P::Sector wrap{{0,1},{0,-1}};\n    assert(extreme.count(wrap,0,std::numeric_limits<U>::max())==2);\n\
    \    std::vector<IntPoint> big(120000);\n    for (int i=0;i<120000;++i) big[i]={i-60000,0};\n\
    \    const P axis({0,0},big);\n    const P::Sector ray{{1,0},{2,0}};\n    assert(axis.count(ray,0,std::numeric_limits<U>::max())==60000);\n\
    \    assert(axis.kth_squared_distance(ray,59999)==59999ULL*59999);\n}\n"
  dependsOn:
  - daily/geometry/PolarSectorIndex.hpp
  - daily/data-structure/WaveletMatrix.hpp
  - daily/geometry/ArgumentSort.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_polar_sector_index.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_polar_sector_index.cpp
layout: document
redirect_from:
- /library/tests/daily_polar_sector_index.cpp
- /library/tests/daily_polar_sector_index.cpp.html
title: tests/daily_polar_sector_index.cpp
---

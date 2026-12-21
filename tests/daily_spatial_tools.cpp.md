---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ArgumentSort.hpp
    title: "\u6574\u6570\u70B9\u306E\u504F\u89D2\u30BD\u30FC\u30C8"
  - icon: ':warning:'
    path: daily/geometry/CircleTangents.hpp
    title: "\u5186\u3078\u306E\u63A5\u70B9\u3068\u4E8C\u5186\u306E\u5171\u901A\u63A5\
      \u7DDA"
  - icon: ':warning:'
    path: daily/geometry/ConvexPolygonClip.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u306E\u534A\u5E73\u9762\u5207\u65AD\u3068\u5171\
      \u901A\u9818\u57DF"
  - icon: ':warning:'
    path: daily/geometry/OrthogonalCrossings.hpp
    title: "\u6C34\u5E73\u7DDA\u5206\u3068\u5782\u76F4\u7DDA\u5206\u306E\u4EA4\u5DEE\
      \u6570"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ArgumentSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ArgumentSort.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Integer x,y in [-2e9,2e9]. Angle in (-pi,pi], and the origin has angle\
    \ zero.\nstruct ArgumentLess {\n    template<class Point>\n    constexpr bool\
    \ operator()(const Point& a, const Point& b) const {\n        auto sector = [](const\
    \ auto& p) {\n            if (p.y < 0) return 0;\n            if (p.y > 0) return\
    \ 2;\n            return p.x < 0 ? 3 : 1;\n        };\n        const int x = sector(a),\
    \ y = sector(b);\n        if (x != y) return x < y;\n        return std::int64_t(a.x)\
    \ * std::int64_t(b.y) > std::int64_t(a.y) * std::int64_t(b.x);\n    }\n};\n\n\
    template<class Point>\nvoid sort_by_argument(std::vector<Point>& p) {\n    std::stable_sort(p.begin(),\
    \ p.end(), ArgumentLess{});\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/CircleTangents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/CircleTangents.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #line 4 \"daily/geometry/PlanarProjection.hpp\"\n#include <complex>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily::planar {\n\nusing Point = std::complex<long\
    \ double>;\ninline long double dot(Point a, Point b) {\n    return a.real() *\
    \ b.real() + a.imag() * b.imag();\n}\ninline long double cross(Point a, Point\
    \ b) {\n    return a.real() * b.imag() - a.imag() * b.real();\n}\ninline Point\
    \ unit_vector(Point a) {\n    auto len = std::abs(a);\n    if (len == 0) throw\
    \ std::invalid_argument(\"zero planar direction\");\n    return a / len;\n}\n\
    inline Point project_line(Point p, Point a, Point b) {\n    const auto u = unit_vector(b\
    \ - a);\n    return a + dot(p - a, u) * u;\n}\ninline Point project_segment(Point\
    \ p, Point a, Point b) {\n    const auto d = b - a;\n    const auto len = std::abs(d);\n\
    \    if (len == 0) return a;\n    const auto u = d / len;\n    const auto t =\
    \ dot(p - a, u);\n    return t <= 0 ? a : t >= len ? b : a + t * u;\n}\ninline\
    \ Point reflect_line(Point p, Point a, Point b) {\n    auto foot = project_line(p,\
    \ a, b);\n    return foot + (foot - p);\n}\ninline long double distance_line(Point\
    \ p, Point a, Point b) {\n    return std::abs(cross(unit_vector(b - a), p - a));\n\
    }\ninline long double distance_segment(Point p, Point a, Point b) {\n    return\
    \ std::abs(p - project_segment(p, a, b));\n}\n\n} // namespace eez::daily::planar\n\
    #line 5 \"daily/geometry/CircleTangents.hpp\"\n#include <cmath>\n#include <limits>\n\
    #line 8 \"daily/geometry/CircleTangents.hpp\"\n#include <utility>\n#line 10 \"\
    daily/geometry/CircleTangents.hpp\"\n\nnamespace eez::daily::planar {\n\ninline\
    \ constexpr long double tangent_eps = 64 * std::numeric_limits<long double>::epsilon();\n\
    \nstruct CircleTangent {\n    Point first, second, normal;\n    bool external;\n\
    };\nstruct CommonTangents {\n    bool infinite;\n    std::vector<CircleTangent>\
    \ lines;\n};\n\nnamespace tangent_detail {\ninline void validate(long double r,\
    \ long double eps) {\n    if (!std::isfinite(r) || r <= 0 || !std::isfinite(eps)\
    \ || eps < 0 || eps >= 1)\n        throw std::invalid_argument(\"invalid tangent\
    \ radius or epsilon\");\n}\ntemplate<class Add>\nvoid normals(Point d, long double\
    \ len, long double delta, long double eps, Add add) {\n    const auto gap = len\
    \ - std::abs(delta), tol = eps * std::max(len, std::abs(delta));\n    if (gap\
    \ < -tol) return;\n    const auto u = d / len;\n    if (gap <= tol) { add(delta\
    \ < 0 ? -u : u); return; }\n    const auto q = delta / len;\n    const auto h\
    \ = std::sqrt((gap / len) * (1 + std::abs(q)));\n    const Point v{-u.imag(),\
    \ u.real()};\n    add(q * u - h * v);\n    add(q * u + h * v);\n}\n} // namespace\
    \ tangent_detail\n\ninline std::vector<Point> tangent_points(Point center, long\
    \ double radius, Point source,\n                                          long\
    \ double eps = tangent_eps) {\n    tangent_detail::validate(radius, eps);\n  \
    \  const auto d = source - center;\n    const auto len = std::abs(d);\n    std::vector<Point>\
    \ points;\n    if (len != 0) tangent_detail::normals(d, len, radius, eps, [&](Point\
    \ n) {\n        points.push_back(center + radius * n);\n    });\n    return points;\n\
    }\n\n// Tangent line represented by the first contact and unit normal.\ninline\
    \ CommonTangents common_tangents(Point a, long double r, Point b, long double\
    \ s,\n                                      long double eps = tangent_eps) {\n\
    \    tangent_detail::validate(r, eps);\n    tangent_detail::validate(s, eps);\n\
    \    const auto d = b - a;\n    const auto len = std::abs(d);\n    if (len ==\
    \ 0) return {r == s, {}};\n    std::vector<CircleTangent> lines;\n    for (bool\
    \ external : {true, false}) {\n        const auto t = external ? s : -s;\n   \
    \     tangent_detail::normals(d, len, r - t, eps, [&](Point n) {\n           \
    \ lines.push_back({a + r * n, b + t * n, n, external});\n        });\n    }\n\
    \    return {false, std::move(lines)};\n}\n\n} // namespace eez::daily::planar\n\
    #line 2 \"daily/geometry/ConvexPolygonClip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexPolygonClip.hpp.html\n\
    #line 5 \"daily/geometry/ConvexPolygonClip.hpp\"\n#include <cstddef>\n#include\
    \ <span>\n#line 9 \"daily/geometry/ConvexPolygonClip.hpp\"\n\nnamespace eez::daily::planar\
    \ {\n\n// Keep the left closed half-plane of a->b, expanded outward by 'expand'.\n\
    inline std::vector<Point> clip_left(std::span<const Point> polygon, Point a, Point\
    \ b,\n                                    long double expand = 0) {\n    const\
    \ auto u = unit_vector(b - a);\n    if (!std::isfinite(expand) || expand < 0)\
    \ throw std::invalid_argument(\"invalid half-plane expansion\");\n    if (polygon.empty())\
    \ return {};\n    std::vector<Point> result;\n    auto add = [&](Point v) { if\
    \ (result.empty() || result.back() != v) result.push_back(v); };\n    auto signed_distance\
    \ = [&](Point v) { return cross(u, v - a) + expand; };\n    Point p = polygon.back();\n\
    \    auto s = signed_distance(p);\n    for (Point q : polygon) {\n        const\
    \ auto t = signed_distance(q);\n        if ((s < 0 && t > 0) || (s > 0 && t <\
    \ 0)) {\n            const auto ps = std::abs(s), qs = std::abs(t), sum = ps +\
    \ qs;\n            // Symmetric on reversed edges, including a two-vertex polygon.\n\
    \            add((qs / sum) * p + (ps / sum) * q);\n        }\n        if (t >=\
    \ 0) add(q);\n        p = q;\n        s = t;\n    }\n    if (result.size() > 1\
    \ && result.front() == result.back()) result.pop_back();\n    return result;\n\
    }\n\n// clipper must be a nondegenerate CCW convex polygon, with no zero-length\
    \ edges.\ninline std::vector<Point> intersect_convex_polygons(std::span<const\
    \ Point> subject,\n                                                    std::span<const\
    \ Point> clipper) {\n    if (clipper.size() < 3) throw std::invalid_argument(\"\
    clipper needs three vertices\");\n    std::vector<Point> result(subject.begin(),\
    \ subject.end());\n    for (std::size_t i = 0; i < clipper.size() && !result.empty();\
    \ ++i)\n        result = clip_left(result, clipper[i], clipper[(i + 1) % clipper.size()]);\n\
    \    return result;\n}\n\n} // namespace eez::daily::planar\n#line 2 \"daily/geometry/OrthogonalCrossings.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalCrossings.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 11 \"daily/geometry/OrthogonalCrossings.hpp\"\n\nnamespace eez::daily {\n\n\
    struct HorizontalSegment { std::int64_t y, x0, x1; };\nstruct VerticalSegment\
    \ { std::int64_t x, y0, y1; };\nstruct OrthogonalCrossings {\n    std::uint64_t\
    \ pairs;\n    std::vector<std::size_t> by_horizontal, by_vertical;\n};\n\nnamespace\
    \ orthogonal_crossings_detail {\nstruct Segment { std::int64_t fixed, lo, hi;\
    \ };\ninline std::vector<std::size_t> sweep(std::span<const Segment> active, std::span<const\
    \ Segment> query) {\n    struct Event { std::int64_t pos; int type; std::size_t\
    \ id; };\n    std::vector<std::int64_t> coord;\n    std::vector<Event> events;\n\
    \    for (std::size_t i = 0; i < active.size(); ++i) {\n        auto [f, l, r]\
    \ = active[i];\n        coord.push_back(f);\n        events.push_back({l, 0, i});\n\
    \        events.push_back({r, 2, i});\n    }\n    for (std::size_t i = 0; i <\
    \ query.size(); ++i) events.push_back({query[i].fixed, 1, i});\n    std::sort(coord.begin(),\
    \ coord.end());\n    coord.erase(std::unique(coord.begin(), coord.end()), coord.end());\n\
    \    std::sort(events.begin(), events.end(), [](auto a, auto b) {\n        return\
    \ a.pos != b.pos ? a.pos < b.pos : a.type < b.type;\n    });\n    auto lower =\
    \ [&](std::int64_t x) { return std::lower_bound(coord.begin(), coord.end(), x)\
    \ - coord.begin(); };\n    FenwickTree<std::size_t> counts(coord.size());\n  \
    \  std::vector<std::size_t> answer(query.size());\n    for (auto [x, k, i] : events)\
    \ {\n        if (k == 1) {\n            auto [f, lo, hi] = query[i];\n       \
    \     auto up = std::upper_bound(coord.begin(), coord.end(), hi) - coord.begin();\n\
    \            answer[i] = counts.sum(lower(lo), up);\n        } else {\n      \
    \      counts.add(lower(active[i].fixed), k == 0 ? 1 : std::size_t{0} - 1);\n\
    \        }\n        (void)x;\n    }\n    return answer;\n}\n} // namespace orthogonal_crossings_detail\n\
    \ninline OrthogonalCrossings orthogonal_crossings(std::span<const HorizontalSegment>\
    \ horizontal,\n                                                std::span<const\
    \ VerticalSegment> vertical) {\n    using namespace orthogonal_crossings_detail;\n\
    \    std::vector<Segment> h, v;\n    for (auto [y, a, b] : horizontal) h.push_back({y,\
    \ std::min(a, b), std::max(a, b)});\n    for (auto [x, a, b] : vertical) v.push_back({x,\
    \ std::min(a, b), std::max(a, b)});\n    OrthogonalCrossings out{0, sweep(v, h),\
    \ sweep(h, v)};\n    for (auto n : out.by_vertical) {\n        if (n > std::numeric_limits<std::uint64_t>::max()\
    \ - out.pairs)\n            throw std::overflow_error(\"orthogonal crossing pair\
    \ count\");\n        out.pairs += n;\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 5 \"tests/daily_spatial_tools.cpp\"\n#include <cassert>\n\
    #line 8 \"tests/daily_spatial_tools.cpp\"\n#include <random>\n\nusing namespace\
    \ eez::daily;\nusing namespace eez::daily::planar;\n\nstruct IP { std::int64_t\
    \ x, y; int id; };\nlong double area(const std::vector<Point>& p) {\n    long\
    \ double s = 0;\n    for (std::size_t i = 0; i < p.size(); ++i) s += cross(p[i],\
    \ p[(i+1)%p.size()]);\n    return std::abs(s) / 2;\n}\n\nint main() {\n    std::mt19937\
    \ rng(801254);\n    auto rnd = [&](int n) { return static_cast<int>(rng() % n);\
    \ };\n    std::vector<IP> angles{{-2000000000, -1999999999, 7},{-1999999999,-1999999998,8},\n\
    \                           {0,0,0},{1,0,1},{0,-2,2},{-2,0,3},{0,2,4}};\n    sort_by_argument(angles);\n\
    \    assert(angles.front().id == 8 && angles[1].id == 7);\n    assert(angles[3].id\
    \ == 0 && angles[4].id == 1 && angles.back().id == 3);\n    for (int k = 0; k\
    \ < 300; ++k) {\n        std::vector<IP> points(100);\n        for (int i=0; i<100;\
    \ ++i) points[i]={rnd(31)-15,rnd(31)-15,i};\n        auto expected = points;\n\
    \        auto angle = [](auto p) { return std::atan2(static_cast<long double>(p.y),static_cast<long\
    \ double>(p.x)); };\n        std::stable_sort(expected.begin(), expected.end(),\
    \ [&](auto a,auto b) { return angle(a)<angle(b); });\n        sort_by_argument(points);\n\
    \        for (std::size_t i=0;i<points.size();++i) assert(std::abs(angle(points[i])-angle(expected[i]))<1e-15L);\n\
    \        for (std::size_t i=1;i<points.size();++i)\n            if (!ArgumentLess{}(points[i-1],points[i]))\
    \ assert(points[i-1].id < points[i].id);\n    }\n    auto coord = [&]() { return\
    \ static_cast<long double>(rnd(49)-24); };\n    for (int k=0;k<2200;++k) {\n \
    \       Point p{coord(),coord()},a{coord(),coord()},b{coord(),coord()};\n    \
    \    if (a == b) {\n            assert(project_segment(p,a,b)==a);\n         \
    \   continue;\n        }\n        const auto ab=b-a, ap=p-a, foot=project_line(p,a,b),\
    \ near=project_segment(p,a,b);\n        auto t=((ap.real()*ab.real())+(ap.imag()*ab.imag()))\
    \ /(std::norm(ab));\n        assert(std::abs(near-(a+ab*std::clamp(t,0.L,1.L)))<1e-12L);\n\
    \        assert(std::abs(foot-(a+ab*t))<1e-12L);\n        assert(std::abs(reflect_line(reflect_line(p,a,b),a,b)-p)<1e-12L);\n\
    \        assert(std::abs(distance_line(p,a,b)-std::abs(foot-p))<1e-12L);\n   \
    \ }\n    auto rect = [](int x, int y, int w, int h) -> std::vector<Point> {\n\
    \        long double l=x,b=y,r=x+w,t=y+h;\n        return {{l,b},{r,b},{r,t},{l,t}};\n\
    \    };\n    for (int k=0;k<2300;++k) {\n        int x=rnd(14),y=rnd(14),w=1+rnd(7),h=1+rnd(7);\n\
    \        int a=rnd(14),b=rnd(14),u=1+rnd(7),v=1+rnd(7);\n        auto p=intersect_convex_polygons(rect(x,y,w,h),rect(a,b,u,v));\n\
    \        int dx=std::min(x+w,a+u)-std::max(x,a),dy=std::min(y+h,b+v)-std::max(y,b);\n\
    \        assert(std::abs(area(p)-std::max(0,dx)*std::max(0,dy))<1e-12L);\n   \
    \     assert(p.empty()==(dx<0 || dy<0));\n        for (auto q:p) {\n         \
    \   assert(q.real()>=std::max(x,a)-1e-12L&&q.real()<=std::min(x+w,a+u)+1e-12L);\n\
    \            assert(q.imag()>=std::max(y,b)-1e-12L&&q.imag()<=std::min(y+h,b+v)+1e-12L);\n\
    \        }\n    }\n    for (int k=0;k<500;++k) {\n        const Point a{-0.1L-rnd(9),coord()},\
    \ b{0.3L+rnd(9),coord()};\n        const std::vector<Point> edge{a,b};\n     \
    \   auto q=clip_left(edge,{0,0},{0,-1});\n        assert(q.size()==2 && (q[0]==b\
    \ || q[1]==b));\n        assert(std::abs((q[0]+q[1]-b).real())<1e-15L);\n    }\n\
    \    auto p = clip_left(rect(0,0,4,4),{4,0},{0,4});\n    assert(area(p)==8);\n\
    \    assert(area(clip_left(rect(0,0,4,4),{4,0},{0,0},2))==8);\n    for (int k=0;k<7000;++k)\
    \ {\n        const int x=rnd(31), r=1+rnd(19), s=1+rnd(19);\n        Point a{20,-30},\
    \ b=a+Point{static_cast<long double>(x),0};\n        auto c=common_tangents(a,r,b,s);\n\
    \        assert(c.infinite==(x==0&&r==s));\n        auto count=[&](int v){return\
    \ x>v ? 2 : x==v ? 1 : 0;};\n        assert(c.lines.size()==static_cast<unsigned>(x==0?0:count(r+s)+count(std::abs(r-s))));\n\
    \        for(auto [p0,p1,n,ext]:c.lines) {\n            assert(std::abs(dot(p1-p0,n))<1e-12L);\n\
    \            assert(std::abs(std::abs(n)-1)<1e-12L);\n            assert(std::abs(std::abs(p0-a)-r)<1e-12L\
    \ && std::abs(std::abs(p1-b)-s)<1e-12L);\n            assert((dot(p0-a,p1-b)>0)==ext);\n\
    \        }\n        auto t=tangent_points(a,r,b);\n        assert(t.size()==static_cast<unsigned>(count(r)));\n\
    \        for(auto q:t) assert(std::abs(std::abs(q-a)-r)<1e-12L && std::abs(dot(q-a,q-b))<1e-12L);\n\
    \    }\n    auto tiny=common_tangents({0,0},1e12L,{1e-12L,0},1e12L);\n    assert(tiny.lines.size()==2&&!tiny.infinite);\n\
    \    assert(tiny.lines[0].normal.imag()==-1 && tiny.lines[1].normal.imag()==1);\n\
    \    for (int k=0;k<3500;++k) {\n        std::vector<HorizontalSegment> h(rnd(35));\n\
    \        std::vector<VerticalSegment> v(rnd(35));\n        auto n=[&]() -> std::int64_t\
    \ { return rnd(4)==0 ? (rnd(2) ? std::numeric_limits<std::int64_t>::max() :\n\
    \                        std::numeric_limits<std::int64_t>::min()) : rnd(13)-6;\
    \ };\n        for (auto& a:h) a={n(),n(),n()};\n        for (auto& b:v) b={n(),n(),n()};\n\
    \        auto g=orthogonal_crossings(h,v);\n        std::vector<std::size_t> H(h.size()),\
    \ V(v.size());\n        for (std::size_t i=0;i<h.size();++i) for(std::size_t j=0;j<v.size();++j)\
    \ {\n            auto [y,l,r]=h[i];\n            auto [x,a,b]=v[j];\n        \
    \    if (std::min(l,r)<=x&&x<=std::max(l,r)&&std::min(a,b)<=y&&y<=std::max(a,b))\
    \ ++H[i],++V[j];\n        }\n        assert(g.by_horizontal==H&&g.by_vertical==V);\n\
    \        std::size_t sum=0;\n        for(auto x:H) sum+=x;\n        assert(sum==g.pairs);\n\
    \    }\n}\n"
  code: "#include \"../daily/geometry/ArgumentSort.hpp\"\n#include \"../daily/geometry/CircleTangents.hpp\"\
    \n#include \"../daily/geometry/ConvexPolygonClip.hpp\"\n#include \"../daily/geometry/OrthogonalCrossings.hpp\"\
    \n#include <cassert>\n#include <cmath>\n#include <limits>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing namespace eez::daily::planar;\n\nstruct IP\
    \ { std::int64_t x, y; int id; };\nlong double area(const std::vector<Point>&\
    \ p) {\n    long double s = 0;\n    for (std::size_t i = 0; i < p.size(); ++i)\
    \ s += cross(p[i], p[(i+1)%p.size()]);\n    return std::abs(s) / 2;\n}\n\nint\
    \ main() {\n    std::mt19937 rng(801254);\n    auto rnd = [&](int n) { return\
    \ static_cast<int>(rng() % n); };\n    std::vector<IP> angles{{-2000000000, -1999999999,\
    \ 7},{-1999999999,-1999999998,8},\n                           {0,0,0},{1,0,1},{0,-2,2},{-2,0,3},{0,2,4}};\n\
    \    sort_by_argument(angles);\n    assert(angles.front().id == 8 && angles[1].id\
    \ == 7);\n    assert(angles[3].id == 0 && angles[4].id == 1 && angles.back().id\
    \ == 3);\n    for (int k = 0; k < 300; ++k) {\n        std::vector<IP> points(100);\n\
    \        for (int i=0; i<100; ++i) points[i]={rnd(31)-15,rnd(31)-15,i};\n    \
    \    auto expected = points;\n        auto angle = [](auto p) { return std::atan2(static_cast<long\
    \ double>(p.y),static_cast<long double>(p.x)); };\n        std::stable_sort(expected.begin(),\
    \ expected.end(), [&](auto a,auto b) { return angle(a)<angle(b); });\n       \
    \ sort_by_argument(points);\n        for (std::size_t i=0;i<points.size();++i)\
    \ assert(std::abs(angle(points[i])-angle(expected[i]))<1e-15L);\n        for (std::size_t\
    \ i=1;i<points.size();++i)\n            if (!ArgumentLess{}(points[i-1],points[i]))\
    \ assert(points[i-1].id < points[i].id);\n    }\n    auto coord = [&]() { return\
    \ static_cast<long double>(rnd(49)-24); };\n    for (int k=0;k<2200;++k) {\n \
    \       Point p{coord(),coord()},a{coord(),coord()},b{coord(),coord()};\n    \
    \    if (a == b) {\n            assert(project_segment(p,a,b)==a);\n         \
    \   continue;\n        }\n        const auto ab=b-a, ap=p-a, foot=project_line(p,a,b),\
    \ near=project_segment(p,a,b);\n        auto t=((ap.real()*ab.real())+(ap.imag()*ab.imag()))\
    \ /(std::norm(ab));\n        assert(std::abs(near-(a+ab*std::clamp(t,0.L,1.L)))<1e-12L);\n\
    \        assert(std::abs(foot-(a+ab*t))<1e-12L);\n        assert(std::abs(reflect_line(reflect_line(p,a,b),a,b)-p)<1e-12L);\n\
    \        assert(std::abs(distance_line(p,a,b)-std::abs(foot-p))<1e-12L);\n   \
    \ }\n    auto rect = [](int x, int y, int w, int h) -> std::vector<Point> {\n\
    \        long double l=x,b=y,r=x+w,t=y+h;\n        return {{l,b},{r,b},{r,t},{l,t}};\n\
    \    };\n    for (int k=0;k<2300;++k) {\n        int x=rnd(14),y=rnd(14),w=1+rnd(7),h=1+rnd(7);\n\
    \        int a=rnd(14),b=rnd(14),u=1+rnd(7),v=1+rnd(7);\n        auto p=intersect_convex_polygons(rect(x,y,w,h),rect(a,b,u,v));\n\
    \        int dx=std::min(x+w,a+u)-std::max(x,a),dy=std::min(y+h,b+v)-std::max(y,b);\n\
    \        assert(std::abs(area(p)-std::max(0,dx)*std::max(0,dy))<1e-12L);\n   \
    \     assert(p.empty()==(dx<0 || dy<0));\n        for (auto q:p) {\n         \
    \   assert(q.real()>=std::max(x,a)-1e-12L&&q.real()<=std::min(x+w,a+u)+1e-12L);\n\
    \            assert(q.imag()>=std::max(y,b)-1e-12L&&q.imag()<=std::min(y+h,b+v)+1e-12L);\n\
    \        }\n    }\n    for (int k=0;k<500;++k) {\n        const Point a{-0.1L-rnd(9),coord()},\
    \ b{0.3L+rnd(9),coord()};\n        const std::vector<Point> edge{a,b};\n     \
    \   auto q=clip_left(edge,{0,0},{0,-1});\n        assert(q.size()==2 && (q[0]==b\
    \ || q[1]==b));\n        assert(std::abs((q[0]+q[1]-b).real())<1e-15L);\n    }\n\
    \    auto p = clip_left(rect(0,0,4,4),{4,0},{0,4});\n    assert(area(p)==8);\n\
    \    assert(area(clip_left(rect(0,0,4,4),{4,0},{0,0},2))==8);\n    for (int k=0;k<7000;++k)\
    \ {\n        const int x=rnd(31), r=1+rnd(19), s=1+rnd(19);\n        Point a{20,-30},\
    \ b=a+Point{static_cast<long double>(x),0};\n        auto c=common_tangents(a,r,b,s);\n\
    \        assert(c.infinite==(x==0&&r==s));\n        auto count=[&](int v){return\
    \ x>v ? 2 : x==v ? 1 : 0;};\n        assert(c.lines.size()==static_cast<unsigned>(x==0?0:count(r+s)+count(std::abs(r-s))));\n\
    \        for(auto [p0,p1,n,ext]:c.lines) {\n            assert(std::abs(dot(p1-p0,n))<1e-12L);\n\
    \            assert(std::abs(std::abs(n)-1)<1e-12L);\n            assert(std::abs(std::abs(p0-a)-r)<1e-12L\
    \ && std::abs(std::abs(p1-b)-s)<1e-12L);\n            assert((dot(p0-a,p1-b)>0)==ext);\n\
    \        }\n        auto t=tangent_points(a,r,b);\n        assert(t.size()==static_cast<unsigned>(count(r)));\n\
    \        for(auto q:t) assert(std::abs(std::abs(q-a)-r)<1e-12L && std::abs(dot(q-a,q-b))<1e-12L);\n\
    \    }\n    auto tiny=common_tangents({0,0},1e12L,{1e-12L,0},1e12L);\n    assert(tiny.lines.size()==2&&!tiny.infinite);\n\
    \    assert(tiny.lines[0].normal.imag()==-1 && tiny.lines[1].normal.imag()==1);\n\
    \    for (int k=0;k<3500;++k) {\n        std::vector<HorizontalSegment> h(rnd(35));\n\
    \        std::vector<VerticalSegment> v(rnd(35));\n        auto n=[&]() -> std::int64_t\
    \ { return rnd(4)==0 ? (rnd(2) ? std::numeric_limits<std::int64_t>::max() :\n\
    \                        std::numeric_limits<std::int64_t>::min()) : rnd(13)-6;\
    \ };\n        for (auto& a:h) a={n(),n(),n()};\n        for (auto& b:v) b={n(),n(),n()};\n\
    \        auto g=orthogonal_crossings(h,v);\n        std::vector<std::size_t> H(h.size()),\
    \ V(v.size());\n        for (std::size_t i=0;i<h.size();++i) for(std::size_t j=0;j<v.size();++j)\
    \ {\n            auto [y,l,r]=h[i];\n            auto [x,a,b]=v[j];\n        \
    \    if (std::min(l,r)<=x&&x<=std::max(l,r)&&std::min(a,b)<=y&&y<=std::max(a,b))\
    \ ++H[i],++V[j];\n        }\n        assert(g.by_horizontal==H&&g.by_vertical==V);\n\
    \        std::size_t sum=0;\n        for(auto x:H) sum+=x;\n        assert(sum==g.pairs);\n\
    \    }\n}\n"
  dependsOn:
  - daily/geometry/ArgumentSort.hpp
  - daily/geometry/CircleTangents.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/ConvexPolygonClip.hpp
  - daily/geometry/OrthogonalCrossings.hpp
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: tests/daily_spatial_tools.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_spatial_tools.cpp
layout: document
redirect_from:
- /library/tests/daily_spatial_tools.cpp
- /library/tests/daily_spatial_tools.cpp.html
title: tests/daily_spatial_tools.cpp
---

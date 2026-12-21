---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/LeastSquaresQR.hpp
    title: "QR \u5206\u89E3\u306B\u3088\u308B\u6700\u5C0F\u4E8C\u4E57\u6CD5"
  - icon: ':warning:'
    path: daily/math/AdaptiveSimpson.hpp
    title: "\u9069\u5FDC Simpson \u6CD5\u306B\u3088\u308B\u6570\u5024\u7A4D\u5206"
  - icon: ':warning:'
    path: daily/math/MonotoneCubicSpline.hpp
    title: "\u5358\u8ABF\u6027\u3092\u4FDD\u3064\u533A\u5206\u4E09\u6B21\u88DC\u9593\
      \ (PCHIP)"
  - icon: ':heavy_check_mark:'
    path: daily/math/RencontresNumbers.hpp
    title: "\u5B8C\u5168\u9806\u5217\u3068\u4E0D\u52D5\u70B9\u306E\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/LeastSquaresQR.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/LeastSquaresQR.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct LeastSquaresResult {\n    std::vector<long double>\
    \ x;\n    std::size_t rank;\n    long double residual_norm;\n};\n\n// Pivoted\
    \ Householder QR. In rank-deficient problems, free pivot coordinates are set to\
    \ zero.\ninline LeastSquaresResult least_squares_qr(\n    std::vector<std::vector<long\
    \ double>> a, std::vector<long double> b,\n    long double relative_tolerance\
    \ = 64 * std::numeric_limits<long double>::epsilon()) {\n    const auto m = a.size(),\
    \ n = m ? a[0].size() : 0;\n    if (b.size() != m || !(relative_tolerance >= 0\
    \ && relative_tolerance < 1))\n        throw std::invalid_argument(\"invalid least-squares\
    \ data\");\n    long double scale = 0, rhs_scale = 0;\n    for (const auto& row\
    \ : a) {\n        if (row.size() != n) throw std::invalid_argument(\"ragged matrix\"\
    );\n        for (const auto x : row) {\n            if (!std::isfinite(x)) throw\
    \ std::invalid_argument(\"nonfinite matrix\");\n            scale = std::max(scale,\
    \ std::abs(x));\n        }\n    }\n    for (const auto x : b) {\n        if (!std::isfinite(x))\
    \ throw std::invalid_argument(\"nonfinite rhs\");\n        rhs_scale = std::max(rhs_scale,\
    \ std::abs(x));\n    }\n    if (scale != 0) for (auto& row : a) for (auto& x :\
    \ row) x /= scale;\n    if (rhs_scale != 0) for (auto& x : b) x /= rhs_scale;\n\
    \    std::vector<std::size_t> p(n);\n    std::iota(p.begin(), p.end(), std::size_t{0});\n\
    \    std::vector<long double> v(m), z(n), x(n);\n    std::size_t r = 0;\n    long\
    \ double initial_norm = 0;\n    for (; r < std::min(m, n); ++r) {\n        std::size_t\
    \ pivot = r;\n        long double norm = 0;\n        for (auto j = r; j < n; ++j)\
    \ {\n            long double t = 0;\n            for (auto i = r; i < m; ++i)\
    \ t = std::hypot(t, a[i][j]);\n            if (t > norm) { norm = t; pivot = j;\
    \ }\n        }\n        if (r == 0) initial_norm = norm;\n        if (norm <=\
    \ relative_tolerance * initial_norm) break;\n        std::swap(p[r], p[pivot]);\n\
    \        for (auto& row : a) std::swap(row[r], row[pivot]);\n        const auto\
    \ sign = std::copysign(1.0L, a[r][r]);\n        for (auto i = r; i < m; ++i) v[i]\
    \ = a[i][r] / norm;\n        v[r] += sign;\n        const auto den = std::sqrt(2\
    \ * std::abs(v[r]));\n        for (auto i = r; i < m; ++i) v[i] /= den;\n    \
    \    for (auto j = r + 1; j < n; ++j) {\n            long double s = 0;\n    \
    \        for (auto i = r; i < m; ++i) s += v[i] * a[i][j];\n            for (auto\
    \ i = r; i < m; ++i) a[i][j] -= (2 * s) * v[i];\n        }\n        long double\
    \ s = 0;\n        for (auto i = r; i < m; ++i) s += v[i] * b[i];\n        for\
    \ (auto i = r; i < m; ++i) b[i] -= (2 * s) * v[i];\n        a[r][r] = -sign *\
    \ norm;\n    }\n    for (auto i = r; i-- > 0;) {\n        auto sum = b[i];\n \
    \       for (auto j = i + 1; j < r; ++j) sum -= a[i][j] * z[j];\n        z[i]\
    \ = sum / a[i][i];\n        if (!std::isfinite(z[i])) throw std::overflow_error(\"\
    least-squares solution overflows\");\n        if (z[i] != 0 && rhs_scale != 0)\
    \ {\n            int ze, be, ae;\n            const auto zm = std::frexp(z[i],\
    \ &ze), bm = std::frexp(rhs_scale, &be);\n            const auto am = std::frexp(scale,\
    \ &ae);\n            x[p[i]] = std::ldexp((zm * bm) / am, ze + be - ae);\n   \
    \     }\n        if (!std::isfinite(x[p[i]]))\n            throw std::overflow_error(\"\
    least-squares solution overflows\");\n    }\n    long double residual = 0;\n \
    \   for (auto i = r; i < m; ++i) residual = std::hypot(residual, b[i]);\n    residual\
    \ *= rhs_scale;\n    if (!std::isfinite(residual)) throw std::overflow_error(\"\
    least-squares residual overflows\");\n    return {std::move(x), r, residual};\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/AdaptiveSimpson.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/math/AdaptiveSimpson.hpp.html\n#line\
    \ 10 \"daily/math/AdaptiveSimpson.hpp\"\n\nnamespace eez::daily {\nstruct AdaptiveSimpsonResult\
    \ {\n    long double value, estimated_error;\n    std::size_t evaluations;\n \
    \   bool converged;\n};\n\n// Local Richardson difference is an estimator, not\
    \ a certified error bound.\ntemplate<class F>\nAdaptiveSimpsonResult adaptive_simpson(\n\
    \    F&& f, long double l, long double r, long double absolute_tolerance,\n  \
    \  std::size_t max_evaluations = 100001, unsigned max_depth = 40) {\n    if (!std::isfinite(l)\
    \ || !std::isfinite(r) || !std::isfinite(absolute_tolerance)\n        || absolute_tolerance\
    \ <= 0 || max_evaluations < 3)\n        throw std::invalid_argument(\"invalid\
    \ adaptive Simpson data\");\n    if (l == r) return {0, 0, 0, true};\n    const\
    \ auto sign = l < r ? 1 : -1;\n    if (sign < 0) std::swap(l, r);\n    const auto\
    \ midpoint = std::midpoint(l, r);\n    const auto eval = [&f](long double x) {\n\
    \        const long double y = f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"\
    nonfinite integrand sample\");\n        return y;\n    };\n    const auto panel\
    \ = [](long double a, long double b, long double fa,\n                       \
    \   long double fm, long double fb) {\n        const auto value = (b - a) * (fa\
    \ / 6 + fm * (2.0L / 3) + fb / 6);\n        if (!std::isfinite(value)) throw std::overflow_error(\"\
    Simpson panel overflows\");\n        return value;\n    };\n    const auto fl\
    \ = eval(l), fm = eval(midpoint), fr = eval(r);\n    struct Item { long double\
    \ a, m, b, fa, fm, fb, coarse, tol; unsigned depth; };\n    std::vector<Item>\
    \ stack{{l, midpoint, r, fl, fm, fr,\n                             panel(l, r,\
    \ fl, fm, fr), absolute_tolerance, 0}};\n    AdaptiveSimpsonResult result{0, 0,\
    \ 3, true};\n    constexpr auto inf = std::numeric_limits<long double>::infinity();\n\
    \    while (!stack.empty()) {\n        const auto cur = stack.back();\n      \
    \  stack.pop_back();\n        const auto [a, m, b, fa, mid, fb, coarse, tol, depth]\
    \ = cur;\n        const auto x = std::midpoint(a, m), y = std::midpoint(m, b);\n\
    \        if (!(a < x && x < m && m < y && y < b)\n            || max_evaluations\
    \ - result.evaluations < 2) {\n            result.value += coarse;\n         \
    \   result.estimated_error = inf;\n            result.converged = false;\n   \
    \         continue;\n        }\n        const auto fx = eval(x), fy = eval(y);\n\
    \        result.evaluations += 2;\n        const auto left = panel(a, m, fa, fx,\
    \ mid), right = panel(m, b, mid, fy, fb);\n        const auto fine = left + right,\
    \ correction = (fine - coarse) / 15;\n        if (!std::isfinite(correction))\
    \ throw std::overflow_error(\"Simpson refinement overflows\");\n        if (std::abs(correction)\
    \ <= tol || depth == max_depth || tol / 2 == 0) {\n            result.value +=\
    \ fine + correction;\n            result.estimated_error += std::abs(correction);\n\
    \            result.converged &= std::abs(correction) <= tol;\n        } else\
    \ {\n            stack.push_back({m, y, b, mid, fy, fb, right, tol / 2, depth\
    \ + 1});\n            stack.push_back({a, x, m, fa, fx, mid, left, tol / 2, depth\
    \ + 1});\n        }\n    }\n    if (!std::isfinite(result.value)) throw std::overflow_error(\"\
    Simpson result overflows\");\n    result.value *= sign;\n    return result;\n\
    }\n}  // namespace eez::daily\n#line 2 \"daily/math/MonotoneCubicSpline.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/math/MonotoneCubicSpline.hpp.html\n\
    #line 9 \"daily/math/MonotoneCubicSpline.hpp\"\n\nnamespace eez::daily {\nclass\
    \ MonotoneCubicSpline {\n    std::vector<long double> x_, y_, d_;\n\n    static\
    \ bool same_sign(long double a, long double b) {\n        return a != 0 && b !=\
    \ 0 && std::signbit(a) == std::signbit(b);\n    }\n\n    static long double endpoint(long\
    \ double a, long double b, long double h, long double k) {\n        if (a == 0)\
    \ return 0;\n        const auto scale = std::max(h, k);\n        const auto w\
    \ = (h / scale) / (h / scale + k / scale);\n        const auto d = a + w * a -\
    \ w * b;\n        if (!same_sign(a, d)) return 0;\n        if (!same_sign(a, b)\
    \ && std::abs(d) / 3 > std::abs(a)) return 3 * a;\n        return d;\n    }\n\n\
    \    std::size_t interval(long double x) const {\n        if (!std::isfinite(x)\
    \ || x < x_.front() || x > x_.back())\n            throw std::out_of_range(\"\
    spline argument outside knots\");\n        return x == x_.back() ? x_.size() -\
    \ 2\n            : std::upper_bound(x_.begin(), x_.end(), x) - x_.begin() - 1;\n\
    \    }\n\npublic:\n    MonotoneCubicSpline(std::vector<long double> x, std::vector<long\
    \ double> y)\n        : x_(std::move(x)), y_(std::move(y)), d_(x_.size()) {\n\
    \        const auto n = x_.size();\n        if (n < 2 || n != y_.size()) throw\
    \ std::invalid_argument(\"invalid spline knots\");\n        for (std::size_t i\
    \ = 0; i < n; ++i)\n            if (!std::isfinite(x_[i]) || !std::isfinite(y_[i])\
    \ || (i && x_[i] <= x_[i - 1]))\n                throw std::invalid_argument(\"\
    invalid spline knots\");\n        std::vector<long double> h(n - 1), s(n - 1);\n\
    \        for (std::size_t i = 0; i + 1 < n; ++i) {\n            h[i] = x_[i +\
    \ 1] - x_[i];\n            s[i] = (y_[i + 1] - y_[i]) / h[i];\n            if\
    \ (!std::isfinite(h[i]) || !std::isfinite(s[i]))\n                throw std::overflow_error(\"\
    spline interval overflows\");\n        }\n        if (n == 2) { d_[0] = d_[1]\
    \ = s[0]; return; }\n        d_[0] = endpoint(s[0], s[1], h[0], h[1]);\n     \
    \   d_[n - 1] = endpoint(s[n - 2], s[n - 3], h[n - 2], h[n - 3]);\n        for\
    \ (std::size_t i = 1; i + 1 < n; ++i) if (same_sign(s[i - 1], s[i])) {\n     \
    \       const auto max_h = std::max(h[i - 1], h[i]);\n            const auto a\
    \ = h[i - 1] / max_h, b = h[i] / max_h;\n            const auto weight = (a +\
    \ 2*b) / (3 * (a+b));\n            const auto low = std::min(std::abs(s[i - 1]),\
    \ std::abs(s[i]));\n            d_[i] = low / (weight*(low/s[i - 1]) + (1-weight)*(low/s[i]));\n\
    \        }\n        for (const auto d : d_) if (!std::isfinite(d))\n         \
    \   throw std::overflow_error(\"spline tangent overflows\");\n    }\n\n    long\
    \ double value(long double x) const {\n        const auto i = interval(x);\n \
    \       const auto h = x_[i + 1] - x_[i], t = (x - x_[i]) / h;\n        const\
    \ auto a = y_[i], b = y_[i + 1];\n        if (a == b) return a;\n        const\
    \ auto s = (b - a) / h;\n        if (s == 0) return std::lerp(a, b, t);\n    \
    \    // The interior control points are between the endpoint values.\n       \
    \ const auto p = std::lerp(a, b, std::clamp((d_[i] / s) / 3, 0.0L, 1.0L));\n \
    \       const auto q = std::lerp(b, a, std::clamp((d_[i + 1] / s) / 3, 0.0L, 1.0L));\n\
    \        const auto u = std::lerp(a, p, t), v = std::lerp(p, q, t), w = std::lerp(q,\
    \ b, t);\n        return std::lerp(std::lerp(u, v, t), std::lerp(v, w, t), t);\n\
    \    }\n\n    long double derivative(long double x) const {\n        const auto\
    \ i = interval(x);\n        if (x == x_[i]) return d_[i];\n        if (x == x_[i\
    \ + 1]) return d_[i + 1];\n        const auto h = x_[i + 1] - x_[i], t = (x -\
    \ x_[i]) / h;\n        const auto s = (y_[i + 1] - y_[i]) / h;\n        const\
    \ auto result = d_[i]*(1-t)*(1-t) + d_[i+1]*t*t\n                          + (s\
    \ - d_[i]/3 - d_[i+1]/3) * (6*t*(1-t));\n        if (!std::isfinite(result)) throw\
    \ std::overflow_error(\"spline derivative overflows\");\n        return result;\n\
    \    }\n};\n}  // namespace eez::daily\n#line 2 \"daily/math/RencontresNumbers.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/math/RencontresNumbers.hpp.html\n\
    #line 7 \"daily/math/RencontresNumbers.hpp\"\n\nnamespace eez::daily {\n// T only\
    \ needs addition, multiplication and a constructor from size_t.\ntemplate<class\
    \ T>\nstd::vector<T> derangement_numbers(std::size_t n) {\n    if (n == std::numeric_limits<std::size_t>::max())\n\
    \        throw std::length_error(\"derangement table too large\");\n    std::vector<T>\
    \ d(n + 1, T{0});\n    d[0] = T{1};\n    for (std::size_t i = 2; i <= n; ++i)\n\
    \        d[i] = static_cast<T>(i - 1) * (d[i - 1] + d[i - 2]);\n    return d;\n\
    }\n\n// Pascal update in one row; works without factorial division over arbitrary\
    \ rings.\ntemplate<class T>\nstd::vector<T> rencontres_numbers(std::size_t n)\
    \ {\n    const auto d = derangement_numbers<T>(n);\n    std::vector<T> ans(n +\
    \ 1, T{0});\n    ans[0] = T{1};\n    for (std::size_t i = 1; i <= n; ++i)\n  \
    \      for (auto j = i; j != 0; --j) ans[j] = ans[j] + ans[j - 1];\n    for (std::size_t\
    \ k = 0; k <= n; ++k) ans[k] = ans[k] * d[n - k];\n    return ans;\n}\n}  // namespace\
    \ eez::daily\n#line 6 \"tests/daily_numeric_and_rencontres.cpp\"\n#include <cassert>\n\
    #line 9 \"tests/daily_numeric_and_rencontres.cpp\"\n#include <random>\n#line 11\
    \ \"tests/daily_numeric_and_rencontres.cpp\"\n\nusing namespace eez::daily;\n\n\
    int main() {\n    std::mt19937 rng(1783);\n    for (int test=0; test<1000; ++test)\
    \ {\n        const auto m = 4 + rng()%15, n = 1 + rng()%4;\n        std::vector<std::vector<long\
    \ double>> a(m, std::vector<long double>(n));\n        std::vector<long double>\
    \ b(m);\n        for (auto& row : a) for (auto& x : row) x = static_cast<int>(rng()%101)-50;\n\
    \        for (auto& x : b) x = static_cast<int>(rng()%21)-10;\n        const auto\
    \ sol = least_squares_qr(a, b);\n        assert(sol.rank == n);\n        std::vector<long\
    \ double> residual(m);\n        for (std::size_t i=0; i<m; ++i)\n            residual[i]\
    \ = std::inner_product(a[i].begin(), a[i].end(), sol.x.begin(), -b[i]);\n    \
    \    const auto norm = std::sqrt(std::inner_product(residual.begin(), residual.end(),\
    \ residual.begin(), 0.0L));\n        assert(std::abs(norm-sol.residual_norm)<1e-10L);\n\
    \        for (std::size_t j=0; j<n; ++j) {\n            long double dot=0;\n \
    \           for (std::size_t i=0; i<m; ++i) dot+=a[i][j]*residual[i];\n      \
    \      assert(std::abs(dot)<1e-9L);\n        }\n    }\n    const auto dep = least_squares_qr({\
    \ {1,3,0}, {2,6,0}, {-1,-3,0} }, {4,8,-4});\n    assert(dep.rank==1 && dep.residual_norm<1e-15L\
    \ && std::abs(dep.x[1]-4.0L/3)<1e-14L);\n    const auto wide = least_squares_qr({\
    \ {1,3,0}, {0,0,2} }, {4,8});\n    assert(wide.rank==2 && wide.residual_norm==0\
    \ && std::abs(wide.x[2]-4.0L)<1e-14L);\n    const auto zero = least_squares_qr({\
    \ {0,0}, {0,0} }, {3,4});\n    assert(zero.rank==0 && zero.residual_norm==5 &&\
    \ zero.x==std::vector<long double>(2,0));\n    assert(least_squares_qr({},{}).rank==0);\n\
    \    const auto huge = std::numeric_limits<long double>::max()/2;\n    assert(std::abs(least_squares_qr({\
    \ {huge} }, {huge}).x[0]-1)<1e-15L);\n\n    for (int i=0; i<120; ++i) {\n    \
    \    const auto a = static_cast<int>(rng()%80)/10.0L-4, b = static_cast<int>(rng()%80)/10.0L-4;\n\
    \        const auto exact = std::atan(b)-std::atan(a);\n        const auto got\
    \ = adaptive_simpson([](long double x){ return 1/(1+x*x); },a,b,1e-11L);\n   \
    \     assert(got.converged && std::abs(exact-got.value)<1e-11L && got.evaluations\
    \ <= 100001);\n        const auto cubic=adaptive_simpson([](long double x){ return\
    \ 2*x*x*x-3*x; },a,b,1e-11L);\n        assert(cubic.converged && std::abs((b*b*b*b-a*a*a*a)/2-1.5L*(b*b-a*a)-cubic.value)<1e-11L);\n\
    \    }\n    const auto no_budget = adaptive_simpson([](long double x){ return\
    \ std::exp(x); },0,1,1e-20L,4);\n    assert(!no_budget.converged && std::isinf(no_budget.estimated_error)\
    \ && no_budget.evaluations==3);\n    const auto no_depth = adaptive_simpson([](long\
    \ double x){ return std::exp(x); },0,1,1e-20L,7,0);\n    assert(!no_depth.converged\
    \ && no_depth.evaluations==5);\n    bool rejected=false;\n    try {\n        (void)adaptive_simpson([](long\
    \ double x){ return 1/x; },-1,1,1e-7L);\n    } catch(const std::domain_error&)\
    \ { rejected=true; }\n    assert(rejected);\n\n    for (int i=0; i<1300; ++i)\
    \ {\n        const auto n = 2 + rng()%16;\n        std::vector<long double> x(n),\
    \ y(n);\n        for (std::size_t j=1; j<n; ++j) {\n            x[j] = x[j-1]+1+rng()%12;\n\
    \            y[j] = y[j-1]+static_cast<int>(rng()%17)-8;\n        }\n        const\
    \ MonotoneCubicSpline s(x,y);\n        for (std::size_t j=1; j<n; ++j) {\n   \
    \         assert(s.value(x[j-1])==y[j-1] && s.value(x[j])==y[j]);\n          \
    \  auto prev=y[j-1];\n            for (int k=1; k<=30; ++k) {\n              \
    \  const auto z=std::lerp(x[j-1],x[j],k/30.0L), cur=s.value(z);\n            \
    \    if (y[j]>=y[j-1]) assert(prev<=cur+1e-14L);\n                if (y[j]<=y[j-1])\
    \ assert(prev>=cur-1e-14L);\n                if (k<30) {\n                   \
    \ constexpr auto dx=1e-5L;\n                    assert(std::abs((s.value(z+dx)-s.value(z-dx))/(2*dx)-s.derivative(z))<1e-7L);\n\
    \                }\n                prev=cur;\n            }\n        }\n    }\n\
    \n    const auto d = derangement_numbers<long long>(14);\n    for (std::size_t\
    \ n=0; n<=9; ++n) {\n        std::vector<std::size_t> p(n);\n        std::vector<long\
    \ long> want(n+1);\n        std::iota(p.begin(),p.end(),0);\n        do {\n  \
    \          std::size_t f=0;\n            for (std::size_t i=0;i<n;++i) f+=p[i]==i;\n\
    \            ++want[f];\n        } while (std::next_permutation(p.begin(),p.end()));\n\
    \        assert(d[n]==want[0] && rencontres_numbers<long long>(n)==want);\n  \
    \  }\n}\n"
  code: "#include \"../daily/linear-algebra/LeastSquaresQR.hpp\"\n#include \"../daily/math/AdaptiveSimpson.hpp\"\
    \n#include \"../daily/math/MonotoneCubicSpline.hpp\"\n#include \"../daily/math/RencontresNumbers.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <numeric>\n\
    #include <random>\n#include <vector>\n\nusing namespace eez::daily;\n\nint main()\
    \ {\n    std::mt19937 rng(1783);\n    for (int test=0; test<1000; ++test) {\n\
    \        const auto m = 4 + rng()%15, n = 1 + rng()%4;\n        std::vector<std::vector<long\
    \ double>> a(m, std::vector<long double>(n));\n        std::vector<long double>\
    \ b(m);\n        for (auto& row : a) for (auto& x : row) x = static_cast<int>(rng()%101)-50;\n\
    \        for (auto& x : b) x = static_cast<int>(rng()%21)-10;\n        const auto\
    \ sol = least_squares_qr(a, b);\n        assert(sol.rank == n);\n        std::vector<long\
    \ double> residual(m);\n        for (std::size_t i=0; i<m; ++i)\n            residual[i]\
    \ = std::inner_product(a[i].begin(), a[i].end(), sol.x.begin(), -b[i]);\n    \
    \    const auto norm = std::sqrt(std::inner_product(residual.begin(), residual.end(),\
    \ residual.begin(), 0.0L));\n        assert(std::abs(norm-sol.residual_norm)<1e-10L);\n\
    \        for (std::size_t j=0; j<n; ++j) {\n            long double dot=0;\n \
    \           for (std::size_t i=0; i<m; ++i) dot+=a[i][j]*residual[i];\n      \
    \      assert(std::abs(dot)<1e-9L);\n        }\n    }\n    const auto dep = least_squares_qr({\
    \ {1,3,0}, {2,6,0}, {-1,-3,0} }, {4,8,-4});\n    assert(dep.rank==1 && dep.residual_norm<1e-15L\
    \ && std::abs(dep.x[1]-4.0L/3)<1e-14L);\n    const auto wide = least_squares_qr({\
    \ {1,3,0}, {0,0,2} }, {4,8});\n    assert(wide.rank==2 && wide.residual_norm==0\
    \ && std::abs(wide.x[2]-4.0L)<1e-14L);\n    const auto zero = least_squares_qr({\
    \ {0,0}, {0,0} }, {3,4});\n    assert(zero.rank==0 && zero.residual_norm==5 &&\
    \ zero.x==std::vector<long double>(2,0));\n    assert(least_squares_qr({},{}).rank==0);\n\
    \    const auto huge = std::numeric_limits<long double>::max()/2;\n    assert(std::abs(least_squares_qr({\
    \ {huge} }, {huge}).x[0]-1)<1e-15L);\n\n    for (int i=0; i<120; ++i) {\n    \
    \    const auto a = static_cast<int>(rng()%80)/10.0L-4, b = static_cast<int>(rng()%80)/10.0L-4;\n\
    \        const auto exact = std::atan(b)-std::atan(a);\n        const auto got\
    \ = adaptive_simpson([](long double x){ return 1/(1+x*x); },a,b,1e-11L);\n   \
    \     assert(got.converged && std::abs(exact-got.value)<1e-11L && got.evaluations\
    \ <= 100001);\n        const auto cubic=adaptive_simpson([](long double x){ return\
    \ 2*x*x*x-3*x; },a,b,1e-11L);\n        assert(cubic.converged && std::abs((b*b*b*b-a*a*a*a)/2-1.5L*(b*b-a*a)-cubic.value)<1e-11L);\n\
    \    }\n    const auto no_budget = adaptive_simpson([](long double x){ return\
    \ std::exp(x); },0,1,1e-20L,4);\n    assert(!no_budget.converged && std::isinf(no_budget.estimated_error)\
    \ && no_budget.evaluations==3);\n    const auto no_depth = adaptive_simpson([](long\
    \ double x){ return std::exp(x); },0,1,1e-20L,7,0);\n    assert(!no_depth.converged\
    \ && no_depth.evaluations==5);\n    bool rejected=false;\n    try {\n        (void)adaptive_simpson([](long\
    \ double x){ return 1/x; },-1,1,1e-7L);\n    } catch(const std::domain_error&)\
    \ { rejected=true; }\n    assert(rejected);\n\n    for (int i=0; i<1300; ++i)\
    \ {\n        const auto n = 2 + rng()%16;\n        std::vector<long double> x(n),\
    \ y(n);\n        for (std::size_t j=1; j<n; ++j) {\n            x[j] = x[j-1]+1+rng()%12;\n\
    \            y[j] = y[j-1]+static_cast<int>(rng()%17)-8;\n        }\n        const\
    \ MonotoneCubicSpline s(x,y);\n        for (std::size_t j=1; j<n; ++j) {\n   \
    \         assert(s.value(x[j-1])==y[j-1] && s.value(x[j])==y[j]);\n          \
    \  auto prev=y[j-1];\n            for (int k=1; k<=30; ++k) {\n              \
    \  const auto z=std::lerp(x[j-1],x[j],k/30.0L), cur=s.value(z);\n            \
    \    if (y[j]>=y[j-1]) assert(prev<=cur+1e-14L);\n                if (y[j]<=y[j-1])\
    \ assert(prev>=cur-1e-14L);\n                if (k<30) {\n                   \
    \ constexpr auto dx=1e-5L;\n                    assert(std::abs((s.value(z+dx)-s.value(z-dx))/(2*dx)-s.derivative(z))<1e-7L);\n\
    \                }\n                prev=cur;\n            }\n        }\n    }\n\
    \n    const auto d = derangement_numbers<long long>(14);\n    for (std::size_t\
    \ n=0; n<=9; ++n) {\n        std::vector<std::size_t> p(n);\n        std::vector<long\
    \ long> want(n+1);\n        std::iota(p.begin(),p.end(),0);\n        do {\n  \
    \          std::size_t f=0;\n            for (std::size_t i=0;i<n;++i) f+=p[i]==i;\n\
    \            ++want[f];\n        } while (std::next_permutation(p.begin(),p.end()));\n\
    \        assert(d[n]==want[0] && rencontres_numbers<long long>(n)==want);\n  \
    \  }\n}\n"
  dependsOn:
  - daily/linear-algebra/LeastSquaresQR.hpp
  - daily/math/AdaptiveSimpson.hpp
  - daily/math/MonotoneCubicSpline.hpp
  - daily/math/RencontresNumbers.hpp
  isVerificationFile: false
  path: tests/daily_numeric_and_rencontres.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_numeric_and_rencontres.cpp
layout: document
redirect_from:
- /library/tests/daily_numeric_and_rencontres.cpp
- /library/tests/daily_numeric_and_rencontres.cpp.html
title: tests/daily_numeric_and_rencontres.cpp
---

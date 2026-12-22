---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/vector_shortest_path.cpp
    title: tests/vector_shortest_path.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/VectorShortestPath.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/VectorShortestPath.hpp
  bundledCode: "#line 2 \"fast/optimization/VectorShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/VectorShortestPath.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast::vector_shortest_path {\n\nusing Point\
    \ = std::vector<long long>;\nusing Wide = __int128_t;\nstruct Move { Point delta;\
    \ long long cost; };\nenum class Method { trivial, independent_axes, elimination,\
    \ enumeration, grid, residue, doubling, none, bounded_grid };\nstruct UsageLimits\
    \ {\n    std::vector<std::optional<long long>> per_move = {}; // empty, or one\
    \ entry per input move\n    std::optional<long long> total = std::nullopt;   \
    \     // all limits are inclusive\n};\nenum class Status { optimal, unreachable,\
    \ outside_budget, overflow };\nstruct Result {\n    Status status;\n    Wide cost;\
    \ // valid only for optimal\n    Method method;\n};\nstruct Options {\n    std::uint64_t\
    \ work_limit = 500000000;\n    std::size_t memory_bytes = 128u << 20; // estimated\
    \ solver scratch, excluding input/normalization\n};\n\nnamespace detail {\nusing\
    \ U = __uint128_t;\nusing Vec = std::vector<Wide>;\nusing Size = std::size_t;\n\
    struct Step { Vec v; Wide c; };\nconstexpr U inf = ~U(0), large = U(1) << 127;\n\
    inline U plus_cost(U a, U b) {\n    if (a == inf || b == inf) return inf;\n  \
    \  if (a >= large || b >= large) return large;\n    return std::min(large, a +\
    \ b);\n}\ninline Result answer(U d, Method m) {\n    if (d == inf) return {Status::unreachable,\
    \ 0, m};\n    if (d >= large) return {Status::overflow, 0, m};\n    return {Status::optimal,\
    \ Wide(d), m};\n}\nconstexpr Result skip{Status::outside_budget, 0, Method::none};\n\
    inline Wide mag(Wide a) { return a < 0 ? -a : a; }\ninline Wide gcd(Wide a, Wide\
    \ b) {\n    while (b) { Wide r = a % b; a = b; b = r; }\n    return a;\n}\ninline\
    \ Wide floor_div(Wide a, Wide b) { return a / b - (a % b < 0); }\ninline int bits(Wide\
    \ a) {\n    int n = 0;\n    while (a) { a >>= 1; ++n; }\n    return n;\n}\n\n\
    // Track all integer solutions as x + sum t_i * basis[i]. Unimodular\n// column\
    \ operations consume one parameter per independent equation.\nstruct TooWide {};\n\
    inline Wide combine(Wide a, Wide x, Wide b, Wide y) {\n    Wide p, q, z;\n   \
    \ if (__builtin_mul_overflow(a, x, &p) || __builtin_mul_overflow(b, y, &q) ||\n\
    \        __builtin_add_overflow(p, q, &z) || z == std::numeric_limits<Wide>::min())\n\
    \        throw TooWide{};\n    return z;\n}\ninline Result eliminate(const Vec&\
    \ b, const std::vector<Step>& a) {\n    constexpr Method method = Method::elimination;\n\
    \    const Size m = a.size();\n    Vec x(m);\n    std::vector<Vec> basis(m, Vec(m));\n\
    \    for (Size i = 0; i < m; ++i) basis[i][i] = 1;\n    for (Size j = 0; j < b.size();\
    \ ++j) {\n        auto dot = [&](const Vec& u) {\n            Wide z = 0;\n  \
    \          for (Size i = 0; i < m; ++i) z = combine(1, z, a[i].v[j], u[i]);\n\
    \            return z;\n        };\n        Wide rhs = combine(1, b[j], -1, dot(x));\n\
    \        Wide g = basis.empty() ? 0 : dot(basis[0]);\n        for (Size i = 1;\
    \ i < basis.size(); ++i) {\n            Wide h = dot(basis[i]);\n            if\
    \ (!h) continue;\n            Wide r = mag(g), s = mag(h), u = 1, v = 0, p = 0,\
    \ q = 1;\n            while (s) {\n                Wide t = r / s;\n         \
    \       r %= s;\n                std::swap(r, s);\n                u = combine(1,\
    \ u, -t, p);\n                v = combine(1, v, -t, q);\n                std::swap(u,\
    \ p);\n                std::swap(v, q);\n            }\n            if (g < 0)\
    \ u = -u;\n            if (h < 0) v = -v;\n            for (Size l = 0; l < m;\
    \ ++l) {\n                Wide y = basis[0][l], z = basis[i][l];\n           \
    \     basis[0][l] = combine(u, y, v, z);\n                basis[i][l] = combine(-h\
    \ / r, y, g / r, z);\n            }\n            g = r;\n        }\n        if\
    \ (!g && !rhs) continue;\n        if (!g || rhs % g) return answer(inf, method);\n\
    \        for (Size i = 0; i < m; ++i)\n            x[i] = combine(1, x[i], rhs\
    \ / g, basis[0][i]);\n        std::swap(basis.front(), basis.back());\n      \
    \  basis.pop_back();\n    }\n    if (basis.size() > 1) return skip;\n    Vec slope\
    \ = basis.empty() ? Vec(m) : basis.front();\n    Wide lo = -std::numeric_limits<Wide>::max(),\
    \ hi = -lo;\n    for (Size i = 0; i < m; ++i) {\n        if (slope[i] > 0) lo\
    \ = std::max(lo, -floor_div(x[i], slope[i]));\n        else if (slope[i] < 0)\
    \ hi = std::min(hi, floor_div(x[i], -slope[i]));\n        else if (x[i] < 0) return\
    \ answer(inf, method);\n    }\n    if (lo > hi) return answer(inf, method);\n\
    \    auto value = [&](Wide t) {\n        U sum = 0;\n        for (Size i = 0;\
    \ i < m; ++i) {\n            if (!a[i].c) continue;\n            Wide n = combine(1,\
    \ x[i], slope[i], t);\n            if (U(n) > (large - 1) / U(a[i].c)) return\
    \ large;\n            sum = plus_cost(sum, U(n) * U(a[i].c));\n        }\n   \
    \     return sum;\n    };\n    // On a half-line the finite endpoint suffices\
    \ (costs are nonnegative).\n    bool pos = false, neg = false;\n    for (Wide\
    \ s : slope) { pos |= s > 0; neg |= s < 0; }\n    if (!pos && !neg) return answer(value(0),\
    \ method);\n    if (!pos || !neg) return answer(value(pos ? lo : hi), method);\n\
    \    return answer(std::min(value(lo), value(hi)), method);\n}\n\n// Each move\
    \ sweeps its valid source rectangle in increasing index order.\ninline U grid(const\
    \ Vec& b, const std::vector<Step>& a, Size cells) {\n    const Size k = b.size();\n\
    \    std::vector<U> dp(cells, inf);\n    dp[0] = 0;\n    std::vector<Size> stride(k,\
    \ 1);\n    for (Size j = 1; j < k; ++j) stride[j] = stride[j-1] * Size(b[j-1]+1);\n\
    \    for (const auto& e : a) {\n        Size shift = 0;\n        for (Size j =\
    \ 0; j < k; ++j) shift += stride[j] * Size(e.v[j]);\n        auto sweep = [&](auto&&\
    \ self, Size j, Size idx) -> void {\n            const Size count = Size(b[j]\
    \ - e.v[j] + 1);\n            for (Size i = 0; i < count; ++i, idx += stride[j])\
    \ {\n                if (j) self(self, j-1, idx);\n                else if (dp[idx]\
    \ != inf)\n                    dp[idx+shift] = std::min(dp[idx+shift], plus_cost(dp[idx],\
    \ U(e.c)));\n            }\n        };\n        sweep(sweep, k-1, 0);\n    }\n\
    \    return dp.back();\n}\n\n// For anchor (d,p), edge r -> (r+v) mod d has nonnegative\
    \ integer\n// weight c + floor(r*p/d) - floor((r+v)*p/d). The potentials telescope.\n\
    inline Result residue(Wide b, const std::vector<Step>& a, Wide d, Wide p) {\n\
    \    using Label = std::pair<U, Wide>; // reduced cost, then number of moves\n\
    \    using Entry = std::pair<Label, Size>;\n    std::vector<Label> dist(Size(d),\
    \ {inf, 0});\n    std::vector<Wide> displacement(Size(d), 0);\n    std::set<Entry>\
    \ queue;\n    dist[0] = {0, 0};\n    queue.insert({dist[0], 0});\n    while (!queue.empty())\
    \ {\n        auto [key, r] = *queue.begin();\n        queue.erase(queue.begin());\n\
    \        if (Wide(r) == b % d) {\n            if (displacement[r] > b) return\
    \ skip;\n            return answer(plus_cost(key.first, U(b)*U(p)/U(d)), Method::residue);\n\
    \        }\n        for (const auto& e : a) {\n            Wide x = Wide(r) +\
    \ e.v[0];\n            Size s = Size((x % d + d) % d);\n            Wide w = e.c\
    \ + Wide(r)*p/d - floor_div(x*p, d);\n            Label cand{plus_cost(key.first,\
    \ U(w)), key.second+1};\n            if (cand >= dist[s]) continue;\n        \
    \    queue.erase({dist[s], s});\n            dist[s] = cand;\n            displacement[s]\
    \ = displacement[r] + e.v[0];\n            queue.insert({cand, s});\n        }\n\
    \    }\n    return answer(inf, Method::residue);\n}\n\n// Enumerate bounded multiplicities,\
    \ leaving the most expensive loop\n// (possibly the only unbounded one) to a single\
    \ exact division.\ninline U enumerate(Vec rem, const std::vector<Step>& a, const\
    \ Vec& cap, Size last,\n                   Wide total = -1) {\n    Size pivot\
    \ = 0;\n    while (!a[last].v[pivot]) ++pivot;\n    U best = inf;\n    auto dfs\
    \ = [&](auto&& self, Size i, U cost, Wide remaining) -> void {\n        if (cost\
    \ >= best) return;\n        if (i == last) ++i;\n        if (i == a.size()) {\n\
    \            Wide x = rem[pivot] / a[last].v[pivot];\n            if (x < 0 ||\
    \ x > cap[last] || (remaining >= 0 && x > remaining)) return;\n            for\
    \ (Size j = 0; j < rem.size(); ++j)\n                if (combine(1, rem[j], -x,\
    \ a[last].v[j])) return;\n            U c = U(a[last].c);\n            U extra\
    \ = c && U(x) > (large-1)/c ? large : U(x)*c;\n            best = std::min(best,\
    \ plus_cost(cost, extra));\n            return;\n        }\n        const Wide\
    \ hi = remaining < 0 ? cap[i] : std::min(cap[i], remaining);\n        for (Wide\
    \ n = 0; ; ++n) {\n            self(self, i+1, cost, remaining < 0 ? remaining\
    \ : remaining-n);\n            if (n == hi) break;\n            cost = plus_cost(cost,\
    \ U(a[i].c));\n            for (Size j = 0; j < rem.size(); ++j)\n           \
    \     rem[j] = combine(1, rem[j], -1, a[i].v[j]);\n        }\n        for (Size\
    \ j = 0; j < rem.size(); ++j)\n            rem[j] = combine(1, rem[j], hi, a[i].v[j]);\n\
    \    };\n    dfs(dfs, 0, 0, total);\n    return best;\n}\n\n// At depth h keep\
    \ a box around b/2^h. A balanced split of a padded\n// multiset deviates from\
    \ half its sum by <= (k+1)*(max-min)/4 per row.\ninline U doubling(const Vec&\
    \ b, const std::vector<Step>& a, const Vec& radius,\n                  const Vec&\
    \ width, Size cells, int height) {\n    const Size k = b.size();\n    std::vector<Size>\
    \ stride(k, 1);\n    for (Size j = 1; j < k; ++j) stride[j] = stride[j-1]*Size(width[j-1]);\n\
    \    auto origin = [&](int h) {\n        Vec low(k);\n        for (Size j = 0;\
    \ j < k; ++j) {\n            if (width[j] == 2*radius[j]+1)\n                low[j]\
    \ = (h >= 64 ? 0 : b[j] >> h) - radius[j];\n        }\n        return low;\n \
    \   };\n    Vec low = origin(height);\n    std::vector<U> dp(cells, inf), next(cells);\n\
    \    auto index = [&](const Vec& v) {\n        Size idx = 0;\n        for (Size\
    \ j = 0; j < k; ++j) {\n            Wide x = v[j] - low[j];\n            if (x\
    \ < 0 || x >= width[j]) return cells;\n            idx += Size(x)*stride[j];\n\
    \        }\n        return idx;\n    };\n    dp[index(Vec(k))] = 0;\n    for (const\
    \ auto& e : a) {\n        Size i = index(e.v);\n        if (i < cells) dp[i] =\
    \ std::min(dp[i], U(e.c));\n    }\n    std::vector<int> left(k), right(k);\n \
    \   for (int h = height-1; h >= 0; --h) {\n        Vec dest = origin(h);\n   \
    \     std::fill(next.begin(), next.end(), inf);\n        Size first = 0, end =\
    \ cells;\n        if (h == 0) {\n            low.swap(dest);\n            first\
    \ = index(b);\n            low.swap(dest);\n            end = first+1;\n     \
    \   }\n        for (Size t = first; t < end; ++t) {\n            // A valid split\
    \ has digit sums s[j]. Its flat indices sum to total.\n            Size total\
    \ = 0, q = t;\n            bool ok = true;\n            for (Size j = 0; j < k;\
    \ ++j) {\n                int w = int(width[j]);\n                Wide s = dest[j]\
    \ - 2*low[j] + Wide(q % w);\n                if (s < 0 || s > 2*(w-1)) { ok =\
    \ false; break; }\n                q /= w;\n                total += Size(s) *\
    \ stride[j];\n                left[j] = std::max(0, int(s)-w+1);\n           \
    \     right[j] = std::min(w-1, int(s));\n            }\n            if (!ok) continue;\n\
    \            U best = inf;\n            auto visit = [&](auto&& self, Size j,\
    \ Size base) -> void {\n                Size start = base + stride[j]*left[j];\n\
    \                Size stop = std::min(base + stride[j]*right[j], total/2);\n \
    \               if (j) {\n                    for (Size i = start; i <= stop;\
    \ i += stride[j]) self(self, j-1, i);\n                } else {\n            \
    \        for (Size i = start; i <= stop; ++i) {\n                        if (dp[i]\
    \ == inf || dp[total-i] == inf) continue;\n                        best = std::min(best,\
    \ plus_cost(dp[i], dp[total-i]));\n                    }\n                }\n\
    \            };\n            visit(visit, k-1, 0);\n            next[t] = best;\n\
    \        }\n        dp.swap(next);\n        low.swap(dest);\n    }\n    return\
    \ dp[index(b)];\n}\n\ninline Result dispatch(const Vec& b, const std::vector<Step>&\
    \ a, const Options& opt) {\n    const Size k = b.size(), m = a.size();\n    Vec\
    \ mn(k), mx(k);\n    for (const auto& e : a) for (Size j = 0; j < k; ++j) {\n\
    \        mn[j] = std::min(mn[j], e.v[j]);\n        mx[j] = std::max(mx[j], e.v[j]);\n\
    \    }\n    Vec cap(m, std::numeric_limits<Wide>::max()), radius(k), width(k);\n\
    \    Wide sum = 0, max_b = 0, d = 0, p = 0;\n    bool monotone = true;\n    long\
    \ double grid_size = 1, box_size = 1, pairs = 1;\n    for (Size j = 0; j < k;\
    \ ++j) {\n        sum += b[j];\n        max_b = std::max(max_b, b[j]);\n     \
    \   radius[j] = ((Wide(k)+1)*(mx[j]-mn[j])+1)/2;\n        // With three fractional\
    \ choices, t*(1-t/3) <= 2/3.\n        if (k == 2) radius[j] = (4*(mx[j]-mn[j])+2)/3;\n\
    \        width[j] = 2*radius[j]+1;\n        if (!mn[j]) {\n            width[j]\
    \ = std::min(width[j], b[j]+1);\n            for (Size i = 0; i < m; ++i)\n  \
    \              if (a[i].v[j]) cap[i] = std::min(cap[i], b[j]/a[i].v[j]);\n   \
    \     } else monotone = false;\n        grid_size *= b[j]+1;\n        box_size\
    \ *= width[j];\n        // The w largest coefficients of (1+x+...+x^(w-1))^2\n\
    \        // sum to w^2 - floor(w^2/4).\n        long double w = width[j];\n  \
    \      pairs *= w*w - (width[j]/2)*static_cast<long double>((width[j]+1)/2);\n\
    \    }\n    if (k == 1) for (const auto& e : a) {\n        Wide v = e.v[0];\n\
    \        if (v > 0 && (!d || e.c*d < p*v || (e.c*d == p*v && v < d))) {\n    \
    \        d = v;\n            p = e.c;\n        }\n    }\n    if (d && b[0] % d\
    \ == 0) return answer(U(b[0]/d)*U(p), Method::residue);\n\n    struct Plan { long\
    \ double work; Method method; };\n    std::vector<Plan> plans;\n    auto offer\
    \ = [&](Method method, long double work, long double bytes) {\n        if (work\
    \ <= opt.work_limit && bytes <= opt.memory_bytes)\n            plans.push_back({work,\
    \ method});\n    };\n    const long double n = m;\n    if (m <= k+1) offer(Method::elimination,\
    \ n*m*k, 16*n*(n+8));\n    Size last = Size(std::max_element(cap.begin(), cap.end())-cap.begin());\n\
    \    if (m <= 64) {\n        long double loops = 1;\n        for (Size i = 0;\
    \ i < m; ++i) if (i != last) loops *= U(cap[i])+1;\n        offer(Method::enumeration,\
    \ loops*k*m, 16.L*k + 128*n);\n    }\n    if (monotone)\n        offer(Method::grid,\
    \ grid_size*k*m, 16*grid_size+8.L*k);\n    if (d) offer(Method::residue, n*d*bits(d),\
    \ 192.L*d);\n\n    int height = bits(sum);\n    if (!monotone && box_size <= opt.memory_bytes)\
    \ {\n        // Append max_b unit-sized return steps and apply Steinitz.\n   \
    \     // Between returns the walk cannot repeat a point in a shortest optimum.\n\
    \        height = bits(max_b+1);\n        for (Size j = 0; j < k; ++j)\n     \
    \       height += bits(2*Wide(k)*std::max(mx[j], -mn[j])+1);\n    }\n    if (box_size\
    \ <= std::numeric_limits<int>::max()/2)\n        offer(Method::doubling, ((pairs+box_size)/2\
    \ + k*box_size)*height + n*k,\n              32*box_size + 128.L*k);\n\n    std::sort(plans.begin(),\
    \ plans.end(), [](Plan x, Plan y) { return x.work < y.work; });\n    for (const\
    \ auto& plan : plans) {\n        Method alg = plan.method;\n        try {\n  \
    \          if (alg == Method::grid) return answer(grid(b, a, Size(grid_size)),\
    \ alg);\n            if (alg == Method::doubling)\n                return answer(doubling(b,\
    \ a, radius, width, Size(box_size), height), alg);\n            if (alg == Method::enumeration)\
    \ return answer(enumerate(b, a, cap, last), alg);\n            Result r = alg\
    \ == Method::elimination ? eliminate(b, a) : residue(b[0], a, d, p);\n       \
    \     if (r.status != Status::outside_budget) return r;\n        } catch (TooWide&)\
    \ {\n            // An intermediate failed to fit. Another solver may still certify\
    \ the answer.\n        }\n    }\n    return skip;\n}\n} // namespace detail\n\n\
    inline Result solve(const Point& from, const Point& to, const std::vector<Move>&\
    \ moves,\n                    Options opt = {}) {\n    using namespace detail;\n\
    \    const Size k = from.size();\n    if (to.size() != k) throw std::invalid_argument(\"\
    point dimension\");\n    for (const auto& e : moves)\n        if (e.delta.size()\
    \ != k || e.cost < 0) throw std::invalid_argument(\"invalid move\");\n    if (from\
    \ == to) return answer(0, Method::trivial);\n    Vec goal(k), sign(k), g(k);\n\
    \    std::vector<Size> backwards(k), pending;\n    std::vector<bool> removed(moves.size());\n\
    \    for (Size j = 0; j < k; ++j) {\n        sign[j] = from[j] > to[j] ? -1 :\
    \ 1;\n        goal[j] = mag(Wide(to[j])-from[j]);\n        for (const auto& e\
    \ : moves) backwards[j] += sign[j]*e.delta[j] < 0;\n        if (!backwards[j])\
    \ pending.push_back(j);\n    }\n    // Removing a move can make a previously signed\
    \ axis monotone.\n    while (!pending.empty()) {\n        Size j = pending.back();\n\
    \        pending.pop_back();\n        for (Size i = 0; i < moves.size(); ++i)\
    \ {\n            const auto& v = moves[i].delta;\n            if (removed[i] ||\
    \ sign[j]*v[j] <= goal[j]) continue;\n            removed[i] = true;\n       \
    \     for (Size l = 0; l < k; ++l)\n                if (sign[l]*v[l] < 0 && !--backwards[l])\
    \ pending.push_back(l);\n        }\n    }\n    std::vector<Step> a;\n    for (Size\
    \ i = 0; i < moves.size(); ++i) if (!removed[i]) {\n        Vec v(k);\n      \
    \  bool nonzero = false;\n        for (Size j = 0; j < k; ++j) {\n           \
    \ v[j] = sign[j]*moves[i].delta[j];\n            nonzero |= v[j] != 0;\n     \
    \       g[j] = gcd(g[j], mag(v[j]));\n        }\n        if (nonzero) a.push_back({std::move(v),\
    \ moves[i].cost});\n    }\n    Vec b;\n    for (Size j = 0; j < k; ++j) {\n  \
    \      if (!g[j] ? goal[j] != 0 : goal[j] % g[j] != 0)\n            return answer(inf,\
    \ Method::trivial);\n        if (!g[j]) continue;\n        b.push_back(goal[j]/g[j]);\n\
    \        bool positive = false;\n        for (auto& e : a) {\n            e.v[b.size()-1]\
    \ = e.v[j]/g[j];\n            positive |= e.v[b.size()-1] > 0;\n        }\n  \
    \      if (!positive && goal[j]) return answer(inf, Method::trivial);\n    }\n\
    \    for (auto& e : a) e.v.resize(b.size());\n    std::sort(a.begin(), a.end(),\
    \ [](const Step& x, const Step& y) {\n        return x.v != y.v ? x.v < y.v :\
    \ x.c < y.c;\n    });\n    a.erase(std::unique(a.begin(), a.end(), [](const Step&\
    \ x, const Step& y) {\n        return x.v == y.v;\n    }), a.end());\n    // A\
    \ Cartesian product of independent one-dimensional problems.\n    if (b.size()\
    \ > 1) {\n        std::vector<std::vector<Step>> groups(b.size());\n        for\
    \ (const auto& e : a) {\n            Size axis = b.size();\n            for (Size\
    \ j = 0; j < b.size(); ++j) if (e.v[j]) {\n                if (axis != b.size())\
    \ return dispatch(b, a, opt);\n                axis = j;\n            }\n    \
    \        groups[axis].push_back({{e.v[axis]}, e.c});\n        }\n        U sum\
    \ = 0;\n        for (Size j = 0; j < b.size(); ++j) if (b[j]) {\n            Result\
    \ r = dispatch({b[j]}, groups[j], opt);\n            if (r.status == Status::outside_budget)\
    \ return dispatch(b, a, opt);\n            if (r.status == Status::unreachable)\
    \ return answer(inf, Method::independent_axes);\n            sum = plus_cost(sum,\
    \ r.status == Status::overflow ? large : U(r.cost));\n        }\n        return\
    \ answer(sum, Method::independent_axes);\n    }\n    return dispatch(b, a, opt);\n\
    }\n\nnamespace detail {\n\n// Coordinatewise monotone moves. Keep the number of\
    \ real moves as another\n// grid axis only when its upper bound is tighter than\
    \ the target's 1-norm.\ninline Result bounded_grid(const Vec& b, const std::vector<Step>&\
    \ a, const Vec& caps,\n                           Wide total, Options opt, long\
    \ double cheaper_than) {\n    const Size k = b.size();\n    Wide sum = 0;\n  \
    \  for (Wide t : b) sum += t;\n    const bool track = total >= 0 && total < sum;\n\
    \    const Size dim = k + Size(track);\n    const Size cell_limit = opt.memory_bytes\
    \ / sizeof(U);\n    std::vector<Size> width(dim), stride(dim);\n    Size cells\
    \ = 1;\n    for (Size j = 0; j < dim; ++j) {\n        const Wide w = (j == k ?\
    \ total : b[j]) + 1;\n        if (U(w) > cell_limit / cells) return skip;\n  \
    \      width[j] = Size(w); stride[j] = cells; cells *= width[j];\n    }\n    //\
    \ fit[i] is the natural upper bound in this grid, independent of its supply.\n\
    \    Vec fit(a.size(), std::numeric_limits<Wide>::max());\n    long double passes\
    \ = 0;\n    for (Size i = 0; i < a.size(); ++i) {\n        if (track) fit[i] =\
    \ total;\n        for (Size j = 0; j < k; ++j) if (a[i].v[j])\n            fit[i]\
    \ = std::min(fit[i], b[j] / a[i].v[j]);\n        if (fit[i]) passes += caps[i]\
    \ < fit[i] ? bits(caps[i]) : 1;\n    }\n    if (!passes) return answer(inf, Method::trivial);\n\
    \    const long double work = passes*dim*cells;\n    if (work > opt.work_limit\
    \ || work >= cheaper_than) return skip;\n    std::vector<U> dp(cells, inf);\n\
    \    dp[0] = 0;\n    std::vector<Size> step(dim);\n    for (Size i = 0; i < a.size();\
    \ ++i) if (fit[i]) {\n        auto pass = [&](Wide n, bool reusable) {\n     \
    \       Size shift = 0;\n            for (Size j = 0; j < dim; ++j) {\n      \
    \          step[j] = Size(n*(j == k ? Wide(1) : a[i].v[j]));\n               \
    \ shift += step[j]*stride[j];\n            }\n            const U c = U(n)*U(a[i].c);\
    \ // n <= natural reach on a nonzero axis\n            auto relax = [&](Size t)\
    \ {\n                if (dp[t-shift] == inf) return;\n                for (Size\
    \ j = 0; j < dim; ++j)\n                    if (t/stride[j]%width[j] < step[j])\
    \ return; // no digit wrap\n                dp[t] = std::min(dp[t], plus_cost(dp[t-shift],\
    \ c));\n            };\n            if (reusable) for (Size t = shift; t < cells;\
    \ ++t) relax(t);\n            else for (Size t = cells; t-- > shift;) relax(t);\n\
    \        };\n        if (caps[i] >= fit[i]) { pass(1, true); continue; }\n   \
    \     Wide left = caps[i];\n        for (Wide block = 1; left; block *= 2) {\n\
    \            const Wide n = std::min(block, left);\n            pass(n, false);\n\
    \            left -= n;\n        }\n    }\n    U best = dp.back();\n    if (track)\
    \ for (Size t = stride[k]-1; t < cells; t += stride[k])\n        best = std::min(best,\
    \ dp[t]);\n    return answer(best, Method::bounded_grid);\n}\n} // namespace detail\n\
    \n// A separate name keeps existing solve(..., {}) and Move aggregates unchanged.\n\
    inline Result solve_bounded(const Point& from, const Point& to, const std::vector<Move>&\
    \ moves,\n                            const UsageLimits& limits, Options opt =\
    \ {}) {\n    using namespace detail;\n    const Size k = from.size(), m = moves.size();\n\
    \    if (to.size() != k || (!limits.per_move.empty() && limits.per_move.size()\
    \ != m))\n        throw std::invalid_argument(\"usage limit or point dimension\"\
    );\n    if (limits.total && *limits.total < 0) throw std::invalid_argument(\"\
    negative total limit\");\n    bool limited = limits.total.has_value();\n    for\
    \ (Size i = 0; i < m; ++i) {\n        if (moves[i].delta.size() != k || moves[i].cost\
    \ < 0) throw std::invalid_argument(\"invalid move\");\n        if (!limits.per_move.empty()\
    \ && limits.per_move[i]) {\n            if (*limits.per_move[i] < 0) throw std::invalid_argument(\"\
    negative move limit\");\n            limited = true;\n        }\n    }\n    if\
    \ (!limited) return solve(from, to, moves, opt);\n    if (from == to) return answer(0,\
    \ Method::trivial);\n    if (limits.total && !*limits.total) return answer(inf,\
    \ Method::trivial);\n    const Wide unbounded = std::numeric_limits<Wide>::max();\n\
    \    Wide total = limits.total ? Wide(*limits.total) : -1;\n    Vec b(k), caps;\n\
    \    for (Size j = 0; j < k; ++j) b[j] = mag(Wide(to[j])-from[j]);\n    std::vector<Step>\
    \ a;\n    std::vector<Size> ids;\n    bool monotone = true;\n    U max_uses =\
    \ 0;\n    for (Size i = 0; i < m; ++i) {\n        Wide cap = !limits.per_move.empty()\
    \ && limits.per_move[i] ? Wide(*limits.per_move[i]) : unbounded;\n        if (!cap\
    \ || std::all_of(moves[i].delta.begin(), moves[i].delta.end(), [](auto x){ return\
    \ x == 0; })) continue;\n        Vec v(k);\n        for (Size j = 0; j < k; ++j)\
    \ {\n            v[j] = from[j] <= to[j] ? Wide(moves[i].delta[j]) : -Wide(moves[i].delta[j]);\n\
    \            monotone &= v[j] >= 0;\n        }\n        max_uses = std::min(U(unbounded),\
    \ max_uses + U(cap));\n        a.push_back({std::move(v), moves[i].cost}); ids.push_back(i);\
    \ caps.push_back(cap);\n    }\n    if (a.empty()) return answer(inf, Method::trivial);\n\
    \    if (total >= 0 && max_uses <= U(total)) total = -1;\n\n    Vec enum_cap =\
    \ caps;\n    for (Wide& t : enum_cap) if (total >= 0) t = std::min(t, total);\n\
    \    if (monotone) for (Size i = 0; i < a.size(); ++i)\n        for (Size j =\
    \ 0; j < k; ++j) if (a[i].v[j]) enum_cap[i] = std::min(enum_cap[i], b[j]/a[i].v[j]);\n\
    \    const Size last = Size(std::max_element(enum_cap.begin(), enum_cap.end())-enum_cap.begin());\n\
    \    long double work = static_cast<long double>(a.size())*k;\n    for (Size i\
    \ = 0; i < a.size(); ++i) if (i != last) work *= static_cast<long double>(enum_cap[i])+1;\n\
    \    bool enumerate_ok = a.size() <= 64 && work <= opt.work_limit && 16.L*k+128.L*a.size()\
    \ <= opt.memory_bytes;\n    if (monotone) {\n        auto r = bounded_grid(b,\
    \ a, caps, total, opt, enumerate_ok ? work : std::numeric_limits<long double>::infinity());\n\
    \        if (r.status != Status::outside_budget) return r;\n    }\n    if (enumerate_ok)\
    \ try {\n        return answer(enumerate(b, a, enum_cap, last, total), Method::enumeration);\n\
    \    } catch (TooWide&) { /* The lifted model can still certify a result. */ }\n\
    \n    // x_i <= c_i is exactly x_i + s_i = c_i (s_i >= 0), likewise for the\n\
    \    // total. Slack moves have cost zero and do not use any other counter.\n\
    \    auto needs_row = [&](Size i) { return caps[i] < unbounded && (total < 0 ||\
    \ caps[i] < total); };\n    Size rows = Size(total >= 0);\n    for (Size i = 0;\
    \ i < a.size(); ++i) rows += needs_row(i);\n    if (rows > std::numeric_limits<Size>::max()-std::max(k,\
    \ a.size())) return skip;\n    if (rows && (static_cast<long double>(k+rows)*(a.size()+rows)*64\
    \ > opt.memory_bytes ||\n                 static_cast<long double>(k+rows)*(a.size()+rows)\
    \ > opt.work_limit)) return skip;\n    Point x = from, y = to;\n    x.resize(k+rows);\
    \ y.resize(k+rows);\n    std::vector<Move> lifted;\n    Size r = k;\n    for (Size\
    \ i = 0; i < a.size(); ++i) {\n        Move move = moves[ids[i]];\n        move.delta.resize(k+rows);\n\
    \        if (needs_row(i)) { y[r] = static_cast<long long>(caps[i]); move.delta[r++]\
    \ = 1; }\n        if (total >= 0) move.delta.back() = 1;\n        lifted.push_back(std::move(move));\n\
    \    }\n    if (total >= 0) y.back() = static_cast<long long>(total);\n    for\
    \ (Size j = k; j < k+rows; ++j) {\n        Move slack{Point(k+rows), 0}; slack.delta[j]\
    \ = 1;\n        lifted.push_back(std::move(slack));\n    }\n    return solve(x,\
    \ y, lifted, opt);\n}\n\n} // namespace eez::fast::vector_shortest_path\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/VectorShortestPath.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/VectorShortestPath.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <set>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast::vector_shortest_path {\n\nusing Point\
    \ = std::vector<long long>;\nusing Wide = __int128_t;\nstruct Move { Point delta;\
    \ long long cost; };\nenum class Method { trivial, independent_axes, elimination,\
    \ enumeration, grid, residue, doubling, none, bounded_grid };\nstruct UsageLimits\
    \ {\n    std::vector<std::optional<long long>> per_move = {}; // empty, or one\
    \ entry per input move\n    std::optional<long long> total = std::nullopt;   \
    \     // all limits are inclusive\n};\nenum class Status { optimal, unreachable,\
    \ outside_budget, overflow };\nstruct Result {\n    Status status;\n    Wide cost;\
    \ // valid only for optimal\n    Method method;\n};\nstruct Options {\n    std::uint64_t\
    \ work_limit = 500000000;\n    std::size_t memory_bytes = 128u << 20; // estimated\
    \ solver scratch, excluding input/normalization\n};\n\nnamespace detail {\nusing\
    \ U = __uint128_t;\nusing Vec = std::vector<Wide>;\nusing Size = std::size_t;\n\
    struct Step { Vec v; Wide c; };\nconstexpr U inf = ~U(0), large = U(1) << 127;\n\
    inline U plus_cost(U a, U b) {\n    if (a == inf || b == inf) return inf;\n  \
    \  if (a >= large || b >= large) return large;\n    return std::min(large, a +\
    \ b);\n}\ninline Result answer(U d, Method m) {\n    if (d == inf) return {Status::unreachable,\
    \ 0, m};\n    if (d >= large) return {Status::overflow, 0, m};\n    return {Status::optimal,\
    \ Wide(d), m};\n}\nconstexpr Result skip{Status::outside_budget, 0, Method::none};\n\
    inline Wide mag(Wide a) { return a < 0 ? -a : a; }\ninline Wide gcd(Wide a, Wide\
    \ b) {\n    while (b) { Wide r = a % b; a = b; b = r; }\n    return a;\n}\ninline\
    \ Wide floor_div(Wide a, Wide b) { return a / b - (a % b < 0); }\ninline int bits(Wide\
    \ a) {\n    int n = 0;\n    while (a) { a >>= 1; ++n; }\n    return n;\n}\n\n\
    // Track all integer solutions as x + sum t_i * basis[i]. Unimodular\n// column\
    \ operations consume one parameter per independent equation.\nstruct TooWide {};\n\
    inline Wide combine(Wide a, Wide x, Wide b, Wide y) {\n    Wide p, q, z;\n   \
    \ if (__builtin_mul_overflow(a, x, &p) || __builtin_mul_overflow(b, y, &q) ||\n\
    \        __builtin_add_overflow(p, q, &z) || z == std::numeric_limits<Wide>::min())\n\
    \        throw TooWide{};\n    return z;\n}\ninline Result eliminate(const Vec&\
    \ b, const std::vector<Step>& a) {\n    constexpr Method method = Method::elimination;\n\
    \    const Size m = a.size();\n    Vec x(m);\n    std::vector<Vec> basis(m, Vec(m));\n\
    \    for (Size i = 0; i < m; ++i) basis[i][i] = 1;\n    for (Size j = 0; j < b.size();\
    \ ++j) {\n        auto dot = [&](const Vec& u) {\n            Wide z = 0;\n  \
    \          for (Size i = 0; i < m; ++i) z = combine(1, z, a[i].v[j], u[i]);\n\
    \            return z;\n        };\n        Wide rhs = combine(1, b[j], -1, dot(x));\n\
    \        Wide g = basis.empty() ? 0 : dot(basis[0]);\n        for (Size i = 1;\
    \ i < basis.size(); ++i) {\n            Wide h = dot(basis[i]);\n            if\
    \ (!h) continue;\n            Wide r = mag(g), s = mag(h), u = 1, v = 0, p = 0,\
    \ q = 1;\n            while (s) {\n                Wide t = r / s;\n         \
    \       r %= s;\n                std::swap(r, s);\n                u = combine(1,\
    \ u, -t, p);\n                v = combine(1, v, -t, q);\n                std::swap(u,\
    \ p);\n                std::swap(v, q);\n            }\n            if (g < 0)\
    \ u = -u;\n            if (h < 0) v = -v;\n            for (Size l = 0; l < m;\
    \ ++l) {\n                Wide y = basis[0][l], z = basis[i][l];\n           \
    \     basis[0][l] = combine(u, y, v, z);\n                basis[i][l] = combine(-h\
    \ / r, y, g / r, z);\n            }\n            g = r;\n        }\n        if\
    \ (!g && !rhs) continue;\n        if (!g || rhs % g) return answer(inf, method);\n\
    \        for (Size i = 0; i < m; ++i)\n            x[i] = combine(1, x[i], rhs\
    \ / g, basis[0][i]);\n        std::swap(basis.front(), basis.back());\n      \
    \  basis.pop_back();\n    }\n    if (basis.size() > 1) return skip;\n    Vec slope\
    \ = basis.empty() ? Vec(m) : basis.front();\n    Wide lo = -std::numeric_limits<Wide>::max(),\
    \ hi = -lo;\n    for (Size i = 0; i < m; ++i) {\n        if (slope[i] > 0) lo\
    \ = std::max(lo, -floor_div(x[i], slope[i]));\n        else if (slope[i] < 0)\
    \ hi = std::min(hi, floor_div(x[i], -slope[i]));\n        else if (x[i] < 0) return\
    \ answer(inf, method);\n    }\n    if (lo > hi) return answer(inf, method);\n\
    \    auto value = [&](Wide t) {\n        U sum = 0;\n        for (Size i = 0;\
    \ i < m; ++i) {\n            if (!a[i].c) continue;\n            Wide n = combine(1,\
    \ x[i], slope[i], t);\n            if (U(n) > (large - 1) / U(a[i].c)) return\
    \ large;\n            sum = plus_cost(sum, U(n) * U(a[i].c));\n        }\n   \
    \     return sum;\n    };\n    // On a half-line the finite endpoint suffices\
    \ (costs are nonnegative).\n    bool pos = false, neg = false;\n    for (Wide\
    \ s : slope) { pos |= s > 0; neg |= s < 0; }\n    if (!pos && !neg) return answer(value(0),\
    \ method);\n    if (!pos || !neg) return answer(value(pos ? lo : hi), method);\n\
    \    return answer(std::min(value(lo), value(hi)), method);\n}\n\n// Each move\
    \ sweeps its valid source rectangle in increasing index order.\ninline U grid(const\
    \ Vec& b, const std::vector<Step>& a, Size cells) {\n    const Size k = b.size();\n\
    \    std::vector<U> dp(cells, inf);\n    dp[0] = 0;\n    std::vector<Size> stride(k,\
    \ 1);\n    for (Size j = 1; j < k; ++j) stride[j] = stride[j-1] * Size(b[j-1]+1);\n\
    \    for (const auto& e : a) {\n        Size shift = 0;\n        for (Size j =\
    \ 0; j < k; ++j) shift += stride[j] * Size(e.v[j]);\n        auto sweep = [&](auto&&\
    \ self, Size j, Size idx) -> void {\n            const Size count = Size(b[j]\
    \ - e.v[j] + 1);\n            for (Size i = 0; i < count; ++i, idx += stride[j])\
    \ {\n                if (j) self(self, j-1, idx);\n                else if (dp[idx]\
    \ != inf)\n                    dp[idx+shift] = std::min(dp[idx+shift], plus_cost(dp[idx],\
    \ U(e.c)));\n            }\n        };\n        sweep(sweep, k-1, 0);\n    }\n\
    \    return dp.back();\n}\n\n// For anchor (d,p), edge r -> (r+v) mod d has nonnegative\
    \ integer\n// weight c + floor(r*p/d) - floor((r+v)*p/d). The potentials telescope.\n\
    inline Result residue(Wide b, const std::vector<Step>& a, Wide d, Wide p) {\n\
    \    using Label = std::pair<U, Wide>; // reduced cost, then number of moves\n\
    \    using Entry = std::pair<Label, Size>;\n    std::vector<Label> dist(Size(d),\
    \ {inf, 0});\n    std::vector<Wide> displacement(Size(d), 0);\n    std::set<Entry>\
    \ queue;\n    dist[0] = {0, 0};\n    queue.insert({dist[0], 0});\n    while (!queue.empty())\
    \ {\n        auto [key, r] = *queue.begin();\n        queue.erase(queue.begin());\n\
    \        if (Wide(r) == b % d) {\n            if (displacement[r] > b) return\
    \ skip;\n            return answer(plus_cost(key.first, U(b)*U(p)/U(d)), Method::residue);\n\
    \        }\n        for (const auto& e : a) {\n            Wide x = Wide(r) +\
    \ e.v[0];\n            Size s = Size((x % d + d) % d);\n            Wide w = e.c\
    \ + Wide(r)*p/d - floor_div(x*p, d);\n            Label cand{plus_cost(key.first,\
    \ U(w)), key.second+1};\n            if (cand >= dist[s]) continue;\n        \
    \    queue.erase({dist[s], s});\n            dist[s] = cand;\n            displacement[s]\
    \ = displacement[r] + e.v[0];\n            queue.insert({cand, s});\n        }\n\
    \    }\n    return answer(inf, Method::residue);\n}\n\n// Enumerate bounded multiplicities,\
    \ leaving the most expensive loop\n// (possibly the only unbounded one) to a single\
    \ exact division.\ninline U enumerate(Vec rem, const std::vector<Step>& a, const\
    \ Vec& cap, Size last,\n                   Wide total = -1) {\n    Size pivot\
    \ = 0;\n    while (!a[last].v[pivot]) ++pivot;\n    U best = inf;\n    auto dfs\
    \ = [&](auto&& self, Size i, U cost, Wide remaining) -> void {\n        if (cost\
    \ >= best) return;\n        if (i == last) ++i;\n        if (i == a.size()) {\n\
    \            Wide x = rem[pivot] / a[last].v[pivot];\n            if (x < 0 ||\
    \ x > cap[last] || (remaining >= 0 && x > remaining)) return;\n            for\
    \ (Size j = 0; j < rem.size(); ++j)\n                if (combine(1, rem[j], -x,\
    \ a[last].v[j])) return;\n            U c = U(a[last].c);\n            U extra\
    \ = c && U(x) > (large-1)/c ? large : U(x)*c;\n            best = std::min(best,\
    \ plus_cost(cost, extra));\n            return;\n        }\n        const Wide\
    \ hi = remaining < 0 ? cap[i] : std::min(cap[i], remaining);\n        for (Wide\
    \ n = 0; ; ++n) {\n            self(self, i+1, cost, remaining < 0 ? remaining\
    \ : remaining-n);\n            if (n == hi) break;\n            cost = plus_cost(cost,\
    \ U(a[i].c));\n            for (Size j = 0; j < rem.size(); ++j)\n           \
    \     rem[j] = combine(1, rem[j], -1, a[i].v[j]);\n        }\n        for (Size\
    \ j = 0; j < rem.size(); ++j)\n            rem[j] = combine(1, rem[j], hi, a[i].v[j]);\n\
    \    };\n    dfs(dfs, 0, 0, total);\n    return best;\n}\n\n// At depth h keep\
    \ a box around b/2^h. A balanced split of a padded\n// multiset deviates from\
    \ half its sum by <= (k+1)*(max-min)/4 per row.\ninline U doubling(const Vec&\
    \ b, const std::vector<Step>& a, const Vec& radius,\n                  const Vec&\
    \ width, Size cells, int height) {\n    const Size k = b.size();\n    std::vector<Size>\
    \ stride(k, 1);\n    for (Size j = 1; j < k; ++j) stride[j] = stride[j-1]*Size(width[j-1]);\n\
    \    auto origin = [&](int h) {\n        Vec low(k);\n        for (Size j = 0;\
    \ j < k; ++j) {\n            if (width[j] == 2*radius[j]+1)\n                low[j]\
    \ = (h >= 64 ? 0 : b[j] >> h) - radius[j];\n        }\n        return low;\n \
    \   };\n    Vec low = origin(height);\n    std::vector<U> dp(cells, inf), next(cells);\n\
    \    auto index = [&](const Vec& v) {\n        Size idx = 0;\n        for (Size\
    \ j = 0; j < k; ++j) {\n            Wide x = v[j] - low[j];\n            if (x\
    \ < 0 || x >= width[j]) return cells;\n            idx += Size(x)*stride[j];\n\
    \        }\n        return idx;\n    };\n    dp[index(Vec(k))] = 0;\n    for (const\
    \ auto& e : a) {\n        Size i = index(e.v);\n        if (i < cells) dp[i] =\
    \ std::min(dp[i], U(e.c));\n    }\n    std::vector<int> left(k), right(k);\n \
    \   for (int h = height-1; h >= 0; --h) {\n        Vec dest = origin(h);\n   \
    \     std::fill(next.begin(), next.end(), inf);\n        Size first = 0, end =\
    \ cells;\n        if (h == 0) {\n            low.swap(dest);\n            first\
    \ = index(b);\n            low.swap(dest);\n            end = first+1;\n     \
    \   }\n        for (Size t = first; t < end; ++t) {\n            // A valid split\
    \ has digit sums s[j]. Its flat indices sum to total.\n            Size total\
    \ = 0, q = t;\n            bool ok = true;\n            for (Size j = 0; j < k;\
    \ ++j) {\n                int w = int(width[j]);\n                Wide s = dest[j]\
    \ - 2*low[j] + Wide(q % w);\n                if (s < 0 || s > 2*(w-1)) { ok =\
    \ false; break; }\n                q /= w;\n                total += Size(s) *\
    \ stride[j];\n                left[j] = std::max(0, int(s)-w+1);\n           \
    \     right[j] = std::min(w-1, int(s));\n            }\n            if (!ok) continue;\n\
    \            U best = inf;\n            auto visit = [&](auto&& self, Size j,\
    \ Size base) -> void {\n                Size start = base + stride[j]*left[j];\n\
    \                Size stop = std::min(base + stride[j]*right[j], total/2);\n \
    \               if (j) {\n                    for (Size i = start; i <= stop;\
    \ i += stride[j]) self(self, j-1, i);\n                } else {\n            \
    \        for (Size i = start; i <= stop; ++i) {\n                        if (dp[i]\
    \ == inf || dp[total-i] == inf) continue;\n                        best = std::min(best,\
    \ plus_cost(dp[i], dp[total-i]));\n                    }\n                }\n\
    \            };\n            visit(visit, k-1, 0);\n            next[t] = best;\n\
    \        }\n        dp.swap(next);\n        low.swap(dest);\n    }\n    return\
    \ dp[index(b)];\n}\n\ninline Result dispatch(const Vec& b, const std::vector<Step>&\
    \ a, const Options& opt) {\n    const Size k = b.size(), m = a.size();\n    Vec\
    \ mn(k), mx(k);\n    for (const auto& e : a) for (Size j = 0; j < k; ++j) {\n\
    \        mn[j] = std::min(mn[j], e.v[j]);\n        mx[j] = std::max(mx[j], e.v[j]);\n\
    \    }\n    Vec cap(m, std::numeric_limits<Wide>::max()), radius(k), width(k);\n\
    \    Wide sum = 0, max_b = 0, d = 0, p = 0;\n    bool monotone = true;\n    long\
    \ double grid_size = 1, box_size = 1, pairs = 1;\n    for (Size j = 0; j < k;\
    \ ++j) {\n        sum += b[j];\n        max_b = std::max(max_b, b[j]);\n     \
    \   radius[j] = ((Wide(k)+1)*(mx[j]-mn[j])+1)/2;\n        // With three fractional\
    \ choices, t*(1-t/3) <= 2/3.\n        if (k == 2) radius[j] = (4*(mx[j]-mn[j])+2)/3;\n\
    \        width[j] = 2*radius[j]+1;\n        if (!mn[j]) {\n            width[j]\
    \ = std::min(width[j], b[j]+1);\n            for (Size i = 0; i < m; ++i)\n  \
    \              if (a[i].v[j]) cap[i] = std::min(cap[i], b[j]/a[i].v[j]);\n   \
    \     } else monotone = false;\n        grid_size *= b[j]+1;\n        box_size\
    \ *= width[j];\n        // The w largest coefficients of (1+x+...+x^(w-1))^2\n\
    \        // sum to w^2 - floor(w^2/4).\n        long double w = width[j];\n  \
    \      pairs *= w*w - (width[j]/2)*static_cast<long double>((width[j]+1)/2);\n\
    \    }\n    if (k == 1) for (const auto& e : a) {\n        Wide v = e.v[0];\n\
    \        if (v > 0 && (!d || e.c*d < p*v || (e.c*d == p*v && v < d))) {\n    \
    \        d = v;\n            p = e.c;\n        }\n    }\n    if (d && b[0] % d\
    \ == 0) return answer(U(b[0]/d)*U(p), Method::residue);\n\n    struct Plan { long\
    \ double work; Method method; };\n    std::vector<Plan> plans;\n    auto offer\
    \ = [&](Method method, long double work, long double bytes) {\n        if (work\
    \ <= opt.work_limit && bytes <= opt.memory_bytes)\n            plans.push_back({work,\
    \ method});\n    };\n    const long double n = m;\n    if (m <= k+1) offer(Method::elimination,\
    \ n*m*k, 16*n*(n+8));\n    Size last = Size(std::max_element(cap.begin(), cap.end())-cap.begin());\n\
    \    if (m <= 64) {\n        long double loops = 1;\n        for (Size i = 0;\
    \ i < m; ++i) if (i != last) loops *= U(cap[i])+1;\n        offer(Method::enumeration,\
    \ loops*k*m, 16.L*k + 128*n);\n    }\n    if (monotone)\n        offer(Method::grid,\
    \ grid_size*k*m, 16*grid_size+8.L*k);\n    if (d) offer(Method::residue, n*d*bits(d),\
    \ 192.L*d);\n\n    int height = bits(sum);\n    if (!monotone && box_size <= opt.memory_bytes)\
    \ {\n        // Append max_b unit-sized return steps and apply Steinitz.\n   \
    \     // Between returns the walk cannot repeat a point in a shortest optimum.\n\
    \        height = bits(max_b+1);\n        for (Size j = 0; j < k; ++j)\n     \
    \       height += bits(2*Wide(k)*std::max(mx[j], -mn[j])+1);\n    }\n    if (box_size\
    \ <= std::numeric_limits<int>::max()/2)\n        offer(Method::doubling, ((pairs+box_size)/2\
    \ + k*box_size)*height + n*k,\n              32*box_size + 128.L*k);\n\n    std::sort(plans.begin(),\
    \ plans.end(), [](Plan x, Plan y) { return x.work < y.work; });\n    for (const\
    \ auto& plan : plans) {\n        Method alg = plan.method;\n        try {\n  \
    \          if (alg == Method::grid) return answer(grid(b, a, Size(grid_size)),\
    \ alg);\n            if (alg == Method::doubling)\n                return answer(doubling(b,\
    \ a, radius, width, Size(box_size), height), alg);\n            if (alg == Method::enumeration)\
    \ return answer(enumerate(b, a, cap, last), alg);\n            Result r = alg\
    \ == Method::elimination ? eliminate(b, a) : residue(b[0], a, d, p);\n       \
    \     if (r.status != Status::outside_budget) return r;\n        } catch (TooWide&)\
    \ {\n            // An intermediate failed to fit. Another solver may still certify\
    \ the answer.\n        }\n    }\n    return skip;\n}\n} // namespace detail\n\n\
    inline Result solve(const Point& from, const Point& to, const std::vector<Move>&\
    \ moves,\n                    Options opt = {}) {\n    using namespace detail;\n\
    \    const Size k = from.size();\n    if (to.size() != k) throw std::invalid_argument(\"\
    point dimension\");\n    for (const auto& e : moves)\n        if (e.delta.size()\
    \ != k || e.cost < 0) throw std::invalid_argument(\"invalid move\");\n    if (from\
    \ == to) return answer(0, Method::trivial);\n    Vec goal(k), sign(k), g(k);\n\
    \    std::vector<Size> backwards(k), pending;\n    std::vector<bool> removed(moves.size());\n\
    \    for (Size j = 0; j < k; ++j) {\n        sign[j] = from[j] > to[j] ? -1 :\
    \ 1;\n        goal[j] = mag(Wide(to[j])-from[j]);\n        for (const auto& e\
    \ : moves) backwards[j] += sign[j]*e.delta[j] < 0;\n        if (!backwards[j])\
    \ pending.push_back(j);\n    }\n    // Removing a move can make a previously signed\
    \ axis monotone.\n    while (!pending.empty()) {\n        Size j = pending.back();\n\
    \        pending.pop_back();\n        for (Size i = 0; i < moves.size(); ++i)\
    \ {\n            const auto& v = moves[i].delta;\n            if (removed[i] ||\
    \ sign[j]*v[j] <= goal[j]) continue;\n            removed[i] = true;\n       \
    \     for (Size l = 0; l < k; ++l)\n                if (sign[l]*v[l] < 0 && !--backwards[l])\
    \ pending.push_back(l);\n        }\n    }\n    std::vector<Step> a;\n    for (Size\
    \ i = 0; i < moves.size(); ++i) if (!removed[i]) {\n        Vec v(k);\n      \
    \  bool nonzero = false;\n        for (Size j = 0; j < k; ++j) {\n           \
    \ v[j] = sign[j]*moves[i].delta[j];\n            nonzero |= v[j] != 0;\n     \
    \       g[j] = gcd(g[j], mag(v[j]));\n        }\n        if (nonzero) a.push_back({std::move(v),\
    \ moves[i].cost});\n    }\n    Vec b;\n    for (Size j = 0; j < k; ++j) {\n  \
    \      if (!g[j] ? goal[j] != 0 : goal[j] % g[j] != 0)\n            return answer(inf,\
    \ Method::trivial);\n        if (!g[j]) continue;\n        b.push_back(goal[j]/g[j]);\n\
    \        bool positive = false;\n        for (auto& e : a) {\n            e.v[b.size()-1]\
    \ = e.v[j]/g[j];\n            positive |= e.v[b.size()-1] > 0;\n        }\n  \
    \      if (!positive && goal[j]) return answer(inf, Method::trivial);\n    }\n\
    \    for (auto& e : a) e.v.resize(b.size());\n    std::sort(a.begin(), a.end(),\
    \ [](const Step& x, const Step& y) {\n        return x.v != y.v ? x.v < y.v :\
    \ x.c < y.c;\n    });\n    a.erase(std::unique(a.begin(), a.end(), [](const Step&\
    \ x, const Step& y) {\n        return x.v == y.v;\n    }), a.end());\n    // A\
    \ Cartesian product of independent one-dimensional problems.\n    if (b.size()\
    \ > 1) {\n        std::vector<std::vector<Step>> groups(b.size());\n        for\
    \ (const auto& e : a) {\n            Size axis = b.size();\n            for (Size\
    \ j = 0; j < b.size(); ++j) if (e.v[j]) {\n                if (axis != b.size())\
    \ return dispatch(b, a, opt);\n                axis = j;\n            }\n    \
    \        groups[axis].push_back({{e.v[axis]}, e.c});\n        }\n        U sum\
    \ = 0;\n        for (Size j = 0; j < b.size(); ++j) if (b[j]) {\n            Result\
    \ r = dispatch({b[j]}, groups[j], opt);\n            if (r.status == Status::outside_budget)\
    \ return dispatch(b, a, opt);\n            if (r.status == Status::unreachable)\
    \ return answer(inf, Method::independent_axes);\n            sum = plus_cost(sum,\
    \ r.status == Status::overflow ? large : U(r.cost));\n        }\n        return\
    \ answer(sum, Method::independent_axes);\n    }\n    return dispatch(b, a, opt);\n\
    }\n\nnamespace detail {\n\n// Coordinatewise monotone moves. Keep the number of\
    \ real moves as another\n// grid axis only when its upper bound is tighter than\
    \ the target's 1-norm.\ninline Result bounded_grid(const Vec& b, const std::vector<Step>&\
    \ a, const Vec& caps,\n                           Wide total, Options opt, long\
    \ double cheaper_than) {\n    const Size k = b.size();\n    Wide sum = 0;\n  \
    \  for (Wide t : b) sum += t;\n    const bool track = total >= 0 && total < sum;\n\
    \    const Size dim = k + Size(track);\n    const Size cell_limit = opt.memory_bytes\
    \ / sizeof(U);\n    std::vector<Size> width(dim), stride(dim);\n    Size cells\
    \ = 1;\n    for (Size j = 0; j < dim; ++j) {\n        const Wide w = (j == k ?\
    \ total : b[j]) + 1;\n        if (U(w) > cell_limit / cells) return skip;\n  \
    \      width[j] = Size(w); stride[j] = cells; cells *= width[j];\n    }\n    //\
    \ fit[i] is the natural upper bound in this grid, independent of its supply.\n\
    \    Vec fit(a.size(), std::numeric_limits<Wide>::max());\n    long double passes\
    \ = 0;\n    for (Size i = 0; i < a.size(); ++i) {\n        if (track) fit[i] =\
    \ total;\n        for (Size j = 0; j < k; ++j) if (a[i].v[j])\n            fit[i]\
    \ = std::min(fit[i], b[j] / a[i].v[j]);\n        if (fit[i]) passes += caps[i]\
    \ < fit[i] ? bits(caps[i]) : 1;\n    }\n    if (!passes) return answer(inf, Method::trivial);\n\
    \    const long double work = passes*dim*cells;\n    if (work > opt.work_limit\
    \ || work >= cheaper_than) return skip;\n    std::vector<U> dp(cells, inf);\n\
    \    dp[0] = 0;\n    std::vector<Size> step(dim);\n    for (Size i = 0; i < a.size();\
    \ ++i) if (fit[i]) {\n        auto pass = [&](Wide n, bool reusable) {\n     \
    \       Size shift = 0;\n            for (Size j = 0; j < dim; ++j) {\n      \
    \          step[j] = Size(n*(j == k ? Wide(1) : a[i].v[j]));\n               \
    \ shift += step[j]*stride[j];\n            }\n            const U c = U(n)*U(a[i].c);\
    \ // n <= natural reach on a nonzero axis\n            auto relax = [&](Size t)\
    \ {\n                if (dp[t-shift] == inf) return;\n                for (Size\
    \ j = 0; j < dim; ++j)\n                    if (t/stride[j]%width[j] < step[j])\
    \ return; // no digit wrap\n                dp[t] = std::min(dp[t], plus_cost(dp[t-shift],\
    \ c));\n            };\n            if (reusable) for (Size t = shift; t < cells;\
    \ ++t) relax(t);\n            else for (Size t = cells; t-- > shift;) relax(t);\n\
    \        };\n        if (caps[i] >= fit[i]) { pass(1, true); continue; }\n   \
    \     Wide left = caps[i];\n        for (Wide block = 1; left; block *= 2) {\n\
    \            const Wide n = std::min(block, left);\n            pass(n, false);\n\
    \            left -= n;\n        }\n    }\n    U best = dp.back();\n    if (track)\
    \ for (Size t = stride[k]-1; t < cells; t += stride[k])\n        best = std::min(best,\
    \ dp[t]);\n    return answer(best, Method::bounded_grid);\n}\n} // namespace detail\n\
    \n// A separate name keeps existing solve(..., {}) and Move aggregates unchanged.\n\
    inline Result solve_bounded(const Point& from, const Point& to, const std::vector<Move>&\
    \ moves,\n                            const UsageLimits& limits, Options opt =\
    \ {}) {\n    using namespace detail;\n    const Size k = from.size(), m = moves.size();\n\
    \    if (to.size() != k || (!limits.per_move.empty() && limits.per_move.size()\
    \ != m))\n        throw std::invalid_argument(\"usage limit or point dimension\"\
    );\n    if (limits.total && *limits.total < 0) throw std::invalid_argument(\"\
    negative total limit\");\n    bool limited = limits.total.has_value();\n    for\
    \ (Size i = 0; i < m; ++i) {\n        if (moves[i].delta.size() != k || moves[i].cost\
    \ < 0) throw std::invalid_argument(\"invalid move\");\n        if (!limits.per_move.empty()\
    \ && limits.per_move[i]) {\n            if (*limits.per_move[i] < 0) throw std::invalid_argument(\"\
    negative move limit\");\n            limited = true;\n        }\n    }\n    if\
    \ (!limited) return solve(from, to, moves, opt);\n    if (from == to) return answer(0,\
    \ Method::trivial);\n    if (limits.total && !*limits.total) return answer(inf,\
    \ Method::trivial);\n    const Wide unbounded = std::numeric_limits<Wide>::max();\n\
    \    Wide total = limits.total ? Wide(*limits.total) : -1;\n    Vec b(k), caps;\n\
    \    for (Size j = 0; j < k; ++j) b[j] = mag(Wide(to[j])-from[j]);\n    std::vector<Step>\
    \ a;\n    std::vector<Size> ids;\n    bool monotone = true;\n    U max_uses =\
    \ 0;\n    for (Size i = 0; i < m; ++i) {\n        Wide cap = !limits.per_move.empty()\
    \ && limits.per_move[i] ? Wide(*limits.per_move[i]) : unbounded;\n        if (!cap\
    \ || std::all_of(moves[i].delta.begin(), moves[i].delta.end(), [](auto x){ return\
    \ x == 0; })) continue;\n        Vec v(k);\n        for (Size j = 0; j < k; ++j)\
    \ {\n            v[j] = from[j] <= to[j] ? Wide(moves[i].delta[j]) : -Wide(moves[i].delta[j]);\n\
    \            monotone &= v[j] >= 0;\n        }\n        max_uses = std::min(U(unbounded),\
    \ max_uses + U(cap));\n        a.push_back({std::move(v), moves[i].cost}); ids.push_back(i);\
    \ caps.push_back(cap);\n    }\n    if (a.empty()) return answer(inf, Method::trivial);\n\
    \    if (total >= 0 && max_uses <= U(total)) total = -1;\n\n    Vec enum_cap =\
    \ caps;\n    for (Wide& t : enum_cap) if (total >= 0) t = std::min(t, total);\n\
    \    if (monotone) for (Size i = 0; i < a.size(); ++i)\n        for (Size j =\
    \ 0; j < k; ++j) if (a[i].v[j]) enum_cap[i] = std::min(enum_cap[i], b[j]/a[i].v[j]);\n\
    \    const Size last = Size(std::max_element(enum_cap.begin(), enum_cap.end())-enum_cap.begin());\n\
    \    long double work = static_cast<long double>(a.size())*k;\n    for (Size i\
    \ = 0; i < a.size(); ++i) if (i != last) work *= static_cast<long double>(enum_cap[i])+1;\n\
    \    bool enumerate_ok = a.size() <= 64 && work <= opt.work_limit && 16.L*k+128.L*a.size()\
    \ <= opt.memory_bytes;\n    if (monotone) {\n        auto r = bounded_grid(b,\
    \ a, caps, total, opt, enumerate_ok ? work : std::numeric_limits<long double>::infinity());\n\
    \        if (r.status != Status::outside_budget) return r;\n    }\n    if (enumerate_ok)\
    \ try {\n        return answer(enumerate(b, a, enum_cap, last, total), Method::enumeration);\n\
    \    } catch (TooWide&) { /* The lifted model can still certify a result. */ }\n\
    \n    // x_i <= c_i is exactly x_i + s_i = c_i (s_i >= 0), likewise for the\n\
    \    // total. Slack moves have cost zero and do not use any other counter.\n\
    \    auto needs_row = [&](Size i) { return caps[i] < unbounded && (total < 0 ||\
    \ caps[i] < total); };\n    Size rows = Size(total >= 0);\n    for (Size i = 0;\
    \ i < a.size(); ++i) rows += needs_row(i);\n    if (rows > std::numeric_limits<Size>::max()-std::max(k,\
    \ a.size())) return skip;\n    if (rows && (static_cast<long double>(k+rows)*(a.size()+rows)*64\
    \ > opt.memory_bytes ||\n                 static_cast<long double>(k+rows)*(a.size()+rows)\
    \ > opt.work_limit)) return skip;\n    Point x = from, y = to;\n    x.resize(k+rows);\
    \ y.resize(k+rows);\n    std::vector<Move> lifted;\n    Size r = k;\n    for (Size\
    \ i = 0; i < a.size(); ++i) {\n        Move move = moves[ids[i]];\n        move.delta.resize(k+rows);\n\
    \        if (needs_row(i)) { y[r] = static_cast<long long>(caps[i]); move.delta[r++]\
    \ = 1; }\n        if (total >= 0) move.delta.back() = 1;\n        lifted.push_back(std::move(move));\n\
    \    }\n    if (total >= 0) y.back() = static_cast<long long>(total);\n    for\
    \ (Size j = k; j < k+rows; ++j) {\n        Move slack{Point(k+rows), 0}; slack.delta[j]\
    \ = 1;\n        lifted.push_back(std::move(slack));\n    }\n    return solve(x,\
    \ y, lifted, opt);\n}\n\n} // namespace eez::fast::vector_shortest_path\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/optimization/VectorShortestPath.hpp
  requiredBy:
  - tests/vector_shortest_path.cpp
  timestamp: '2026-12-22 12:08:32+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/optimization/VectorShortestPath.hpp
layout: document
title: "\u591A\u6B21\u5143\u306E\u6574\u6570\u30D9\u30AF\u30C8\u30EB\u79FB\u52D5\u306E\
  \u6700\u5C0F\u30B3\u30B9\u30C8"
---

整数格子上の点 X から点 Y まで移動する。毎回、好きな種類のベクトルを 1 本足し、その使用コストを払う。
各種類の使用上限と、全種類を合わせた手数上限を任意に指定し、到達に必要な最小費用を求める。
制限がなければ同じ種類を何回でも使える。負の成分や 0 コストも許す。途中で通れる点に制限はない。

たとえば、右下へ 1 歩進む操作と上へ 1 歩進む操作を組み合わせると、右へ 1 歩進むのに 2 かかる。
次の例では、目的地が遠くても全座標を列挙せずに解ける。

```cpp
#include "fast/optimization/VectorShortestPath.hpp"
#include <cassert>

int main() {
    namespace V = eez::fast::vector_shortest_path;
    const long long n = 1000000000000000000LL;
    std::vector<V::Move> moves{
        { {1,-1},1}, { {0,1},1}, { {-1,0},0}, { {1,1},5}
    };
    auto r = V::solve({0,0}, {n,0}, moves);
    assert(r.status == V::Status::optimal && r.cost == V::Wide(2)*n);
    assert(r.method == V::Method::doubling);

    // 同じ +1 でも、安い方の在庫は1回だけ。3歩の最小費用は 1+10+10。
    std::vector<V::Move> stock{ { {1},1}, { {1},10}};
    V::UsageLimits cap{ {1, std::nullopt}, 3 };
    auto a = V::solve_bounded({0}, {3}, stock, cap);
    assert(a.status == V::Status::optimal && a.cost == 21);
    cap.total = 2;
    assert(V::solve_bounded({0}, {3}, stock, cap).status == V::Status::unreachable);
}
```

## API

- `Point` は `std::vector<long long>`。各 `Move{delta,cost}` の cost は非負の long long。
- `solve(from, to, moves, Options opt = {})` は最小コストを求める。次元の不一致や負コストは `std::invalid_argument`。
- `solve_bounded(from, to, moves, UsageLimits limits, Options opt = {})` は上限制約付きの最小コストを求める。
  `limits.per_move[i]` は入力の第 \(i\) 種の上限、`limits.total` は合計手数の上限。いずれも `std::optional<long long>` で、`std::nullopt` は無制限、`0` は使用不可。
  `per_move` は空（全種類無制限）または `moves.size()` 個。負の上限や長さの不一致は `std::invalid_argument`。
  どちらも「ちょうど」ではなく「以下」。同じ変位の別の入力には別々の上限がかかる。
- `Result::status` が `Status::optimal` のときだけ `cost` が有効。型は `Wide = __int128_t`。
  `unreachable` は到達不能、`overflow` は到達可能で最小値が符号付き 128 bit の上限を超えた場合。
  `outside_budget` は未判定。到達不能として扱わない。
- `Result::method` は答えを確定した手法。前処理で決まれば `trivial`、未判定なら `none`。
- `Options{work_limit, memory_bytes}` の既定値は 5 億と 128 MiB。候補ごとの演算量と作業領域の概算に使う。
  入力・前処理は別で、実行時間や総メモリの厳密な上限ではない。候補の途中計算が 128 bit に収まらない場合や
  最適性を証明できない場合、次の候補を試す。全候補を使い切ると `outside_budget`。

## 回数制限がある場合

\(i\) 番目の移動の使用回数を \(x_i\) とする。与えた上限だけ \(0\le x_i\le c_i\)、\(\sum_i x_i\le T\) を課す。次の順で扱う。

1. **格子 DP**（`bounded_grid`）：座標軸を目的地方向にそろえて全移動が非負なら、目標までの格子上で DP する。手数上限が座標差の和より小さい場合は、使用手数を追加の軸とし、最終点の手数 \(0,\ldots,T\) に対して最小値を取る。
   上限が有効な種類は個数を \(1,2,4,\ldots\) と残余の束に分け、各束を逆順走査で高々一度使う。上限が自然に使える回数以上なら前向きに一度走査する。
   格子の大きさ（手数軸も含む）を \(G\)、走査回数の合計を \(L\) とすると、入力の次元を \(k\)、有効な種類数を \(m\) として、準備込みで \(O(km+kGL)\) 時間、DP 配列は \(O(G)\) 領域。
2. **回数列挙**（`enumeration`）：種類数が64以下なら、一番大きい使用上限の種類だけを残し、他の種類を列挙する。残り1種類の回数は変位から決め、その上限・全座標・合計手数を照合する。負の成分にも対応する。列挙する各種類の (上限+1) の積を \(P\) として \(O(kmP)\) 時間。格子 DP と両方適用できる場合は概算の小さい方を使う。
3. **既存ソルバへの変換**：有限上限ごとに整数座標を1つ追加し、\(x_i+s_i=c_i\) とする。\(s_i\) は費用ゼロでその座標だけを増やす補助移動の回数。同様に全体上限は \(\sum_i x_i+s=T\) とし、補助移動は実際の手数に含めない。
   元の実行可能解には未使用分に等しい補助移動を足せ、逆に拡張後の解から補助移動を除けば元の解になる。費用は変わらない。
   追加する制約が \(r\) 個なら、最大 \(k+r\) 次元・\(m+r\) 種類の無制限問題になる。密な入力を構築する時間・領域は \(O((k+r)(m+r))\)、その後の計算量は下表の選択手法による。大き過ぎる拡張は作らず、予算内で判定できない場合は `outside_budget` を返す。

回数上限のない `solve` と `solve_bounded(..., UsageLimits{})` は従来の手法を使い、補助座標を追加しない。

## 無制限版の自動選択と計算量

各軸の向きをそろえて目標変位 b = Y − X を非負にし、戻れない軸で行き過ぎる移動を除く。
各行の gcd で割り、使わない軸と零ベクトルを除き、同じ移動は最安のものを残す。
入力が M 種、K 次元なら前処理は O(KM log M) 時間、O(KM) 領域。以降は圧縮後の m 種、k 次元で考える。

| Method | 条件・用途 | 時間の目安 | 追加領域 |
| --- | --- | --- | --- |
| elimination | m ≤ k+1 で、方程式を解くと自由変数が高々 1 個 | O(k m²) | O(m²) |
| enumeration | m ≤ 64 で、1 種以外の使用回数の上限が小さい | O(k m P) | O(k+m) |
| grid | 全成分非負で、目標までの格子点数 G が小さい | O(k m G) | O(G+k) |
| residue | 1 次元、単位距離あたり最安の正方向移動の幅 d が小さい | O(m d log d) | O(d) |
| doubling | 正負混在や巨大な目標で、各成分の幅が小さい | O(k H S² + k m) | O(S+k) |

G は各軸の (bⱼ+1) の積。P は戻れない軸から得た各移動の (使用上限+1) の積から、最大の因子を 1 個除いたもの。
残した 1 種の使用回数は非零成分から決め、全成分を照合する。
整数消去は拡張 Euclid 法による列操作で整数解全体を保つ。自由変数が 1 個なら非負条件が定める整数区間の端点だけを調べる。
表では固定幅整数の演算と拡張 Euclid 法を定数扱いとする。

1 本の移動が高々 1 軸しか変えない場合、各軸を独立に解いて和を取る（`independent_axes`）。
その場合、時間は各軸の合計で、予算は軸ごとに適用する。それ以外は表の候補を見積もりの小さい順に試す。実測最速の保証はない。一般には 1 次元でも到達判定が個数無制限の部分和問題を含む。

## 剰余グラフ

最安の正方向移動を (d,p) とする。剰余 r から移動 (v,c) に対して、辺の重みを
`c + floor(r*p/d) - floor((r+v)*p/d)` とする。最安比の定義から非負で、負方向の移動も使える。
変位 z までの重みの和は元のコストから `floor(z*p/d)` を引いた値になる。
目標と同じ剰余への最短路が z ≤ b で終われば、残りを幅 d で埋めて下界を達成できる。
z > b のときは他の手法へ回す。

## ダブリング

最小コストの経路のうち最短手数のものに費用 0 の停止を足し、手数を 2 の H 乗にそろえる。
全成分非負なら手数は各 bⱼ の和以下。負成分がある場合は B = max bⱼ、Dⱼ を各軸の最大絶対成分とし、
−b/B を B 本加えると総和が 0 になる。各軸を Dⱼ で割って Steinitz の補題を使うと、
どの部分和も各軸で ±kDⱼ に収まるよう並べ替えられる。
追加した移動で区切った各区間では同じ点を再訪しない。再訪部分を取り去ればコストか手数を減らせるため。
よって (B+1) と各 (2kDⱼ+1) の積が手数の上界になり、各因子のビット長の和を H に使える。

深さ h では b/2^h 付近への最小費用を保持する。各軸の成分幅を停止も含めて Rⱼ とし、
半径を ceil((k+1)Rⱼ/2) とする。k = 2 では t(1−t/f) ≤ 2/3 を使って ceil(4Rⱼ/3) に縮める。中心を切り捨てた整数から両側にこの半径を取る。
戻れない軸は [0,bⱼ] の方が狭ければそちらを使う。S はこの箱の格子点数。

この幅で十分な理由は、偶数本の移動を等分するとき、片方の和と全体の半分との差を
各軸で (k+1)Rⱼ/4 以下に抑えられるから。
まず全移動を 1/2 ずつ選ぶ。選択数と k 個の座標和を保って、分数の変数が k+1 個以下になるまで
線形従属な方向へ動かして 0 または 1 に固定する。残った f 個の和は整数 t なので大きい順に t 個を選ぶ。
切り上げ量の合計は t(1−t/f) ≤ f/4 で切り下げ量も同じ。したがって上の誤差に収まる。
親の誤差が半分になることと合わせると、子は必ず箱に入る。
実装では分割自体を構成せず、箱内の 2 点の和に対して min-plus 畳み込みを行う。2 層だけ保持する。
幅 w の 1 軸で、和が次の区間に入る順序付きペアは高々 w²−floor(w²/4) 組。
この値を全軸で掛け、同じ点同士の組を除いて 2 で割ることで、左右を入れ替えた重複を省いた仕事量を見積もる。

参考文献 [Jansen, Rohwedder, On Integer Programming and Convolution (ITCS 2019)](https://doi.org/10.4230/LIPIcs.ITCS.2019.43)

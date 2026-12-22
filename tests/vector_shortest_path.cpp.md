---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/optimization/VectorShortestPath.hpp
    title: "\u591A\u6B21\u5143\u306E\u6574\u6570\u30D9\u30AF\u30C8\u30EB\u79FB\u52D5\
      \u306E\u6700\u5C0F\u30B3\u30B9\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ y, lifted, opt);\n}\n\n} // namespace eez::fast::vector_shortest_path\n#line\
    \ 2 \"tests/vector_shortest_path.cpp\"\n#include <cassert>\n#include <climits>\n\
    #include <functional>\n#include <queue>\n#include <map>\n#include <random>\n#include\
    \ <tuple>\n\nusing namespace eez::fast::vector_shortest_path;\nusing I = long\
    \ long;\n\n// Independent shortest paths on a box. For steps in [-2,2]^2 the\n\
    // Steinitz ordering stays within 8 of the straight line to the target.\nstatic\
    \ I brute(int x, int y, const std::vector<Move>& moves) {\n    constexpr int l\
    \ = 8;\n    int w = x+2*l+1, h = y+2*l+1;\n    std::vector<I> d(w*h, LLONG_MAX);\n\
    \    using Entry = std::tuple<I,int,int>;\n    std::priority_queue<Entry, std::vector<Entry>,\
    \ std::greater<Entry>> q;\n    d[l*w+l] = 0;\n    q.emplace(0,l,l);\n    while\
    \ (!q.empty()) {\n        auto [c,i,j] = q.top();\n        q.pop();\n        if\
    \ (d[j*w+i] != c) continue;\n        if (i == x+l && j == y+l) return c;\n   \
    \     for (const auto& e : moves) {\n            int a = i + int(e.delta[0]),\
    \ b = j + int(e.delta[1]);\n            if (a < 0 || a >= w || b < 0 || b >= h)\
    \ continue;\n            if (d[b*w+a] > c+e.cost) {\n                d[b*w+a]\
    \ = c+e.cost;\n                q.emplace(c+e.cost,a,b);\n            }\n     \
    \   }\n    }\n    return -1;\n}\n\nstatic void check(Result r, Wide expected)\
    \ {\n    if (expected < 0) assert(r.status == Status::unreachable);\n    else\
    \ assert(r.status == Status::optimal && r.cost == expected);\n}\n\n// Independent\
    \ small-inventory oracle: introduce each available copy separately.\n// It keeps\
    \ signed intermediate positions (also beyond the destination).\nstatic I coupon_oracle(const\
    \ Point& from, const Point& to, const std::vector<Move>& moves,\n            \
    \           const UsageLimits& limits) {\n    using State = std::pair<Point,int>;\n\
    \    std::map<State, I> dp{{{from, 0}, 0}};\n    for (std::size_t i = 0; i < moves.size();\
    \ ++i) {\n        const auto count = limits.per_move.empty() ? std::nullopt :\
    \ limits.per_move[i];\n        assert(count || limits.total);\n        I n = count\
    \ ? *count : *limits.total;\n        if (limits.total) n = std::min(n, *limits.total);\n\
    \        for (I rep = 0; rep < n; ++rep) {\n            auto next = dp;\n    \
    \        for (const auto& [key, cost] : dp) {\n                if (limits.total\
    \ && key.second >= *limits.total) continue;\n                auto pos = key.first;\n\
    \                for (std::size_t j = 0; j < pos.size(); ++j) pos[j] += moves[i].delta[j];\n\
    \                State dest{std::move(pos), key.second+1};\n                auto\
    \ [it, fresh] = next.emplace(dest, cost+moves[i].cost);\n                if (!fresh)\
    \ it->second = std::min(it->second, cost+moves[i].cost);\n            }\n    \
    \        dp.swap(next);\n        }\n    }\n    I best = LLONG_MAX;\n    for (const\
    \ auto& [key, cost] : dp) if (key.first == to) best = std::min(best, cost);\n\
    \    return best == LLONG_MAX ? -1 : best;\n}\n\nstatic void bounded_tests() {\n\
    \    const auto none = std::nullopt;\n    const std::vector<Move> equal{{{1},1},{{1},10}};\n\
    \    check(solve_bounded({0},{3},equal,{{1,none},none}), 21);\n    check(solve_bounded({0},{3},equal,{{1,1},none}),\
    \ -1);\n    check(solve_bounded({0},{3},equal,{{0,3},3}), 30);\n    check(solve_bounded({0},{0},equal,{{0,0},0}),\
    \ 0);\n    check(solve_bounded({0},{1},equal,{{none,none},0}), -1);\n    check(solve_bounded({0},{3},equal,{}),\
    \ 3);\n    const std::vector<Move> axes{{{1,0},1},{{0,1},2},{{1,1},7}};\n    check(solve_bounded({0,0},{1,1},axes,{{},1}),7);\n\
    \    check(solve_bounded({0,0},{1,1},axes,{{},2}),3);\n    // Only the signed\
    \ detour (+3, -1) hits 2 within the two uses available.\n    check(solve_bounded({0},{2},{{{3},0},{{-1},4},{{0},0}},{{1,1,none},2}),4);\n\
    \    check(solve_bounded({0},{2},{{{3},0},{{-1},4}},{{1,1},1}),-1);\n    // Two\
    \ unbounded signed moves force the lifted model (no finite count box).\n    auto\
    \ lift = solve_bounded({0},{4},{{{3},8},{{-1},1},{{1},0}},{{none,none,1},none});\n\
    \    check(lift,8);\n    // Large multiplicities: the answer must neither expand\
    \ copies nor overflow in 64 bits.\n    check(solve_bounded({0},{LLONG_MAX},equal,{{LLONG_MAX-1,LLONG_MAX},none}),Wide(LLONG_MAX)+9);\n\
    \    check(solve_bounded({0},{LLONG_MIN},{{{-1},1}},{{LLONG_MAX},none}),-1);\n\
    \    check(solve_bounded({0},{LLONG_MIN},{{{LLONG_MIN},7}},{{1},1}),7);\n    auto\
    \ over = solve_bounded({0,0,0},{LLONG_MAX,LLONG_MAX,LLONG_MAX},\n            \
    \                  {{{1,0,0},LLONG_MAX},{{0,1,0},LLONG_MAX},{{0,0,1},LLONG_MAX}},\n\
    \                              {{LLONG_MAX,LLONG_MAX,LLONG_MAX},none});\n    assert(over.status\
    \ == Status::overflow);\n    const auto wide = solve_bounded({1},{2},equal,{{1,2},2},Options{0,0});\n\
    \    assert(wide.status == Status::outside_budget);\n    for (int t = 0; t < 4;\
    \ ++t) {\n        bool caught = false;\n        try {\n            if (t == 0)\
    \ solve_bounded({0},{0},equal,{{1},0});\n            if (t == 1) solve_bounded({0},{0},equal,{{0,-1},0});\n\
    \            if (t == 2) solve_bounded({0},{0},equal,{{},-1});\n            if\
    \ (t == 3) solve_bounded({0},{0},{{{0},-1}},{{0},0});\n        } catch (const\
    \ std::invalid_argument&) { caught = true; }\n        assert(caught);\n    }\n\
    \    std::vector<Move> supplies(80, {{1}, 1});\n    UsageLimits stock; stock.per_move.assign(80,1);\n\
    \    supplies.push_back({{5},8}); stock.per_move.emplace_back(none);\n    auto\
    \ grid = solve_bounded({0},{100},supplies,stock);\n    assert(grid.method == Method::bounded_grid);\
    \ check(grid,112);\n    // Global cap is binding: 12 bundles and 40 singles exactly\
    \ use 52 moves.\n    stock.total = 52;\n    grid = solve_bounded({0},{100},supplies,stock);\n\
    \    assert(grid.method == Method::bounded_grid); check(grid,136);\n    std::mt19937\
    \ rng(971223);\n    for (int test = 0; test < 480; ++test) {\n        const unsigned\
    \ k = 1+rng()%3, m = 1+rng()%5;\n        Point f(k), g(k);\n        for (auto&\
    \ x : f) x = int(rng()%5)-2;\n        for (auto& x : g) x = int(rng()%9)-4;\n\
    \        std::vector<Move> mv(m);\n        UsageLimits l;\n        if (test%3)\
    \ l.total = rng()%6;\n        for (auto& x : mv) {\n            x.delta.resize(k);\
    \ x.cost = rng()%5;\n            for (auto& v : x.delta) v = int(rng()%7)-3;\n\
    \            if (l.total && rng()%3 == 0) l.per_move.push_back(none);\n      \
    \      else l.per_move.emplace_back(rng()%4);\n        }\n        check(solve_bounded(f,g,mv,l),coupon_oracle(f,g,mv,l));\n\
    \    }\n    // More than 64 usable types forces the bounded-grid path. Compare\
    \ each\n    // whole inventory with explicit coupon insertion, including a global\
    \ cap.\n    for (int t = 0; t < 18; ++t) {\n        UsageLimits l; l.total = 2+rng()%4;\n\
    \        std::vector<Move> mv;\n        for (int i = 0; i < 68; ++i) {\n     \
    \       const I x = rng()%3, y = rng()%3;\n            mv.push_back({{x, x ||\
    \ y ? y : 1}, I(rng()%7)});\n            l.per_move.emplace_back(1+rng()%2);\n\
    \        }\n        Point g{1+I(rng()%7),1+I(rng()%7)};\n        auto result =\
    \ solve_bounded({0,0},g,mv,l);\n        assert(result.method == Method::bounded_grid);\n\
    \        check(result,coupon_oracle({0,0},g,mv,l));\n    }\n    // With both +1\
    \ and -1 unlimited, close the remaining displacement\n    // analytically. This\
    \ checks the signed lifted model without guessing a box.\n    for (I goal = -4;\
    \ goal <= 4; ++goal) for (I supply = 0; supply <= 3; ++supply) {\n        const\
    \ std::vector<Move> mv{{{1},5},{{-1},2},{{3},1},{{-2},1}};\n        I best = LLONG_MAX;\n\
    \        for (I a = 0; a <= supply; ++a) for (I b = 0; b <= 2; ++b) {\n      \
    \      I rem = goal - 3*a + 2*b;\n            best = std::min(best,a+b+(rem >=\
    \ 0 ? 5*rem : -2*rem));\n        }\n        check(solve_bounded({0},{goal},mv,{{none,none,supply,2},none}),best);\n\
    \    }\n}\n\nint main() {\n    bounded_tests();\n    check(solve({}, {}, {}),\
    \ 0);\n    check(solve({5}, {7}, {}), -1);\n    check(solve({0}, {7}, {{{4},1},\
    \ {{6},2}}), -1);\n    check(solve({0}, {1}, {{{0},0}, {{1},7}, {{1},2}}), 2);\n\
    \    check(solve({0}, {1}, {{{4},0}, {{-3},0}}), 0);\n    check(solve({LLONG_MIN},\
    \ {LLONG_MAX}, {{{1},LLONG_MAX}}),\n          ((Wide(1)<<64)-1)*LLONG_MAX);\n\
    \    check(solve({0}, {LLONG_MIN}, {{{LLONG_MIN},7}}), 7);\n    auto over = solve({LLONG_MIN,LLONG_MIN},\
    \ {LLONG_MAX,LLONG_MAX},\n                      {{{1,0},LLONG_MAX}, {{0,1},LLONG_MAX}});\n\
    \    assert(over.status == Status::overflow);\n    for (int i = 0; i < 3; ++i)\
    \ {\n        bool caught = false;\n        try {\n            if (i == 0) solve({1},\
    \ {1}, {{{1},-1}});\n            if (i == 1) solve({1}, {1,2}, {});\n        \
    \    if (i == 2) solve({1}, {1}, {{{1,2},1}});\n        } catch (const std::invalid_argument&)\
    \ { caught = true; }\n        assert(caught);\n    }\n    constexpr I n = 1000000000000000000LL;\n\
    \    auto r = solve({0}, {n+1}, {{{3},2}, {{-1},1}, {{1},4}});\n    check(r, 2*((n+2)/3)+1);\n\
    \    assert(r.method == Method::residue);\n\n    // A cheapest residue representative\
    \ can overshoot, even with positive steps.\n    check(solve({0}, {11}, {{{3},0},\
    \ {{10},1}, {{1},20}}), 21);\n    r = solve({0,0}, {n,n}, {{{1,1},1}, {{1,0},2},\
    \ {{0,1},2}});\n    check(r, n);\n    assert(r.method == Method::elimination);\n\
    \    r = solve({0,0}, {n,1}, {{{1,0},4}, {{2,1},2}, {{3,1},7}, {{1,1},5}});\n\
    \    check(r, Wide(n-2)*4+2);\n    assert(r.method == Method::enumeration);\n\
    \    r = solve({0,0}, {7,6}, {{{1,0},5}, {{0,1},5}, {{1,1},1}, {{2,1},2}});\n\
    \    check(r, 7);\n    assert(r.method == Method::grid);\n    std::vector<Move>\
    \ signed_moves{{{1,-1},1}, {{0,1},1}, {{-1,0},0}, {{1,1},5}};\n    r = solve({0,0},\
    \ {n,0}, signed_moves);\n    check(r, Wide(n)*2);\n    assert(r.method == Method::doubling);\n\
    \    assert(solve({0,0}, {n,0}, signed_moves, {100,128}).status == Status::outside_budget);\n\
    \    assert(solve({0,0}, {n,0}, signed_moves, {0,1u<<20}).status == Status::outside_budget);\n\
    \n    // The first move disappears, making the second axis monotone too.\n   \
    \ check(solve({0,0}, {2,1}, {{{3,-1},0}, {{1,2},0}, {{1,0},1}, {{0,1},3}}), 5);\n\
    \    std::vector<Move> axes;\n    for (int i = 0; i < 20; ++i) {\n        Point\
    \ v(20);\n        v[i] = 1;\n        axes.push_back({v,1});\n        v[i] = -1;\n\
    \        axes.push_back({v,0});\n    }\n    r = solve(Point(20), Point(20,n),\
    \ axes);\n    check(r, Wide(20)*n);\n    assert(r.method == Method::independent_axes);\n\
    \n    // Every step costs at least its x increment. (10,10) attains the bound.\n\
    \    std::vector<Move> dense;\n    dense.reserve(200000);\n    for (int i = 0;\
    \ i < 200000; ++i) {\n        I x = i%21-10, y = i/21%21-10;\n        dense.push_back({{x,y},\
    \ x == 10 && y == 10 ? 10 : 15});\n    }\n    r = solve({0,0}, {n,n}, dense);\n\
    \    check(r, n);\n    assert(r.method == Method::doubling);\n\n    std::mt19937\
    \ rng(20261221);\n    for (int t = 0; t < 2200; ++t) {\n        int x = rng()%13,\
    \ y = rng()%11, m = 1+rng()%8;\n        bool line = t%3 == 0, positive = t%4 ==\
    \ 0;\n        if (line) y = 0;\n        std::vector<Move> moves;\n        auto\
    \ delta = [&]() { return positive ? int(rng()%3) : int(rng()%5)-2; };\n      \
    \  for (int i = 0; i < m; ++i)\n            moves.push_back({{delta(),line ? 0\
    \ : delta()}, I(rng()%8)});\n        I expected = brute(x,y,moves);\n        check(solve({0,0},\
    \ {x,y}, moves), expected);\n        for (auto& e : moves) { e.delta[0] *= -7;\
    \ e.delta[1] *= 11; }\n        check(solve({12,-1}, {12-7*x,11*y-1}, moves), expected);\n\
    \    }\n}\n"
  code: "#include \"../fast/optimization/VectorShortestPath.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <functional>\n#include <queue>\n#include <map>\n\
    #include <random>\n#include <tuple>\n\nusing namespace eez::fast::vector_shortest_path;\n\
    using I = long long;\n\n// Independent shortest paths on a box. For steps in [-2,2]^2\
    \ the\n// Steinitz ordering stays within 8 of the straight line to the target.\n\
    static I brute(int x, int y, const std::vector<Move>& moves) {\n    constexpr\
    \ int l = 8;\n    int w = x+2*l+1, h = y+2*l+1;\n    std::vector<I> d(w*h, LLONG_MAX);\n\
    \    using Entry = std::tuple<I,int,int>;\n    std::priority_queue<Entry, std::vector<Entry>,\
    \ std::greater<Entry>> q;\n    d[l*w+l] = 0;\n    q.emplace(0,l,l);\n    while\
    \ (!q.empty()) {\n        auto [c,i,j] = q.top();\n        q.pop();\n        if\
    \ (d[j*w+i] != c) continue;\n        if (i == x+l && j == y+l) return c;\n   \
    \     for (const auto& e : moves) {\n            int a = i + int(e.delta[0]),\
    \ b = j + int(e.delta[1]);\n            if (a < 0 || a >= w || b < 0 || b >= h)\
    \ continue;\n            if (d[b*w+a] > c+e.cost) {\n                d[b*w+a]\
    \ = c+e.cost;\n                q.emplace(c+e.cost,a,b);\n            }\n     \
    \   }\n    }\n    return -1;\n}\n\nstatic void check(Result r, Wide expected)\
    \ {\n    if (expected < 0) assert(r.status == Status::unreachable);\n    else\
    \ assert(r.status == Status::optimal && r.cost == expected);\n}\n\n// Independent\
    \ small-inventory oracle: introduce each available copy separately.\n// It keeps\
    \ signed intermediate positions (also beyond the destination).\nstatic I coupon_oracle(const\
    \ Point& from, const Point& to, const std::vector<Move>& moves,\n            \
    \           const UsageLimits& limits) {\n    using State = std::pair<Point,int>;\n\
    \    std::map<State, I> dp{{{from, 0}, 0}};\n    for (std::size_t i = 0; i < moves.size();\
    \ ++i) {\n        const auto count = limits.per_move.empty() ? std::nullopt :\
    \ limits.per_move[i];\n        assert(count || limits.total);\n        I n = count\
    \ ? *count : *limits.total;\n        if (limits.total) n = std::min(n, *limits.total);\n\
    \        for (I rep = 0; rep < n; ++rep) {\n            auto next = dp;\n    \
    \        for (const auto& [key, cost] : dp) {\n                if (limits.total\
    \ && key.second >= *limits.total) continue;\n                auto pos = key.first;\n\
    \                for (std::size_t j = 0; j < pos.size(); ++j) pos[j] += moves[i].delta[j];\n\
    \                State dest{std::move(pos), key.second+1};\n                auto\
    \ [it, fresh] = next.emplace(dest, cost+moves[i].cost);\n                if (!fresh)\
    \ it->second = std::min(it->second, cost+moves[i].cost);\n            }\n    \
    \        dp.swap(next);\n        }\n    }\n    I best = LLONG_MAX;\n    for (const\
    \ auto& [key, cost] : dp) if (key.first == to) best = std::min(best, cost);\n\
    \    return best == LLONG_MAX ? -1 : best;\n}\n\nstatic void bounded_tests() {\n\
    \    const auto none = std::nullopt;\n    const std::vector<Move> equal{{{1},1},{{1},10}};\n\
    \    check(solve_bounded({0},{3},equal,{{1,none},none}), 21);\n    check(solve_bounded({0},{3},equal,{{1,1},none}),\
    \ -1);\n    check(solve_bounded({0},{3},equal,{{0,3},3}), 30);\n    check(solve_bounded({0},{0},equal,{{0,0},0}),\
    \ 0);\n    check(solve_bounded({0},{1},equal,{{none,none},0}), -1);\n    check(solve_bounded({0},{3},equal,{}),\
    \ 3);\n    const std::vector<Move> axes{{{1,0},1},{{0,1},2},{{1,1},7}};\n    check(solve_bounded({0,0},{1,1},axes,{{},1}),7);\n\
    \    check(solve_bounded({0,0},{1,1},axes,{{},2}),3);\n    // Only the signed\
    \ detour (+3, -1) hits 2 within the two uses available.\n    check(solve_bounded({0},{2},{{{3},0},{{-1},4},{{0},0}},{{1,1,none},2}),4);\n\
    \    check(solve_bounded({0},{2},{{{3},0},{{-1},4}},{{1,1},1}),-1);\n    // Two\
    \ unbounded signed moves force the lifted model (no finite count box).\n    auto\
    \ lift = solve_bounded({0},{4},{{{3},8},{{-1},1},{{1},0}},{{none,none,1},none});\n\
    \    check(lift,8);\n    // Large multiplicities: the answer must neither expand\
    \ copies nor overflow in 64 bits.\n    check(solve_bounded({0},{LLONG_MAX},equal,{{LLONG_MAX-1,LLONG_MAX},none}),Wide(LLONG_MAX)+9);\n\
    \    check(solve_bounded({0},{LLONG_MIN},{{{-1},1}},{{LLONG_MAX},none}),-1);\n\
    \    check(solve_bounded({0},{LLONG_MIN},{{{LLONG_MIN},7}},{{1},1}),7);\n    auto\
    \ over = solve_bounded({0,0,0},{LLONG_MAX,LLONG_MAX,LLONG_MAX},\n            \
    \                  {{{1,0,0},LLONG_MAX},{{0,1,0},LLONG_MAX},{{0,0,1},LLONG_MAX}},\n\
    \                              {{LLONG_MAX,LLONG_MAX,LLONG_MAX},none});\n    assert(over.status\
    \ == Status::overflow);\n    const auto wide = solve_bounded({1},{2},equal,{{1,2},2},Options{0,0});\n\
    \    assert(wide.status == Status::outside_budget);\n    for (int t = 0; t < 4;\
    \ ++t) {\n        bool caught = false;\n        try {\n            if (t == 0)\
    \ solve_bounded({0},{0},equal,{{1},0});\n            if (t == 1) solve_bounded({0},{0},equal,{{0,-1},0});\n\
    \            if (t == 2) solve_bounded({0},{0},equal,{{},-1});\n            if\
    \ (t == 3) solve_bounded({0},{0},{{{0},-1}},{{0},0});\n        } catch (const\
    \ std::invalid_argument&) { caught = true; }\n        assert(caught);\n    }\n\
    \    std::vector<Move> supplies(80, {{1}, 1});\n    UsageLimits stock; stock.per_move.assign(80,1);\n\
    \    supplies.push_back({{5},8}); stock.per_move.emplace_back(none);\n    auto\
    \ grid = solve_bounded({0},{100},supplies,stock);\n    assert(grid.method == Method::bounded_grid);\
    \ check(grid,112);\n    // Global cap is binding: 12 bundles and 40 singles exactly\
    \ use 52 moves.\n    stock.total = 52;\n    grid = solve_bounded({0},{100},supplies,stock);\n\
    \    assert(grid.method == Method::bounded_grid); check(grid,136);\n    std::mt19937\
    \ rng(971223);\n    for (int test = 0; test < 480; ++test) {\n        const unsigned\
    \ k = 1+rng()%3, m = 1+rng()%5;\n        Point f(k), g(k);\n        for (auto&\
    \ x : f) x = int(rng()%5)-2;\n        for (auto& x : g) x = int(rng()%9)-4;\n\
    \        std::vector<Move> mv(m);\n        UsageLimits l;\n        if (test%3)\
    \ l.total = rng()%6;\n        for (auto& x : mv) {\n            x.delta.resize(k);\
    \ x.cost = rng()%5;\n            for (auto& v : x.delta) v = int(rng()%7)-3;\n\
    \            if (l.total && rng()%3 == 0) l.per_move.push_back(none);\n      \
    \      else l.per_move.emplace_back(rng()%4);\n        }\n        check(solve_bounded(f,g,mv,l),coupon_oracle(f,g,mv,l));\n\
    \    }\n    // More than 64 usable types forces the bounded-grid path. Compare\
    \ each\n    // whole inventory with explicit coupon insertion, including a global\
    \ cap.\n    for (int t = 0; t < 18; ++t) {\n        UsageLimits l; l.total = 2+rng()%4;\n\
    \        std::vector<Move> mv;\n        for (int i = 0; i < 68; ++i) {\n     \
    \       const I x = rng()%3, y = rng()%3;\n            mv.push_back({{x, x ||\
    \ y ? y : 1}, I(rng()%7)});\n            l.per_move.emplace_back(1+rng()%2);\n\
    \        }\n        Point g{1+I(rng()%7),1+I(rng()%7)};\n        auto result =\
    \ solve_bounded({0,0},g,mv,l);\n        assert(result.method == Method::bounded_grid);\n\
    \        check(result,coupon_oracle({0,0},g,mv,l));\n    }\n    // With both +1\
    \ and -1 unlimited, close the remaining displacement\n    // analytically. This\
    \ checks the signed lifted model without guessing a box.\n    for (I goal = -4;\
    \ goal <= 4; ++goal) for (I supply = 0; supply <= 3; ++supply) {\n        const\
    \ std::vector<Move> mv{{{1},5},{{-1},2},{{3},1},{{-2},1}};\n        I best = LLONG_MAX;\n\
    \        for (I a = 0; a <= supply; ++a) for (I b = 0; b <= 2; ++b) {\n      \
    \      I rem = goal - 3*a + 2*b;\n            best = std::min(best,a+b+(rem >=\
    \ 0 ? 5*rem : -2*rem));\n        }\n        check(solve_bounded({0},{goal},mv,{{none,none,supply,2},none}),best);\n\
    \    }\n}\n\nint main() {\n    bounded_tests();\n    check(solve({}, {}, {}),\
    \ 0);\n    check(solve({5}, {7}, {}), -1);\n    check(solve({0}, {7}, {{{4},1},\
    \ {{6},2}}), -1);\n    check(solve({0}, {1}, {{{0},0}, {{1},7}, {{1},2}}), 2);\n\
    \    check(solve({0}, {1}, {{{4},0}, {{-3},0}}), 0);\n    check(solve({LLONG_MIN},\
    \ {LLONG_MAX}, {{{1},LLONG_MAX}}),\n          ((Wide(1)<<64)-1)*LLONG_MAX);\n\
    \    check(solve({0}, {LLONG_MIN}, {{{LLONG_MIN},7}}), 7);\n    auto over = solve({LLONG_MIN,LLONG_MIN},\
    \ {LLONG_MAX,LLONG_MAX},\n                      {{{1,0},LLONG_MAX}, {{0,1},LLONG_MAX}});\n\
    \    assert(over.status == Status::overflow);\n    for (int i = 0; i < 3; ++i)\
    \ {\n        bool caught = false;\n        try {\n            if (i == 0) solve({1},\
    \ {1}, {{{1},-1}});\n            if (i == 1) solve({1}, {1,2}, {});\n        \
    \    if (i == 2) solve({1}, {1}, {{{1,2},1}});\n        } catch (const std::invalid_argument&)\
    \ { caught = true; }\n        assert(caught);\n    }\n    constexpr I n = 1000000000000000000LL;\n\
    \    auto r = solve({0}, {n+1}, {{{3},2}, {{-1},1}, {{1},4}});\n    check(r, 2*((n+2)/3)+1);\n\
    \    assert(r.method == Method::residue);\n\n    // A cheapest residue representative\
    \ can overshoot, even with positive steps.\n    check(solve({0}, {11}, {{{3},0},\
    \ {{10},1}, {{1},20}}), 21);\n    r = solve({0,0}, {n,n}, {{{1,1},1}, {{1,0},2},\
    \ {{0,1},2}});\n    check(r, n);\n    assert(r.method == Method::elimination);\n\
    \    r = solve({0,0}, {n,1}, {{{1,0},4}, {{2,1},2}, {{3,1},7}, {{1,1},5}});\n\
    \    check(r, Wide(n-2)*4+2);\n    assert(r.method == Method::enumeration);\n\
    \    r = solve({0,0}, {7,6}, {{{1,0},5}, {{0,1},5}, {{1,1},1}, {{2,1},2}});\n\
    \    check(r, 7);\n    assert(r.method == Method::grid);\n    std::vector<Move>\
    \ signed_moves{{{1,-1},1}, {{0,1},1}, {{-1,0},0}, {{1,1},5}};\n    r = solve({0,0},\
    \ {n,0}, signed_moves);\n    check(r, Wide(n)*2);\n    assert(r.method == Method::doubling);\n\
    \    assert(solve({0,0}, {n,0}, signed_moves, {100,128}).status == Status::outside_budget);\n\
    \    assert(solve({0,0}, {n,0}, signed_moves, {0,1u<<20}).status == Status::outside_budget);\n\
    \n    // The first move disappears, making the second axis monotone too.\n   \
    \ check(solve({0,0}, {2,1}, {{{3,-1},0}, {{1,2},0}, {{1,0},1}, {{0,1},3}}), 5);\n\
    \    std::vector<Move> axes;\n    for (int i = 0; i < 20; ++i) {\n        Point\
    \ v(20);\n        v[i] = 1;\n        axes.push_back({v,1});\n        v[i] = -1;\n\
    \        axes.push_back({v,0});\n    }\n    r = solve(Point(20), Point(20,n),\
    \ axes);\n    check(r, Wide(20)*n);\n    assert(r.method == Method::independent_axes);\n\
    \n    // Every step costs at least its x increment. (10,10) attains the bound.\n\
    \    std::vector<Move> dense;\n    dense.reserve(200000);\n    for (int i = 0;\
    \ i < 200000; ++i) {\n        I x = i%21-10, y = i/21%21-10;\n        dense.push_back({{x,y},\
    \ x == 10 && y == 10 ? 10 : 15});\n    }\n    r = solve({0,0}, {n,n}, dense);\n\
    \    check(r, n);\n    assert(r.method == Method::doubling);\n\n    std::mt19937\
    \ rng(20261221);\n    for (int t = 0; t < 2200; ++t) {\n        int x = rng()%13,\
    \ y = rng()%11, m = 1+rng()%8;\n        bool line = t%3 == 0, positive = t%4 ==\
    \ 0;\n        if (line) y = 0;\n        std::vector<Move> moves;\n        auto\
    \ delta = [&]() { return positive ? int(rng()%3) : int(rng()%5)-2; };\n      \
    \  for (int i = 0; i < m; ++i)\n            moves.push_back({{delta(),line ? 0\
    \ : delta()}, I(rng()%8)});\n        I expected = brute(x,y,moves);\n        check(solve({0,0},\
    \ {x,y}, moves), expected);\n        for (auto& e : moves) { e.delta[0] *= -7;\
    \ e.delta[1] *= 11; }\n        check(solve({12,-1}, {12-7*x,11*y-1}, moves), expected);\n\
    \    }\n}\n"
  dependsOn:
  - fast/optimization/VectorShortestPath.hpp
  isVerificationFile: false
  path: tests/vector_shortest_path.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:08:32+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/vector_shortest_path.cpp
layout: document
redirect_from:
- /library/tests/vector_shortest_path.cpp
- /library/tests/vector_shortest_path.cpp.html
title: tests/vector_shortest_path.cpp
---

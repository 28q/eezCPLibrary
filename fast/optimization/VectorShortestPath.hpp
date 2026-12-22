#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/VectorShortestPath.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/VectorShortestPath.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::vector_shortest_path {

using Point = std::vector<long long>;
using Wide = __int128_t;
struct Move { Point delta; long long cost; };
enum class Method { trivial, independent_axes, elimination, enumeration, grid, residue, doubling, none, bounded_grid };
struct UsageLimits {
    std::vector<std::optional<long long>> per_move = {}; // empty, or one entry per input move
    std::optional<long long> total = std::nullopt;        // all limits are inclusive
};
enum class Status { optimal, unreachable, outside_budget, overflow };
struct Result {
    Status status;
    Wide cost; // valid only for optimal
    Method method;
};
struct Options {
    std::uint64_t work_limit = 500000000;
    std::size_t memory_bytes = 128u << 20; // estimated solver scratch, excluding input/normalization
};

namespace detail {
using U = __uint128_t;
using Vec = std::vector<Wide>;
using Size = std::size_t;
struct Step { Vec v; Wide c; };
constexpr U inf = ~U(0), large = U(1) << 127;
inline U plus_cost(U a, U b) {
    if (a == inf || b == inf) return inf;
    if (a >= large || b >= large) return large;
    return std::min(large, a + b);
}
inline Result answer(U d, Method m) {
    if (d == inf) return {Status::unreachable, 0, m};
    if (d >= large) return {Status::overflow, 0, m};
    return {Status::optimal, Wide(d), m};
}
constexpr Result skip{Status::outside_budget, 0, Method::none};
inline Wide mag(Wide a) { return a < 0 ? -a : a; }
inline Wide gcd(Wide a, Wide b) {
    while (b) { Wide r = a % b; a = b; b = r; }
    return a;
}
inline Wide floor_div(Wide a, Wide b) { return a / b - (a % b < 0); }
inline int bits(Wide a) {
    int n = 0;
    while (a) { a >>= 1; ++n; }
    return n;
}

// Track all integer solutions as x + sum t_i * basis[i]. Unimodular
// column operations consume one parameter per independent equation.
struct TooWide {};
inline Wide combine(Wide a, Wide x, Wide b, Wide y) {
    Wide p, q, z;
    if (__builtin_mul_overflow(a, x, &p) || __builtin_mul_overflow(b, y, &q) ||
        __builtin_add_overflow(p, q, &z) || z == std::numeric_limits<Wide>::min())
        throw TooWide{};
    return z;
}
inline Result eliminate(const Vec& b, const std::vector<Step>& a) {
    constexpr Method method = Method::elimination;
    const Size m = a.size();
    Vec x(m);
    std::vector<Vec> basis(m, Vec(m));
    for (Size i = 0; i < m; ++i) basis[i][i] = 1;
    for (Size j = 0; j < b.size(); ++j) {
        auto dot = [&](const Vec& u) {
            Wide z = 0;
            for (Size i = 0; i < m; ++i) z = combine(1, z, a[i].v[j], u[i]);
            return z;
        };
        Wide rhs = combine(1, b[j], -1, dot(x));
        Wide g = basis.empty() ? 0 : dot(basis[0]);
        for (Size i = 1; i < basis.size(); ++i) {
            Wide h = dot(basis[i]);
            if (!h) continue;
            Wide r = mag(g), s = mag(h), u = 1, v = 0, p = 0, q = 1;
            while (s) {
                Wide t = r / s;
                r %= s;
                std::swap(r, s);
                u = combine(1, u, -t, p);
                v = combine(1, v, -t, q);
                std::swap(u, p);
                std::swap(v, q);
            }
            if (g < 0) u = -u;
            if (h < 0) v = -v;
            for (Size l = 0; l < m; ++l) {
                Wide y = basis[0][l], z = basis[i][l];
                basis[0][l] = combine(u, y, v, z);
                basis[i][l] = combine(-h / r, y, g / r, z);
            }
            g = r;
        }
        if (!g && !rhs) continue;
        if (!g || rhs % g) return answer(inf, method);
        for (Size i = 0; i < m; ++i)
            x[i] = combine(1, x[i], rhs / g, basis[0][i]);
        std::swap(basis.front(), basis.back());
        basis.pop_back();
    }
    if (basis.size() > 1) return skip;
    Vec slope = basis.empty() ? Vec(m) : basis.front();
    Wide lo = -std::numeric_limits<Wide>::max(), hi = -lo;
    for (Size i = 0; i < m; ++i) {
        if (slope[i] > 0) lo = std::max(lo, -floor_div(x[i], slope[i]));
        else if (slope[i] < 0) hi = std::min(hi, floor_div(x[i], -slope[i]));
        else if (x[i] < 0) return answer(inf, method);
    }
    if (lo > hi) return answer(inf, method);
    auto value = [&](Wide t) {
        U sum = 0;
        for (Size i = 0; i < m; ++i) {
            if (!a[i].c) continue;
            Wide n = combine(1, x[i], slope[i], t);
            if (U(n) > (large - 1) / U(a[i].c)) return large;
            sum = plus_cost(sum, U(n) * U(a[i].c));
        }
        return sum;
    };
    // On a half-line the finite endpoint suffices (costs are nonnegative).
    bool pos = false, neg = false;
    for (Wide s : slope) { pos |= s > 0; neg |= s < 0; }
    if (!pos && !neg) return answer(value(0), method);
    if (!pos || !neg) return answer(value(pos ? lo : hi), method);
    return answer(std::min(value(lo), value(hi)), method);
}

// Each move sweeps its valid source rectangle in increasing index order.
inline U grid(const Vec& b, const std::vector<Step>& a, Size cells) {
    const Size k = b.size();
    std::vector<U> dp(cells, inf);
    dp[0] = 0;
    std::vector<Size> stride(k, 1);
    for (Size j = 1; j < k; ++j) stride[j] = stride[j-1] * Size(b[j-1]+1);
    for (const auto& e : a) {
        Size shift = 0;
        for (Size j = 0; j < k; ++j) shift += stride[j] * Size(e.v[j]);
        auto sweep = [&](auto&& self, Size j, Size idx) -> void {
            const Size count = Size(b[j] - e.v[j] + 1);
            for (Size i = 0; i < count; ++i, idx += stride[j]) {
                if (j) self(self, j-1, idx);
                else if (dp[idx] != inf)
                    dp[idx+shift] = std::min(dp[idx+shift], plus_cost(dp[idx], U(e.c)));
            }
        };
        sweep(sweep, k-1, 0);
    }
    return dp.back();
}

// For anchor (d,p), edge r -> (r+v) mod d has nonnegative integer
// weight c + floor(r*p/d) - floor((r+v)*p/d). The potentials telescope.
inline Result residue(Wide b, const std::vector<Step>& a, Wide d, Wide p) {
    using Label = std::pair<U, Wide>; // reduced cost, then number of moves
    using Entry = std::pair<Label, Size>;
    std::vector<Label> dist(Size(d), {inf, 0});
    std::vector<Wide> displacement(Size(d), 0);
    std::set<Entry> queue;
    dist[0] = {0, 0};
    queue.insert({dist[0], 0});
    while (!queue.empty()) {
        auto [key, r] = *queue.begin();
        queue.erase(queue.begin());
        if (Wide(r) == b % d) {
            if (displacement[r] > b) return skip;
            return answer(plus_cost(key.first, U(b)*U(p)/U(d)), Method::residue);
        }
        for (const auto& e : a) {
            Wide x = Wide(r) + e.v[0];
            Size s = Size((x % d + d) % d);
            Wide w = e.c + Wide(r)*p/d - floor_div(x*p, d);
            Label cand{plus_cost(key.first, U(w)), key.second+1};
            if (cand >= dist[s]) continue;
            queue.erase({dist[s], s});
            dist[s] = cand;
            displacement[s] = displacement[r] + e.v[0];
            queue.insert({cand, s});
        }
    }
    return answer(inf, Method::residue);
}

// Enumerate bounded multiplicities, leaving the most expensive loop
// (possibly the only unbounded one) to a single exact division.
inline U enumerate(Vec rem, const std::vector<Step>& a, const Vec& cap, Size last,
                   Wide total = -1) {
    Size pivot = 0;
    while (!a[last].v[pivot]) ++pivot;
    U best = inf;
    auto dfs = [&](auto&& self, Size i, U cost, Wide remaining) -> void {
        if (cost >= best) return;
        if (i == last) ++i;
        if (i == a.size()) {
            Wide x = rem[pivot] / a[last].v[pivot];
            if (x < 0 || x > cap[last] || (remaining >= 0 && x > remaining)) return;
            for (Size j = 0; j < rem.size(); ++j)
                if (combine(1, rem[j], -x, a[last].v[j])) return;
            U c = U(a[last].c);
            U extra = c && U(x) > (large-1)/c ? large : U(x)*c;
            best = std::min(best, plus_cost(cost, extra));
            return;
        }
        const Wide hi = remaining < 0 ? cap[i] : std::min(cap[i], remaining);
        for (Wide n = 0; ; ++n) {
            self(self, i+1, cost, remaining < 0 ? remaining : remaining-n);
            if (n == hi) break;
            cost = plus_cost(cost, U(a[i].c));
            for (Size j = 0; j < rem.size(); ++j)
                rem[j] = combine(1, rem[j], -1, a[i].v[j]);
        }
        for (Size j = 0; j < rem.size(); ++j)
            rem[j] = combine(1, rem[j], hi, a[i].v[j]);
    };
    dfs(dfs, 0, 0, total);
    return best;
}

// At depth h keep a box around b/2^h. A balanced split of a padded
// multiset deviates from half its sum by <= (k+1)*(max-min)/4 per row.
inline U doubling(const Vec& b, const std::vector<Step>& a, const Vec& radius,
                  const Vec& width, Size cells, int height) {
    const Size k = b.size();
    std::vector<Size> stride(k, 1);
    for (Size j = 1; j < k; ++j) stride[j] = stride[j-1]*Size(width[j-1]);
    auto origin = [&](int h) {
        Vec low(k);
        for (Size j = 0; j < k; ++j) {
            if (width[j] == 2*radius[j]+1)
                low[j] = (h >= 64 ? 0 : b[j] >> h) - radius[j];
        }
        return low;
    };
    Vec low = origin(height);
    std::vector<U> dp(cells, inf), next(cells);
    auto index = [&](const Vec& v) {
        Size idx = 0;
        for (Size j = 0; j < k; ++j) {
            Wide x = v[j] - low[j];
            if (x < 0 || x >= width[j]) return cells;
            idx += Size(x)*stride[j];
        }
        return idx;
    };
    dp[index(Vec(k))] = 0;
    for (const auto& e : a) {
        Size i = index(e.v);
        if (i < cells) dp[i] = std::min(dp[i], U(e.c));
    }
    std::vector<int> left(k), right(k);
    for (int h = height-1; h >= 0; --h) {
        Vec dest = origin(h);
        std::fill(next.begin(), next.end(), inf);
        Size first = 0, end = cells;
        if (h == 0) {
            low.swap(dest);
            first = index(b);
            low.swap(dest);
            end = first+1;
        }
        for (Size t = first; t < end; ++t) {
            // A valid split has digit sums s[j]. Its flat indices sum to total.
            Size total = 0, q = t;
            bool ok = true;
            for (Size j = 0; j < k; ++j) {
                int w = int(width[j]);
                Wide s = dest[j] - 2*low[j] + Wide(q % w);
                if (s < 0 || s > 2*(w-1)) { ok = false; break; }
                q /= w;
                total += Size(s) * stride[j];
                left[j] = std::max(0, int(s)-w+1);
                right[j] = std::min(w-1, int(s));
            }
            if (!ok) continue;
            U best = inf;
            auto visit = [&](auto&& self, Size j, Size base) -> void {
                Size start = base + stride[j]*left[j];
                Size stop = std::min(base + stride[j]*right[j], total/2);
                if (j) {
                    for (Size i = start; i <= stop; i += stride[j]) self(self, j-1, i);
                } else {
                    for (Size i = start; i <= stop; ++i) {
                        if (dp[i] == inf || dp[total-i] == inf) continue;
                        best = std::min(best, plus_cost(dp[i], dp[total-i]));
                    }
                }
            };
            visit(visit, k-1, 0);
            next[t] = best;
        }
        dp.swap(next);
        low.swap(dest);
    }
    return dp[index(b)];
}

inline Result dispatch(const Vec& b, const std::vector<Step>& a, const Options& opt) {
    const Size k = b.size(), m = a.size();
    Vec mn(k), mx(k);
    for (const auto& e : a) for (Size j = 0; j < k; ++j) {
        mn[j] = std::min(mn[j], e.v[j]);
        mx[j] = std::max(mx[j], e.v[j]);
    }
    Vec cap(m, std::numeric_limits<Wide>::max()), radius(k), width(k);
    Wide sum = 0, max_b = 0, d = 0, p = 0;
    bool monotone = true;
    long double grid_size = 1, box_size = 1, pairs = 1;
    for (Size j = 0; j < k; ++j) {
        sum += b[j];
        max_b = std::max(max_b, b[j]);
        radius[j] = ((Wide(k)+1)*(mx[j]-mn[j])+1)/2;
        // With three fractional choices, t*(1-t/3) <= 2/3.
        if (k == 2) radius[j] = (4*(mx[j]-mn[j])+2)/3;
        width[j] = 2*radius[j]+1;
        if (!mn[j]) {
            width[j] = std::min(width[j], b[j]+1);
            for (Size i = 0; i < m; ++i)
                if (a[i].v[j]) cap[i] = std::min(cap[i], b[j]/a[i].v[j]);
        } else monotone = false;
        grid_size *= b[j]+1;
        box_size *= width[j];
        // The w largest coefficients of (1+x+...+x^(w-1))^2
        // sum to w^2 - floor(w^2/4).
        long double w = width[j];
        pairs *= w*w - (width[j]/2)*static_cast<long double>((width[j]+1)/2);
    }
    if (k == 1) for (const auto& e : a) {
        Wide v = e.v[0];
        if (v > 0 && (!d || e.c*d < p*v || (e.c*d == p*v && v < d))) {
            d = v;
            p = e.c;
        }
    }
    if (d && b[0] % d == 0) return answer(U(b[0]/d)*U(p), Method::residue);

    struct Plan { long double work; Method method; };
    std::vector<Plan> plans;
    auto offer = [&](Method method, long double work, long double bytes) {
        if (work <= opt.work_limit && bytes <= opt.memory_bytes)
            plans.push_back({work, method});
    };
    const long double n = m;
    if (m <= k+1) offer(Method::elimination, n*m*k, 16*n*(n+8));
    Size last = Size(std::max_element(cap.begin(), cap.end())-cap.begin());
    if (m <= 64) {
        long double loops = 1;
        for (Size i = 0; i < m; ++i) if (i != last) loops *= U(cap[i])+1;
        offer(Method::enumeration, loops*k*m, 16.L*k + 128*n);
    }
    if (monotone)
        offer(Method::grid, grid_size*k*m, 16*grid_size+8.L*k);
    if (d) offer(Method::residue, n*d*bits(d), 192.L*d);

    int height = bits(sum);
    if (!monotone && box_size <= opt.memory_bytes) {
        // Append max_b unit-sized return steps and apply Steinitz.
        // Between returns the walk cannot repeat a point in a shortest optimum.
        height = bits(max_b+1);
        for (Size j = 0; j < k; ++j)
            height += bits(2*Wide(k)*std::max(mx[j], -mn[j])+1);
    }
    if (box_size <= std::numeric_limits<int>::max()/2)
        offer(Method::doubling, ((pairs+box_size)/2 + k*box_size)*height + n*k,
              32*box_size + 128.L*k);

    std::sort(plans.begin(), plans.end(), [](Plan x, Plan y) { return x.work < y.work; });
    for (const auto& plan : plans) {
        Method alg = plan.method;
        try {
            if (alg == Method::grid) return answer(grid(b, a, Size(grid_size)), alg);
            if (alg == Method::doubling)
                return answer(doubling(b, a, radius, width, Size(box_size), height), alg);
            if (alg == Method::enumeration) return answer(enumerate(b, a, cap, last), alg);
            Result r = alg == Method::elimination ? eliminate(b, a) : residue(b[0], a, d, p);
            if (r.status != Status::outside_budget) return r;
        } catch (TooWide&) {
            // An intermediate failed to fit. Another solver may still certify the answer.
        }
    }
    return skip;
}
} // namespace detail

inline Result solve(const Point& from, const Point& to, const std::vector<Move>& moves,
                    Options opt = {}) {
    using namespace detail;
    const Size k = from.size();
    if (to.size() != k) throw std::invalid_argument("point dimension");
    for (const auto& e : moves)
        if (e.delta.size() != k || e.cost < 0) throw std::invalid_argument("invalid move");
    if (from == to) return answer(0, Method::trivial);
    Vec goal(k), sign(k), g(k);
    std::vector<Size> backwards(k), pending;
    std::vector<bool> removed(moves.size());
    for (Size j = 0; j < k; ++j) {
        sign[j] = from[j] > to[j] ? -1 : 1;
        goal[j] = mag(Wide(to[j])-from[j]);
        for (const auto& e : moves) backwards[j] += sign[j]*e.delta[j] < 0;
        if (!backwards[j]) pending.push_back(j);
    }
    // Removing a move can make a previously signed axis monotone.
    while (!pending.empty()) {
        Size j = pending.back();
        pending.pop_back();
        for (Size i = 0; i < moves.size(); ++i) {
            const auto& v = moves[i].delta;
            if (removed[i] || sign[j]*v[j] <= goal[j]) continue;
            removed[i] = true;
            for (Size l = 0; l < k; ++l)
                if (sign[l]*v[l] < 0 && !--backwards[l]) pending.push_back(l);
        }
    }
    std::vector<Step> a;
    for (Size i = 0; i < moves.size(); ++i) if (!removed[i]) {
        Vec v(k);
        bool nonzero = false;
        for (Size j = 0; j < k; ++j) {
            v[j] = sign[j]*moves[i].delta[j];
            nonzero |= v[j] != 0;
            g[j] = gcd(g[j], mag(v[j]));
        }
        if (nonzero) a.push_back({std::move(v), moves[i].cost});
    }
    Vec b;
    for (Size j = 0; j < k; ++j) {
        if (!g[j] ? goal[j] != 0 : goal[j] % g[j] != 0)
            return answer(inf, Method::trivial);
        if (!g[j]) continue;
        b.push_back(goal[j]/g[j]);
        bool positive = false;
        for (auto& e : a) {
            e.v[b.size()-1] = e.v[j]/g[j];
            positive |= e.v[b.size()-1] > 0;
        }
        if (!positive && goal[j]) return answer(inf, Method::trivial);
    }
    for (auto& e : a) e.v.resize(b.size());
    std::sort(a.begin(), a.end(), [](const Step& x, const Step& y) {
        return x.v != y.v ? x.v < y.v : x.c < y.c;
    });
    a.erase(std::unique(a.begin(), a.end(), [](const Step& x, const Step& y) {
        return x.v == y.v;
    }), a.end());
    // A Cartesian product of independent one-dimensional problems.
    if (b.size() > 1) {
        std::vector<std::vector<Step>> groups(b.size());
        for (const auto& e : a) {
            Size axis = b.size();
            for (Size j = 0; j < b.size(); ++j) if (e.v[j]) {
                if (axis != b.size()) return dispatch(b, a, opt);
                axis = j;
            }
            groups[axis].push_back({{e.v[axis]}, e.c});
        }
        U sum = 0;
        for (Size j = 0; j < b.size(); ++j) if (b[j]) {
            Result r = dispatch({b[j]}, groups[j], opt);
            if (r.status == Status::outside_budget) return dispatch(b, a, opt);
            if (r.status == Status::unreachable) return answer(inf, Method::independent_axes);
            sum = plus_cost(sum, r.status == Status::overflow ? large : U(r.cost));
        }
        return answer(sum, Method::independent_axes);
    }
    return dispatch(b, a, opt);
}

namespace detail {

// Coordinatewise monotone moves. Keep the number of real moves as another
// grid axis only when its upper bound is tighter than the target's 1-norm.
inline Result bounded_grid(const Vec& b, const std::vector<Step>& a, const Vec& caps,
                           Wide total, Options opt, long double cheaper_than) {
    const Size k = b.size();
    Wide sum = 0;
    for (Wide t : b) sum += t;
    const bool track = total >= 0 && total < sum;
    const Size dim = k + Size(track);
    const Size cell_limit = opt.memory_bytes / sizeof(U);
    std::vector<Size> width(dim), stride(dim);
    Size cells = 1;
    for (Size j = 0; j < dim; ++j) {
        const Wide w = (j == k ? total : b[j]) + 1;
        if (U(w) > cell_limit / cells) return skip;
        width[j] = Size(w); stride[j] = cells; cells *= width[j];
    }
    // fit[i] is the natural upper bound in this grid, independent of its supply.
    Vec fit(a.size(), std::numeric_limits<Wide>::max());
    long double passes = 0;
    for (Size i = 0; i < a.size(); ++i) {
        if (track) fit[i] = total;
        for (Size j = 0; j < k; ++j) if (a[i].v[j])
            fit[i] = std::min(fit[i], b[j] / a[i].v[j]);
        if (fit[i]) passes += caps[i] < fit[i] ? bits(caps[i]) : 1;
    }
    if (!passes) return answer(inf, Method::trivial);
    const long double work = passes*dim*cells;
    if (work > opt.work_limit || work >= cheaper_than) return skip;
    std::vector<U> dp(cells, inf);
    dp[0] = 0;
    std::vector<Size> step(dim);
    for (Size i = 0; i < a.size(); ++i) if (fit[i]) {
        auto pass = [&](Wide n, bool reusable) {
            Size shift = 0;
            for (Size j = 0; j < dim; ++j) {
                step[j] = Size(n*(j == k ? Wide(1) : a[i].v[j]));
                shift += step[j]*stride[j];
            }
            const U c = U(n)*U(a[i].c); // n <= natural reach on a nonzero axis
            auto relax = [&](Size t) {
                if (dp[t-shift] == inf) return;
                for (Size j = 0; j < dim; ++j)
                    if (t/stride[j]%width[j] < step[j]) return; // no digit wrap
                dp[t] = std::min(dp[t], plus_cost(dp[t-shift], c));
            };
            if (reusable) for (Size t = shift; t < cells; ++t) relax(t);
            else for (Size t = cells; t-- > shift;) relax(t);
        };
        if (caps[i] >= fit[i]) { pass(1, true); continue; }
        Wide left = caps[i];
        for (Wide block = 1; left; block *= 2) {
            const Wide n = std::min(block, left);
            pass(n, false);
            left -= n;
        }
    }
    U best = dp.back();
    if (track) for (Size t = stride[k]-1; t < cells; t += stride[k])
        best = std::min(best, dp[t]);
    return answer(best, Method::bounded_grid);
}
} // namespace detail

// A separate name keeps existing solve(..., {}) and Move aggregates unchanged.
inline Result solve_bounded(const Point& from, const Point& to, const std::vector<Move>& moves,
                            const UsageLimits& limits, Options opt = {}) {
    using namespace detail;
    const Size k = from.size(), m = moves.size();
    if (to.size() != k || (!limits.per_move.empty() && limits.per_move.size() != m))
        throw std::invalid_argument("usage limit or point dimension");
    if (limits.total && *limits.total < 0) throw std::invalid_argument("negative total limit");
    bool limited = limits.total.has_value();
    for (Size i = 0; i < m; ++i) {
        if (moves[i].delta.size() != k || moves[i].cost < 0) throw std::invalid_argument("invalid move");
        if (!limits.per_move.empty() && limits.per_move[i]) {
            if (*limits.per_move[i] < 0) throw std::invalid_argument("negative move limit");
            limited = true;
        }
    }
    if (!limited) return solve(from, to, moves, opt);
    if (from == to) return answer(0, Method::trivial);
    if (limits.total && !*limits.total) return answer(inf, Method::trivial);
    const Wide unbounded = std::numeric_limits<Wide>::max();
    Wide total = limits.total ? Wide(*limits.total) : -1;
    Vec b(k), caps;
    for (Size j = 0; j < k; ++j) b[j] = mag(Wide(to[j])-from[j]);
    std::vector<Step> a;
    std::vector<Size> ids;
    bool monotone = true;
    U max_uses = 0;
    for (Size i = 0; i < m; ++i) {
        Wide cap = !limits.per_move.empty() && limits.per_move[i] ? Wide(*limits.per_move[i]) : unbounded;
        if (!cap || std::all_of(moves[i].delta.begin(), moves[i].delta.end(), [](auto x){ return x == 0; })) continue;
        Vec v(k);
        for (Size j = 0; j < k; ++j) {
            v[j] = from[j] <= to[j] ? Wide(moves[i].delta[j]) : -Wide(moves[i].delta[j]);
            monotone &= v[j] >= 0;
        }
        max_uses = std::min(U(unbounded), max_uses + U(cap));
        a.push_back({std::move(v), moves[i].cost}); ids.push_back(i); caps.push_back(cap);
    }
    if (a.empty()) return answer(inf, Method::trivial);
    if (total >= 0 && max_uses <= U(total)) total = -1;

    Vec enum_cap = caps;
    for (Wide& t : enum_cap) if (total >= 0) t = std::min(t, total);
    if (monotone) for (Size i = 0; i < a.size(); ++i)
        for (Size j = 0; j < k; ++j) if (a[i].v[j]) enum_cap[i] = std::min(enum_cap[i], b[j]/a[i].v[j]);
    const Size last = Size(std::max_element(enum_cap.begin(), enum_cap.end())-enum_cap.begin());
    long double work = static_cast<long double>(a.size())*k;
    for (Size i = 0; i < a.size(); ++i) if (i != last) work *= static_cast<long double>(enum_cap[i])+1;
    bool enumerate_ok = a.size() <= 64 && work <= opt.work_limit && 16.L*k+128.L*a.size() <= opt.memory_bytes;
    if (monotone) {
        auto r = bounded_grid(b, a, caps, total, opt, enumerate_ok ? work : std::numeric_limits<long double>::infinity());
        if (r.status != Status::outside_budget) return r;
    }
    if (enumerate_ok) try {
        return answer(enumerate(b, a, enum_cap, last, total), Method::enumeration);
    } catch (TooWide&) { /* The lifted model can still certify a result. */ }

    // x_i <= c_i is exactly x_i + s_i = c_i (s_i >= 0), likewise for the
    // total. Slack moves have cost zero and do not use any other counter.
    auto needs_row = [&](Size i) { return caps[i] < unbounded && (total < 0 || caps[i] < total); };
    Size rows = Size(total >= 0);
    for (Size i = 0; i < a.size(); ++i) rows += needs_row(i);
    if (rows > std::numeric_limits<Size>::max()-std::max(k, a.size())) return skip;
    if (rows && (static_cast<long double>(k+rows)*(a.size()+rows)*64 > opt.memory_bytes ||
                 static_cast<long double>(k+rows)*(a.size()+rows) > opt.work_limit)) return skip;
    Point x = from, y = to;
    x.resize(k+rows); y.resize(k+rows);
    std::vector<Move> lifted;
    Size r = k;
    for (Size i = 0; i < a.size(); ++i) {
        Move move = moves[ids[i]];
        move.delta.resize(k+rows);
        if (needs_row(i)) { y[r] = static_cast<long long>(caps[i]); move.delta[r++] = 1; }
        if (total >= 0) move.delta.back() = 1;
        lifted.push_back(std::move(move));
    }
    if (total >= 0) y.back() = static_cast<long long>(total);
    for (Size j = k; j < k+rows; ++j) {
        Move slack{Point(k+rows), 0}; slack.delta[j] = 1;
        lifted.push_back(std::move(slack));
    }
    return solve(x, y, lifted, opt);
}

} // namespace eez::fast::vector_shortest_path

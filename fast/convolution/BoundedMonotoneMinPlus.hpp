#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/BoundedMonotoneMinPlus.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/BoundedMonotoneMinPlus.hpp.html
#include "../../daily/convolution/ConvexKernelMin.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include "detail/BoundedMonotonePaper.hpp"
#include "detail/BoundedMonotoneWork.hpp"
#include "detail/BoundedMonotoneAffinePeriods.hpp"
#include "detail/BoundedMonotoneAffinePieces.hpp"
#include "detail/BoundedMonotoneLowBand.hpp"
#include "detail/BoundedMonotoneLowRuns.hpp"
#include "detail/BoundedMonotoneMarginal.hpp"
#include "detail/BoundedMonotoneOneWidth.hpp"
#include "detail/BoundedMonotonePackedSearch.hpp"
#include "detail/BoundedMonotoneParity.hpp"
#include "detail/BoundedMonotoneSparseCurvature.hpp"
#include "detail/BoundedMonotoneValueDual.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {
namespace bounded_monotone_min_plus_detail {

using I = __int128_t;
using U = __uint128_t;
using Span = std::span<const std::int64_t>;
using Values = std::vector<I>;

struct Shape {
    bool convex = true;
    bool concave = true;
    int runs = 1;
    int drops = 0;
};

inline Shape shape(Span a) {
    Shape out;
    I prev = 0;
    for (std::size_t i = 1; i < a.size(); ++i) {
        const I d = I(a[i]) - a[i - 1];
        if (d < 0) throw std::invalid_argument("min-plus operands must be nondecreasing");
        out.runs += d != 0;
        if (i != 1) {
            out.convex &= prev <= d;
            out.drops += prev > d;
            out.concave &= prev >= d;
        }
        prev = d;
    }
    return out;
}

inline Values convex_both(Span a, Span b) {
    Values c(a.size() + b.size() - 1);
    std::size_t i = 1, j = 1;
    c[0] = I(a[0]) + b[0];
    for (std::size_t k = 1; k < c.size(); ++k) {
        if (j == b.size() || (i != a.size() && I(a[i]) - a[i - 1] <= I(b[j]) - b[j - 1])) {
            c[k] = c[k - 1] + (I(a[i]) - a[i - 1]);
            ++i;
        } else {
            c[k] = c[k - 1] + (I(b[j]) - b[j - 1]);
            ++j;
        }
    }
    return c;
}

inline Values concave_both(Span a, Span b) {
    Values c(a.size() + b.size() - 1);
    const int n = int(a.size()), m = int(b.size());
    for (int k = 0; k < int(c.size()); ++k) {
        const int l = std::max(0, k - m + 1), h = std::min(n - 1, k);
        c[k] = std::min(I(a[l]) + b[k - l], I(a[h]) + b[k - h]);
    }
    return c;
}

// A valid band splits into maximal dyadic row rectangles. Reversing columns
// makes every wholly valid rectangle Monge for a concave kernel.
inline Values concave_arbitrary(Span kernel, Span other) {
    const std::size_t L = kernel.size() + (other.size() - 1);
    Values out(L, I(1) << 100);
    const auto rows = [&](auto&& self, std::size_t l, std::size_t r,
                          std::size_t bl, std::size_t br) -> void {
        const std::size_t lo = r > kernel.size() ? r - kernel.size() : 0;
        const std::size_t hi = std::min(other.size(), l + 1);
        const std::size_t a = std::max(lo, bl), b = std::min(hi, br);
        if (a < b) {
            const auto cost = [&](std::size_t i, std::size_t col) {
                const std::size_t j = b - 1 - col;
                return I(other[j]) + kernel[l + i - j];
            };
            if (r - l <= 12 || b - a <= 4) {
                for (std::size_t i = 0; i < r - l; ++i)
                    for (std::size_t j = 0; j < b - a; ++j)
                        out[l + i] = std::min(out[l + i], cost(i, j));
            } else {
                const auto best = eez::daily::smawk(r - l, b - a,
                    [&](std::size_t i, std::size_t x, std::size_t y) {
                        return cost(i, x) < cost(i, y);
                    });
                for (std::size_t i = 0; i < r - l; ++i)
                    out[l + i] = std::min(out[l + i], cost(i, best[i]));
            }
        }
        if (r - l > 1) {
            const std::size_t mid = l + (r - l) / 2;
            self(self, l, mid, 0, lo);
            self(self, mid, r, hi, other.size());
        }
    };
    rows(rows, 0, L, 0, other.size());
    return out;
}

inline Values convex_pieces(Span a, Span b) {
    Values out(a.size() + (b.size() - 1), I(1) << 100);
    const auto consume = [&](std::size_t l, std::size_t r) {
        const auto part = eez::daily::minplus_convex_arbitrary(a.subspan(l, r - l), b);
        for (std::size_t j = 0; j < part.size(); ++j) out[l + j] = std::min(out[l + j], part[j]);
    };
    std::size_t l = 0;
    for (std::size_t i = 2; i < a.size(); ++i)
        if (i >= l + 2 && I(a[i]) - a[i - 1] < I(a[i - 1]) - a[i - 2]) {
            consume(l, i);
            l = i;
        }
    consume(l, a.size());
    return out;
}

inline Values value_dual(Span a,Span b,int maximum=1'200'000) {
    if(a.empty()||b.empty())return {};
    const I va=I(a.back())-a.front(),vb=I(b.back())-b.front();
    if(va+vb>std::min<std::int64_t>(maximum,2*std::int64_t(a.size()+b.size())))return {};
    int da=value_dual_detail::inverse_drops(a),db=value_dual_detail::inverse_drops(b);
    if(da>4&&db>4)return {};
    const int sum=int(va+vb),out=int(a.size()+(b.size()-1));
    const I shift=I(a.front())+b.front();
    auto x=value_dual_detail::inverse_curve(a,int(va)),y=value_dual_detail::inverse_curve(b,int(vb));
    if(db<da){x.swap(y);std::swap(da,db);}
    const auto dual=da==0 && db==0?convex_both(x,y):
        da==0?eez::daily::minplus_convex_arbitrary(x,y):convex_pieces(x,y);
    Values result(out);
    for(int k=0,t=0;k<out;++k) {
        // Reachable index sums are downward closed, by monotonicity.
        while(dual[sum-t]>out-1-k)++t;
        result[k]=shift+t;
    }
    return result;
}

template<class T>
std::vector<T> plateau_product(Span a, Span b) {
    const auto pack = [](Span v) {
        std::vector<std::pair<int, T>> out;
        for (int i = 0; i < int(v.size()); ++i)
            if (i + 1 == int(v.size()) || v[i] != v[i + 1])
                out.emplace_back(i, T(I(v[i]) - v[0]));
        return out;
    };
    auto x = pack(a), y = pack(b);
    if (x.size() > y.size()) x.swap(y);
    std::vector<T> c(a.size() + b.size() - 1, ~T(0));
    for (const auto& [i, u] : x) for (const auto& [j, v] : y)
        c[i + j] = std::min(c[i + j], T(u + v));
    for (int k = int(c.size()) - 1; k > 0; --k) c[k - 1] = std::min(c[k - 1], c[k]);
    return c;
}

struct Line {
    I p;
    std::int64_t q;
    I alo, ahi, blo, bhi;
    I range() const { return (ahi - alo) + (bhi - blo); }
};

inline Line profile(Span a, Span b, I p, std::int64_t q) {
    auto band = [=](Span x) {
        I lo = I(x.front()) * q, hi = lo, shift = 0;
        for (const auto v : x) {
            const I r = I(v) * q - shift;
            lo = std::min(lo, r);
            hi = std::max(hi, r);
            shift += p;
        }
        return std::pair{lo, hi};
    };
    const auto [al, ah] = band(a);
    const auto [bl, bh] = band(b);
    return {p, q, al, ah, bl, bh};
}

template<class T>
std::vector<T> residual(Span a, I p, std::int64_t q, I lo) {
    std::vector<T> out(a.size());
    I shift = lo;
    for (std::size_t i = 0; i < a.size(); ++i) {
        out[i] = T(I(a[i]) * q - shift);
        shift += p;
    }
    return out;
}

template<class T>
Values restore(const std::vector<T>& c, const Line& s) {
    Values out(c.size());
    I base = s.alo + s.blo;
    for (std::size_t k = 0; k < c.size(); ++k) {
        out[k] = (base + I(c[k])) / s.q;
        base += s.p;
    }
    return out;
}

inline I gcd(I a, I b) {
    while (b != 0) {
        const I r = a % b;
        a = b;
        b = r;
    }
    return a;
}

inline I lattice(Span a, Span b, const Line& s) {
    I d = gcd(s.ahi - s.alo, s.bhi - s.blo);
    const auto collect = [&](Span x, I lo) {
        I shift = lo;
        for (const std::int64_t v : x) {
            if (d == 1) break;
            d = gcd(d, I(v) * s.q - shift);
            shift += s.p;
        }
    };
    if (d) {
        collect(a, s.alo);
        collect(b, s.blo);
    }
    return d == 0 ? 1 : d;
}

inline Values narrow_band(Span a, Span b, const Line& s, I step) {
    namespace ntt = eez::daily::ntt998;
    const std::size_t w = std::size_t(s.range() / step) + 1;
    auto poly = [&](Span x, I lo, I hi) {
        std::vector<ntt::mint> out((x.size() - 1) * w + std::size_t((hi - lo) / step) + 1);
        I shift = lo;
        for (std::size_t i = 0; i < x.size(); ++i) {
            out[i * w + std::size_t((I(x[i]) * s.q - shift) / step)] = 1;
            shift += s.p;
        }
        return out;
    };
    const auto x = poly(a, s.alo, s.ahi), y = poly(b, s.blo, s.bhi);
    const auto z = ntt::convolution(x, y);
    Values answer(a.size() + b.size() - 1);
    I base = s.alo + s.blo;
    for (std::size_t i = 0; i < answer.size(); ++i) {
        std::size_t d = 0;
        while (!z[i * w + d].val()) ++d; // at least one pair; coefficient < modulus
        answer[i] = (base + I(d) * step) / s.q;
        base += s.p;
    }
    return answer;
}

// Encode each pair of residual values by a unique exponent instead of their
// possibly huge sum. This is useful for small alphabets with incommensurate gaps.
inline std::vector<I> few_values(Span a, Span b, const Line& s) {
    namespace ntt = eez::daily::ntt998;
    const std::size_t len = a.size() + (b.size() - 1), cap = ntt::max_size / len;
    if (cap < 4 || std::min(a.size(), b.size()) >= ntt::mod) return {};
    constexpr std::size_t max_values = 5;
    const auto ids = [&](Span x, I lo, std::vector<unsigned char>& id) {
        std::vector<I> vals;
        I shift = lo;
        for (std::size_t i = 0; i < x.size(); ++i) {
            const I v = I(x[i]) * s.q - shift;
            shift += s.p;
            const auto it = std::find(vals.begin(), vals.end(), v);
            const std::size_t pos = std::size_t(it - vals.begin());
            if (pos == vals.size()) {
                if (pos == max_values) return std::vector<I>{};
                vals.push_back(v);
            }
            id[i] = static_cast<unsigned char>(pos);
        }
        return vals;
    };
    std::vector<unsigned char> ai(a.size()), bi(b.size());
    const auto va = ids(a, s.alo, ai);
    if (va.empty()) return {};
    const auto vb = ids(b, s.blo, bi);
    if (vb.empty()) return {};
    const std::size_t w = va.size() * vb.size();
    if (w > cap || w > 16) return {};
    std::vector<ntt::mint> x((a.size() - 1) * w + (va.size() - 1) * vb.size() + 1);
    std::vector<ntt::mint> y((b.size() - 1) * w + vb.size());
    for (std::size_t i = 0; i < ai.size(); ++i) x[i * w + ai[i] * vb.size()] = 1;
    for (std::size_t i = 0; i < bi.size(); ++i) y[i * w + bi[i]] = 1;
    std::vector<std::pair<I, std::size_t>> order;
    for (std::size_t i = 0; i < va.size(); ++i)
        for (std::size_t j = 0; j < vb.size(); ++j)
            order.emplace_back(va[i] + vb[j], i * vb.size() + j);
    std::sort(order.begin(), order.end());
    const auto z = ntt::convolution(x, y);
    Values answer(len);
    I base = s.alo + s.blo;
    for (std::size_t k = 0; k < len; ++k) {
        for (const auto& [score, index] : order) if (z[k * w + index].val()) {
            answer[k] = (base + score) / s.q;
            break;
        }
        base += s.p;
    }
    return answer;
}

template<class T>
std::vector<unsigned char> zero_hits(const std::vector<T>& a, const std::vector<T>& rb) {
    namespace ntt = eez::daily::ntt998;
    const std::size_t len = a.size() + (rb.size() - 1);
    const auto ca = std::count(a.begin(), a.end(), T(0));
    const auto cb = std::count(rb.begin(), rb.end(), T(0));
    const std::int64_t pairs = std::int64_t(ca) * cb;
    if (pairs < std::int64_t(len)) return {};
    std::vector<unsigned char> yes(len);
    if (pairs <= 8 * std::int64_t(len)) {
        std::vector<int> bj;
        for (int j = 0; j < int(rb.size()); ++j) if (rb[j] == 0)
            bj.push_back(int(rb.size()) - 1 - j);
        for (int i = 0; i < int(a.size()); ++i) if (a[i] == 0)
            for (const int j : bj) yes[i + j] = 1;
    } else {
        if (len > ntt::max_size || std::min(a.size(), rb.size()) >= ntt::mod) return {};
        std::vector<ntt::mint> x(a.size()), y(rb.size());
        for (std::size_t i = 0; i < a.size(); ++i) x[i] = int(a[i] == 0);
        for (std::size_t j = 0; j < rb.size(); ++j) y[rb.size() - 1 - j] = int(rb[j] == 0);
        const auto z = ntt::convolution(x, y);
        for (std::size_t k = 0; k < len; ++k) yes[k] = z[k].val() != 0;
    }
    return yes;
}

// If zeros are abundant, certify all such diagonals with a single narrow
// ordinary convolution. The samples only decide whether it is worth trying.
// Nonzero diagonals are solved directly only under a proven work cap.
inline Values dense_zero_band(Span a, Span b, const Line& s) {
    if (std::min(a.size(), b.size()) < 128 || a.size() + b.size() < 16384 ||
        s.range() > std::numeric_limits<std::uint32_t>::max()) return {};
    const auto x = residual<std::uint32_t>(a, s.p, s.q, s.alo);
    auto rev = residual<std::uint32_t>(b, s.p, s.q, s.blo);
    std::reverse(rev.begin(), rev.end());
    const int n = int(a.size()), m = int(b.size()), len = n + (m - 1);
    int misses = 0;
    for (int p = 1; p <= 32; ++p) {
        const int k = int(std::int64_t(p) * (len - 1) / 33);
        const int l = std::max(0, k + 1 - m), r = std::min(n, k + 1);
        bool ok = false;
        for (int j = 0; j < 49; ++j) {
            const int i = l + int(std::int64_t(j) * (r - l - 1) / 48);
            if (x[i] == 0 && rev[m - 1 - (k - i)] == 0) { ok = true; break; }
        }
        if (!ok && ++misses > 1) return {};
    }
    const auto known = zero_hits(x, rev);
    if (known.empty()) return {};
    std::uint64_t work = 0;
    for (int k = 0; k < len; ++k) if (!known[k]) {
        work += std::min(n, k + 1) - std::max(0, k + 1 - m);
        if (work > 12 * std::uint64_t(len)) return {};
    }
    std::vector<std::uint32_t> c(len);
    for (int k = 0; k < len; ++k) if (!known[k]) {
        const int l = std::max(0, k + 1 - m), r = std::min(n, k + 1);
        std::uint32_t best = ~std::uint32_t(0);
        for (int i = l; i < r; ++i) best = std::min(best, x[i] + rev[m - 1 - (k - i)]);
        c[k] = best;
    }
    return restore(c, s);
}

template<class T>
std::vector<T> direct(const std::vector<T>& a, const std::vector<T>& b) {
    std::vector<T> c(a.size() + b.size() - 1, ~T(0));
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = 0; j < b.size(); ++j)
            c[i + j] = std::min(c[i + j], T(a[i] + b[j]));
    return c;
}

// Minimum of the arbitrary operand in the sliding window generated
// by a zero constant operand. The input may be physically reversed.
template<class T>
std::vector<T> constant_product(const std::vector<T>& a, std::size_t width, bool reversed) {
    std::vector<T> c(a.size() + (width - 1));
    std::vector<std::size_t> deque(a.size());
    const auto value = [&](std::size_t i) { return a[reversed ? a.size() - 1 - i : i]; };
    std::size_t begin = 0, end = 0;
    for (std::size_t k = 0; k < c.size(); ++k) {
        if (k < a.size()) {
            while (begin != end && value(deque[end - 1]) >= value(k)) --end;
            deque[end++] = k;
        }
        if (k >= width && deque[begin] == k - width) ++begin;
        c[k] = value(deque[begin]);
    }
    return c;
}

// Cheap convolution of sparse, low residual values. A found score <= cut
// is final: any omitted operand already exceeds cut, and neither is negative.
template<class T>
std::pair<std::vector<T>, T> small_band_seed(const std::vector<T>& a,
                                              const std::vector<T>& rb, bool has_zero) {
    const std::size_t len = a.size() + rb.size() - 1;
    if (has_zero || len < 16384 ||
        *std::max_element(a.begin(), a.end()) > 4096 ||
        *std::max_element(rb.begin(), rb.end()) > 4096) return {};
    constexpr int cap = 96;
    std::array<int, cap + 1> ac{}, bc{};
    for (const T x : a) if (x <= cap) ++ac[std::size_t(x)];
    for (const T x : rb) if (x <= cap) ++bc[std::size_t(x)];
    std::int64_t x = 0, y = 0, count = 0;
    int cut = 0;
    for (int j = 0; j <= cap; ++j) {
        x += ac[j]; y += bc[j];
        if (x * y > std::min<std::int64_t>(20'000'000, 56 * std::int64_t(len))) break;
        count = x * y;
        cut = j;
    }
    if (cut == 0 || count < std::int64_t(len) / 2) return {};
    std::vector<std::pair<int, T>> u, v;
    for (int i = 0; i < int(a.size()); ++i) if (a[i] <= T(cut)) u.emplace_back(i, a[i]);
    for (int j = 0; j < int(rb.size()); ++j) if (rb[j] <= T(cut))
        v.emplace_back(int(rb.size()) - 1 - j, rb[j]);
    if (u.size() > v.size()) u.swap(v);
    std::vector<T> out(len, ~T(0));
    for (const auto& [i, p] : u) for (const auto& [j, q] : v)
        out[i + j] = std::min(out[i + j], T(p + q));
    return {std::move(out), T(cut)};
}

template<class T>
std::vector<T> pruned(const std::vector<T>& a, const std::vector<T>& reversed_b,
                      bool allow_tiled = false, bool allow_packet = false, TreeBudget* budget = nullptr) {
    const int n = int(a.size()), m = int(reversed_b.size()), len = n + (m - 1);
    if (std::all_of(a.begin(), a.end(), [](T x) { return x == 0; }))
        return constant_product(reversed_b, a.size(), true);
    if (std::all_of(reversed_b.begin(), reversed_b.end(), [](T x) { return x == 0; }))
        return constant_product(a, reversed_b.size(), false);
    if (std::min(n, m) <= 48) {
        auto b = reversed_b;
        std::reverse(b.begin(), b.end());
        return a.size() <= b.size() ? direct(a, b) : direct(b, a);
    }
    const auto zero = zero_hits(a, reversed_b);
    const auto tiled = allow_tiled ? tiled_band(a, reversed_b, !zero.empty()) : TiledBand<T>{};
    const auto [seed, cutoff] = tiled.best.empty()
        ? small_band_seed(a, reversed_b, !zero.empty()) : std::pair<std::vector<T>, T>{};
#if defined(__SSE2__)
    if constexpr (std::is_same_v<T, std::uint32_t>) {
        if (allow_packet) {
            const auto init = [&](int k) -> std::pair<bool,T> {
                if (!zero.empty() && zero[k]) return {true, 0};
                if (!tiled.best.empty() && tiled.has(k)) return {true, tiled.best[k]};
                if (!seed.empty()) return {seed[k] <= cutoff, seed[k]};
                return {false, ~T(0)};
            };
            if (auto packet = packed_search::product(a, reversed_b, init, 8192, budget); !packet.empty()) return packet;
        }
    }
#else
    (void)allow_packet;
#endif
    constexpr int log_block = 4;
    constexpr int block = 1 << log_block;
    const int levels = int(std::bit_width(unsigned(std::min(n, m)))) - log_block;
    using Row = std::vector<T>;
    std::vector<Row> amin(std::size_t(levels), Row{}), bmin(std::size_t(levels), Row{});

    amin[0].resize(n / block);
    for (int i = 0; i < int(amin[0].size()); ++i)
        amin[0][i] = *std::min_element(a.begin() + i * block, a.begin() + (i + 1) * block);
    bmin[0].resize(m - block + 1);
    // Sliding block minima, in two passes without a deque.
    T v = ~T(0);
    std::vector<T> pre(m);
    for (int i = 0; i < m; ++i) {
        if (!(i & (block - 1))) v = ~T(0);
        pre[i] = v = std::min(v, reversed_b[i]);
    }
    for (int i = m - 1; i >= 0; --i) {
        if (i == m - 1 || (i & (block - 1)) == block - 1) v = ~T(0);
        v = std::min(v, reversed_b[i]);
        if (i <= m - block) bmin[0][i] = std::min(v, pre[i + block - 1]);
    }
    for (int s = 1; s < levels; ++s) {
        const int half = block << (s - 1), dx = half * 2;
        amin[s].resize(n / dx);
        bmin[s].resize(m - dx + 1);
        for (int i = 0; i < int(amin[s].size()); ++i)
            amin[s][i] = std::min(amin[s - 1][i * 2], amin[s - 1][i * 2 + 1]);
        for (int i = 0; i < int(bmin[s].size()); ++i)
            bmin[s][i] = std::min(bmin[s - 1][i], bmin[s - 1][i + half]);
    }
    std::vector<T> c(len);
    int prev = 0;
    for (int k = 0; k < len; ++k) {
        if (!zero.empty() && zero[k]) continue;
        if (!tiled.best.empty() && tiled.has(k)) { c[k] = tiled.best[k]; continue; }
        if (!seed.empty() && seed[k] <= cutoff) { c[k] = seed[k]; continue; }
        const int offset = m - 1 - k;
        const int lo = std::max(0, -offset), hi = std::min(n, k + 1);
        int pos = std::clamp(prev, lo, hi - 1);
        const T* br = reversed_b.data() + std::max(0, offset);
        const int corr = std::min(0, offset);
        // Use only valid indexes; never form a pointer before the allocation.
        const auto term = [&](int i) { return T(a[i] + br[i + corr]); };
        T best = term(pos);
        if (!seed.empty()) best = std::min(best, seed[k]);
        const auto visit = [&](int i) {
            const T d = term(i);
            if (d < best) best = d, pos = i;
        };
        if (pos + 1 < hi) visit(pos + 1);
        visit(lo);
        visit(hi - 1);

        const auto lower = [&](int level, int i) {
            return T(amin[level][i >> (log_block + level)] + bmin[level][i + offset]);
        };
        unsigned expanded = 0;
        const auto search = [&](auto&& self, int s, int i, T bound) -> void {
            if (bound >= best) return;
            ++expanded;
            if (s == 0) {
                T v = term(i);
                for (int j = i + 1; j < i + block; ++j) v = std::min(v, term(j));
                if (v < best) {
                    int j = i;
                    while (term(j) != v) ++j;
                    best = v;
                    pos = j;
                }
                return;
            }
            const int t = i + (block << (s - 1));
            const T x = lower(s - 1, i), y = lower(s - 1, t);
            if (x <= y) {
                self(self, s - 1, i, x);
                self(self, s - 1, t, y);
            } else {
                self(self, s - 1, t, y);
                self(self, s - 1, i, x);
            }
        };

        int i = lo;
        for (; i < hi && (i & (block - 1)); ++i) visit(i);
        while (hi - i >= block) {
            const int lg = int(std::bit_width(unsigned(hi - i))) - 1;
            const int align = i ? int(std::countr_zero(unsigned(i))) : lg;
            const int s = std::min(align, lg) - log_block;
            search(search, s, i, lower(s, i));
            i += block << s;
        }
        for (; i < hi; ++i) visit(i);
        if (budget) budget->charge(expanded);
        c[k] = best;
        prev = pos;
    }
    return c;
}

template<class T>
int period(const std::vector<T>& x, int cap) {
    std::vector<int> pi(x.size());
    for (int i = 1; i < int(x.size()); ++i) {
        int j = pi[i - 1];
        while (j && x[i] != x[j]) j = pi[j - 1];
        pi[i] = j + int(x[i] == x[j]);
    }
    const int d = int(x.size()) - pi.back();
    return d <= cap ? d : 0;
}

template<class T>
std::vector<T> affine_periodic_product(const std::vector<T>& a, const std::vector<T>& b) {
    if (std::min(a.size(), b.size()) < 512) return {};
    const int pa = period(a, 512);
    if (!pa) return {};
    const int pb = period(b, 512);
    if (!pb) return {};
    const std::size_t d = std::size_t(std::lcm(pa, pb));
    if (d > 512 || d > std::min(a.size(), b.size())) return {};
    const std::size_t ar = a.size() % d, br = b.size() % d;
    const std::size_t base = a.size() / d + b.size() / d - 1;
    std::array<T, 6> inf;
    inf.fill(~T(0));
    std::vector<std::array<T, 6>> val(d, inf);
    for (std::size_t i = 0; i < d; ++i) for (std::size_t j = 0; j < d; ++j) {
        const std::size_t r = i + j, extra = std::size_t(i < ar) + std::size_t(j < br);
        T& u = val[r % d][3 * (r / d) + extra];
        u = std::min(u, T(a[i] + b[j]));
    }
    std::vector<T> out(a.size() + b.size() - 1, ~T(0));
    for (std::size_t k = 0; k < out.size(); ++k)
        for (std::size_t z = 0; z < 6; ++z)
            if (z / 3 <= k / d && k / d < z / 3 + base + z % 3)
                out[k] = std::min(out[k], val[k % d][z]);
    return out;
}

// A periodic low/high mask is only a dispatch hint, not an assumption. A few
// mask deviations are fine: the residue products still use the original costs.
template<class T>
int low_period(const std::vector<T>& x) {
    if (x.size() < 512) return 0;
    constexpr int cap = 64;
    const T cut = *std::max_element(x.begin(), x.end()) / 4;
    int ones = 0;
    std::vector<unsigned char> mask(x.size());
    for (std::size_t i = 0; i < x.size(); ++i) ones += (mask[i] = x[i] <= cut);
    if (ones == 0 || ones == int(x.size())) return 0;
    if (const int d = period(mask, cap)) return d;
    for (int d = 2; d <= cap; ++d) {
        int loss = 0, low = 0, high = 0;
        for (int r = 0; r < d; ++r) {
            int yes = 0, no = 0;
            for (int i = r; i < std::min(2048, int(x.size())); i += d)
                (mask[i] ? yes : no)++;
            low += yes; high += no;
            loss += std::min(yes, no);
        }
        if (4 * loss < std::min(low, high)) return d;
    }
    return 0;
}

template<class T>
std::vector<T> periodic_product(const std::vector<T>& a, const std::vector<T>& b,
                                TreeBudget* budget = nullptr) {
    const int pa = low_period(a);
    if (!pa) return {};
    const int pb = low_period(b);
    if (!pb) return {};
    const int d = std::lcm(pa, pb);
    if (d > 64) return {};
    std::vector<std::vector<T>> x(d), y(d);
    const auto slice = [&](const std::vector<T>& in, std::vector<std::vector<T>>& out) {
        std::vector<T> base(d, ~T(0));
        for (int r = 0; r < d; ++r) {
            out[r].reserve((in.size() - 1 - std::size_t(r)) / d + 1);
            for (std::size_t i = r; i < in.size(); i += std::size_t(d)) {
                out[r].push_back(in[i]);
                base[r] = std::min(base[r], in[i]);
            }
        }
        return base;
    };
    const auto al = slice(a, x), bl = slice(b, y);
    struct Task { T base; int i, j; };
    std::vector<Task> tasks;
    for (int i = 0; i < d; ++i) for (int j = 0; j < d; ++j)
        tasks.push_back({T(al[i] + bl[j]), i, j});
    std::sort(tasks.begin(), tasks.end(), [](const Task& x, const Task& y) { return x.base < y.base; });
    const std::size_t len = a.size() + (b.size() - 1);
    std::vector<std::vector<T>> rows(d);
    for (int r = 0; r < d; ++r) rows[r].assign((len - 1 - std::size_t(r)) / d + 1, ~T(0));
    for (const auto& t : tasks) {
        const auto& u = x[t.i];
        const auto& v = y[t.j];
        const std::size_t n = u.size(), m = v.size(), size = n + (m - 1);
        const std::size_t shift = (t.i + t.j) / d;
        auto& row = rows[(t.i + t.j) % d];
        std::uint64_t work = 0;
        for (std::size_t k = 0; k < size; ++k) if (row[k + shift] > t.base) {
            work += std::min(n, k + 1) - (k >= m ? k - m + 1 : 0);
            if (work > 12 * std::uint64_t(size)) break;
        }
        if (!work) continue;
        const auto visit = [&](std::size_t k, T val) { row[k + shift] = std::min(row[k + shift], val); };
        if (work <= 12 * std::uint64_t(size)) {
            for (std::size_t k = 0; k < size; ++k) if (row[k + shift] > t.base) {
                const std::size_t lo = k >= m ? k - m + 1 : 0, hi = std::min(n, k + 1);
                T best = row[k + shift];
                for (std::size_t i = lo; i < hi; ++i) best = std::min(best, T(u[i] + v[k - i]));
                visit(k, best);
            }
        } else {
            std::vector<T> a0(n), b0(m);
            for (std::size_t i = 0; i < n; ++i) a0[i] = u[i] - al[t.i];
            for (std::size_t j = 0; j < m; ++j) b0[m - 1 - j] = v[j] - bl[t.j];
            const auto z = pruned(a0, b0, false, false, budget);
            for (std::size_t k = 0; k < z.size(); ++k) visit(k, t.base + z[k]);
        }
    }
    std::vector<T> c(len);
    for (std::size_t k = 0; k < len; ++k) c[k] = rows[k % d][k / d];
    return c;
}

template<class T>
Values branch(Span a, Span b, const Line& s, TreeBudget* budget = nullptr) {
    if (a.size() > b.size()) {
        const Line swapped{s.p, s.q, s.blo, s.bhi, s.alo, s.ahi};
        return branch<T>(b, a, swapped, budget);
    }
    auto x = residual<T>(a, s.p, s.q, s.alo), y = residual<T>(b, s.p, s.q, s.blo);
    auto split = affine_periodic_product(x, y);
    if (!split.empty()) return restore(split, s);
    if (a.size() >= 1024) {
        const auto width = std::uint64_t(a.size() + b.size());
        auto independent = affine_periods::product(a, b, std::min<std::uint64_t>(24'000'000, 16 * width));
        if (!independent.empty()) return independent;
    }
    split = periodic_product(x, y, budget);
    if (split.empty()) split = periodic_low_runs::product(x, y);
    if (!split.empty()) return restore(split, s);
    const I w1=s.ahi-s.alo,w2=s.bhi-s.blo;
    if(std::min(x.size(),y.size())>=512&&std::max(w1,w2)>384){
        // If the wider operand spends most of its time already near its
        // global floor, long dense strips (and isolated upward outliers)
        // favor the incumbent tree. Use this only as a dispatch hint.
        const auto allow_stripes=[&](const Line& line,I aw,I bw){
            const bool first_is_wider=aw>bw;
            const Span wide=first_is_wider?a:b;
            const I base=first_is_wider?line.alo:line.blo;
            const I w=std::min(aw,bw);
            int nearby=0;
            for(int h=0;h<64;++h){
                const auto i=std::size_t(I(h)*(wide.size()-1)/63);
                nearby+=I(wide[i])*line.q-line.p*i-base<=w;
            }
            return nearby<=48;
        };
        if(std::min(w1,w2)>0&&std::min(w1,w2)<=96&&allow_stripes(s,w1,w2)){
            if(auto stripe=one_width::product(x,y);!stripe.empty())return restore(stripe,s);
        }else if(std::min(w1,w2)>96){
            // The best shared fit can hide a narrow individual operand.
            // Probe each integer endpoint slope cheaply, then verify the
            // actual widths before selecting any exact stripe computation.
            const auto probe=[&](Span z)->Values {
                const I den=I(z.size()-1);
                const I p=((I(z.back())-z.front())+den/2)/den;
                if(p*s.q==s.p)return {};
                I lo=z.front(),hi=lo;
                for(int h=1;h<=48;++h){
                    const auto i=std::size_t(I(h)*den/48);
                    const I u=I(z[i])-p*i;
                    lo=std::min(lo,u);hi=std::max(hi,u);
                    if(hi-lo>96)return {};
                }
                const auto v=profile(a,b,p,1);
                const I u1=v.ahi-v.alo,u2=v.bhi-v.blo;
                if(std::min(u1,u2)==0||std::min(u1,u2)>96||std::max(u1,u2)<=384||
                   !allow_stripes(v,u1,u2))return {};
                const auto run=[&]<class Z>()->Values{
                    const auto left=residual<Z>(a,v.p,v.q,v.alo),right=residual<Z>(b,v.p,v.q,v.blo);
                    auto stripe=one_width::product(left,right);
                    return stripe.empty()?Values{}:restore(stripe,v);
                };
                if(v.range()<=std::numeric_limits<std::uint32_t>::max())
                    return run.template operator()<std::uint32_t>();
                if(v.range()<=std::numeric_limits<std::uint64_t>::max())
                    return run.template operator()<std::uint64_t>();
                return run.template operator()<U>();
            };
            if(auto stripe=probe(a);!stripe.empty())return stripe;
            if(auto stripe=probe(b);!stripe.empty())return stripe;
        }
    }
    std::reverse(y.begin(), y.end());
    return restore(pruned(x, y, true, s.range() < 32767, budget), s);
}
} // namespace bounded_monotone_min_plus_detail

// Guaranteed deterministic fallback, also callable without practical front-end probes.
inline std::vector<__int128_t> bounded_monotone_min_plus_paper(
        std::span<const std::int64_t> a, std::span<const std::int64_t> b) {
    return bounded_monotone_min_plus_detail::paper_minplus::solve(a,b);
}

namespace bounded_monotone_min_plus_detail {
inline Values dispatch(Span a, Span b, std::uint64_t max_nodes, bool* used_paper=nullptr) {
    if (a.empty() || b.empty()) return {};
    constexpr auto limit = std::size_t(std::numeric_limits<int>::max());
    if (a.size() > limit || b.size() > limit - a.size() + 1)
        throw std::length_error("min-plus result too long");
    const int n = int(a.size()), m = int(b.size()), len = n + (m - 1);
    const auto sa = shape(a), sb = shape(b);
    if (sa.convex && sb.convex) return convex_both(a, b);
    if (sa.concave && sb.concave) return concave_both(a, b);
    if (sa.convex) return eez::daily::minplus_convex_arbitrary(a, b);
    if (sb.convex) return eez::daily::minplus_convex_arbitrary(b, a);
    if (sa.drops <= 4 && sa.drops <= sb.drops) return convex_pieces(a, b);
    if (sb.drops <= 4) return convex_pieces(b, a);
    if (sa.concave) return concave_arbitrary(a, b);
    if (sb.concave) return concave_arbitrary(b, a);

    const Line natural{0, 1, a.front(), a.back(), b.front(), b.back()};
    if (std::int64_t(sa.runs) * sb.runs <= std::min<std::int64_t>(16'000'000, 32LL * len)) {
        if (natural.range() <= std::numeric_limits<std::uint32_t>::max())
            return restore(plateau_product<std::uint32_t>(a, b), natural);
        if (natural.range() <= std::numeric_limits<std::uint64_t>::max())
            return restore(plateau_product<std::uint64_t>(a, b), natural);
        return restore(plateau_product<U>(a, b), natural);
    }

    if (auto z = value_dual(a, b); !z.empty()) return z;
    if (auto z = marginal_band::product(a, b); !z.empty()) return z;
    // Limit data-dependent tree work across all routes, including nested calls.
    const auto span = std::max(std::uint64_t(a.back())-std::uint64_t(a.front()),
                               std::uint64_t(b.back())-std::uint64_t(b.front()));
    // Do not spend the old tree budget on endpoint-slope outliers when the
    // deterministic tiled refinement can consume verified narrow strips.
    if (paper_minplus::prefer_tiled_strips(a,b,span)) {
        if (used_paper) *used_paper=true;
        return bounded_monotone_min_plus_paper(a,b);
    }
    const auto scale = std::max<std::uint64_t>(256, paper_minplus::root_scale(span));
    TreeBudget budget{std::min({max_nodes,std::uint64_t(n)*m,std::uint64_t(len)*scale})};
    try {
        if (auto z = parity_band::product(a, b, 8192, &budget); !z.empty()) return z;
        if (auto z = affine_pieces::product(a, b); !z.empty()) return z;
        if (auto z = sparse_curvature::product(a, b); !z.empty()) return z;

        Line best = natural, packed = natural;
        const I slope = natural.range(); // sum of rises
        for (const std::int64_t q : {1, 2, 4, 8, 16, 64}) {
            const I den = std::int64_t(n) + m - 2;
            const I p = (slope * q + den / 2) / den;
            if (p % 2 == 0 && q != 1) continue; // already tried this exact line
            const Line v = profile(a, b, p, q);
            if (v.range() * best.q < best.range() * v.q) best = v;
            if (v.range() < packed.range()) packed = v;
        }
        namespace ntt = eez::daily::ntt998;
        const auto fits = [&](I width) {
            return std::size_t(std::min(n, m)) < ntt::mod &&
                   width < I(ntt::max_size / std::size_t(len)) && width <= 16;
        };
        if (fits(packed.range())) {
            if (auto c = dense_zero_band(a, b, packed); !c.empty()) return c;
            return narrow_band(a, b, packed, 1);
        }
        const I d = lattice(a, b, best);
        if (d > 1 && fits(best.range() / d)) {
            if (auto c = dense_zero_band(a, b, best); !c.empty()) return c;
            return narrow_band(a, b, best, d);
        }
        if (auto c = few_values(a, b, best); !c.empty()) return c;
        if (best.range() <= std::numeric_limits<std::uint32_t>::max()) return branch<std::uint32_t>(a, b, best, &budget);
        if (best.range() <= std::numeric_limits<std::uint64_t>::max()) return branch<std::uint64_t>(a, b, best, &budget);
        return branch<U>(a, b, best, &budget);
    } catch (const TreeBudgetExceeded&) {
        if (used_paper) *used_paper=true;
        return bounded_monotone_min_plus_paper(a, b);
    }
}

} // namespace bounded_monotone_min_plus_detail

// Exact min-plus for integer nondecreasing operands. No infinity sentinel.
inline std::vector<__int128_t> bounded_monotone_min_plus(
        std::span<const std::int64_t> a, std::span<const std::int64_t> b) {
    return bounded_monotone_min_plus_detail::dispatch(a,b,std::numeric_limits<std::uint64_t>::max());
}

} // namespace eez::fast

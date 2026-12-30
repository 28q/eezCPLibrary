#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/MatrixSeries.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/MatrixSeries.hpp.html
#include "Analytic998.hpp"

namespace eez::fps998 {
using SeriesMatrix = std::vector<std::vector<poly>>;

namespace matrix_series_detail {
inline usize columns(const SeriesMatrix& a, usize n) {
    if (n > ntt998::max_ntt_size / 2) throw std::length_error("matrix precision exceeds 2^22");
    if (a.empty() || a.front().empty()) throw std::invalid_argument("empty series matrix");
    for (const auto& row : a)
        if (row.size() != a.front().size()) throw std::invalid_argument("ragged series matrix");
    return a.front().size();
}
inline SeriesMatrix zeros(usize h, usize w, usize n) {
    return SeriesMatrix(h, std::vector<poly>(w, poly(n)));
}
inline SeriesMatrix forward_block(const SeriesMatrix& a, usize i0, usize j0,
                                  usize h, usize w, usize n, usize z) {
    auto b = zeros(h, w, z);
    for (usize i = 0; i < h; ++i) for (usize j = 0; j < w; ++j) {
        const auto& f = a[i0+i][j0+j];
        std::copy_n(f.begin(), std::min(n, f.size()), b[i][j].begin());
        ntt998::forward(b[i][j]);
    }
    return b;
}
// Keep frequencies contiguous. Each transform is shared by a whole row or column.
inline void add_product(poly& c, const poly& a, const poly& b) {
    for (usize t = 0; t < c.size(); ++t) c[t] += a[t] * b[t];
}
inline SeriesMatrix product(const SeriesMatrix& a, const SeriesMatrix& b) {
    auto c = zeros(a.size(), b[0].size(), a[0][0].size());
    for (usize i = 0; i < a.size(); ++i)
        for (usize k = 0; k < b.size(); ++k)
            for (usize j = 0; j < b[0].size(); ++j)
                add_product(c[i][j], a[i][k], b[k][j]);
    return c;
}

// Return det A(0) and, when it exists, the constant inverse.
inline mint constant(const SeriesMatrix& a, SeriesMatrix& g) {
    const usize d = a.size();
    std::vector<poly> b(d, poly(2*d));
    for (usize i = 0; i < d; ++i) {
        b[i][d+i] = 1;
        for (usize j = 0; j < d; ++j) if (!a[i][j].empty()) b[i][j] = a[i][j][0];
    }
    mint det = 1;
    for (usize i = 0; i < d; ++i) {
        usize p = i;
        while (p < d && b[p][i] == mint{}) ++p;
        if (p == d) return 0;
        if (i != p) { b[i].swap(b[p]); det = -det; }
        det *= b[i][i];
        mint scale = b[i][i].inv();
        for (usize k = i; k < 2*d; ++k) b[i][k] *= scale;
        for (usize j = 0; j < d; ++j) if (j != i) {
            mint v = b[j][i];
            for (usize k = i; k < 2*d; ++k) b[j][k] -= v * b[i][k];
        }
    }
    g = zeros(d, d, 1);
    for (usize i = 0; i < d; ++i)
        for (usize j = 0; j < d; ++j) g[i][j][0] = b[i][d+j];
    return det;
}

inline void lift(const SeriesMatrix& a, SeriesMatrix& g, usize n) {
    const usize d = a.size();
    for (usize m = 1; m < n; m *= 2) {
        const usize len = std::min(m, n-m), z = 2*m;
        auto G = forward_block(g, 0, 0, d, d, m, z);
        auto e = product(forward_block(a, 0, 0, d, d, m+len, z), G);
        // AG = I + x^m E. Cyclic wrap only changes coefficients below m.
        for (auto& row : e) for (auto& f : row) {
            ntt998::inverse(f);
            std::copy_n(f.begin()+m, len, f.begin());
            std::fill(f.begin()+len, f.end(), mint{});
            ntt998::forward(f);
        }
        // Reuse G for -GE, preserving the order of the noncommuting factors.
        auto h = product(G, e);
        for (usize i = 0; i < d; ++i) for (usize j = 0; j < d; ++j) {
            ntt998::inverse(h[i][j]);
            for (usize t = 0; t < len; ++t) g[i][j].push_back(-h[i][j][t]);
        }
    }
}

// Singular constant term: PLU over F[x]/(x^n), with L stored below U.
// Eliminate columns [l,r) in all rows from l down. Whole-row swaps also
// permute the previous multipliers and the not-yet-processed columns.
struct BlockLU {
    SeriesMatrix a;
    usize n;
    mint sign = 1;

    // Subtract a[u:v,l:k] * a[l:k,col:r] from a[u:v,col:r].
    void update(usize u, usize v, usize l, usize k, usize col, usize r) {
        const usize z = std::bit_ceil(2*n-1);
        auto c = product(forward_block(a, u, l, v-u, k-l, n, z),
                         forward_block(a, l, col, k-l, r-col, n, z));
        for (usize i = u; i < v; ++i) for (usize j = col; j < r; ++j) {
            auto& f = c[i-u][j-col];
            ntt998::inverse(f);
            for (usize t = 0; t < n; ++t) a[i][j][t] -= f[t];
        }
    }
    // Solve the unit lower triangular system on rows [l,k) for columns [col,r).
    void solve_rows(usize l, usize k, usize col, usize r) {
        if (k-l <= 1) return;
        usize m = (l+k)/2;
        solve_rows(l, m, col, r);
        update(m, k, l, m, col, r);
        solve_rows(m, k, col, r);
    }
    bool factor(usize l, usize r) {
        if (r-l > 1) {
            usize k = (l+r)/2;
            if (!factor(l, k)) return false;
            solve_rows(l, k, k, r);
            update(k, a.size(), l, k, k, r);
            return factor(k, r);
        }
        usize p = l, v = n;
        for (usize i = l; i < a.size(); ++i) {
            usize t = 0;
            while (t < v && a[i][l][t] == mint{}) ++t;
            if (t < v) { p = i; v = t; }
        }
        if (v == n) return false;
        if (p != l) { a[p].swap(a[l]); sign = -sign; }
        // Minimal valuation v makes every quotient integral. Any lift of the
        // quotient modulo x^(n-v) eliminates the entry modulo x^n.
        if (l+1 < a.size()) {
            auto g = inv(std::span(a[l][l]).subspan(v), n-v);
            for (usize i = l+1; i < a.size(); ++i) {
                auto q = ntt998::convolution(std::span(a[i][l]).subspan(v), g);
                q.resize(n-v);
                a[i][l] = std::move(q);
            }
        }
        return true;
    }
};
inline poly singular_det(const SeriesMatrix& a, usize n) {
    const usize d = a.size();
    BlockLU lu{zeros(d, d, n), n};
    for (usize i = 0; i < d; ++i) for (usize j = 0; j < d; ++j)
        std::copy_n(a[i][j].begin(), std::min(n, a[i][j].size()), lu.a[i][j].begin());
    if (!lu.factor(0, d)) return poly(n);
    poly det{lu.sign};
    for (usize i = 0; i < d; ++i) {
        det = ntt998::convolution(det, lu.a[i][i]);
        det.resize(n);
    }
    return det;
}
} // namespace matrix_series_detail

inline SeriesMatrix matrix_mul(const SeriesMatrix& a, const SeriesMatrix& b, usize n) {
    using namespace matrix_series_detail;
    usize k = columns(a, n), w = columns(b, n);
    if (b.size() != k) throw std::invalid_argument("incompatible matrix dimensions");
    if (!n) return zeros(a.size(), w, 0);
    const usize z = std::bit_ceil(2*n-1);
    auto A = forward_block(a, 0, 0, a.size(), k, n, z);
    auto c = &a == &b ? product(A, A) : product(A, forward_block(b, 0, 0, k, w, n, z));
    for (auto& row : c) for (auto& f : row) {
        ntt998::inverse(f);
        f.resize(n);
    }
    return c;
}

inline SeriesMatrix matrix_inv(const SeriesMatrix& a, usize n) {
    using namespace matrix_series_detail;
    if (columns(a, n) != a.size()) throw std::invalid_argument("square matrix required");
    if (!n) return zeros(a.size(), a.size(), 0);
    SeriesMatrix g;
    if (constant(a, g) == mint{}) throw std::domain_error("singular constant matrix");
    lift(a, g, n);
    return g;
}

inline poly matrix_det(const SeriesMatrix& a, usize n) {
    using namespace matrix_series_detail;
    const usize d = a.size();
    if (columns(a, n) != d) throw std::invalid_argument("square matrix required");
    if (!n) return {};
    SeriesMatrix g;
    mint c = constant(a, g);
    if (n == 1) return {c};
    if (c == mint{}) return singular_det(a, n);
    lift(a, g, n-1);
    // Jacobi: (log(det A / c))' = tr(A^-1 A'). Sum before a single inverse NTT.
    const usize z = std::bit_ceil(2*(n-1)-1);
    poly trace(z);
    for (usize i = 0; i < d; ++i) for (usize j = 0; j < d; ++j) {
        const auto& f = a[j][i];
        poly df(z);
        for (usize t = 1; t < std::min(n, f.size()); ++t) df[t-1] = mint(t) * f[t];
        auto& h = g[i][j];
        h.resize(z);
        ntt998::forward(h);
        ntt998::forward(df);
        add_product(trace, h, df);
    }
    ntt998::inverse(trace);
    auto log_det = analytic_detail::reciprocals(n);
    for (usize t = 1; t < n; ++t) log_det[t] *= trace[t-1];
    auto det = exp(log_det, n);
    for (auto& x : det) x *= c;
    return det;
}

// Full polynomial determinant. Bound the degree before transforming: using
// only n evaluation points for a truncated determinant would alias high terms.
inline poly matrix_det(const SeriesMatrix& a) {
    using namespace matrix_series_detail;
    const usize d = a.size(), cap = ntt998::max_ntt_size;
    if (columns(a, 0) != d) throw std::invalid_argument("square matrix required");
    std::vector<usize> rows(d), cols(d);
    for (usize i = 0; i < d; ++i) for (usize j = 0; j < d; ++j) {
        const auto& f = a[i][j];
        usize len = f.size();
        while (len && f[len-1] == mint{}) --len;
        if (len) {
            rows[i] = std::max(rows[i], len-1);
            cols[j] = std::max(cols[j], len-1);
        }
    }
    auto bound = [=](const std::vector<usize>& degrees) {
        usize n = 1;
        for (usize deg : degrees) {
            if (deg > cap-n) return cap+1;
            n += deg;
        }
        return n;
    };
    const usize n = std::min(bound(rows), bound(cols));
    if (n > cap) throw std::length_error("polynomial determinant exceeds 2^23");
    const usize z = std::bit_ceil(n);
    auto A = forward_block(a, 0, 0, d, d, n, z);
    std::vector<poly> b(d, poly(d));
    poly det(z, 1);
    for (usize t = 0; t < z; ++t) {
        for (usize i = 0; i < d; ++i)
            for (usize j = 0; j < d; ++j) b[i][j] = A[i][j][t];
        for (usize k = 0; k < d; ++k) {
            usize p = k;
            while (p < d && b[p][k] == mint{}) ++p;
            if (p == d) { det[t] = 0; break; }
            if (p != k) { b[p].swap(b[k]); det[t] = -det[t]; }
            det[t] *= b[k][k];
            if (k+1 == d) break;
            mint iv = b[k][k].inv();
            for (usize i = k+1; i < d; ++i) {
                mint f = b[i][k]*iv;
                for (usize j = k+1; j < d; ++j) b[i][j] -= f*b[k][j];
            }
        }
    }
    ntt998::inverse(det);
    det.resize(n);
    return det;
}
} // namespace eez::fps998

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/linear-algebra/BlackBoxDeterminant.hpp
// https://28q.github.io/eezCPLibrary/fast/linear-algebra/BlackBoxDeterminant.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast::black_box {
// The random stream only affects whether a certificate is found.
// apply must be one fixed linear map over the exact field F.
enum class Status { invertible, singular, unknown };
template<class F> struct Certificate {
    int n;
    Status status;
    F determinant;
    std::vector<F> kernel, diagonal, row, column, relation;
};

namespace detail {
template<class F> using Vec = std::vector<F>;
template<class F, class Apply>
Vec<F> product(Apply& apply, const Vec<F>& x) {
    Vec<F> y = apply(x);
    if (y.size() != x.size()) throw std::invalid_argument("matrix-vector dimension");
    return y;
}
template<class F>
void scale(Vec<F>& x, const Vec<F>& d) {
    for (std::size_t i = 0; i < x.size(); ++i) x[i] = x[i] * d[i];
}
template<class F>
bool zero(const Vec<F>& x) {
    return std::all_of(x.begin(), x.end(), [](const F& a) { return a == F(0); });
}

// Berlekamp--Massey. Keep the order separately: trailing zero
// feedback coefficients are meaningful for an initial transient.
template<class F>
Vec<F> minimal(const Vec<F>& s) {
    Vec<F> c{F(1)}, backup{F(1)};
    F prev(1);
    int len = 0, shift = 1;
    for (int r = 0; r < int(s.size()); ++r) {
        F delta = s[r];
        for (int j = 1; j <= len; ++j) delta = delta + c[j] * s[r-j];
        if (delta == F(0)) { ++shift; continue; }
        const F coeff = delta * prev.inv();
        const bool grow = 2 * len <= r;
        Vec<F> old;
        if (grow) old = c;
        if (c.size() < backup.size() + shift)
            c.resize(backup.size() + shift, F(0));
        for (int j = 0; j < int(backup.size()); ++j)
            c[j+shift] = c[j+shift] - coeff * backup[j];
        if (grow) {
            len = r + 1 - len;
            backup = std::move(old);
            prev = delta;
            shift = 1;
        } else ++shift;
    }
    c.resize(len + 1, F(0));
    std::reverse(c.begin(), c.end());
    return c;
}
template<class F, class Apply>
Vec<F> polynomial(const Certificate<F>& c, Apply& apply) {
    Vec<F> s(2*c.n, F(0)), x = c.column;
    for (int k = 0; k < 2*c.n; ++k) {
        F t(0);
        for (int i = 0; i < c.n; ++i) t = t + c.row[i] * x[i];
        s[k] = t;
        if (k + 1 != 2*c.n) {
            scale(x, c.diagonal);
            x = product(apply, x);
        }
    }
    return minimal(s);
}
template<class F>
F det(const Certificate<F>& c) {
    F d(1);
    for (const F& a : c.diagonal) d = d * a;
    if (c.n % 2) d = F(0) - d;
    return c.relation[0] * d.inv();
}
// D * ((p(x) - p(0))/x)(A D) * rhs, p monic of positive degree.
template<class F, class Apply>
Vec<F> quotient(const Certificate<F>& c, Apply& apply, const Vec<F>& rhs) {
    Vec<F> x = rhs;
    for (int j = int(c.relation.size())-2; j >= 1; --j) {
        scale(x, c.diagonal);
        x = product(apply, x);
        for (int i = 0; i < c.n; ++i) x[i] = x[i] + c.relation[j] * rhs[i];
    }
    scale(x, c.diagonal);
    return x;
}
template<class F>
bool shape(const Certificate<F>& c) {
    const auto n = std::size_t(c.n);
    return c.status == Status::invertible && c.kernel.empty() &&
           c.diagonal.size() == n && c.row.size() == n && c.column.size() == n &&
           c.relation.size() == n+1 && c.relation.back() == F(1) &&
           !(c.relation.front() == F(0)) &&
           std::none_of(c.diagonal.begin(), c.diagonal.end(),
                        [](const F& a) { return a == F(0); });
}
} // namespace detail

template<class F, class Apply, class Draw>
Certificate<F> analyze(int n, Apply apply, Draw draw, int trials = 3) {
    if (n < 0 || trials < 0) throw std::invalid_argument("negative size or trials");
    if (n > INT_MAX/4) throw std::length_error("matrix dimension");
    if (!n) return {0, Status::invertible, F(1), {}, {}, {}, {}, {F(1)}};
    for (int round = 0; round < trials; ++round) {
        Certificate<F> c{n, Status::unknown, F(0), {}, {}, {}, {}, {}};
        for (auto* w : {&c.diagonal, &c.row, &c.column}) {
            w->reserve(n);
            for (int i = 0; i < n; ++i) w->push_back(draw());
        }
        for (F& a : c.diagonal) if (a == F(0)) a = F(1);
        c.relation = detail::polynomial(c, apply);
        if (c.relation.front() == F(0)) {
            auto z = detail::quotient(c, apply, c.column);
            if (!detail::zero(z) && detail::zero(detail::product(apply, z)))
                return {n, Status::singular, F(0), std::move(z), {}, {}, {}, {}};
        } else if (int(c.relation.size()) == n+1) {
            c.determinant = detail::det(c);
            c.status = Status::invertible;
            return c;
        }
    }
    return {n, Status::unknown, F(0), {}, {}, {}, {}, {}};
}

template<class F, class Apply>
bool verify(const Certificate<F>& c, Apply apply) {
    if (c.n < 0 || c.n > INT_MAX/4) return false;
    if (c.status == Status::singular)
        return c.determinant == F(0) && c.kernel.size() == std::size_t(c.n) &&
               c.diagonal.empty() && c.row.empty() && c.column.empty() && c.relation.empty() &&
               !detail::zero(c.kernel) && detail::zero(detail::product(apply, c.kernel));
    return detail::shape(c) && detail::det(c) == c.determinant &&
           detail::polynomial(c, apply) == c.relation;
}

// Use a verified invertible certificate for the same operator.
// Re-evaluate only the residual, not the full scalar recurrence.
template<class F, class Apply>
std::vector<F> solve(const Certificate<F>& c, Apply apply, const std::vector<F>& rhs) {
    if (c.n < 0 || c.n > INT_MAX/4 || rhs.size() != std::size_t(c.n))
        throw std::invalid_argument("right-hand side dimension");
    if (!detail::shape(c) || !(detail::det(c) == c.determinant))
        throw std::logic_error("invertible certificate required");
    if (!c.n) return {};
    auto x = detail::quotient(c, apply, rhs);
    const F a = F(0) - c.relation.front().inv();
    for (auto& t : x) t = t * a;
    if (!(detail::product(apply, x) == rhs)) throw std::logic_error("nonzero residual");
    return x;
}
} // namespace eez::fast::black_box

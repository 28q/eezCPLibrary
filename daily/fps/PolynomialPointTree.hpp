#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialPointTree.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html
// Product tree for multipoint evaluation and interpolation.
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace polynomial_point_tree_detail {

inline constexpr std::size_t direct_pair_cutoff = 32;

template<class T>
T difference_product_naive(std::span<const T> a, T result) {
    for (std::size_t i = 0; i < a.size(); ++i)
        for (std::size_t j = i + 1; j < a.size(); ++j)
            result = result * (a[i] - a[j]);
    return result;
}

} // namespace polynomial_point_tree_detail

template<class T, class Convolve>
class PolynomialPointTree {
    using Poly = std::vector<T>;
    using Span = std::span<const T>;
    using Size = std::size_t;
    static constexpr Size cutoff = 32;

    Poly points_;
    T zero_, one_;
    Convolve convolve_;
    std::vector<Poly> tree_;

    Poly multiply(Span a, Span b) const {
        if (a.empty() || b.empty()) return {};
        if (std::min(a.size(), b.size()) > cutoff) {
            Poly c = convolve_(a, b);
            if (c.size() != a.size() + b.size() - 1)
                throw std::length_error("invalid point-tree convolution length");
            return c;
        }
        Poly c(a.size() + b.size() - 1, zero_);
        for (Size i = 0; i < a.size(); ++i)
            for (Size j = 0; j < b.size(); ++j)
                c[i + j] = c[i + j] + a[i] * b[j];
        return c;
    }

    void build(Size v, Size l, Size r) {
        if (r - l == 1) {
            tree_[v] = {zero_ - points_[l], one_};
            return;
        }
        const Size m = l + (r - l) / 2;
        build(2 * v, l, m);
        build(2 * v + 1, m, r);
        tree_[v] = multiply(tree_[2 * v], tree_[2 * v + 1]);
    }

    Poly remainder(Span f, Span g) const {
        if (f.size() < g.size()) return Poly(f.begin(), f.end());
        const Size d = g.size() - 1, qn = f.size() - d;
        if (std::min(d, qn) <= cutoff) {
            Poly a(f.begin(), f.end());
            for (Size k = qn; k-- > 0;)
                for (Size j = 0; j < d; ++j)
                    a[k + j] = a[k + j] - a[k + d] * g[j];
            a.resize(d, zero_);
            return a;
        }

        // Reverse the monic divisor, then compute its reciprocal modulo X^qn.
        const Size gn = std::min(g.size(), qn);
        Poly rev(g.rbegin(), g.rbegin() + gn), h{one_};
        while (h.size() < qn) {
            const Size k = h.size() + std::min(h.size(), qn - h.size());
            Poly e = multiply(Span(rev).first(std::min(k, gn)), h);
            e.resize(k, zero_);
            for (T& x : e) x = zero_ - x;
            e[0] = e[0] + one_ + one_;
            h = multiply(h, e);
            h.resize(k, zero_);
        }
        Poly top(f.rbegin(), f.rbegin() + qn);
        Poly q = multiply(top, h);
        q.resize(qn, zero_);
        std::reverse(q.begin(), q.end());
        Poly a = multiply(q, g.first(d));
        a.resize(d, zero_);
        for (Size i = 0; i < d; ++i) a[i] = f[i] - a[i];
        return a;
    }

    void evaluate_at(Size v, Size l, Size r, Span f, Poly& out) const {
        if (r - l <= cutoff) {
            for (Size i = l; i < r; ++i) {
                T acc = zero_;
                for (Size j = f.size(); j-- > 0;) acc = acc * points_[i] + f[j];
                out[i] = acc;
            }
            return;
        }
        const Size m = l + (r - l) / 2;
        evaluate_at(2 * v, l, m, remainder(f, tree_[2 * v]), out);
        evaluate_at(2 * v + 1, m, r, remainder(f, tree_[2 * v + 1]), out);
    }

    T difference_product_at(Size v, Size l, Size r, Poly& values) const {
        if (r - l <= polynomial_point_tree_detail::direct_pair_cutoff)
            return polynomial_point_tree_detail::difference_product_naive(Span(points_).subspan(l, r - l), one_);
        const Size m = l + (r - l) / 2;
        T left = difference_product_at(2 * v, l, m, values);
        if (left == zero_) return zero_;
        T right = difference_product_at(2 * v + 1, m, r, values);
        T result = left * right;
        if (result == zero_) return zero_;
        // At each left point, the right product contributes all cross pairs.
        evaluate_at(2 * v, l, m, remainder(tree_[2 * v + 1], tree_[2 * v]), values);
        for (Size i = l; i < m; ++i) result = result * values[i];
        return result;
    }

    Poly recover(Size v, Size l, Size r, Span weights) const {
        if (r - l == 1) return Poly{weights[l]};
        const Size m = l + (r - l) / 2;
        Poly a = multiply(recover(2 * v, l, m, weights), tree_[2 * v + 1]);
        Poly b = multiply(recover(2 * v + 1, m, r, weights), tree_[2 * v]);
        for (Size i = 0; i < a.size(); ++i) a[i] = a[i] + b[i];
        return a;
    }

public:
    PolynomialPointTree(Span points, T zero, T one, Convolve convolve)
        : points_(points.begin(), points.end()), zero_(std::move(zero)),
          one_(std::move(one)), convolve_(std::move(convolve)) {
        if (points_.size() > tree_.max_size() / 4)
            throw std::length_error("too many polynomial points");
        if (!points_.empty()) {
            tree_.resize(4 * points_.size());
            build(1, 0, points_.size());
        }
    }

    Size size() const { return points_.size(); }

    Poly product() const { return size() ? tree_[1] : Poly{one_}; }

    // Ordered product of (points[i] - points[j]) over i < j.
    T difference_product() const {
        if (size() < 2) return one_;
        Poly values(size(), zero_);
        return difference_product_at(1, 0, size(), values);
    }

    // sum_i w[i] product_{j!=i} (X - points[j]), including repeated points.
    Poly weighted_sum(Span w) const {
        if (w.size() != size()) throw std::invalid_argument("wrong number of weights");
        return size() ? recover(1, 0, size(), w) : Poly{};
    }

    Poly evaluate(Span coefficients) const {
        Poly out(size(), zero_);
        if (size() <= cutoff) {
            if (size()) evaluate_at(1, 0, size(), coefficients, out);
        } else {
            evaluate_at(1, 0, size(), remainder(coefficients, tree_[1]), out);
        }
        return out;
    }

    template<class Inverse>
    Poly interpolate(Span values, Inverse inverse) const {
        if (values.size() != size()) throw std::invalid_argument("wrong number of values");
        if (!size()) return {};
        Poly derivative(size(), zero_), prefix(size() + 1, one_);
        T i = one_;
        for (Size j = 1; j <= size(); ++j, i = i + one_)
            derivative[j - 1] = tree_[1][j] * i;
        Poly weights = evaluate(derivative);
        for (Size j = 0; j < size(); ++j) {
            if (weights[j] == zero_) throw std::invalid_argument("interpolation needs distinct points");
            prefix[j + 1] = prefix[j] * weights[j];
        }
        T inv = inverse(prefix.back());
        for (Size j = size(); j-- > 0;) {
            T next = inv * weights[j];
            weights[j] = values[j] * prefix[j] * inv;
            inv = next;
        }
        return recover(1, 0, size(), weights);
    }
};

} // namespace eez::daily

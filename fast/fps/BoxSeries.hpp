#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/BoxSeries.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/BoxSeries.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Mixed-radix truncation modulo x_i^shape[i]. The first axis varies fastest.
// Transform(v, false) turns cyclic convolution into pointwise product;
// Transform(v, true) is its normalized inverse. Exact commutative ring.
template<class F, class Transform>
class BoxSeries {
    using Vec = std::vector<F>;
    using Shape = std::vector<int>;
    Shape shape_;
    int n_ = 1;
    Transform transform_;

    void check(const Vec& a) const {
        if (a.size() != std::size_t(n_)) throw std::invalid_argument("box volume mismatch");
    }
    void run(Vec& a, bool inverse) {
        const auto n = a.size();
        transform_(a, inverse);
        if (a.size() != n) throw std::invalid_argument("transform resized vector");
    }

    // For i+j=s < volume, chi(s)-chi(i)-chi(j) counts carries
    // across the k-1 internal radix boundaries, modulo k.
    Vec product(const Shape& shape, const Vec& a, const Vec& b, int n) {
        if (n == 1) return {a[0]*b[0]};
        const int k = int(shape.size());
        const int length = int(std::bit_ceil(unsigned(2*n-1)));
        std::vector<unsigned char> chi(n, 0);
        int stride = 1;
        for (int t = 1; t < k; ++t) {
            stride *= shape[t-1];
            for (int block = 1, i = stride; i < n; ++block, i += stride) {
                const int delta = block % k;
                for (int j = i; j < i+stride; ++j) {
                    int c = chi[j] + delta;
                    chi[j] = static_cast<unsigned char>(c < k ? c : c-k);
                }
            }
        }
        std::vector<Vec> x(k, Vec(length, F(0))), y(k, Vec(length, F(0)));
        for (int i = 0; i < n; ++i) x[chi[i]][i] = a[i], y[chi[i]][i] = b[i];
        for (int c = 0; c < k; ++c) {
            run(x[c], false);
            run(y[c], false);
        }
        // Form the cyclic product in the carry coordinate at each frequency.
        Vec z(k, F(0));
        for (int f = 0; f < length; ++f) {
            std::fill(z.begin(), z.end(), F(0));
            for (int i = 0; i < k; ++i) {
                const F u = x[i][f];
                for (int j = 0; j < k-i; ++j) z[i+j] = z[i+j] + u*y[j][f];
                for (int j = k-i; j < k; ++j) z[i+j-k] = z[i+j-k] + u*y[j][f];
            }
            for (int i = 0; i < k; ++i) x[i][f] = z[i];
        }
        for (auto& row : x) run(row, true);
        Vec out;
        out.reserve(n);
        for (int i = 0; i < n; ++i) out.push_back(x[chi[i]][i]);
        return out;
    }

    // Lift along the last axis over the smaller quotient ring.
    // If a*g = 1 + X^h r, extend by appending -g*r mod X^(d-h).
    Vec invert(Shape shape, const Vec& a, const F& unit, int n) {
        if (n == 1) return {unit};
        const int d = shape.back(), h = (d+1)/2, slice = n/d;
        const int low = h*slice;
        Shape half = shape;
        if (h == 1) half.pop_back();
        else half.back() = h;
        Vec g = invert(std::move(half), a, unit, low);
        g.resize(n, F(0));
        Vec r = product(shape, a, g, n);
        r.erase(r.begin(), r.begin()+low);
        if (d-h == 1) shape.pop_back();
        else shape.back() = d-h;
        Vec extra = product(shape, g, r, n-low);
        for (int i = low; i < n; ++i) g[i] = F(0) - extra[i-low];
        return g;
    }

public:
    BoxSeries(const Shape& dimensions, Transform transform)
        : transform_(std::move(transform)) {
        for (int d : dimensions) {
            if (d <= 0) throw std::invalid_argument("nonpositive radix");
            if (d > (1 << 29)/n_) throw std::length_error("box volume");
            if (d != 1) shape_.push_back(d);
            n_ *= d;
        }
    }
    int size() const { return n_; }

    Vec multiply(const Vec& a, const Vec& b) {
        check(a); check(b);
        return product(shape_, a, b, n_);
    }
    Vec transpose(const Vec& a, const Vec& weights) {
        check(a); check(weights);
        Vec out = product(shape_, a, Vec(weights.rbegin(), weights.rend()), n_);
        std::reverse(out.begin(), out.end());
        return out;
    }
    Vec inverse(const Vec& a, const F& inv_constant) {
        check(a);
        if (!(a[0]*inv_constant == F(1))) throw std::invalid_argument("invalid inverse");
        return invert(shape_, a, inv_constant, n_);
    }
};
} // namespace eez::fast

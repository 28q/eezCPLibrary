#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/ResidueProduct.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/ResidueProduct.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {
// Convolution on the multiplicative monoid of Z / p^k Z (including zero).
// Coefficients need a commutative semiring, F(0), and an ordinary linear
// convolution callback. No division or subtraction is used here.
class ResidueProduct {
    using I = std::int64_t;
    template<class F> using Row = std::vector<F>;
    template<class F> using Level = std::vector<Row<F>>;
    template<class F> using Triangle = std::vector<std::vector<Level<F>>>;

    int p_, k_, n_ = 1;
    // Coordinates at valuation t: (sign, exponent in a cyclic subgroup).
    std::vector<Level<int>> ids_;

    static int power(I x, int e, int m) {
        I a = 1;
        for (; e; e /= 2, x = x*x%m) if (e&1) a = a*x%m;
        return int(a);
    }
    int generator() const {
        if (p_ == 2) return 5;
        int t = p_-1;
        std::vector<int> primes;
        for (int d = 2; I(d)*d <= t; ++d) if (!(t%d)) {
            primes.push_back(d);
            do t /= d; while (!(t%d));
        }
        if (t > 1) primes.push_back(t);
        for (int g = 2; ; ++g) {
            bool ok = true;
            for (int d : primes) if (power(g,(p_-1)/d,p_) == 1) {
                ok = false;
                break;
            }
            if (ok) return k_ > 1 && power(g,p_-1,p_*p_) == 1 ? g+p_ : g;
        }
    }

    template<class F>
    Level<F> collect(const Row<F>& a, int t) const {
        Level<F> y;
        for (const auto& group : ids_[t]) {
            auto& b = y.emplace_back();
            b.reserve(group.size());
            for (int i : group) b.push_back(a[i]);
        }
        return y;
    }
    template<class F>
    Level<F> zeros(int t) const {
        return Level<F>(ids_[t].size(),Row<F>(ids_[t][0].size(),F(0)));
    }

    // Projection onto the next smaller unit group. The transpose copies
    // a coefficient to all its lifts, with no division by the fiber size.
    template<class F>
    static void transfer(Level<F>& large, Level<F>& small, bool adjoint) {
        for (std::size_t s = 0; s < large.size(); ++s) {
            auto& a = large[s];
            auto& b = small[s % small.size()];
            std::size_t j = 0;
            for (std::size_t i = 0; i < a.size(); ++i) {
                if (adjoint) a[i] = a[i] + b[j];
                else b[j] = b[j] + a[i];
                if (++j == b.size()) j = 0;
            }
        }
    }

    template<class F>
    Triangle<F> project(const Row<F>& a, bool empty) const {
        Triangle<F> z(k_);
        for (int t = 0; t < k_; ++t) {
            z[t].reserve(t+1);
            for (int i = 0; i < t; ++i) {
                z[t].push_back(zeros<F>(t));
                if (!empty) transfer(z[t-1][i],z[t][i],false);
            }
            z[t].push_back(empty ? zeros<F>(t) : collect(a,t));
        }
        return z;
    }

    template<class F>
    std::vector<F> suffix(const Triangle<F>& layers, const Row<F>& input) const {
        std::vector<F> sum(k_+1,F(0));
        sum[k_] = input[0];
        for (int i = k_-1; i >= 0; --i) {
            sum[i] = sum[i+1];
            for (const auto& row : layers[i][i])
                for (const auto& v : row) sum[i] = sum[i]+v;
        }
        return sum;
    }

    template<class F, class Conv>
    static void accumulate(const Level<F>& a, const Level<F>& b, Level<F>& c, Conv& conv) {
        const std::size_t d = c[0].size();
        for (std::size_t i = 0; i < c.size(); ++i)
            for (std::size_t j = 0; j < c.size(); ++j) {
                auto v = conv(a[i],b[j]);
                if (v.size() != 2*d-1) throw std::invalid_argument("linear convolution length");
                auto& row = c[i^j];
                for (std::size_t e = 0; e < d; ++e) row[e] = row[e]+v[e];
                for (std::size_t e = d; e < v.size(); ++e) row[e-d] = row[e-d]+v[e];
            }
    }

    template<class F, class Conv>
    Row<F> run(const Row<F>& a, const Row<F>& b, Conv& conv, bool adjoint) const {
        if (a.size() != std::size_t(n_) || b.size() != a.size())
            throw std::invalid_argument("residue array size");
        auto x = project(a,false), y = project(b,adjoint);
        auto sums = suffix(x,a);
        Row<F> out(n_,F(0));
        out[0] = sums[0]*b[0];
        for (int t = k_-1; t >= 0; --t) {
            Level<F> c = adjoint ? collect(b,t) : zeros<F>(t);
            for (int i = 0; i <= t; ++i) {
                int j = t-i;
                if (!adjoint) accumulate(x[t][i],y[t][j],c,conv);
                else {
                    // Inversion fixes the sign and negates the exponent.
                    for (auto& row : x[t][i]) std::reverse(row.begin()+1,row.end());
                    accumulate(x[t][i],c,y[t][j],conv);
                    if (j < t) transfer(y[t-1][j],y[t][j],true);
                }
            }
            const auto& values = adjoint ? y[t][t] : c;
            for (std::size_t s = 0; s < values.size(); ++s)
                for (std::size_t e = 0; e < values[s].size(); ++e) {
                    int id = ids_[t][s][e];
                    out[id] = values[s][e];
                    if (adjoint) out[id] = out[id]+sums[k_-t]*b[0];
                    else out[0] = out[0]+sums[k_-t]*b[id];
                }
        }
        return out;
    }

public:
    ResidueProduct(int prime, int exponent) : p_(prime), k_(exponent) {
        if (p_ < 2 || k_ < 0) throw std::invalid_argument("prime power");
        for (int d = 2; I(d)*d <= p_; ++d)
            if (!(p_%d)) throw std::invalid_argument("composite base");
        for (int i = 0; i < k_; ++i) {
            if (I(n_)*p_ > INT_MAX/4) throw std::length_error("residue modulus");
            n_ *= p_;
        }
        if (!k_) return;
        int g = generator();
        for (int m = n_; m > 1; m /= p_) {
            int signs = p_ == 2 && m >= 4 ? 2 : 1;
            int d = (m-m/p_)/signs, scale = n_/m;
            auto& layer = ids_.emplace_back(signs,Row<int>(d));
            I x = 1;
            for (int i = 0; i < d; ++i) {
                layer[0][i] = int(x)*scale;
                if (signs == 2) layer[1][i] = n_-layer[0][i];
                x = x*g%m;
            }
        }
    }
    int size() const { return n_; }

    // out[k] = sum_{ij = k mod n} a[i] b[j].
    template<class F, class Conv>
    Row<F> multiply(const Row<F>& a, const Row<F>& b, Conv conv) const {
        return run(a,b,conv,false);
    }
    // out[j] = sum_i fixed[i] weights[ij mod n].
    template<class F, class Conv>
    Row<F> transpose(const Row<F>& fixed, const Row<F>& weights, Conv conv) const {
        return run(fixed,weights,conv,true);
    }
};
} // namespace eez::fast

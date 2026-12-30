#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/MultivariateComposition.hpp
// https://28q.github.io/eezCPLibrary/fast/fps/MultivariateComposition.hpp.html
#include <bit>
#include "CompositionPlan.hpp"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/TaylorShift.hpp"
#include <algorithm>
#include <cstddef>
#include <type_traits>
#include <stdexcept>
#include <utility>
#include <variant>
#include <vector>

namespace eez::fast {
namespace multivariate_detail {
namespace ntt = eez::daily::ntt998;
using F = ntt::mint;
using Vec = std::vector<F>;

// A coefficient in the quotient ring of the remaining axes.
// CompositionPlan constructs only the additive identity via Row(0).
struct Row {
    Vec v;
    Row() = default;
    explicit Row(int) {}
    bool operator==(const Row&) const = default;
    friend Row operator+(Row a, const Row& b) {
        if (a.v.empty()) return b;
        for (int i = 0; i < int(b.v.size()); ++i) a.v[i] += b.v[i];
        return a;
    }
    friend Row operator-(Row a, const Row& b) {
        if (a.v.empty()) a.v.resize(b.v.size());
        for (int i = 0; i < int(b.v.size()); ++i) a.v[i] -= b.v[i];
        return a;
    }
};

// Reuse the twiddle table across all calls for the same inner polynomial.
// DIF and DIT use the same roots; reverse indices after the second DFT.
struct Transform {
    Vec root{0,1};
    void run(Vec& a, bool inverse) {
        int n = int(a.size());
        while (int(root.size()) < n) {
            int h = int(root.size());
            F w = F(3).pow((ntt::mod-1)/(2*h));
            root.resize(2*h);
            for (int i = h/2; i < h; ++i) {
                root[2*i] = root[i];
                root[2*i+1] = root[i]*w;
            }
        }
        if (!inverse) {
            for (int h = n/2; h; h /= 2)
                for (int i = 0; i < n; i += 2*h)
                    for (int j = 0; j < h; ++j) {
                        F x = a[i+j], y = a[i+j+h];
                        a[i+j] = x+y;
                        a[i+j+h] = (x-y)*root[h+j];
                    }
        } else {
            for (int h = 1; h < n; h *= 2)
                for (int i = 0; i < n; i += 2*h)
                    for (int j = 0; j < h; ++j) {
                        F x = a[i+j], y = a[i+j+h]*root[h+j];
                        a[i+j] = x+y;
                        a[i+j+h] = x-y;
                    }
            std::reverse(a.begin()+1,a.end());
            F scale = F(n).inv();
            for (F& x : a) x *= scale;
        }
    }
};

struct RowProduct {
    std::vector<int> tail;
    int width;
    Transform ntt_plan{};
    using Rows = std::vector<Row>;
    Rows operator()(const Rows& a, const Rows& b) {
        int len = int(a.size()+b.size()-1);
        Rows out(len);
        auto used = [](const Rows& r) {
            int n = int(r.size());
            while (n && r[n-1].v.empty()) --n;
            return n;
        };
        int na = used(a), nb = used(b);
        if (!na || !nb) return out;
        // As in BoxSeries, colour by the sum of quotients at radix boundaries.
        // The last axis is a full product, so only pad to the actual linear length.
        const int k = int(tail.size())+1;
        const int limit = (na+nb-1)*width;
        const int n = int(std::bit_ceil(unsigned(limit+width-1)));
        std::vector<unsigned char> colour(limit);
        int stride = 1;
        for (int d : tail) {
            stride *= d;
            for (int i = stride, block = 1; i < limit; i += stride, ++block) {
                int delta = block%k;
                for (int j = i; j < i+stride; ++j) {
                    int t = colour[j]+delta;
                    colour[j] = static_cast<unsigned char>(t < k ? t : t-k);
                }
            }
        }
        auto pack = [&](const Rows& r, int size) {
            std::vector<Vec> x(k,Vec(n));
            for (int i = 0; i < size; ++i)
                for (int j = 0; j < int(r[i].v.size()); ++j) {
                    int p = i*width+j;
                    x[colour[p]][p] = r[i].v[j];
                }
            for (auto& v : x) ntt_plan.run(v,false);
            return x;
        };
        auto x = pack(a,na);
        std::vector<Vec> other;
        if (&a != &b) other = pack(b,nb);
        const auto& y = &a == &b ? x : other;
        for (int j = 0; j < limit/width; ++j) out[j].v.resize(width);
        Vec z(n);
        for (int c = 0; c < k; ++c) {
            std::fill(z.begin(),z.end(),F{});
            for (int i = 0; i < k; ++i) {
                const Vec& v = y[(c+k-i)%k];
                for (int j = 0; j < n; ++j) z[j] += x[i][j]*v[j];
            }
            ntt_plan.run(z,true);
            for (int i = 0; i < limit; ++i)
                if (colour[i] == c) out[i/width].v[i%width] = z[i];
        }
        return out;
    }
};

struct ScalarProduct {
    Transform ntt_plan{};
    Vec operator()(const Vec& a, const Vec& b) {
        if (std::min(a.size(),b.size()) <= 24) return ntt::convolution(a,b);
        int len = int(a.size()+b.size()-1);
        int n = int(std::bit_ceil(unsigned(len)));
        Vec x(a);
        x.resize(n);
        ntt_plan.run(x,false);
        if (&a == &b) {
            for (F& t : x) t *= t;
        } else {
            Vec y(b);
            y.resize(n);
            ntt_plan.run(y,false);
            for (int j = 0; j < n; ++j) x[j] *= y[j];
        }
        ntt_plan.run(x,true);
        x.resize(len);
        return x;
    }
};

// Modulo x^3, substitution of v*x+w*x^2 is triangular.
// Avoid padding the length-three axis to a full composition tree.
struct ShortPlan {
    using Rows = std::vector<Row>;
    RowProduct product;
    Rows inner;
    Row square;
    ShortPlan(const Rows& a, RowProduct prod) : product(std::move(prod)), inner(a) {
        if (a.size() == 3) {
            Rows v{a[1]};
            square = product(v,v)[0];
        }
    }
    Row mul(const Row& x, const Row& y) { return product({x},{y})[0]; }
    Rows compose(const Rows& a) {
        Rows b{a[0],mul(a[1],inner[1])};
        if (a.size() == 3) b.push_back(mul(a[1],inner[2])+mul(a[2],square));
        return b;
    }
    Rows project(const Rows& a) {
        Rows b{a[0],mul(a[1],inner[1])};
        if (a.size() == 3) {
            b[1] = b[1]+mul(a[2],inner[2]);
            b.push_back(mul(a[2],square));
        }
        return b;
    }
};

// For the transpose, store the weights reflected in every remaining axis.
// Then multiplication by a ring element is self-adjoint under [top](a*b).
template<class T, class Product, class Plan = CompositionPlan<T,Product>>
struct Axis {
    int n, width, count;
    Plan plan;
    Axis(int d, int w, int c, const std::vector<T>& inner, Product product)
        : n(d), width(w), count(c), plan(inner, std::move(product)) {}

    template<bool transpose>
    Vec step(const Vec& dp, const Vec& ifact) {
        Vec next((transpose ? count+n-1 : count*n)*width);
        for (int u = 0; u < count; ++u) {
            std::vector<T> a(n);
            for (int j = 0; j < n; ++j) {
                auto read = [&](int t) {
                    if constexpr (transpose) return dp[(u*width+t)*n+n-1-j];
                    else return dp[(u+j)*width+t]*ifact[j];
                };
                if constexpr (std::is_same_v<T,F>) a[j] = read(0);
                else {
                    a[j].v.resize(width);
                    for (int t = 0; t < width; ++t) a[j].v[t] = read(t);
                }
            }
            auto b = transpose ? plan.project(a) : plan.compose(a);
            for (int j = 0; j < n; ++j) {
                auto write = [&](int t, F x) {
                    if constexpr (transpose) next[(u+j)*width+t] += x*ifact[j];
                    else next[(u*width+t)*n+j] = x;
                };
                if constexpr (std::is_same_v<T,F>) write(0,b[j]);
                else for (int t = 0; t < int(b[j].v.size()); ++t) write(t,b[j].v[t]);
            }
        }
        return next;
    }
};
using ScalarAxis = Axis<F,ScalarProduct>;
using BoxAxis = Axis<Row,RowProduct>;
using ShortAxis = Axis<Row,RowProduct,ShortPlan>;
} // namespace multivariate_detail

// First axis varies fastest. The inner constant is unrestricted.
class MultivariateCompositionPlan {
public:
    using mint = multivariate_detail::F;
    using Vec = std::vector<mint>;
    static constexpr int max_volume = 1 << 19;
    static constexpr int max_terms = 1 << 22;
private:
    using Stage = std::variant<multivariate_detail::ScalarAxis, multivariate_detail::BoxAxis,
                               multivariate_detail::ShortAxis>;
    int volume_ = 1, terms_ = 1;
    mint constant_;
    std::vector<int> perm_;
    std::vector<Stage> stages_;
    Vec fact_, ifact_;

    void factorials(int size) {
        if (int(fact_.size()) >= size) return;
        fact_.resize(size);
        ifact_.resize(size);
        fact_[0] = 1;
        for (int i = 1; i < size; ++i) fact_[i] = fact_[i-1]*i;
        ifact_.back() = fact_.back().inv();
        for (int i = size-1; i > 0; --i) ifact_[i-1] = ifact_[i]*i;
    }

public:
    MultivariateCompositionPlan(const Vec& g, const std::vector<int>& shape) {
        using namespace multivariate_detail;
        std::vector<std::pair<int,int>> axes;
        for (int d : shape) {
            if (d < 1) throw std::invalid_argument("nonpositive axis length");
            if (d > max_volume/volume_) throw std::length_error("box volume");
            if (d > 1) axes.emplace_back(d,volume_);
            volume_ *= d;
            terms_ += d-1;
        }
        if (g.size() != std::size_t(volume_)) throw std::invalid_argument("inner size");
        constant_ = g[0];
        factorials(terms_);
        std::sort(axes.begin(),axes.end());
        std::vector<int> dims;
        perm_.push_back(0);
        for (auto [d,stride] : axes) {
            dims.push_back(d);
            int m = int(perm_.size());
            for (int j = 1; j < d; ++j)
                for (int i = 0; i < m; ++i) perm_.push_back(perm_[i]+j*stride);
        }
        int skip = 1, count = 1;
        for (int i = 0; i < int(dims.size()); ++i) {
            int n = dims[i], width = volume_/skip/n;
            // g_i = G(0,...,0,x_i,...) - G(0,...,0,0,...).
            if (width == 1) {
                Vec inner(n);
                for (int j = 1; j < n; ++j) inner[j] = g[perm_[skip*j]];
                stages_.emplace_back(std::in_place_type<ScalarAxis>,
                                     n,1,count,inner,ScalarProduct{});
            } else {
                std::vector<Row> inner(n);
                for (int j = 1; j < n; ++j) {
                    inner[j].v.resize(width);
                    for (int t = 0; t < width; ++t)
                        inner[j].v[t] = g[perm_[skip*(j+n*t)]];
                }
                RowProduct prod{{dims.begin()+i+1,dims.end()},width};
                if (n <= 3)
                    stages_.emplace_back(std::in_place_type<ShortAxis>,
                                         n,width,count,inner,std::move(prod));
                else
                    stages_.emplace_back(std::in_place_type<BoxAxis>,
                                         n,width,count,inner,std::move(prod));
            }
            count += n-1;
            skip *= n;
        }
    }
    int size() const { return volume_; }
    int terms() const { return terms_; }

    Vec compose(const Vec& f) {
        Vec dp(terms_);
        if (constant_ == mint{}) {
            std::copy_n(f.begin(),std::min(f.size(),dp.size()),dp.begin());
        } else {
            if (f.size() > max_terms) throw std::length_error("Taylor shift length");
            dp = eez::daily::taylor_shift<mint>(f,constant_,0,1,
                eez::daily::ntt998::convolution,[](mint x) { return x.inv(); });
            dp.resize(terms_);
        }
        // dp[u] starts at f^(u)(g[0]). Reintroduce axes from largest to smallest.
        for (int u = 0; u < terms_; ++u) dp[u] *= fact_[u];
        for (auto it = stages_.rbegin(); it != stages_.rend(); ++it)
            dp = std::visit([&](auto& a) { return a.template step<false>(dp,ifact_); },*it);
        Vec out(volume_);
        for (int i = 0; i < volume_; ++i) out[perm_[i]] = dp[i];
        return out;
    }

    // out[j] = dot(weights, g^j), including the effect of g[0].
    Vec project(const Vec& weights, std::size_t m) {
        if (weights.size() != perm_.size()) throw std::invalid_argument("weight size");
        if (m > max_terms) throw std::length_error("projection length");
        if (!m) return {};
        Vec dp(volume_);
        for (int i = 0; i < volume_; ++i) dp[volume_-1-i] = weights[perm_[i]];
        for (auto& stage : stages_)
            dp = std::visit([&](auto& a) { return a.template step<true>(dp,ifact_); },stage);
        dp.resize(m);
        if (constant_ != mint{}) {
            // Transpose Taylor shift: j! sum_i dp[i] c^(j-i)/(j-i)!.
            factorials(int(m));
            Vec a(m);
            mint power = 1;
            for (std::size_t i = 0; i < m; ++i) {
                a[i] = power*ifact_[i];
                power *= constant_;
            }
            dp = eez::daily::ntt998::convolution(dp,a);
            dp.resize(m);
        }
        for (int i = 0; i < int(m) && i < int(fact_.size()); ++i) dp[i] *= fact_[i];
        return dp;
    }
};

inline auto multivariate_compose(const MultivariateCompositionPlan::Vec& f,
                                 const MultivariateCompositionPlan::Vec& g,
                                 const std::vector<int>& shape) {
    return MultivariateCompositionPlan(g,shape).compose(f);
}
} // namespace eez::fast

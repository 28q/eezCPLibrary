#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/convolution/SetPartitions.hpp
// https://28q.github.io/eezCPLibrary/fast/convolution/SetPartitions.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast::set_partitions {
namespace detail {
using Size = std::size_t;

template<class T>
int dimension(const std::vector<T>& f) {
    static_assert(!std::is_same_v<T,bool>);
    if (!std::has_single_bit(f.size()))
        throw std::invalid_argument("expected power-of-two table");
    return int(std::bit_width(f.size()))-1;
}

// Subset convolution by one fixed highest-bit slice, shared by the
// different coefficient shifts at this level. Reversing both input and
// output (complementing masks) gives the transpose of the same map.
template<class T>
class Layer {
    int n_, stride_;
    Size h_;
    const T* slice_;
    std::vector<unsigned char> rank_;
    std::vector<T> fixed_, work_;
    static constexpr int direct = 6;

    void lift(std::vector<T>& a,const T* f,Size flip) {
        std::fill(a.begin(),a.end(),T(0));
        for (Size s = 0; s < h_; ++s)
            a[s*stride_+rank_[s]] = f[s^flip];
        for (Size bit = 1; bit < h_; bit *= 2)
            for (Size lo = 0; lo < h_; lo += 2*bit)
                for (Size s = lo; s < lo+bit; ++s) {
                    auto* v = a.data()+s*stride_;
                    auto* u = v+bit*stride_;
                    for (int i = 0; i <= rank_[s]; ++i) u[i] += v[i];
                }
    }

public:
    Layer(int n,const T* slice): n_(n),stride_(n+1),h_(Size(1)<<n),slice_(slice) {
        if (n_ <= direct) return;
        if (h_ > work_.max_size()/stride_) throw std::length_error("rank table");
        rank_.resize(h_);
        for (Size s = 0; s < h_; ++s) rank_[s] = std::popcount(s);
        fixed_.assign(h_*stride_,T(0));
        work_.assign(h_*stride_,T(0));
        lift(fixed_,slice_,0);
    }

    // Add the product into out. src and out are disjoint h_-element ranges.
    void accumulate(const T* src,T* out,bool transpose = false) {
        Size flip = transpose ? h_-1 : 0;
        if (n_ <= direct) {
            for (Size s = 0; s < h_; ++s) {
                Size t = s;
                for (;;) {
                    out[s^flip] += slice_[s^t]*src[t^flip];
                    if (!t) break;
                    t = (t-1)&s;
                }
            }
            return;
        }
        lift(work_,src,flip);
        // At mask s only ranks >= |s| can contribute to the final
        // diagonal at a superset. Multiply high to low to reuse work_.
        for (Size s = 0; s < h_; ++s) {
            int k = rank_[s];
            const T* x = fixed_.data()+s*stride_;
            T* y = work_.data()+s*stride_;
            for (int r = std::min(2*k,n_); r >= k; --r) {
                T sum(0);
                for (int j = r-k; j <= k; ++j) sum += x[j]*y[r-j];
                y[r] = sum;
            }
        }
        for (Size bit = 1; bit < h_; bit *= 2)
            for (Size lo = 0; lo < h_; lo += 2*bit)
                for (Size s = lo; s < lo+bit; ++s) {
                    int k = rank_[s];
                    auto* v = work_.data()+s*stride_;
                    auto* u = v+bit*stride_;
                    for (int i = k+1; i <= std::min(n_,2*k); ++i) u[i] -= v[i];
                }
        for (Size s = 0; s < h_; ++s)
            out[s^flip] += work_[s*stride_+rank_[s]];
    }
};

template<class T>
std::vector<T> forward(const std::vector<T>& f,const std::vector<T>& c,int n) {
    std::vector<std::vector<T>> rows;
    for (const auto& x : c) rows.push_back({x});
    for (int i = 0; i < n; ++i) {
        Size h = Size(1)<<i;
        Layer<T> layer(i,f.data()+h);
        // A new mask partitions uniquely by the block containing bit i.
        // Its remaining blocks use the next coefficient shift.
        for (int j = 0; j < n-i; ++j) {
            rows[j].resize(2*h,T(0));
            layer.accumulate(rows[j+1].data(),rows[j].data()+h);
        }
        rows.pop_back();
    }
    return std::move(rows[0]);
}

template<class T>
std::vector<T> backward(const std::vector<T>& f,const std::vector<T>& w,int n) {
    if (w.size() != f.size()) throw std::invalid_argument("weight length");
    std::vector<std::vector<T>> rows{w};
    for (int i = n-1; i >= 0; --i) {
        Size h = Size(1)<<i;
        Layer<T> layer(i,f.data()+h);
        std::vector<std::vector<T>> next(n-i+1,std::vector<T>(h,T(0)));
        for (int j = 0; j < n-i; ++j) {
            for (Size s = 0; s < h; ++s) next[j][s] += rows[j][s];
            layer.accumulate(rows[j].data()+h,next[j+1].data(),true);
        }
        rows.swap(next);
    }
    std::vector<T> ans;
    for (const auto& a : rows) ans.push_back(a[0]);
    return ans;
}
} // namespace detail

// For each mask S sum c[|partition|] * product f[block] over all
// unordered partitions of S. No factorial inverses, even in small characteristic.
template<class T>
std::vector<T> transform(const std::vector<T>& f,const std::vector<T>& c) {
    int n = detail::dimension(f);
    if (!(f[0] == T(0)) || detail::Size(n+1) != c.size())
        throw std::invalid_argument("block table or coefficients");
    return detail::forward(f,c,n);
}

template<class T>
std::vector<T> project(const std::vector<T>& f,const std::vector<T>& w) {
    int n = detail::dimension(f);
    if (!(f[0] == T(0))) throw std::invalid_argument("empty block");
    return detail::backward(f,w,n);
}

template<class T>
std::vector<T> exp(const std::vector<T>& f) {
    int n = detail::dimension(f);
    if (!(f[0] == T(0))) throw std::invalid_argument("exp constant");
    std::vector<T> a(f.size(),T(0));
    a[0] = T(1);
    for (int i = 0; i < n; ++i) {
        auto h = detail::Size(1)<<i;
        detail::Layer<T>(i,f.data()+h).accumulate(a.data(),a.data()+h);
    }
    return a;
}

template<class T>
std::vector<T> log(const std::vector<T>& f) {
    int n = detail::dimension(f);
    if (!(f[0] == T(1))) throw std::invalid_argument("log constant");
    std::vector<T> c(n+1,T(0));
    if (n) c[1] = T(1);
    for (int k = 1; k < n; ++k) c[k+1] = T(-k)*c[k];
    return detail::forward(f,c,n);
}

// Ordinary polynomial coefficients in ascending order. The empty-set
// coefficient of the series f is unrestricted.
template<class T>
std::vector<T> compose(const std::vector<T>& f,const std::vector<T>& coeff) {
    int n = detail::dimension(f);
    std::vector<T> c(n+1,T(0));
    for (auto p = coeff.rbegin(); p != coeff.rend(); ++p) {
        for (int k = n; k > 0; --k) {
            c[k] = f[0]*c[k];
            c[k] += T(k)*c[k-1];
        }
        c[0] = f[0]*c[0];
        c[0] += *p;
    }
    return detail::forward(f,c,n);
}

template<class T>
std::vector<T> power_projection(const std::vector<T>& f,const std::vector<T>& w,int count) {
    int n = detail::dimension(f);
    if (count < 0 || f.size() != w.size()) throw std::invalid_argument("weight length or count");
    if (!count) return {};
    auto z = detail::backward(f,w,n);
    std::vector<T> result;
    result.reserve(count);
    for (int i = 0; i < count; ++i) {
        result.push_back(z[0]);
        // Transpose the derivative recurrence of one Horner step.
        for (int k = 0; k < n; ++k) {
            z[k] = f[0]*z[k];
            z[k] += T(k+1)*z[k+1];
        }
        z[n] = f[0]*z[n];
    }
    return result;
}
} // namespace eez::fast::set_partitions

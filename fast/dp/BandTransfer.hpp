#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/BandTransfer.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/BandTransfer.hpp.html
#include <algorithm>
#include <climits>
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast::band {

template<class F>
struct Touch { int x,y; F scale,bias; };

template<class F>
struct Result { std::vector<F> right,top,values; };

namespace detail {

template<class F, class Conv>
class Sweep {
    using Vec = std::vector<F>;
    const std::vector<int>& lo_;
    const std::vector<int>& hi_;
    const std::vector<Touch<F>>& touch_;
    Conv& conv_;
    Result<F> out_;
    std::vector<int> ids_;
    Vec fact_, inv_;

    bool precedes(int i,int j) const {
        const auto& a = touch_[i];
        const auto& b = touch_[j];
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    }
    Vec mul(const Vec& a, const Vec& b) {
        Vec c = conv_(a,b);
        if (c.size() != a.size()+b.size()-1)
            throw std::invalid_argument("band convolution length");
        return c;
    }

    // Input at offset i along one side reaches offset j on the opposite
    // side via C(d-1+j-i,d-1) walks, and offset j on the adjacent output
    // side via C(j+k-1-i,j), where k is the input side length.
    void side(const Vec& a, Vec& opposite, Vec& adjacent) {
        const int k = int(a.size()), d = int(adjacent.size());
        if (std::all_of(a.begin(),a.end(),[](const F& x){ return x == F(0); })) return;
        Vec kernel;
        kernel.reserve(k+d-1);
        for (int i=0; i<k; ++i) kernel.push_back(fact_[d-1+i]*inv_[d-1]*inv_[i]);
        auto c = mul(a,kernel);
        for (int j=0; j<k; ++j) opposite[j] = opposite[j]+c[j];
        Vec scaled;
        scaled.reserve(k);
        for (int i=0; i<k; ++i) scaled.push_back(a[i]*inv_[k-1-i]);
        kernel.assign(fact_.begin(),fact_.begin()+k+d-1);
        c = mul(scaled,kernel);
        for (int j=0; j<d; ++j) adjacent[j] = adjacent[j]+c[k-1+j]*inv_[j];
    }

    void plain(int l,int r,int b,int t,int a,int z) {
        std::sort(ids_.begin()+a,ids_.begin()+z,[&](int i,int j){ return precedes(i,j); });
        for (int x=l; x<r; ++x) {
            F s = out_.top[x];
            for (int y=b; y<t; ++y) {
                bool active = lo_[x] <= y && y < hi_[x];
                s = active ? s+out_.right[y] : F(0);
                if (a<z) {
                    int id = ids_[a];
                    const auto& p = touch_[id];
                    if (p.x == x && p.y == y) {
                        if (active) s = p.scale*s+p.bias;
                        out_.values[id] = s;
                        ++a;
                    }
                }
                out_.right[y] = s;
            }
            out_.top[x] = s;
        }
    }

    // The two boundary slices are overwritten in place. Process the
    // southwest corner first and the northeast corner last.
    void visit(int l,int r,int b,int t,int a,int z) {
        auto left = out_.right.begin()+b, bottom = out_.top.begin()+l;
        int w = r-l, h = t-b;
        if (hi_[r-1] <= b || lo_[l] >= t) {
            std::fill(left,left+h,F(0));
            std::fill(bottom,bottom+w,F(0));
            return;
        }
        if (std::min(w,h) <= 80) {
            plain(l,r,b,t,a,z);
            return;
        }
        if (a == z && lo_[r-1] <= b && hi_[l] >= t) {
            Vec right(h,F(0)), top(w,F(0));
            side(Vec(left,left+h),right,top);
            side(Vec(bottom,bottom+w),top,right);
            std::copy(right.begin(),right.end(),left);
            std::copy(top.begin(),top.end(),bottom);
            return;
        }
        int x = l+w/2, y = b+h/2;
        auto split = [&](int i,int j,auto pred) {
            return int(std::partition(ids_.begin()+i,ids_.begin()+j,pred)-ids_.begin());
        };
        auto below = [&](int i){ return touch_[i].y < y; };
        int c = split(a,z,[&](int i){ return touch_[i].x < x; });
        int u = split(a,c,below), v = split(c,z,below);
        visit(l,x,b,y,a,u);
        visit(x,r,b,y,c,v);
        visit(l,x,y,t,u,c);
        visit(x,r,y,t,v,z);
    }

public:
    Sweep(const std::vector<int>& lo,const std::vector<int>& hi,
          const std::vector<Touch<F>>& touch,Conv& conv)
        : lo_(lo), hi_(hi), touch_(touch), conv_(conv) {}

    Result<F> run(Vec left,Vec bottom) {
        static_assert(!std::is_same_v<F,bool>, "use an exact field type");
        if (left.empty() || bottom.empty() || lo_.size()!=bottom.size() || hi_.size()!=bottom.size())
            throw std::invalid_argument("band shape");
        if (left.size()>INT_MAX/4 || bottom.size()>INT_MAX/4 || touch_.size()>INT_MAX/4)
            throw std::length_error("band size");
        int w = int(bottom.size()), h = int(left.size());
        for (int i=0; i<w; ++i)
            if (lo_[i]<0 || lo_[i]>hi_[i] || hi_[i]>h ||
                (i && (lo_[i]<lo_[i-1] || hi_[i]<hi_[i-1])))
                throw std::invalid_argument("band boundaries");
        for (const auto& p : touch_)
            if (p.x<0 || p.x>=w || p.y<0 || p.y>=h)
                throw std::out_of_range("band touch");
        ids_.resize(touch_.size());
        std::iota(ids_.begin(),ids_.end(),0);
        std::sort(ids_.begin(),ids_.end(),[&](int i,int j){ return precedes(i,j); });
        for (int j=1; j<int(ids_.size()); ++j)
            if (!precedes(ids_[j-1],ids_[j])) throw std::invalid_argument("band duplicate");

        int n = w+h-2;
        fact_.reserve(n+1);
        fact_.push_back(F(1));
        for (int i=1; i<=n; ++i) fact_.push_back(fact_.back()*F(i));
        if (fact_[n] == F(0)) throw std::domain_error("band factorial");
        inv_.assign(n+1,F(0));
        inv_[n] = fact_[n].inv();
        for (int i=n; i>0; --i) inv_[i-1] = inv_[i]*F(i);
        out_ = {std::move(left),std::move(bottom),Vec(ids_.size(),F(0))};
        visit(0,w,0,h,0,int(ids_.size()));
        return std::move(out_);
    }
};

} // namespace detail

// x grows right, y grows up. An active cell sums the incoming values;
// an optional point rule then replaces that sum s by scale*s + bias.
template<class F,class Conv>
Result<F> transfer(const std::vector<int>& lower, const std::vector<int>& upper,
                   std::vector<F> left, std::vector<F> bottom,
                   const std::vector<Touch<F>>& touches, Conv convolution) {
    return detail::Sweep<F,Conv>(lower,upper,touches,convolution)
        .run(std::move(left),std::move(bottom));
}

// Count weakly increasing sequences with lower[i] <= x[i] < upper[i].
template<class F,class Conv>
F count(int m, std::vector<int> lower, std::vector<int> upper, Conv convolution) {
    if (m<=0 || lower.size()!=upper.size()) throw std::invalid_argument("band count");
    if (m>INT_MAX/4 || lower.size()>=INT_MAX/4) throw std::length_error("band size");
    int n = int(lower.size());
    if (!n) return F(1);
    for (int i=0; i<n; ++i)
        if (lower[i]<0 || lower[i]>upper[i] || upper[i]>m)
            throw std::invalid_argument("band bounds");
    for (int i=1; i<n; ++i) lower[i] = std::max(lower[i],lower[i-1]);
    for (int i=n-1; i>0; --i) upper[i-1] = std::min(upper[i-1],upper[i]);
    for (int i=0; i<n; ++i) if (lower[i]>=upper[i]) return F(0);
    // The chosen value x[i] is the height where a path crosses from
    // column i to i+1. The overlap of these columns is [lo[i],hi[i]).
    lower.insert(lower.begin(),0);
    upper.push_back(m);
    std::vector<F> left(m,F(0));
    left[0] = F(1);
    return transfer(lower,upper,std::move(left),std::vector<F>(n+1,F(0)),
                    {},std::move(convolution)).right.back();
}

} // namespace eez::fast::band

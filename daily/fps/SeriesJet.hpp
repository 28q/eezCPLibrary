#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/SeriesJet.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/SeriesJet.hpp.html
#include "FPS.hpp"

namespace eez::daily::fps998 {
using ntt998::mint;
using ntt998::usize;

// Forward-mode AD over F[x]/(x^n). Each tangent is a full series.
// An empty tangent array represents a constant, compatible with any dimension.
class SeriesJet {
    Series value_;
    std::vector<Series> tangent_;

    SeriesJet(Series v,std::vector<Series> d)
        : value_(std::move(v)),tangent_(std::move(d)) {}
    static usize dimension(const SeriesJet& a,const SeriesJet& b) {
        if (a.size()!=b.size()) throw std::invalid_argument("different jet precisions");
        if (a.dim() && b.dim() && a.dim()!=b.dim())
            throw std::invalid_argument("different jet dimensions");
        return std::max(a.dim(),b.dim());
    }
    SeriesJet chain(Series value,const Series& slope) const {
        std::vector<Series> grad;
        grad.reserve(dim());
        for (const auto& d:tangent_) grad.push_back(d.mul(slope,size()));
        return SeriesJet(std::move(value),std::move(grad));
    }
public:
    static SeriesJet constant(const Series& a,usize n) { return SeriesJet(a.pre(n),{}); }
    static SeriesJet seed(Series value,std::vector<Series> directions) {
        for (auto& v:directions) v.resize(value.size());
        return SeriesJet(std::move(value),std::move(directions));
    }
    static SeriesJet variable(const Series& a,usize n,usize id=0,usize count=1) {
        if (id>=count) throw std::out_of_range("jet variable index");
        std::vector<Series> grad(count,Series(n));
        if (n) grad[id][0]=1;
        return SeriesJet(a.pre(n),std::move(grad));
    }
    usize size() const { return value_.size(); }
    usize dim() const { return tangent_.size(); }
    const Series& value() const { return value_; }
    Series partial(usize id) const { return dim() ? tangent_.at(id) : Series(size()); }

    friend SeriesJet operator+(SeriesJet a,const SeriesJet& b) {
        dimension(a,b);
        a.value_+=b.value_;
        if (!a.dim()) a.tangent_=b.tangent_;
        else for (usize i=0; i<b.dim(); ++i) a.tangent_[i]+=b.tangent_[i];
        return a;
    }
    friend SeriesJet operator*(const SeriesJet& a,const SeriesJet& b) {
        const usize n=a.size(),d=dimension(a,b);
        std::vector<Series> grad(d);
        for (usize i=0; i<d; ++i) {
            if (a.dim()) grad[i]=a.tangent_[i].mul(b.value_,n);
            if (b.dim()) grad[i]+=b.tangent_[i].mul(a.value_,n);
        }
        return SeriesJet(a.value_.mul(b.value_,n),std::move(grad));
    }
    friend SeriesJet operator+(SeriesJet a,mint c) {
        if (a.size()) a.value_[0]+=c;
        return a;
    }
    friend SeriesJet operator+(mint c,SeriesJet a) { return std::move(a)+c; }
    friend SeriesJet operator*(SeriesJet a,mint c) {
        a.value_*=c;
        for (auto& d:a.tangent_) d*=c;
        return a;
    }
    friend SeriesJet operator*(mint c,SeriesJet a) { return std::move(a)*c; }
    SeriesJet operator-() const { return *this*mint(-1); }
    friend SeriesJet operator-(SeriesJet a,const SeriesJet& b) { return std::move(a)+(-b); }
    friend SeriesJet operator-(SeriesJet a,mint c) { return std::move(a)+(-c); }
    friend SeriesJet operator-(mint c,const SeriesJet& a) { return (-a)+c; }
    friend SeriesJet operator/(const SeriesJet& a,const SeriesJet& b) { return a*b.inv(); }
    friend SeriesJet operator/(SeriesJet a,mint c) { return std::move(a)*c.inv(); }
    friend SeriesJet operator/(mint c,const SeriesJet& b) { return b.inv()*c; }

    SeriesJet inv() const {
        auto r=value_.inv(size());
        auto slope=-r.mul(r,size());
        return chain(std::move(r),slope);
    }
    SeriesJet exp() const {
        auto r=value_.exp(size());
        return chain(r,r);
    }
    SeriesJet log() const { return chain(value_.log(size()),value_.inv(size())); }
    SeriesJet pow(std::uint64_t k) const {
        if (!k) return chain(Series{1}.pre(size()),{});
        if (k==1) return *this;
        auto p=value_.pow(k-1,size());
        return chain(p.mul(value_,size()),p*mint(k));
    }
};
} // namespace eez::daily::fps998

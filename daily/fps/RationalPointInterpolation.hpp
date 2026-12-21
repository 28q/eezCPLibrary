#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/RationalPointInterpolation.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/RationalPointInterpolation.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Field>
struct RationalPointInterpolant {
    std::vector<Field> numerator,denominator; // Low degree first, denominator monic.
};

// Exact-field interpolation with distinct x and degree bounds p+q<n.
template<class Field>
std::optional<RationalPointInterpolant<Field>> rational_point_interpolation(
    std::span<const Field> x,std::span<const Field> y,std::size_t p,std::size_t q) {
    const auto n=x.size();
    if (y.size()!=n||p>=n||q>=n-p) throw std::invalid_argument("rational interpolation dimensions");
    using Poly=std::vector<Field>;
    auto trim=[](Poly& f) { while (!f.empty()&&f.back()==Field{}) f.pop_back(); };
    auto evaluate=[](const Poly& f,const Field& a) {
        Field value{};
        for (std::size_t i=f.size();i>0;--i) value=value*a+f[i-1];
        return value;
    };
    Poly vanishing{Field{1}},values(n);
    for (std::size_t i=0;i<n;++i) {
        const Field gap=evaluate(vanishing,x[i]);
        if (gap==Field{}) throw std::invalid_argument("repeated rational interpolation point");
        const Field c=(y[i]-evaluate(values,x[i]))/gap;
        for (std::size_t j=0;j<=i;++j) values[j]=values[j]+vanishing[j]*c;
        vanishing.push_back(Field{});
        for (std::size_t j=vanishing.size()-1;j>0;--j)
            vanishing[j]=vanishing[j-1]-vanishing[j]*x[i];
        vanishing[0]=Field{}-vanishing[0]*x[i];
    }
    trim(values);
    if (values.empty()) return RationalPointInterpolant<Field>{{},{Field{1}}};
    Poly prev=std::move(vanishing),r=std::move(values),prev_s,s{Field{1}};
    while (r.size()-1>p) {
        const Field inv=Field{1}/r.back();
        const auto count=prev.size()-r.size()+1;
        Poly next_s=std::move(prev_s);
        next_s.resize(std::max(next_s.size(),s.size()+count-1));
        for (std::size_t i=count;i>0;--i) {
            const auto k=i-1;
            const Field a=prev[k+r.size()-1]*inv;
            for (std::size_t j=0;j<r.size();++j) prev[k+j]=prev[k+j]-a*r[j];
            for (std::size_t j=0;j<s.size();++j) next_s[k+j]=next_s[k+j]-a*s[j];
        }
        trim(prev);
        if (prev.empty()) return std::nullopt;
        trim(next_s);
        prev.swap(r);
        prev_s=std::move(s);
        s=std::move(next_s);
    }
    if (s.size()-1>q) return std::nullopt;
    for (const auto& a:x) if (evaluate(s,a)==Field{}) return std::nullopt;
    const Field scale=Field{1}/s.back();
    for (auto& c:r) c=c*scale;
    for (auto& c:s) c=c*scale;
    return RationalPointInterpolant<Field>{std::move(r),std::move(s)};
}

} // namespace eez::daily

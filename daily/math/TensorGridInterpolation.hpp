#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/TensorGridInterpolation.hpp
// https://28q.github.io/eezCPLibrary/daily/math/TensorGridInterpolation.hpp.html
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class F>
class TensorGridInterpolation {
    std::vector<std::vector<F>> nodes_,weight_;
    std::vector<F> grid_;

    static F unit_inverse(F x) {
        if(x==F{0}) throw std::invalid_argument("duplicate tensor interpolation node");
        const F u=[&] {
            if constexpr(requires { x.inv(); }) return x.inv();
            else return F{1}/x;
        }();
        if(!(x*u==F{1})) throw std::invalid_argument("nonunit tensor node difference");
        return u;
    }

public:
    struct ValueGradient { F value; std::vector<F> gradient; };

    TensorGridInterpolation(std::vector<std::vector<F>> nodes,std::vector<F> grid)
        : nodes_(std::move(nodes)),weight_(nodes_.size()),grid_(std::move(grid)) {
        std::size_t volume=1;
        for(const auto& x:nodes_) {
            if(x.empty()) throw std::invalid_argument("empty interpolation axis");
            if(x.size()>std::numeric_limits<std::size_t>::max()/volume)
                throw std::length_error("tensor volume overflows");
            volume*=x.size();
        }
        if(volume!=grid_.size()) throw std::invalid_argument("tensor volume mismatch");
        for(std::size_t axis=0;axis<nodes_.size();++axis) {
            const auto& x=nodes_[axis];
            auto& w=weight_[axis];
            w.resize(x.size());
            for(std::size_t i=0;i<x.size();++i) {
                F den{1};
                for(std::size_t j=0;j<x.size();++j) if(i!=j) den=den*(x[i]-x[j]);
                w[i]=unit_inverse(den);
            }
        }
    }

    ValueGradient evaluate(std::span<const F> point) const {
        const auto d=nodes_.size();
        if(d!=point.size()) throw std::invalid_argument("tensor query dimension mismatch");
        std::vector<std::vector<F>> val(d),deriv(d);
        for(std::size_t a=0;a<d;++a) {
            const auto n=nodes_[a].size();
            val[a].resize(n);deriv[a].resize(n);
            std::vector<F> pref(n+1,F{1}),diff(n+1,F{0});
            for(std::size_t i=0;i<n;++i) {
                const auto t=point[a]-nodes_[a][i];
                pref[i+1]=pref[i]*t;
                diff[i+1]=diff[i]*t+pref[i];
            }
            F tail{1},dtail{0};
            for(auto i=n;i-- >0;) {
                const auto w=weight_[a][i],t=point[a]-nodes_[a][i];
                val[a][i]=pref[i]*tail*w;
                deriv[a][i]=(diff[i]*tail+pref[i]*dtail)*w;
                dtail=dtail*t+tail;
                tail=tail*t;
            }
        }
        ValueGradient out{F{0},std::vector<F>(d,F{0})};
        std::vector<std::size_t> idx(d);
        std::vector<F> left(d+1,F{1});
        for(std::size_t i=0;i<grid_.size();++i) {
            auto q=i;
            for(auto a=d;a-- >0;) { idx[a]=q%nodes_[a].size();q/=nodes_[a].size(); }
            for(std::size_t a=0;a<d;++a) left[a+1]=left[a]*val[a][idx[a]];
            out.value=out.value+grid_[i]*left.back();
            F right=grid_[i];
            for(auto a=d;a-- >0;) {
                out.gradient[a]=out.gradient[a]+left[a]*deriv[a][idx[a]]*right;
                right=right*val[a][idx[a]];
            }
        }
        return out;
    }
};
}  // namespace eez::daily

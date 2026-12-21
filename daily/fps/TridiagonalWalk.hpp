#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/TridiagonalWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/fps/TridiagonalWalk.hpp.html
#include "ContinuedFraction.hpp"

namespace eez::daily::fps998 {
class TridiagonalWalk {
    Series stay,up,down,q;
    // det(I-xT) restricted to [l,r).
    Series determinant(usize l,usize r) const {
        return continuant_detail::product(l,r,[&](usize i) {
            Series a{1,-stay[i]},b;
            if (i+1<r) b={0,0,-up[i]*down[i]};
            a.trim();
            b.trim();
            return continuant_detail::Matrix{std::move(a),std::move(b),{1},{}};
        }).a;
    }
    mint path(usize s,usize t) const {
        if (std::max(s,t)>=stay.size()) throw std::out_of_range("walk endpoint");
        mint c=1;
        for (usize i=s; i<t; ++i) c*=up[i];
        for (usize i=t; i<s; ++i) c*=down[i];
        return c;
    }
public:
    TridiagonalWalk(Series diagonal,Series forward,Series backward)
        : stay(std::move(diagonal)),up(std::move(forward)),down(std::move(backward)) {
        if (stay.empty() || up.size()!=stay.size()-1 || down.size()!=up.size())
            throw std::invalid_argument("walk dimensions");
        q=determinant(0,stay.size());
    }
    Series characteristic() const { return q.pre(stay.size()+1).rev(); }

    // Cofactor = weight of the unique simple path times the determinants
    // of the two intervals left after deleting that path.
    Fraction walks(usize s,usize t) const {
        const auto c=path(s,t);
        if (c==0) return {{},{1}};
        const auto l=std::min(s,t),r=std::max(s,t);
        auto p=determinant(0,l)*determinant(r+1,stay.size());
        return {(p*c)<<(r-l),q};
    }
    Fraction first_hit(usize s,usize t) const {
        auto c=path(s,t);
        if (s==t) return {{1},{1}};
        if (c==0) return {{},{1}};
        // Divide by the generating function of returns to t.
        if (s<t) return {(determinant(0,s)*c)<<(t-s),determinant(0,t)};
        return {(determinant(s+1,stay.size())*c)<<(s-t),determinant(t+1,stay.size())};
    }
    Fraction first_return(usize s) const {
        auto [p,d]=walks(s,s);
        auto num=p-d;
        num.trim();
        return {std::move(num),std::move(p)};
    }
};
} // namespace eez::daily::fps998

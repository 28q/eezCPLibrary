#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/RegisteredRectangleAddSum.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/RegisteredRectangleAddSum.hpp.html
#include "RegisteredFenwick2D.hpp"
#include "SeparableRectangleSum.hpp"
#include <algorithm>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

// Ring weights; updates apply to integer lattice points of a half-open rectangle.
template<class T>
class RegisteredRectangleAddSum {
    using C=long long;
    struct Moment {
        T w{},wx{},wy{},wxy{};
        friend Moment operator+(const Moment& a,const Moment& b) {
            return {a.w+b.w,a.wx+b.wx,a.wy+b.wy,a.wxy+b.wxy};
        }
    };
    using Tree=RegisteredFenwick2D<Moment>;

public:
    using Rectangle=HalfOpenRectangle<C>;

private:
    using Point=typename Tree::Point;
    std::vector<Rectangle> allowed_;
    std::optional<Tree> table_;
    static auto order(const Rectangle& a) { return std::tie(a.left,a.bottom,a.right,a.top); }
    static bool nonempty(const Rectangle& a) {
        if(a.right<a.left || a.top<a.bottom)throw std::invalid_argument("RegisteredRectangleAddSum inverted rectangle");
        return a.left<a.right && a.bottom<a.top;
    }
    void corner(C x,C y,const T& w) {
        const T X(x),Y(y),wx=w*X;
        table_->add(x,y,{w,wx,w*Y,wx*Y});
    }

public:
    explicit RegisteredRectangleAddSum(const std::vector<Rectangle>& allowed) {
        for(const auto& r:allowed)if(nonempty(r))allowed_.push_back(r);
        std::sort(allowed_.begin(),allowed_.end(),[](const auto& a,const auto& b){return order(a)<order(b);});
        allowed_.erase(std::unique(allowed_.begin(),allowed_.end(),[](const auto& a,const auto& b){
            return order(a)==order(b);
        }),allowed_.end());
        std::vector<Point> points;
        if(allowed_.size()>points.max_size()/4)throw std::length_error("RegisteredRectangleAddSum size");
        points.reserve(allowed_.size()*4);
        for(const auto& r:allowed_){
            points.emplace_back(r.left,r.bottom);points.emplace_back(r.left,r.top);
            points.emplace_back(r.right,r.bottom);points.emplace_back(r.right,r.top);
        }
        table_.emplace(points);
    }
    bool add(const Rectangle& r,const T& value) {
        if(!nonempty(r))return true;
        if(!std::binary_search(allowed_.begin(),allowed_.end(),r,[](const auto& a,const auto& b){
            return order(a)<order(b);
        }))return false;
        const T minus=T{}-value;
        corner(r.left,r.bottom,value);corner(r.left,r.top,minus);
        corner(r.right,r.bottom,minus);corner(r.right,r.top,value);
        return true;
    }
    // Weighted sum over all integer lattice points x<a and y<b.
    T prefix(C a,C b) const {
        const auto m=table_->prefix(a,b);
        const T x(a),y(b);
        return (m.w*x-m.wx)*y-m.wy*x+m.wxy;
    }
    T sum(const Rectangle& r) const {
        if(!nonempty(r))return T{};
        return (prefix(r.right,r.top)-prefix(r.left,r.top))
             - (prefix(r.right,r.bottom)-prefix(r.left,r.bottom));
    }
};

} // namespace eez::daily

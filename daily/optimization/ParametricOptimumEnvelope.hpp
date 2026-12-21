#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/ParametricOptimumEnvelope.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/ParametricOptimumEnvelope.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class Int>
class ParametricOptimumEnvelope {
public:
    struct Rational{Int numerator,denominator;};
    struct Line {
        Int intercept,slope;
        bool operator==(const Line&)const=default;
    };
    enum class Tie { minimum_slope, maximum_slope };
    struct Piece {Rational start;Line line;};
private:
    Rational left_,right_;
    std::vector<Piece> pieces_;
    std::size_t calls_=0;

    static Rational norm(Rational x){
        if(x.denominator<=0)throw std::invalid_argument("nonpositive parameter denominator");
        Int a=x.numerator<0?-x.numerator:x.numerator,b=x.denominator;
        while(b!=0){Int r=a%b;a=std::move(b);b=std::move(r);}
        x.numerator/=a;x.denominator/=a;
        return x;
    }
    static bool less(const Rational& a,const Rational& b){
        return a.numerator*b.denominator<b.numerator*a.denominator;
    }
    static Int scaled(const Line& a,const Rational& x){
        return a.intercept*x.denominator+a.slope*x.numerator;
    }
    struct Witness{Rational point;Line line;Tie tie;};
    static bool contradicts(const Witness& w,const Line& a){
        const Int u=scaled(a,w.point),v=scaled(w.line,w.point);
        if(u!=v)return u<v;
        return w.tie==Tie::minimum_slope?a.slope<w.line.slope:a.slope>w.line.slope;
    }
    [[noreturn]] static void inconsistent(){throw std::invalid_argument("inconsistent parametric optimum oracle");}

public:
    template<class Oracle>
    ParametricOptimumEnvelope(Rational left,Rational right,Oracle oracle,
                               std::size_t call_limit=1'000'000,
                               std::size_t piece_limit=1'000'000)
        :left_(norm(std::move(left))),right_(norm(std::move(right))){
        if(less(right_,left_))throw std::invalid_argument("inverted parameter interval");
        if(!piece_limit)throw std::length_error("parametric piece limit");
        const auto ask=[&](const Rational& x,Tie tie)->Witness{
            if(calls_>=call_limit)throw std::length_error("parametric oracle call limit");
            ++calls_;
            return {x,oracle(x,tie),tie};
        };
        const auto a=ask(left_,Tie::minimum_slope);
        pieces_.push_back({left_,a.line});
        if(!less(left_,right_))return;
        const auto b=ask(right_,Tie::maximum_slope);
        if(a.line==b.line)return;
        std::vector<std::pair<Witness,Witness>> pending{{a,b}};
        while(!pending.empty()){
            auto [x,y]=std::move(pending.back());pending.pop_back();
            if(x.line.slope<=y.line.slope || contradicts(x,y.line) || contradicts(y,x.line))
                inconsistent();
            const auto t=norm({y.line.intercept-x.line.intercept,x.line.slope-y.line.slope});
            if(!less(x.point,t) || less(y.point,t))inconsistent();
            auto z=less(t,y.point)?ask(t,Tie::minimum_slope):y;
            const Int v=scaled(x.line,t),w=scaled(z.line,t);
            if(w>v || contradicts(x,z.line) || contradicts(y,z.line))inconsistent();
            if(w==v){
                if(z.line!=y.line || !less(pieces_.back().start,t))inconsistent();
                if(pieces_.size()==piece_limit)throw std::length_error("parametric piece limit");
                pieces_.push_back({t,y.line});
            }else{
                if(!(x.line.slope>z.line.slope && z.line.slope>y.line.slope))inconsistent();
                // Every strict discovery adds one eventual piece.
                if(piece_limit-pieces_.size()<=pending.size()+1)
                    throw std::length_error("parametric piece limit");
                pending.emplace_back(z,std::move(y));
                pending.emplace_back(std::move(x),std::move(z));
            }
        }
    }
    std::span<const Piece> pieces()const{return pieces_;}
    std::size_t oracle_calls()const{return calls_;}
    const Line& line_at(const Rational& t)const{
        if(t.denominator<=0 || less(t,left_) || less(right_,t))
            throw std::out_of_range("parameter outside envelope");
        auto i=std::upper_bound(pieces_.begin(),pieces_.end(),t,
            [](const Rational& x,const Piece& p){return less(x,p.start);});
        return (--i)->line;
    }
    Rational value_at(const Rational& t)const{
        return norm({scaled(line_at(t),t),t.denominator});
    }
};
} // namespace eez::daily

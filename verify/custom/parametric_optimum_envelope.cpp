#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>
#include "../../daily/optimization/ParametricOptimumEnvelope.hpp"
using Z=boost::multiprecision::cpp_int;
using P=eez::daily::ParametricOptimumEnvelope<Z>;
P::Line oracle(const std::vector<P::Line>& lines,const P::Rational& x,P::Tie tie) {
    auto best=lines.front();
    const auto score=[&](const P::Line& l)->Z{return l.intercept*x.denominator+l.slope*x.numerator;};
    Z value=score(best);
    for(const auto& l:lines){
        const Z now=score(l);
        if(now<value || (now==value && (tie==P::Tie::minimum_slope?l.slope<best.slope:l.slope>best.slope))){
            best=l;value=now;
        }
    }
    return best;
}
#ifndef EEZ_PARAMETRIC_TEST
int main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    std::size_t n;
    P::Rational l,r;
    while(std::cin>>n>>l.numerator>>l.denominator>>r.numerator>>r.denominator){
        if(!n)return 1;
        std::vector<P::Line> lines(n);
        for(auto& x:lines)if(!(std::cin>>x.intercept>>x.slope))return 1;
        const P p(l,r,[&](const auto& x,auto tie){return oracle(lines,x,tie);});
        std::cout<<p.pieces().size()<<'\n';
        for(const auto& x:p.pieces())
            std::cout<<x.start.numerator<<' '<<x.start.denominator<<' '
                     <<x.line.intercept<<' '<<x.line.slope<<'\n';
    }
}
#endif

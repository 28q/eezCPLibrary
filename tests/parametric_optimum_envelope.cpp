#include <cassert>
#include <random>
#define EEZ_PARAMETRIC_TEST
#include "../verify/custom/parametric_optimum_envelope.cpp"
bool less(const P::Rational& a,const P::Rational& b){
    return a.numerator*b.denominator<b.numerator*a.denominator;
}
int main(){
    std::mt19937 rng(150318);
    std::size_t checks=0;
    for(int t=0;t<3000;++t){
        const int n=1+rng()%15;
        std::vector<P::Line> lines(n);
        for(auto& l:lines)l={int(rng()%35)-17,int(rng()%21)-10};
        if(t%4==0)lines.back()=lines.front();
        const P::Rational a{-int(rng()%20),1+rng()%8},b{int(rng()%20),1+rng()%8};
        auto query=[&](const auto& x,auto tie){return oracle(lines,x,tie);};
        const P p(a,b,query);
        std::vector<P::Rational> qs{a,b};
        for(auto x:lines)for(auto y:lines)if(x.slope>y.slope){
            P::Rational z{y.intercept-x.intercept,x.slope-y.slope};
            if(!less(z,a) && !less(b,z))qs.push_back(z);
        }
        std::sort(qs.begin(),qs.end(),less);
        const auto count=qs.size();
        for(std::size_t j=1;j<count;++j){
            const auto x=qs[j-1],y=qs[j];
            qs.push_back({x.numerator*y.denominator+y.numerator*x.denominator,2*x.denominator*y.denominator});
        }
        for(const auto& x:qs){
            const auto tie=less(a,b)&&!less(x,b)?P::Tie::maximum_slope:P::Tie::minimum_slope;
            assert(p.line_at(x)==query(x,tie));
            ++checks;
        }
        assert(p.oracle_calls()<=2*p.pieces().size());
        const P again(a,b,query,p.oracle_calls(),p.pieces().size());
        assert(again.pieces().size()==p.pieces().size());
    }
    const Z big=Z(1)<<350;
    const std::vector<P::Line> ls={{0,big},{1,-big},{big,0}};
    auto query=[&](const auto& x,auto tie){return oracle(ls,x,tie);};
    const P wide({0,1},{1,1},query);
    assert(wide.pieces().size()==2 && wide.pieces()[1].start.denominator==2*big);
    assert(wide.value_at({1,2*big}).numerator==1 && wide.value_at({1,2*big}).denominator==2);
    try{(void)P({0,1},{1,1},query,1);assert(false);}catch(const std::length_error&){}
    try{(void)P({0,1},{1,1},query,99,1);assert(false);}catch(const std::length_error&){}
    try{(void)P({0,0},{1,1},query);assert(false);}catch(const std::invalid_argument&){}
    int times=0;
    try{(void)P({0,1},{1,1},[&](auto,auto)->P::Line{
        ++times;return times==1?P::Line{0,2}:times==2?P::Line{1,0}:P::Line{2,0};
    });assert(false);}catch(const std::invalid_argument&){}
    std::cout<<checks<<" exact candidates and interval interiors\n";
}

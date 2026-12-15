#include <algorithm>
#include <cassert>
#include <limits>
#include <set>
#include <boost/multiprecision/cpp_int.hpp>
#include "../daily/math/PellOrbits.hpp"
using Z=boost::multiprecision::cpp_int;
using P=eez::daily::PellOrbits<Z>;
using I=std::int64_t;
I isqrt(I x){
    I l=0,r=x+1;
    while(r-l>1){const I m=l+(r-l)/2;if(m<=x/m)l=m;else r=m;}
    return l;
}
int main(){
    int direct=0,reps=0;
    for(I d=2;d<=290;++d){
        if(isqrt(d)*isqrt(d)==d)continue;
        const P p(d);
        const auto unit=p.positive_unit();
        assert(p.norm(unit)==1 && p.sign(unit)>0 && unit.y>0);
        if(const auto neg=p.negative_unit()){
            const auto sq=p.multiply(*neg,*neg);
            assert(p.norm(*neg)==-1 && sq.x==unit.x && sq.y==unit.y);
        }
        bool got_pos=false,got_neg=false;
        for(I y=1;y<=1300;++y)for(I n:{-1,1}){
            const I z=d*y*y+n,x=isqrt(z);
            if(x*x!=z)continue;
            if(n==1 && !got_pos){assert(unit.x==x && unit.y==y);got_pos=true;++direct;}
            if(n==-1 && !got_neg){
                const auto neg=p.negative_unit();
                assert(neg && neg->x==x && neg->y==y);got_neg=true;++direct;
            }
        }
        if(unit.x>1000) continue;
        const auto e=unit.x.convert_to<I>(),f=unit.y.convert_to<I>();
        for(I n=-18;n<=18;++n)if(n){
            // Independent reduction via repeatedly moving between orbit neighbors.
            const I q=n<0?-n:n, Y=isqrt(2*q*e/d);
            const auto raw_sign=[&](I x,I y){
                if(x>=0 && y>=0)return x||y?1:0;
                if(x<=0 && y<=0)return -1;
                const I norm=x*x-d*y*y;
                return x>0?(norm>0)-(norm<0):(norm<0)-(norm>0);
            };
            std::set<std::pair<I,I>> expected;
            for(I y=-Y;y<=Y;++y){
                const I s=n+d*y*y;
                if(s<0)continue;
                const I z=isqrt(s);
                if(z*z!=s)continue;
                for(I x:{z,-z})if(raw_sign(x,y)>0){
                    const I a=x*x+d*y*y,b=2*x*y;
                    // Equivalent bounds: |conjugate(alpha)|/alpha in (eps^-1,eps].
                    if(raw_sign(a*e+b*d*f-q,a*f+b*e)>=0 &&
                       raw_sign(q*e-a,q*f-b)>0) expected.emplace(x,y);
                }
            }
            auto list=p.representatives(n,2*Y+1);
            assert(list.size()==expected.size());
            for(const auto& a:list){
                assert(expected.erase({a.x.convert_to<I>(),a.y.convert_to<I>()})==1);
                assert(p.norm(a)==n);
                auto b=a;
                for(int j=0;j<6;++j){
                    b=p.multiply(b,unit);assert(p.norm(b)==n && p.sign(b)>0);
                }
                ++reps;
            }
        }
    }
    assert(direct>100 && reps>800);
    const P d61(61),d109(109),d661(661);
    assert(d61.positive_unit().x==1766319049 && d61.negative_unit()->x==29718);
    assert(d109.positive_unit().x==Z("158070671986249"));
    assert(d661.positive_unit().x==Z("16421658242965910275055840472270471049"));
    const auto max=std::numeric_limits<std::uint64_t>::max();
    const P wide(max);
    assert(wide.positive_unit().x==Z(1)<<32);
    assert(wide.representatives(1,1).size()==1 && wide.representatives(0,0).size()==1);
    assert(P(2).representatives(-1,25).front().y!=0);
    for(auto d:{0,1,4,36})try{(void)P(d);assert(false);}catch(const std::invalid_argument&){}
    try{(void)P(61,1);assert(false);}catch(const std::length_error&){}
    try{(void)P(61,100,12);assert(false);}catch(const std::length_error&){}
    try{(void)d61.representatives(Z(1)<<400,100);assert(false);}catch(const std::length_error&){}
}

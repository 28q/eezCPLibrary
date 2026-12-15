#include <cassert>
#include <random>
#include <boost/multiprecision/cpp_int.hpp>
#include "../daily/math/RealRootIsolation.hpp"

using Z=boost::multiprecision::cpp_int;
using R=eez::daily::RealRootIsolation<Z>;
using Q=R::Rational;
using P=std::vector<Z>;
P mul(const P& a,const P& b){
    P z(a.size()+b.size()-1);
    for(std::size_t i=0;i<a.size();++i)for(std::size_t j=0;j<b.size();++j)z[i+j]+=a[i]*b[j];
    return z;
}
int cmp(const Q& a,const Q& b){
    const Z x=a.numerator*b.denominator-b.numerator*a.denominator;
    return (x>0)-(x<0);
}
int surd_cmp(int side,const Q& q){
    if(side==1 && q.numerator<0)return 1;
    if(side==-1 && q.numerator>=0)return -1;
    const Z x=2*q.denominator*q.denominator-q.numerator*q.numerator;
    return side*((x>0)-(x<0));
}
int main(){
    std::mt19937 rng(5003);
    for(int rep=0;rep<1250;++rep){
        const int den=1+rng()%7,irr=rng()%4;
        std::vector<std::pair<Q,std::size_t>> roots;
        P p{rep%2?-4:5};
        for(int k=-8;k<=8;++k)if(rng()%5==0){
            const unsigned m=1+rng()%3;
            roots.push_back({{k,den},m});
            for(unsigned j=0;j<m;++j)p=mul(p,{-k,den});
        }
        for(int i=0;i<irr;++i)p=mul(p,{-2,0,1});
        if(rep%2)p=mul(p,{1,0,1});
        const R idx(p);
        const auto expect=[&](Q a,Q b,bool exact=false){
            std::vector<std::size_t> result;
            for(auto [v,m]:roots)if(exact?cmp(v,b)==0:cmp(v,a)>0&&cmp(v,b)<=0)result.push_back(m);
            if(irr)for(int s:{-1,1})if(!exact && surd_cmp(s,a)>0&&surd_cmp(s,b)<=0)
                result.push_back(irr);
            return result;
        };
        for(int j=0;j<24;++j){
            Q a{int(rng()%41)-20,den},b{int(rng()%41)-20,den};
            if(cmp(a,b)>0) std::swap(a,b);
            assert(idx.count(a,b)==expect(a,b).size());
            Z direct=0,an=1,bd=1;
            for(std::size_t k=1;k<p.size();++k)bd*=a.denominator;
            for(const auto& c:p){direct+=c*an*bd;an*=a.numerator;bd/=a.denominator;}
            assert(idx.sign_at(a)==(direct>0)-(direct<0));
        }
        const auto found=idx.isolate(11);
        assert(found.size()==roots.size()+(irr?2:0));
        for(std::size_t i=0;i<found.size();++i){
            const auto& r=found[i];
            const auto want=expect(r.left,r.right,r.exact);
            assert(want.size()==1 && want[0]==r.multiplicity);
            if(i)assert(cmp(found[i-1].right,r.left)<=0);
        }
    }
    const Z scale=Z(1)<<200;
    const R close(mul({-1,1},{-(scale+1),scale}));
    const auto roots=close.isolate(210);
    assert(roots.size()==2 && close.count({1,1},{scale+1,scale})==1);
    assert(roots[0].exact || cmp(roots[0].right,{1,1})>=0);
    P a{1},b{0,1};
    for(int i=2;i<=70;++i){
        P c(b.size()+1);
        for(std::size_t k=0;k<b.size();++k)c[k+1]=2*b[k];
        for(std::size_t k=0;k<a.size();++k)c[k]-=a[k];
        a=std::move(b);b=std::move(c);
    }
    const R cheb(b);
    assert(cheb.count({-1,1},{1,1})==70 && cheb.isolate(12).size()==70);
    try{(void)R(P{0});assert(false);}catch(const std::invalid_argument&){}
    try{(void)close.count({1,0},{2,1});assert(false);}catch(const std::invalid_argument&){}
    try{(void)close.count({2,1},{1,1});assert(false);}catch(const std::invalid_argument&){}
    try{(void)close.isolate(210,0);assert(false);}catch(const std::length_error&){}
    try{(void)close.isolate(4097);assert(false);}catch(const std::length_error&){}
    try{(void)R(b,12);assert(false);}catch(const std::length_error&){}
}

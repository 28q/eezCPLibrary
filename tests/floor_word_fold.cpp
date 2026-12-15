#include "../daily/math/FloorWordFold.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <string>
#include <utility>

using eez::daily::floor_word_fold;
using U=__uint128_t;
using W=std::uint64_t;
using Affine=std::pair<W,W>;
constexpr W P=998244353;
static Affine mul(Affine a,Affine b) {
    return {a.first*b.first%P,(a.second*b.first+b.second)%P};
}
// Independently exponentiate an affine map from its geometric series.
static W modpow(W b,U e) {
    W a=1;
    for(;e;e/=2,b=b*b%P) if(e%2) a=a*b%P;
    return a;
}
static Affine direct_pow(Affine a,U e) {
    auto [x,y]=a;
    if(x==1) return {1,W(e%P)*y%P};
    W p=modpow(x,e);
    return {p,((p+P-1)%P)*modpow((x+P-1)%P,P-2)%P*y%P};
}
static Affine literal(W n,W m,W a,W b,Affine x,Affine y) {
    U prev=b/m;
    auto acc=direct_pow(y,prev);
    for(W i=0;i<n;++i) {
        U next=(U(a)*(i+1)+b)/m;
        acc=mul(mul(acc,x),direct_pow(y,next-prev));
        prev=next;
    }
    return acc;
}

int main() {
    auto cat=[](const std::string& a,const std::string& b){return a+b;};
    for(W n=0;n<13;++n) for(W m=1;m<16;++m)
        for(W a=0;a<25;++a) for(W b=0;b<26;++b) {
            W prev=b/m;
            std::string word(prev,'Y');
            for(W i=0;i<n;++i) {
                W next=(a*(i+1)+b)/m;
                word+='X';
                word.append(next-prev,'Y');
                prev=next;
            }
            assert(floor_word_fold(n,m,a,b,std::string("X"),std::string("Y"),std::string{},cat)==word);
        }
    std::mt19937_64 rng(52719841);
    const Affine x{2,3},y{5,7},id{1,0};
    const W mx=std::numeric_limits<W>::max();
    for(int i=0;i<7500;++i) {
        W n=i%8==0?mx:rng(),m=i%5==0?1:i%5==1?mx:rng()|1;
        W a=i%7==0?m-1:rng(),b=i%6==0?mx:rng();
        W k=std::min(n,rng());
        W rest=W((U(a)*k+b)%m);
        assert((floor_word_fold(n,m,a,b,x,y,id,mul)==mul(
            floor_word_fold(k,m,a,b,x,y,id,mul),
            floor_word_fold(n-k,m,a,rest,x,y,id,mul))));
        W small=rng()%22;
        assert(floor_word_fold(small,m,a,b,x,y,id,mul)==literal(small,m,a,b,x,y));
    }
    using Count=std::pair<U,U>;
    auto add=[](Count a,Count b) { return Count{a.first+b.first,a.second+b.second}; };
    const Count cx{1,0},cy{0,1},ci{0,0};
    assert((floor_word_fold(mx,1,mx,mx,cx,cy,ci,add)==Count{mx,U(mx)*mx+mx}));
    assert((floor_word_fold(mx,mx,mx-1,mx-2,cx,cy,ci,add)==Count{mx,mx-1}));
    assert((floor_word_fold(0,1,mx,mx,cx,cy,ci,add)==Count{0,mx}));
    bool rejected=false;
    try { floor_word_fold(1,0,0,0,x,y,id,mul); }
    catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected);
}

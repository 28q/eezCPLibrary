#include "../daily/convolution/ntt998.hpp"
#include "../daily/dp/MatrixChainPlan.hpp"
#include "../daily/math/CoprimeRectangleCounter.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/PrimeFactorialIndex.hpp"
#include "../daily/math/WythoffGame.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using I=std::size_t;
using L=long long;

template<unsigned P>
void check_factorials() {
    using F=ModInt<P>;
    for(unsigned max:{0U,1U,P/2,P-1}) {
        const PrimeFactorialIndex<F> index(P,max,[](const auto& a,const auto& b) {
            std::vector<F> out(a.size()+b.size()-1);
            for(I i=0;i<a.size();++i) for(I j=0;j<b.size();++j) out[i+j]+=a[i]*b[j];
            return out;
        });
        F ref=1;
        for(unsigned i=0;i<=max;++i) {
            if(i) ref*=F(i);
            assert(index.factorial(i)==ref);
        }
        assert(index.factorial(P)==F(0) && index.factorial(std::numeric_limits<U>::max())==F(0));
    }
}

int main() {
    check_factorials<2>();
    check_factorials<3>();
    check_factorials<5>();
    check_factorials<17>();
    check_factorials<101>();
    check_factorials<1009>();
    {
        using F=ntt998::mint;
        constexpr auto p=ntt998::mod;
        const PrimeFactorialIndex<F> a(p,p-1,ntt998::convolution);
        F tail=1;
        for(unsigned i=1;i<=15000;++i) {
            assert(a.factorial(p-i)*tail==F(p-1));
            tail*=F(p-i);
        }
        F prefix=1;
        for(unsigned i=1;i<=1300000;++i) {
            prefix*=F(i);
            if(i%5003==0) assert(a.factorial(i)==prefix);
        }
    }

    std::mt19937_64 rng(1113458);
    CoprimeRectangleCounter<L> c(13);
    for(int rep=0;rep<1700;++rep) {
        const U a=1+rng()%65,b=a+rng()%82,u=1+rng()%54,v=u+rng()%87;
        L want=0;
        for(U i=a;i<=b;++i) for(U j=u;j<=v;++j) want+=std::gcd(i,j)==1;
        assert(c.count_rectangle(a,b,u,v)==want);
    }
    {
        const unsigned n=230000;
        const auto phi=PrimeSieve(n).totients();
        const auto sum=std::accumulate(phi.begin(),phi.end(),L{0});
        assert(c.count_leq(n,n)==2*sum-1);
        assert(c.count_leq(0,n)==0 && c.count_rectangle(7,6,1,9)==0);
        using F=ModInt<998244353>;
        CoprimeRectangleCounter<F> modular(20);
        assert(modular.count_leq(std::numeric_limits<U>::max(),1)==F(std::numeric_limits<U>::max()));
    }

    for(int rep=0;rep<1800;++rep) {
        std::vector<U> d(1+rng()%10);
        for(auto& x:d) x=1+rng()%15;
        const I n=d.size()-1;
        const auto enumerate=[&](auto&& self,I l,I r)->std::vector<U> {
            if(r-l<=1) return {0};
            std::vector<U> all;
            for(auto j=l+1;j<r;++j) {
                const auto a=self(self,l,j),b=self(self,j,r);
                for(auto x:a) for(auto y:b) all.push_back(x+y+d[l]*d[j]*d[r]);
            }
            return all;
        };
        const auto all=enumerate(enumerate,0,n);
        const auto ans=matrix_chain_plan(d).value();
        assert(ans.cost==*std::min_element(all.begin(),all.end()));
        std::set<std::pair<I,I>> active;
        for(I i=0;i<n;++i) active.emplace(i,i+1);
        U cost=0;
        for(const auto [a,b,c]:ans.steps) {
            assert(active.erase({a,b})==1 && active.erase({b,c})==1);
            active.emplace(a,c);
            cost+=d[a]*d[b]*d[c];
        }
        assert(cost==ans.cost && (!n || (active.size()==1 && active.contains({0,n}))));
    }
    {
        constexpr auto max=std::numeric_limits<U>::max();
        assert(matrix_chain_plan(std::vector<U>{max,1,1})->cost==max);
        assert(!matrix_chain_plan(std::vector<U>{max,1,2}));
        const auto half_big=max/2+10;
        const auto possible=matrix_chain_plan(std::vector<U>{1,half_big,1,1});
        assert(possible && possible->cost==half_big+1);
    }

    constexpr int n=160;
    std::vector<std::vector<bool>> win(n+1,std::vector<bool>(n+1));
    for(int x=0;x<=n;++x) for(int y=0;y<=n;++y) {
        bool w=false;
        for(int t=1;t<=x;++t) w|=!win[x-t][y];
        for(int t=1;t<=y;++t) w|=!win[x][y-t];
        for(int t=1;t<=std::min(x,y);++t) w|=!win[x-t][y-t];
        win[x][y]=w;
        const auto m=wythoff_winning_move(x,y);
        assert(bool(m)==w);
        if(m) {
            const auto [u,v]=*m;
            assert(u<=x && v<=y && (u!=x || v!=y));
            assert(u==x || v==y || x-u==y-v);
            assert(!win[u][v]);
        }
    }
    for(L i=1,k=1,j=1;i<=40;++i) {
        const L a=j-(i%2==0),b=a+k;
        assert(!wythoff_winning_move(a,b));
        const auto r=wythoff_winning_move(a,b+1);
        assert(r && !wythoff_winning_move(r->first,r->second));
        const auto t=k+j;k=j;j=t;
    }
}

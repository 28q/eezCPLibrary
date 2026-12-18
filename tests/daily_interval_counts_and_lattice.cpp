#include "../daily/dp/ArithmeticSubsequenceCounts.hpp"
#include "../daily/dp/WeightedNoncrossingMatching.hpp"
#include "../daily/math/Factor64.hpp"
#include "../daily/math/GaussLattice2D.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/SegmentedMultiplicativeValues.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <utility>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using I=std::size_t;
using S=std::int64_t;
using L=long long;

int main() {
    std::mt19937_64 rng(940921);
    {
        const SegmentedMultiplicativeValues sieve(1000000);
        const auto terms=[&](U lo,U hi) {
            std::vector<std::vector<U>> received(hi-lo+1);
            sieve.for_each_prime_power(lo,hi,[&](U x,U p,unsigned e) {
                for(unsigned i=0;i<e;++i) received[x-lo].push_back(p);
            });
            for(U x=lo;x<=hi;++x) assert(received[x-lo]==factorize_64(x));
        };
        for(int i=0;i<220;++i) {
            const auto lo=1+rng()%10000000;
            terms(lo,lo+90);
        }
        terms(1,3000);
        terms(999999999900ULL,1000000000000ULL);
        const auto phi=sieve.evaluate<U>(1,700,1,[](U p,unsigned e) {
            U tot=p-1;
            for(unsigned j=1;j<e;++j) tot*=p;
            return tot;
        });
        const auto mu=sieve.evaluate<int>(1,700,1,[](U,unsigned e){return e>1?0:-1;});
        for(U x=1;x<=700;++x) {
            assert(phi[x-1]+0U>0);
            U v=0;
            for(U i=1;i<=x;++i) v+=std::gcd(x,i)==1;
            assert(v==phi[x-1]);
            int sum=0;
            for(U i=1;i<=x;++i) if(x%i==0) sum+=mu[i-1];
            assert(sum==int(x==1));
        }
        assert(sieve.evaluate<U>(3,2,1,[](U,unsigned){return U{0};}).empty());
        bool bad=false;
        try { (void)sieve.evaluate<U>(0,1,1,[](U,unsigned){return U{0};}); }
        catch(const std::invalid_argument&) { bad=true; }
        assert(bad);
        bad=false;
        try { (void)sieve.evaluate<U>(1000002000001ULL,1000002000001ULL,1,[](U,unsigned){return U{0};}); }
        catch(const std::out_of_range&) { bad=true; }
        assert(bad);
    }

    for(int rep=0;rep<2200;++rep) {
        std::vector<S> a(rng()%15);
        for(auto& x:a) x=static_cast<S>(rng()%31)-15;
        std::vector<U> want(a.size()+1);
        const U end=U{1}<<a.size();
        for(U mask=0;mask<end;++mask) {
            auto t=mask;
            if(t) t&=t-1;
            if(!t) { ++want[std::popcount(mask)];continue; }
            auto prev=std::countr_zero(mask),i=std::countr_zero(t);
            const auto d=a[i]-a[prev];
            bool ok=true;
            prev=i;t&=t-1;
            while(t) {
                i=std::countr_zero(t);
                if(a[i]-a[prev]!=d) {ok=false;break;}
                prev=i;t&=t-1;
            }
            if(ok) ++want[std::popcount(mask)];
        }
        assert(arithmetic_subsequence_counts<U>(a)==want);
    }
    {
        const auto lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();
        const std::vector<S> a{lo,-1,hi-1},b{lo,hi,lo},c{hi-1,-1,lo};
        assert(arithmetic_subsequence_counts<U>(a)[3]==1);
        assert(arithmetic_subsequence_counts<U>(b)[3]==0);
        assert(arithmetic_subsequence_counts<U>(c)[3]==1);
        const std::vector<S> same(80,lo);
        const auto got=arithmetic_subsequence_counts<ModInt<101>>(same);
        std::vector<ModInt<101>> row(81);
        row[0]=1;
        for(I i=1;i<=80;++i) for(I j=i;j>0;--j) row[j]+=row[j-1];
        assert(row==got);
    }

    for(int rep=0;rep<750;++rep) {
        const I n=rng()%10;
        std::vector<std::vector<std::optional<L>>> w(n,std::vector<std::optional<L>>(n));
        for(I i=0;i<n;++i) for(auto j=i+1;j<n;++j) if(rng()%3) w[i][j]=L(rng()%31)-15;
        const auto weight=[&](I i,I j){return w[i][j];};
        for(const bool perfect:{false,true}) for(const bool maximum:{false,true}) {
            const auto better=[&](L a,L b){ return maximum?a>b:a<b; };
            std::optional<L> best;
            std::vector<std::pair<I,I>> chosen;
            const auto dfs=[&](auto&& self,U busy,L total)->void {
                if(busy==(U{1}<<n)-1) {
                    for(const auto& [a,b]:chosen) for(const auto& [c,d]:chosen)
                        if(a<c && c<b && b<d) return;
                    if(!best || better(total,*best)) best=total;
                    return;
                }
                const auto i=static_cast<I>(std::countr_zero(~busy));
                busy|=U{1}<<i;
                if(!perfect) self(self,busy,total);
                for(I j=i+1;j<n;++j) if(!(busy&(U{1}<<j)) && w[i][j]) {
                    chosen.emplace_back(i,j);
                    self(self,busy|(U{1}<<j),total+*w[i][j]);
                    chosen.pop_back();
                }
            };
            dfs(dfs,0,0);
            const auto got=weighted_noncrossing_matching<L>(n,weight,perfect,0,better);
            assert(got.has_value()==best.has_value());
            if(got) {
                assert(got->cost==*best);
                L cost=0;
                U busy=0;
                for(const auto& [a,b]:got->pairs) {
                    assert(a<b && b<n && w[a][b] && !(busy&((U{1}<<a)|(U{1}<<b))));
                    busy|=(U{1}<<a)|(U{1}<<b);
                    cost+=*w[a][b];
                    for(const auto& [c,d]:got->pairs) assert(!(a<c && c<b && b<d));
                }
                assert(cost==*best && (!perfect || std::popcount(busy)==static_cast<int>(n)));
            }
        }
    }

    using V=LatticeVector2<L>;
    for(int rep=0;rep<2400;++rep) {
        const auto val=[&](unsigned r){return L(rng()%(2*r+1))-r;};
        const V a{val(8),val(8)},b{val(8),val(8)},t{val(20),val(20)};
        const auto det=a.cross(b);
        if(!det) continue;
        const GaussLattice2D<L> index(a,b);
        const auto g=index.shortest_nonzero();
        const auto c=index.closest(t);
        assert(a*g.coefficients.x+b*g.coefficients.y==g.vector);
        assert(a*c.coefficients.x+b*c.coefficients.y==c.vector);
        assert((t-c.vector).norm2()==c.squared_distance);
        auto closest=t.norm2(),shortest=std::min(a.norm2(),b.norm2());
        for(L x=-50;x<=50;++x) for(L y=-50;y<=50;++y) {
            const V s{x,y};
            if(s.cross(b)%det || a.cross(s)%det) continue;
            closest=std::min(closest,(t-s).norm2());
            if(x || y) shortest=std::min(shortest,s.norm2());
        }
        assert(c.squared_distance==closest && g.vector.norm2()==shortest);
    }
    {
        const V a{1'000'000,999'999},b{999'999,999'998},t{-1'000'000,1'000'000};
        const GaussLattice2D<L> matrix(a,b);
        assert(matrix.shortest_nonzero().vector.norm2()==1);
        const auto c=matrix.closest(t);
        assert(c.squared_distance==0 && a*c.coefficients.x+b*c.coefficients.y==t);
    }
}

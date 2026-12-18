#include "../daily/convolution/EvenModXorConvolution.hpp"
#include "../daily/math/BinaryExtensionField.hpp"
#include "../daily/optimization/CoinSystemCanonicality.hpp"
#include "../daily/optimization/ExactCoverDLX.hpp"

#include <algorithm>
#include <cassert>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;

// Straight polynomial long division for small independent arithmetic cases.
U polyrem(U a,U b) {
    for(unsigned i=62;i>0;--i) if((b>>i)!=0) {
        for(unsigned j=63-i;j-- >0;) if((a>>(j+i))&1) a^=b<<j;
        return a;
    }
    return b==1?0:a;
}
U polytimes(U a,U b) {
    U c=0;
    for(unsigned i=0;i<16;++i) if((b>>i)&1) c^=a<<i;
    return c;
}
bool brute_irreducible(unsigned d,U p) {
    for(unsigned k=1;k<=d/2;++k)
        for(U q=U{1}<<k;q<(U{1}<<(k+1));++q)
            if(!polyrem(p,q)) return false;
    return true;
}

int main() {
    std::mt19937_64 rng(519185);
    for(int t=0;t<500;++t) {
        const std::size_t n=std::size_t{1}<<(rng()%8);
        std::vector<U> a(n),b(n);
        for(auto& x:a) x=rng();
        for(auto& x:b) x=rng();
        std::vector<U> naive(n);
        for(std::size_t i=0;i<n;++i) for(std::size_t j=0;j<n;++j) naive[i^j]+=a[i]*b[j];
        for(const unsigned bits:{0,1,7,16,32,47,63,64}) {
            auto want=naive;
            const auto mask=bits==64?~U{0}:(U{1}<<bits)-1;
            for(auto& x:want) x&=mask;
            assert(xor_convolution_power_of_two(a,b,bits)==want);
        }
    }
    {
        std::vector<U> a(1<<17,~U{0}),b(a.size(),~U{0});
        const auto out=xor_convolution_power_of_two(a,b);
        assert(std::all_of(out.begin(),out.end(),[&](U x){return x==a.size();}));
    }

    for(unsigned d=1;d<=9;++d) for(U lower=0;lower<(U{1}<<d);++lower) {
        const U p=(U{1}<<d)|lower;
        const bool good=brute_irreducible(d,p);
        bool accepted=false;
        try {
            const BinaryExtensionField f(d,lower);
            accepted=true;
            std::vector<bool> image(U{1}<<d);
            for(U x=0;x<image.size();++x) image[polyrem(polytimes(x,x),p)^x]=true;
            for(U x=0;x<image.size();++x) {
                const auto y=rng()%image.size();
                assert(f.multiply(x,y)==polyrem(polytimes(x,y),p));
                if(x) assert(f.multiply(x,f.inverse(x))==1);
                const auto root=f.solve_artin_schreier(x);
                assert(root.has_value()==image[x]);
                assert(f.trace(x)==!image[x]);
                if(root) assert((polyrem(polytimes(*root,*root),p)^*root)==x);
            }
        } catch(const std::invalid_argument&) {}
        assert(accepted==good);
    }
    {
        // Compare against direct carryless product followed by polynomial long division.
        const auto direct=[](U a,U b) {
            std::bitset<128> p;
            for(unsigned i=0;i<64;++i) if((b>>i)&1) p^=std::bitset<128>(a)<<i;
            auto mod=std::bitset<128>(0x1b);
            mod.set(64);
            for(unsigned i=127;i>=64;--i) if(p[i]) p^=mod<<(i-64);
            return p.to_ullong();
        };
        const BinaryExtensionField f(64,0x1b);
        for(int t=0;t<1500;++t) {
            const U a=rng(),b=rng(),c=rng();
            assert(f.multiply(a,b)==direct(a,b));
            assert(f.multiply(a,b^c)==(f.multiply(a,b)^f.multiply(a,c)));
            if(a) assert(f.multiply(a,f.inverse(a))==1);
            const auto y=f.multiply(a,a)^a;
            const auto z=f.solve_artin_schreier(y);
            assert(z && (*z==a || *z==(a^1)));
        }
    }

    for(U mask=0;mask<(U{1}<<13);++mask) {
        std::vector<U> c;
        for(U i=14;i>1;--i) if((mask>>(i-2))&1) c.push_back(i);
        c.push_back(1);
        std::vector<U> dp(2*c.front()+1,999);
        dp[0]=0;
        U first=0;
        for(U x=1;x<dp.size();++x) {
            U count=0,y=x;
            for(auto v:c) {
                if(v<=x) dp[x]=std::min(dp[x],dp[x-v]+1);
                count+=y/v;y%=v;
            }
            if(count>dp[x] && !first) first=x;
        }
        const auto ex=coin_greedy_counterexample(c);
        assert(ex.has_value()==(first!=0));
        if(ex) {
            assert(std::inner_product(c.begin(),c.end(),ex->better.begin(),U{0})==ex->amount);
            assert(std::inner_product(c.begin(),c.end(),ex->greedy.begin(),U{0})==ex->amount);
            assert(std::accumulate(ex->better.begin(),ex->better.end(),U{0})<
                   std::accumulate(ex->greedy.begin(),ex->greedy.end(),U{0}));
        }
    }
    {
        const std::vector<U> c{U{1}<<63,(U{1}<<63)-1,1};
        const auto r=coin_greedy_counterexample(c);
        assert(r && r->amount==~U{0}-1);
    }

    for(int it=0;it<2200;++it) {
        const std::size_t cols=1+rng()%8,primary=1+rng()%cols;
        std::vector<std::vector<std::size_t>> rows(rng()%13);
        for(auto& row:rows) {
            bool p=false;
            for(std::size_t j=0;j<cols;++j) if(rng()%3==0) { row.push_back(j);p|=j<primary; }
            if(!p) row.push_back(rng()%primary);
        }
        const ExactCoverDLX dlx(cols,primary,rows);
        std::set<U> got,want;
        for(U id=0;id<(U{1}<<rows.size());++id) {
            std::vector<unsigned> seen(cols);
            bool valid=true;
            for(std::size_t r=0;r<rows.size();++r) if((id>>r)&1)
                for(auto c:rows[r]) if(++seen[c]>1) valid=false;
            for(std::size_t c=0;c<primary;++c) if(!seen[c]) valid=false;
            if(valid) want.insert(id);
        }
        assert(dlx.enumerate([&](std::span<const std::size_t> ids) {
            U mask=0;
            for(auto i:ids) mask|=U{1}<<i;
            assert(got.insert(mask).second);
            return true;
        }));
        assert(got==want);
        assert(dlx.first_solution().has_value()==!want.empty());
        if(!want.empty()) assert(!dlx.enumerate([](auto){return false;}));
    }
    {
        std::vector<std::vector<std::size_t>> squares;
        for(std::size_t i=0;i<8;++i)
            for(std::size_t j=0;j<8;++j)
                squares.push_back({i,8+j,16+i+j,31+i+7-j});
        const ExactCoverDLX queens(46,16,squares);
        unsigned count=0;
        assert(queens.enumerate([&](std::span<const std::size_t> ids) {
            assert(ids.size()==8);
            ++count;
            return true;
        }));
        assert(count==92);
    }
    {
        const ExactCoverDLX empty(2,0,{});
        const auto r=empty.first_solution();
        assert(r && r->empty());
    }
}

#include "../daily/linear-algebra/PolynomialMatrixDeterminant.hpp"
#include "../daily/linear-algebra/LowRankFactorization.hpp"
#include "../daily/math/SquarefreeCount.hpp"
#include "../daily/math/SternBrocotPath.hpp"
#include "../daily/algorithm/CombinationIndex.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
using F=ModInt<101>;
using P=std::vector<F>;
using U=std::uint64_t;

P mul(const P& a,const P& b) {
    if(a.empty()||b.empty())return {};
    P ans(a.size()+b.size()-1);
    for(std::size_t i=0;i<a.size();++i)
        for(std::size_t j=0;j<b.size();++j)ans[i+j]+=a[i]*b[j];
    return ans;
}
P brute_det(const std::vector<std::vector<P>>& a) {
    std::vector<unsigned> p(a.size());
    std::iota(p.begin(),p.end(),0);
    P ans;
    do{
        P v{1};unsigned parity=0;
        for(std::size_t i=0;i<a.size();++i){
            v=mul(v,a[i][p[i]]);
            for(std::size_t j=0;j<i;++j)parity^=p[j]>p[i];
        }
        if(ans.size()<v.size())ans.resize(v.size());
        for(std::size_t j=0;j<v.size();++j)ans[j]+=parity?-v[j]:v[j];
    }while(std::next_permutation(p.begin(),p.end()));
    while(!ans.empty()&&ans.back()==F{0})ans.pop_back();
    return ans;
}
void determinants(std::mt19937_64& rng) {
    for(unsigned t=0;t<2200;++t){
        const auto n=rng()%6;
        std::vector<std::vector<P>> a(n,std::vector<P>(n));
        for(auto& row:a)for(auto& p:row){
            p.resize(rng()%6);
            for(auto& v:p)v=rng()%101;
        }
        if(n>=2&&t%7==0)a[1]=a[0];
        auto d=polynomial_matrix_determinant(a,F{0},F{1},[](F x){return x.inv();});
        assert(d==brute_det(a));
    }
}

void low_rank(std::mt19937_64& rng) {
    for(unsigned t=0;t<1700;++t){
        const auto n=rng()%6,m=rng()%6;
        const unsigned r=t%6;
        std::vector<std::vector<F>> a(n,std::vector<F>(m));
        for(auto& row:a)for(auto& x:row)x=rng()%101;
        if(r<std::min(n,m)){
            std::vector<std::vector<F>> u(n,std::vector<F>(r)),v(r,std::vector<F>(m));
            for(auto& row:u)for(auto& x:row)x=rng()%11;
            for(auto& row:v)for(auto& x:row)x=rng()%11;
            for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<m;++j){
                a[i][j]=0;
                for(std::size_t k=0;k<r;++k)a[i][j]+=u[i][k]*v[k][j];
            }
        }
        const auto f=low_rank_factorization(a,m,F{0},F{1},[](F x){return x.inv();});
        const auto rank=f.columns.size();
        assert(f.left.size()==n&&f.right.size()==rank&&std::is_sorted(f.columns.begin(),f.columns.end()));
        for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<m;++j){
            F x{0};
            for(std::size_t k=0;k<rank;++k)x+=f.left[i][k]*f.right[k][j];
            assert(x==a[i][j]);
        }
        for(std::size_t i=0;i<n;++i)for(std::size_t k=0;k<rank;++k)
            assert(f.left[i][k]==a[i][f.columns[k]]);
        bool independent=!rank;
        for(unsigned mask=0;mask<(1u<<n);++mask)if(std::popcount(mask)==int(rank)){
            std::vector<std::vector<P>> b;
            for(std::size_t i=0;i<n;++i)if((mask>>i)&1){
                auto& z=b.emplace_back();
                for(std::size_t j=0;j<rank;++j)z.push_back(P{f.left[i][j]});
            }
            if(!brute_det(b).empty())independent=true;
        }
        assert(independent);
    }
}

void squarefree(std::mt19937_64& rng){
    const U n=2'000'000;
    std::vector<bool> sieve(n+1,true);
    for(U p=2;p*p<=n;++p)for(U j=p*p;j<=n;j+=p*p)sieve[j]=false;
    std::vector<U> pref(n+1);
    for(U i=1;i<=n;++i)pref[i]=pref[i-1]+sieve[i];
    for(unsigned i=0;i<1300;++i){auto x=rng()%(n+1);assert(squarefree_count(x)==pref[x]);}
    for(U i=0;i<1750;++i)assert(squarefree_count(i)==pref[i]);
    const U n2=100'000'000'000ULL;
    // Standard direct Mobius inversion oracle, independent of the Mertens cache.
    std::vector<int> sign(316228,1);
    std::vector<bool> composite(sign.size());
    for(std::size_t i=2;i<sign.size();++i)if(!composite[i]){
        for(std::size_t j=i;j<sign.size();j+=i){sign[j]=-sign[j];composite[j]=true;}
        if(i<=(sign.size()-1)/i)for(std::size_t j=i*i;j<sign.size();j+=i*i)sign[j]=0;
    }
    std::int64_t answer=0;
    for(U i=1;i*i<=n2;++i)answer+=std::int64_t(sign[i])*std::int64_t(n2/(i*i));
    assert(squarefree_count(n2)==U(answer));
}

std::string expanded(std::span<const SternBrocotRun> p) {
    std::string s;
    for(auto e:p)s.append(e.count,e.right?'R':'L');
    return s;
}
std::pair<SternBrocotFraction,SternBrocotFraction> brute_interval(const std::string& s) {
    SternBrocotFraction l{0,1},r{1,0};
    for(char c:s){
        SternBrocotFraction next{l.numerator+r.numerator,l.denominator+r.denominator};
        (c=='R'?l:r)=next;
    }
    return {l,r};
}
void stern(std::mt19937_64& rng) {
    for(unsigned t=0;t<5200;++t){
        std::string a,b;
        for(unsigned n=rng()%14;n;--n)a.push_back(rng()%2?'L':'R');
        for(unsigned n=rng()%14;n;--n)b.push_back(rng()%2?'L':'R');
        const auto [l,r]=brute_interval(a);
        auto p=stern_brocot_encode(l.numerator+r.numerator,l.denominator+r.denominator);
        assert(expanded(p)==a&&stern_brocot_bounds(p)==brute_interval(a));
        const auto f=stern_brocot_decode(p);
        assert(f.numerator==l.numerator+r.numerator&&f.denominator==l.denominator+r.denominator);
        const auto [lb,rb]=brute_interval(b);
        auto q=stern_brocot_encode(lb.numerator+rb.numerator,lb.denominator+rb.denominator);
        auto marks=std::mismatch(a.begin(),a.end(),b.begin(),b.end());
        assert(expanded(stern_brocot_common_prefix(p,q))==std::string(a.begin(),marks.first));
        for(std::size_t k=0;k<=a.size();++k) assert(expanded(*stern_brocot_ancestor_path(p,k))==a.substr(0,k));
        assert(!stern_brocot_ancestor_path(p,a.size()+1));
    }
    const U max=std::numeric_limits<U>::max();
    const auto p=stern_brocot_encode(max,1);
    assert((stern_brocot_decode(p)==SternBrocotFraction{max,1}));
    assert((stern_brocot_decode(stern_brocot_encode(1,max))==SternBrocotFraction{1,max}));
    const std::vector<SternBrocotRun> bad{SternBrocotRun{true,max}};
    bool caught=false;
    try{stern_brocot_decode(bad);}catch(const std::overflow_error&){caught=true;}
    assert(caught);
}
void combinations() {
    for(unsigned n=0;n<=14;++n){
        std::vector<U> counts(n+1);
        for(unsigned mask=0;mask<(1u<<n);++mask){
            std::vector<U> a;
            for(unsigned i=0;i<n;++i)if((mask>>i)&1)a.push_back(i);
            auto& next=counts[a.size()];
            assert(colex_combination_rank(n,a)==next);
            assert(colex_combination_unrank(n,a.size(),next)==a);
            ++next;
        }
        for(unsigned k=0;k<=n;++k){
            assert(bounded_binomial_count(n,k)==counts[k]);
            assert(!colex_combination_unrank(n,k,counts[k]));
        }
    }
    const U max=std::numeric_limits<U>::max();
    assert(bounded_binomial_count(max,1)==max);
    assert(!bounded_binomial_count(max,2));
    assert(!bounded_binomial_count(max,max-4));
    assert(bounded_binomial_count(66,33)==7219428434016265740ULL);
    assert(!bounded_binomial_count(68,34));
    const auto a=colex_combination_unrank(max,22,max);
    assert(a&&colex_combination_rank(max,*a)==max);
}
int main() {
    std::mt19937_64 rng(500202);
    determinants(rng);low_rank(rng);squarefree(rng);stern(rng);combinations();
}

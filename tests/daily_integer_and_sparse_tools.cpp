#include "../daily/linear-algebra/PackedBitMatrixProduct.hpp"
#include "../daily/math/BinomialPrefixQueries.hpp"
#include "../daily/math/SignedDecimalInteger.hpp"
#include "../daily/fps/SparsePolynomial.hpp"
#include "../daily/algorithm/CombinationGrayWalk.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using I=std::int64_t;

void bit_matrix(std::mt19937_64& rng){
    for(unsigned t=0;t<500;++t){
        const unsigned n=rng()%20,m=rng()%143,k=rng()%93;
        std::vector<bool> av(n*m),bv(m*k);
        PackedBitMatrix a(n,m),b(m,k);
        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<m;++j)
            a.set(i,j,av[i*m+j]=rng()&1);
        for(unsigned i=0;i<m;++i)for(unsigned j=0;j<k;++j)
            b.set(i,j,bv[i*k+j]=rng()&1);
        auto c=a.multiply(b,1+t%10);
        assert(c.rows()==n&&c.cols()==k);
        for(unsigned i=0;i<n;++i)for(unsigned j=0;j<k;++j){
            bool e=false;
            for(unsigned h=0;h<m;++h)e^=av[i*m+h]&&bv[h*k+j];
            assert(c.get(i,j)==e);
        }
    }
}
void binomial(std::mt19937_64& rng){
    using Z=std::uint32_t;
    for(Z p:{2u,3u,101u,65537u,4294967291u}){
        const Z n=std::min(Z{140},p-1);
        std::vector<std::vector<Z>> pref(n+1);
        std::vector<Z> row(n+1);
        row[0]=1;
        for(Z i=0;i<=n;++i){
            for(Z j=i;j>0;--j)row[j]=Z((U(row[j])+row[j-1])%p);
            U s=0;
            for(Z j=0;j<=i;++j){s=(s+row[j])%p;pref[i].push_back(Z(s));}
        }
        std::vector<std::pair<Z,Z>> queries;
        for(Z i=0;i<=n;++i)for(Z j=0;j<=n+4;++j)queries.emplace_back(i,j);
        std::shuffle(queries.begin(),queries.end(),rng);
        const auto ans=binomial_prefix_queries(queries,p);
        for(std::size_t q=0;q<queries.size();++q){
            const auto [a,b]=queries[q];
            assert(ans[q]==pref[a][std::min(a,b)]);
        }
    }
}
U mod_decimal(const std::string& s,U p){
    U z=0;
    for(char c:s)if(c!='-')z=(z*10+(c-'0'))%p;
    return s[0]=='-'&&z?p-z:z;
}
void decimal(std::mt19937_64& rng){
    using B=SignedDecimalInteger;
    for(unsigned t=0;t<14000;++t){
        const I a=I(rng()%2000000001)-1000000000,b=I(rng()%2000000001)-1000000000;
        const B p(std::to_string(a)),q(std::to_string(b));
        assert((p<=>q)==(a<=>b));
        assert((p+q).str()==std::to_string(a+b));
        assert((p-q).str()==std::to_string(a-b));
        assert((p*q).str()==std::to_string(a*b));
        const auto d=(t%2)?std::uint32_t(rng()%4294967295ULL+1):std::uint32_t(1+rng()%1000);
        const auto [r,s]=p.divmod(d);
        assert(r.str()==std::to_string(a/d)&&s==a%d);
    }
    assert(B("-000")==B("0")&&B("+000123").str()=="123");
    const unsigned n=1400;
    const B a(std::string(n,'9'));
    const std::string squared=std::string(n-1,'9')+"8"+std::string(n-1,'0')+"1";
    assert((a*a).str()==squared);
    assert((a+B("1")).str()=="1"+std::string(n,'0'));
    auto gen=[&]{
        std::string s=rng()&1?"-":"";
        s.push_back(char('1'+rng()%9));
        const auto n0=rng()%1000;
        for(std::size_t i=0;i<n0;++i)s.push_back(char('0'+rng()%10));
        return s;
    };
    for(unsigned t=0;t<260;++t){
        auto x=gen(),y=gen();
        const B p(x),q(y);
        const auto r=(p*q).str();
        for(U m:{65537,999983,1000000007})
            assert(mod_decimal(r,m)==mod_decimal(x,m)*mod_decimal(y,m)%m);
        assert((p+q)-q==p);
    }
}
void sparse(std::mt19937_64& rng){
    using F=ModInt<5>;
    using S=SparsePolynomial<F>;
    for(unsigned t=0;t<2100;++t){
        std::vector<S::Term> a,b;
        std::vector<F> da(100),db(100);
        for(unsigned i=0;i<t%40;++i){
            U d=rng()%100;F x=rng()%5;
            da[d]+=x;a.emplace_back(d,x);
            d=rng()%100;x=rng()%5;
            db[d]+=x;b.emplace_back(d,x);
        }
        const S p(a,0,1),q(b,0,1);
        const U cap=t%2?rng()%200:199;
        const auto r=p.multiply(q,cap);
        std::vector<F> ref(200);
        for(unsigned i=0;i<100;++i)
            for(unsigned j=0;j<100&&i+j<=cap;++j)ref[i+j]+=da[i]*db[j];
        std::vector<S::Term> ans;
        for(unsigned i=0;i<ref.size();++i)if(ref[i]!=F{0})ans.emplace_back(i,ref[i]);
        assert(r.terms()==ans);
        for(F x:{0,1,2,3,4}){
            F y=0;
            for(auto j=da.size();j-- >0;)y=y*x+da[j];
            assert(y==p.evaluate(x));
        }
    }
    const U hi=std::numeric_limits<U>::max();
    std::vector<S::Term> a;
    a.emplace_back(hi,F{1});
    const S p(a,0,1);
    assert(p.evaluate(F{2})==F{2}.pow(hi));
    assert(p.multiply(p,hi).terms().empty());
    bool caught=false;
    try{p.multiply(p);}catch(const std::overflow_error&){caught=true;}
    assert(caught);
}
void gray() {
    for(unsigned n=0;n<=15;++n)
        for(unsigned k=0;k<=n;++k){
            std::vector<bool> seen(U{1}<<n);
            U prev=0,count=0;
            const bool completed=combination_gray_walk(n,k,[&](CombinationGrayStep step){
                const U mask=step.mask;
                assert(mask<seen.size()&&!seen[mask]&&std::popcount(mask)==int(k));
                seen[mask]=true;
                if(!count)assert(step.removed==n&&step.added==n);
                else {
                    assert(step.removed<n&&step.added<n);
                    assert((prev&~mask)==(U{1}<<step.removed));
                    assert((mask&~prev)==(U{1}<<step.added));
                }
                prev=mask;++count;return true;
            });
            assert(completed);
            for(U v=0;v<seen.size();++v)assert(seen[v]==(std::popcount(v)==int(k)));
        }
    unsigned count=0;
    assert(!combination_gray_walk(64,32,[&](auto s){
        assert(std::popcount(s.mask)==32);
        return ++count<10000;
    })&&count==10000);
    assert(combination_gray_walk(64,64,[&](auto s){
        assert(s.mask==std::numeric_limits<U>::max());
        return true;
    }));
}
int main(){
    std::mt19937_64 rng(500031);
    bit_matrix(rng);binomial(rng);decimal(rng);sparse(rng);gray();
}

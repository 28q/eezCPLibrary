#include "../daily/linear-algebra/BandedLinearSystem.hpp"
#include "../daily/linear-algebra/FieldLinearSystem.hpp"
#include "../daily/math/BernoulliNumbers.hpp"
#include "../daily/math/JosephusSurvivor.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/NecklaceBraceletCount.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
using F=ModInt<101>;

int main() {
    std::mt19937 rng(79231);
    for(int rep=0;rep<3600;++rep) {
        const std::size_t n=rng()%23, lo=rng()%14, hi=rng()%14;
        std::vector<std::vector<F>> rows(n);
        DenseMatrix<F> dense(n,n);
        for(std::size_t i=0;i<n;++i) {
            for(auto j=i-std::min(i,lo);j<i+1+std::min(n-i-1,hi);++j) {
                const auto val=F(rng()%5);
                rows[i].push_back(val);
                dense(i,j)=val;
            }
        }
        BandedLinearSystem<F> a(rows,lo,hi);
        assert(a.determinant()==field_rref(dense).determinant.value());
        for(int q=0;q<3;++q) {
            std::vector<F> b(n);
            for(auto& x:b) x=F(rng());
            const auto sol=a.solve(b);
            assert(sol.has_value()==(a.determinant()!=F(0)));
            if(sol) for(std::size_t i=0;i<n;++i) {
                F x=0;
                for(std::size_t j=0;j<n;++j) x+=dense(i,j)*(*sol)[j];
                assert(x==b[i]);
            }
        }
    }
    {
        const std::size_t n=100000;
        std::vector<std::vector<F>> rows(n,{0,0,1,0,0});
        rows[0]={1,0,0}; rows[1]={0,1,0,0};
        rows[n-2]={0,0,1,0}; rows[n-1]={0,0,1};
        const BandedLinearSystem<F> a(rows,2,2);
        const std::vector<F> b(n,F(17));
        assert(a.determinant()==F(1) && *a.solve(b)==b);
    }

    for(U n=1;n<=65;++n)
        for(U k=1;k<=120;++k) {
            std::vector<U> alive(n);
            std::iota(alive.begin(),alive.end(),U{0});
            std::size_t p=0;
            while(alive.size()>1) {
                p=(p+(k-1)%alive.size())%alive.size();
                alive.erase(alive.begin()+p);
            }
            assert(josephus_survivor(n,k)==alive[0]);
        }
    for(int rep=0;rep<500;++rep) {
        U n=1+rng()%5000, k=std::numeric_limits<U>::max()-rng();
        U t=0;
        for(U m=2;m<=n;++m) t=(t+k%m)%m;
        assert(josephus_survivor(n,k)==t);
    }
    assert(josephus_survivor(std::numeric_limits<U>::max(),2)==std::numeric_limits<U>::max()-1);

    const auto b=bernoulli_numbers<F>(100,[](const auto& p,std::size_t n){
        std::vector<F> q(n,F(0));
        q[0]=F(1);
        for(std::size_t i=1;i<n;++i)
            for(std::size_t j=1;j<=i;++j) q[i]-=p[j]*q[i-j];
        return q;
    });
    for(std::size_t n=0;n<100;++n) {
        std::vector<F> row(n+2,F(0));
        row[0]=F(1);
        for(std::size_t i=1;i<=n+1;++i)
            for(auto j=i;j>0;--j) row[j]+=row[j-1];
        F sum=0;
        for(std::size_t k=0;k<=n;++k) sum+=row[k]*b[k];
        assert(sum==F(n==0));
    }
    for(U k=0;k<100;++k)
        for(U n=0;n<220;n+=7) {
            F total=0;
            for(U i=0;i<n;++i) {
                F a=1;
                for(U j=0;j<k;++j) a*=F(i);
                total+=a;
            }
            assert(bernoulli_power_sum(F(n),k,b)==total);
        }

    auto divide=[](U x,U d) { assert(x%d==0); return x/d; };
    assert(necklace_bracelet_count(0,U(0),divide).rotation_orbits==1);
    for(U colors=1;colors<=4;++colors) {
        U all=1;
        for(U n=1;n<=8;++n) {
            all*=colors;
            std::set<std::vector<U>> rot,refl;
            for(U id=0;id<all;++id) {
                std::vector<U> s(n);
                U t=id;
                for(auto& x:s) { x=t%colors; t/=colors; }
                auto a=s,best=s;
                for(U r=0;r<n;++r) {
                    std::rotate(a.begin(),a.begin()+1,a.end());
                    best=std::min(best,a);
                }
                rot.insert(best);
                std::reverse(a.begin(),a.end());
                for(U r=0;r<n;++r) {
                    std::rotate(a.begin(),a.begin()+1,a.end());
                    best=std::min(best,a);
                }
                refl.insert(best);
            }
            const auto got=necklace_bracelet_count(n,colors,divide);
            assert(got.rotation_orbits==rot.size() && got.dihedral_orbits==refl.size());
        }
    }
    const auto known=necklace_bracelet_count(60,U(1),divide);
    assert(known.rotation_orbits==1 && known.dihedral_orbits==1);
}

#include "../daily/fps/RiordanArray.hpp"
#include "../daily/fps/QPolynomial.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::fps998;
static void check_triangular(usize n) {
    std::mt19937 rng(887);
    Series a(n),s(n),l(n),out(n),lah(n),fall(n);
    for (auto& x:a) x=rng();
    if (n) s[0]=l[0]=1;
    for (usize i=0; i<n; ++i) {
        for (usize j=0; j<=i; ++j) {
            out[i]+=s[j]*a[j];
            lah[i]+=l[j]*a[j];
            fall[j]+=s[j]*a[i];
        }
        if (i+1<n) {
            for (usize j=i+1; j; --j) {
                s[j]=s[j-1]+s[j]*j;
                l[j]=l[j-1]+l[j]*(i+j);
            }
            s[0]=l[0]=0;
        }
    }
    assert(stirling_transform(a)==out);
    assert(stirling_transform(out,true)==a);
    assert(to_falling_basis(a)==fall);
    assert(from_falling_basis(fall)==a);
    assert(lah_transform(a)==lah && lah_transform(lah,true)==a);
    RiordanArray r{Series{2,3,1},Series{0,4,-1,3}};
    Series col=r.g.pre(n),f(n),t(n);
    for (usize j=0; j<n; ++j) {
        for (usize i=0; i<n; ++i) {
            f[i]+=col[i]*a[j];
            t[j]+=col[i]*a[i];
        }
        col=col.mul(r.f,n);
    }
    assert(r.apply(a)==f && r.transpose(a)==t);
    auto inv=r.inverse(n);
    assert(inv.apply(f)==a && inv.transpose(t)==a);
    assert(r.multiply(inv,n).apply(a)==a);
}

static Series hist(std::vector<int> a) {
    Series v(40);
    do {
        usize k=0;
        for (usize i=0; i<a.size(); ++i)
            for (usize j=0; j<i; ++j) k+=a[j]>a[i];
        v[k]+=1;
    } while (std::next_permutation(a.begin(),a.end()));
    return v;
}
static Series tableaux(const std::vector<usize>& rows) {
    Series v(40);
    std::vector<usize> used(rows.size());
    auto rec=[&](auto& self,usize pos,usize last,usize maj)->void {
        bool end=true;
        for (usize i=0; i<rows.size(); ++i) {
            if (used[i]==rows[i] || (i && used[i]==used[i-1])) continue;
            end=false;
            ++used[i];
            self(self,pos+1,i,maj+(i>last ? pos : 0));
            --used[i];
        }
        if (end) v[maj]+=1;
    };
    rec(rec,0,0,0);
    return v;
}
int main() {
    for (usize n:{0,1,2,3,8,19,32,65,171}) check_triangular(n);
    std::vector<int> p;
    for (int n=0; n<=8; ++n) {
        assert(q_factorial(n,39)==hist(p));
        for (int k=0; k<=n; ++k) {
            std::vector<int> b(n);
            std::fill(b.end()-k,b.end(),1);
            assert(q_binomial(n,k,39)==hist(b));
        }
        p.push_back(n);
    }
    assert(q_binomial(3,4,7)==Series(8));
    std::vector<std::uint64_t> c{3,0,2,2};
    assert(q_multinomial(c,39)==hist({1,1,1,3,3,4,4}));
    c={UINT64_MAX,UINT64_MAX};
    assert(q_multinomial(c,300)==partition_numbers(300));
    assert(q_binomial(UINT64_MAX,1,31)==Series(32,1));
    for (const auto& rows:std::vector<std::vector<usize>>{{},{0},{5},{3,2},{3,3,2},{5,2,1},{1,1,1,1}}) {
        auto t=tableaux(rows);
        for (usize d:{0,1,2,5,12,39}) assert(tableau_major_index(rows,d)==t.pre(d+1));
    }
    try {
        (void)tableau_major_index(std::array<usize,3>{9,3,4},0);
        assert(false);
    } catch (const std::invalid_argument&) {}
    assert(tableau_major_index(std::array<usize,2>{SIZE_MAX,1},7)==Series({0,1,1,1,1,1,1,1}));
}

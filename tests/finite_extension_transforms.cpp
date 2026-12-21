#include "../daily/math/FiniteExtensionTransforms.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

using namespace eez::daily;

static int ipow(int b, int e) { int r = 1; while (e--) r *= b; return r; }
static std::vector<int> digits(int n, int p, int d) {
    std::vector<int> a(d);
    for (auto& x : a) { x=n%p; n/=p; }
    return a;
}
static bool irreducible(const std::vector<int>& m, int p) {
    const int d=int(m.size())-1;
    for (int e=1; 2*e<=d; ++e) for (int z=0; z<ipow(p,e); ++z) {
        auto t=digits(z,p,e); t.push_back(1);
        auto r=m;
        for (int i=d; i>=e; --i) {
            const int q=r[i];
            for (int j=0; j<=e; ++j) r[i-e+j]=(r[i-e+j]+q*(p-t[j]))%p;
        }
        if (std::all_of(r.begin(),r.end(),[](int x){return x==0;})) return false;
    }
    return true;
}

// Independent small-field oracle: packed base-p digits, successive multiplication by X.
struct Reference {
    const std::vector<int> m;
    int p, d;
    int pack(const std::vector<int>& a) const {
        int x=0;
        for (int i=d; i--;) x=x*p+a[i];
        return x;
    }
    int add(int a,int b) const {
        int z=0, place=1;
        for(int i=0;i<d;++i,place*=p,a/=p,b/=p) z+=place*((a%p+b%p)%p);
        return z;
    }
    int mul(int a,int b) const {
        auto t=digits(a,p,d);
        std::vector<int> r(d);
        while(b) {
            for(int i=0;i<d;++i) r[i]=(r[i]+(b%p)*t[i])%p;
            const int q=t.back();
            for(int i=d;i--;) t[i]=((i?t[i-1]:0)+q*(p-m[i]))%p;
            b/=p;
        }
        return pack(r);
    }
    int pow(int a,int e) const {
        int r=1;
        for(;e;e/=2,a=mul(a,a)) if(e%2) r=mul(r,a);
        return r;
    }
};
static std::size_t cases=0;
template<unsigned P> void check(const std::vector<int>& m) {
    using F=ModInt<P>; using E=std::vector<F>;
    const int d=int(m.size())-1, q=ipow(P,d);
    const Reference ref{m,P,d};
    const PolynomialExtensionField<F> k(E(m.begin(),m.end()));
    const FiniteExtensionTransforms op(k);
    auto elem=[&](int x){ auto z=digits(x,P,d); return E(z.begin(),z.end()); };
    for(int v=0;v<q;++v) {
        ++cases;
        const E a=elem(v);
        int y=v;
        std::vector<E> orbit; std::vector<int> codes;
        do { orbit.push_back(elem(y)); codes.push_back(y); y=ref.pow(y,P); } while(y!=v);
        assert(op.conjugates(a)==orbit);
        assert(op.frobenius(a)==orbit[1%orbit.size()]);
        for(auto step:{std::uint64_t(0),std::uint64_t(d),std::uint64_t(d+1),std::numeric_limits<std::uint64_t>::max()})
            assert(op.frobenius(a,step)==orbit[step%orbit.size()]);
        // Multiply (T-a^(p^i)) in the reference field; the distinct roots force minimality.
        std::vector<int> poly{1};
        for(int root:codes) {
            auto digit=digits(root,P,d); for(auto& c:digit) c=(P-c)%P;
            const int neg=ref.pack(digit);
            std::vector<int> next(poly.size()+1);
            for(std::size_t i=0;i<poly.size();++i) {
                next[i]=ref.add(next[i],ref.mul(neg,poly[i])); next[i+1]=poly[i];
            }
            poly.swap(next);
        }
        for(int c:poly) assert(c<int(P));
        assert(op.minimal_polynomial(a)==E(poly.begin(),poly.end()));
        for(int s=1;s<=d;++s) if(d%s==0) {
            const int qs=ipow(P,s);
            int tr=0, y1=v;
            for(int i=0;i<d/s;++i) { tr=ref.add(tr,y1); y1=ref.pow(y1,qs); }
            int no=ref.pow(v,(q-1)/(qs-1));
            assert(op.in_subfield(a,s)==(ref.pow(v,qs)==v));
            assert(op.relative_norm(a,s)==elem(no));
            assert(op.relative_trace(a,s)==elem(tr));
            if(s==1) {
                assert(no<int(P) && tr<int(P));
                assert(op.trace(a)==F(tr)); assert(op.norm(a)==F(no));
            }
        }
    }
}
template<unsigned P> void exhaust(int max_d) {
    for(int d=1;d<=max_d;++d) for(int z=0;z<ipow(P,d);++z) {
        auto m=digits(z,P,d);m.push_back(1); if(irreducible(m,P)) check<P>(m);
    }
}
template<class Fn> static void rejects(Fn fn) {
    try { fn(); } catch(const std::invalid_argument&) { return; } assert(false);
}
int main() {
    exhaust<2>(4); exhaust<3>(3); exhaust<5>(2);
    check<2>({1,1,0,0,0,0,1}); // degree 6, several proper subfields
    using F=ModInt<998244353>; using E=std::vector<F>;
    // 3 is a quadratic nonresidue, p=1 mod 4, hence X^4-3 is irreducible.
    const PolynomialExtensionField<F> k({-3,0,0,0,1});
    const FiniteExtensionTransforms op(k);
    assert(k.generator()==E({0,1,0,0}));
    const F c=F(3).pow((F::modulus()-1)/4);
    assert(c*c==F(-1));
    assert(op.frobenius(k.generator())==E({0,c,0,0}));
    assert(op.norm(k.generator())==F(-3) && op.trace(k.generator())==F(0));
    assert(op.trace(k.constant(9))==F(36) && op.norm(k.constant(9))==F(9).pow(4));
    assert(op.minimal_polynomial(k.generator())==k.modulus());
    rejects([&]{FiniteExtensionTransforms bad(k, 2);});
    rejects([&]{FiniteExtensionTransforms bad(k, 2ULL*F::modulus());});
    rejects([&]{op.frobenius({},0);});
    rejects([&]{op.in_subfield(k.one(),0);});
    rejects([&]{op.relative_trace(k.one(),3);});
    rejects([&]{op.relative_norm({},1);});
    rejects([&]{op.conjugates({});});
    rejects([&]{op.minimal_polynomial({});});
    rejects([&]{op.trace({});});
    std::cout<<cases<<" exhaustive elements passed\n";
}

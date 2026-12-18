#include "../daily/data-structure/OfflineDynamicDistinctCount.hpp"
#include "../daily/data-structure/PersistentArray.hpp"
#include "../daily/data-structure/RangeModuloSum.hpp"
#include "../daily/data-structure/StaticRangeXorBasis.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace eez::daily;
using U=std::uint64_t;
std::mt19937_64 rng(867223);
int pick(int n) { return static_cast<int>(rng()%n); }
std::pair<int,int> range(int n) {
    int l=pick(n+1),r=pick(n+1);
    return {std::min(l,r),std::max(l,r)};
}
void arrays() {
    for (int trial=0;trial<140;++trial) {
        int n=pick(70);
        std::vector<PersistentArray<std::string>> versions{PersistentArray<std::string>(n,"A")};
        std::vector<std::vector<std::string>> ref(1,std::vector<std::string>(n,"A"));
        for (int q=0;q<480;++q) {
            int a=pick(versions.size()), b=pick(versions.size());
            auto [l,r]=range(n);
            if (q%3==0) {
                auto s=std::to_string(pick(4));
                auto nxt=ref[a];
                if (n && q%2==0) {
                    l=pick(n);
                    nxt[l]=s;
                    versions.push_back(versions[a].set(l,s));
                } else {
                    std::fill(nxt.begin()+l,nxt.begin()+r,s);
                    versions.push_back(versions[a].fill(l,r,s));
                }
                ref.push_back(nxt);
            } else if (q%3==1) {
                auto nxt=ref[a];
                std::copy(ref[b].begin()+l,ref[b].begin()+r,nxt.begin()+l);
                versions.push_back(versions[a].copy(l,r,versions[b]));
                ref.push_back(nxt);
            } else {
                std::vector<int> seen(n);
                U last=l;
                versions[a].differences(l,r,versions[b],[&](U x,U y) {
                    assert(last<=x && x<y && y<=static_cast<U>(r));
                    last=y;
                    for (auto i=x;i<y;++i) seen[i]=1;
                });
                for (int i=0;i<n;++i) {
                    assert(versions[a].get(i)==ref[a][i]);
                    assert(seen[i]==(l<=i && i<r && ref[a][i]!=ref[b][i]));
                }
            }
        }
    }
    constexpr U m=std::numeric_limits<U>::max();
    PersistentArray<int> a(m,13);
    auto b=a.set(m-1,9).fill(0,m/2,5);
    auto c=a.copy(m/2,m,b);
    assert(c.get(m-1)==9 && c.get(0)==13 && b.get(m/2-1)==5);
    U delta=0;
    a.differences(0,m,b,[&](U l,U r) { delta+=r-l; });
    assert(delta==m/2+1);
    assert(a.fill(0,m,11).get(m-1)==11);
    bool bad=false;
    try { (void)a.set(m,1); } catch (const std::out_of_range&) { bad=true; }
    assert(bad);
}
void xor_ranges() {
    for (int t=0;t<1600;++t) {
        int n=pick(16);
        std::vector<U> a(n);
        for (auto& x:a) x=(t%2?rng()%1024:rng());
        StaticRangeXorBasis<U> ds(a,1+pick(20));
        for (int q=0;q<30;++q) {
            auto [l,r]=range(n);
            std::set<U> span{0};
            for (int i=l;i<r;++i) {
                std::vector<U> old(span.begin(),span.end());
                for (U x:old) span.insert(x^a[i]);
            }
            auto b=ds.query(l,r);
            U seed=rng(),mn=seed,mx=seed;
            for (U x:span) {
                mn=std::min(mn,x^seed); mx=std::max(mx,x^seed);
                assert(b.contains(x));
            }
            assert(b.minimum(seed)==mn && b.maximum(seed)==mx);
            assert(span.size()==(1u<<b.rank()));
            assert(b.contains(seed)==span.contains(seed));
        }
    }
    std::vector<U> unit(128);
    for (int j=0;j<128;++j) unit[j]=U{1}<<(j%64);
    StaticRangeXorBasis<U> ds(unit);
    assert(ds.query(27,91).rank()==64 && ds.query(27,91).maximum()==~U{0});
    assert(ds.query(64,65).maximum()==1 && ds.query(65,65).rank()==0);
    StaticRangeXorBasis<unsigned char> tiny({3,7,1},2);
    assert(tiny.query(0,3).rank()==3);
}
void modulo() {
    for (int t=0;t<450;++t) {
        int n=pick(220);
        std::vector<U> a(n);
        for (auto& x:a) x=rng();
        RangeModuloSum<> ds(a);
        for (int q=0;q<600;++q) {
            auto [l,r]=range(n);
            if (q%5<2) {
                U d=q%3==0?1:rng()|1;
                ds.modulo(l,r,d);
                for (int i=l;i<r;++i) a[i]%=d;
            } else if (n && q%5==2) {
                int i=pick(n);
                ds.set(i,a[i]=rng());
            } else assert(ds.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,U{}));
        }
    }
    std::vector<std::uint8_t> a{255,255,10};
    RangeModuloSum<std::uint8_t,std::uint16_t> ds(a);
    assert(ds.sum(0,3)==520);
    ds.modulo(0,1,255);
    assert(ds.sum(0,3)==265);
    bool bad=false;
    try { ds.modulo(0,1,0); } catch (const std::invalid_argument&) { bad=true; }
    assert(bad && ds.sum(0,3)==265);
}
void distinct() {
    constexpr long long lo=std::numeric_limits<long long>::min(),hi=std::numeric_limits<long long>::max();
    for (int t=0;t<390;++t) {
        int n=pick(130);
        std::vector<long long> a(n);
        for (auto& x:a) x=pick(13);
        OfflineDynamicDistinctCount<long long> ds(a);
        std::vector<long long> answers;
        for (int q=0;q<450;++q) {
            if (n && q%2==0) {
                int i=pick(n);
                auto x=q%7==0?lo:q%5==0?hi:pick(13);
                ds.set(i,a[i]=x);
            } else {
                auto [l,r]=range(n);
                assert(ds.query(l,r)==answers.size());
                answers.push_back(std::set<long long>(a.begin()+l,a.begin()+r).size());
            }
        }
        assert(ds.solve()==answers);
        if (t%16==0) assert(ds.solve()==answers);
    }
    std::vector<std::string> a{"same","same","t","same"};
    OfflineDynamicDistinctCount<std::string> ds(a);
    assert(ds.solve().empty());
    ds.query(1,3);
    ds.set(2,"same"); ds.query(1,3);
    ds.set(1,"third"); ds.query(0,4);
    assert((ds.solve()==std::vector<long long>{2,1,2}));
}
int main() { arrays(); xor_ranges(); modulo(); distinct(); }

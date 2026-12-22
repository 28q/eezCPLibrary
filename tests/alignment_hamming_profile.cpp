#include "../fast/string/AlignmentHammingProfile.hpp"
#include <cassert>
#include <limits>
#include <random>
using eez::fast::alignment_hamming_profile;
using eez::fast::AlignmentHammingStats;
template<class A> static std::vector<int> brute(const A& t,const A& p) {
    std::vector<int> ans;
    for(std::size_t s=0;s+p.size()<=t.size();++s) {
        int d=0;
        for(std::size_t j=0;j<p.size();++j) d+=t[s+j]!=p[j];
        ans.push_back(d);
    }
    return ans;
}
int main() {
    assert(alignment_hamming_profile("","")==std::vector<int>({0}));
    assert(alignment_hamming_profile("a","bbb").empty());
    assert(alignment_hamming_profile("abc","")==std::vector<int>({0,0,0,0}));
    for(int n=0;n<=7;++n) for(int m=0;m<=5;++m) {
        for(int a=0;a<(1<<n);++a) for(int b=0;b<(1<<m);++b) {
            std::vector<int> t(n),p(m);
            for(int i=0;i<n;++i)t[i]=(a>>i)&1;
            for(int i=0;i<m;++i)p[i]=(b>>i)&1;
            assert(alignment_hamming_profile(t,p)==brute(t,p));
        }
    }
    std::mt19937_64 rng(5501);
    for(int test=0;test<220;++test) {
        const int n=96+rng()%115,m=25+rng()%70;
        std::vector<std::int64_t> t(n),p(m);
        const int size=1+rng()%24;
        for(auto* v:{&t,&p}) for(auto& x:*v) {
            auto id=rng()%size;
            x=id==0?INT64_MIN:id==1?INT64_MAX:std::int64_t(id*847568907ULL);
        }
        assert(alignment_hamming_profile(t,p)==brute(t,p));
    }
    AlignmentHammingStats st;
    std::vector<unsigned char> tm(4093),pm(1802);
    for(auto* v:{&tm,&pm}) for(auto& x:*v)
        x=rng()%8<6?0:1+rng()%215;
    assert(alignment_hamming_profile(tm,pm,&st)==brute(tm,pm));
    assert(st.sparse_symbols>0 && st.dense_symbols>0 && !st.direct);
    std::fill(pm.begin(),pm.end(),0);
    assert(alignment_hamming_profile(tm,pm,&st)==brute(tm,pm));
    assert(st.homogeneous);
    // All equal at all positions; the caller-visible string can contain NUL.
    std::string z(311,'\0'); assert(alignment_hamming_profile(z,z,&st)==std::vector<int>({0}));
    assert(st.direct);
    std::vector<std::uint64_t> t(420),p(195);
    for(auto* v:{&t,&p}) for(auto& x:*v) x=(rng()&7)==0?UINT64_MAX:rng()%219;
    assert(alignment_hamming_profile(std::span{t},std::span{p})==brute(t,p));
}

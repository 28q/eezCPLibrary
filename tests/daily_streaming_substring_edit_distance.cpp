#include "../daily/string/StreamingSubstringEditDistance.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace eez::daily;
void check(std::string_view p,std::string_view t,StreamingEditMode mode) {
    const bool global=mode==StreamingEditMode::entire_prefix;
    StreamingSubstringEditDistance bit(p,mode);
    std::vector<std::size_t> a(p.size()+1),b(p.size()+1);
    for (int iter=0;iter<2;++iter) {
        bit.reset();
        assert(bit.distance()==p.size());
        std::iota(a.begin(),a.end(),std::size_t{0});
        for (std::size_t j=0;j<t.size();++j) {
            b[0]=global?j+1:0;
            for (std::size_t i=0;i<p.size();++i)
                b[i+1]=std::min({a[i+1]+1,b[i]+1,a[i]+(p[i]!=t[j])});
            const auto r=bit.push(static_cast<unsigned char>(t[j]));
            assert(r==b.back() && bit.distance()==r);
            a.swap(b);
        }
    }
}
int main() {
    const int boundaries[]={0,1,2,31,32,63,64,65,66,95,127,128,129,255,256,257,385};
    std::mt19937 rng(5244);
    for (int i=0;i<2900;++i) {
        const auto n=i%2?rng()%170:boundaries[rng()%17];
        const auto m=rng()%306;
        std::string p(n,'a'),t(m,'a');
        const unsigned alphabet=i%3==0?1:(i%3==1?3:256);
        for (auto& z:p) z=static_cast<char>(rng()%alphabet);
        for (auto& z:t) z=static_cast<char>(rng()%alphabet);
        if (i%5==0 && m>=n) {
            auto offset=rng()%(m-n+1);
            t.replace(offset,n,p);
        }
        check(p,t,StreamingEditMode::entire_prefix);
        check(p,t,StreamingEditMode::any_suffix);
    }
    check("kitten","sitting",StreamingEditMode::entire_prefix);
    check("abc","zzabxczz",StreamingEditMode::any_suffix);
    StreamingSubstringEditDistance long_run(std::string(4097,'x'));
    for (int i=0;i<170000;++i) assert(long_run.push('z')==4097);
    for (int i=1;i<=4097;++i) assert(long_run.push('x')==std::size_t(4097-i));
    assert(long_run.push('x')==0);
    long_run.reset();
    assert(long_run.distance()==4097);
}

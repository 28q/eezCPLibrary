#include "../daily/string/StreamingClassMatcher.hpp"
#include <array>
#include <cassert>
#include <random>
#include <vector>
using M=eez::daily::StreamingClassMatcher;

void check(const std::vector<M::Class>& p,const std::vector<unsigned char>& t,std::size_t k) {
    M m(p,k);
    assert(m.length()==p.size() && m.limit()==std::min(k,p.size()));
    assert(m.mismatches()==(p.empty()?std::optional<std::size_t>(0):std::nullopt));
    for (int repeat=0;repeat<2;++repeat) {
        m.reset();
        for (std::size_t i=0;i<t.size();++i) {
            std::optional<std::size_t> dist;
            if (i+1>=p.size()) {
                std::size_t d=0;
                for (std::size_t j=0;j<p.size();++j) if (!p[j][t[i+1-p.size()+j]]) ++d;
                if (d<=k) dist=d;
            }
            const auto ok=m.push(t[i]);
            assert(ok==bool(dist) && m.mismatches()==dist);
        }
    }
}
int main() {
    std::mt19937 gen(54288);
    const std::array boundary={0,1,2,62,63,64,65,66,127,128,129,193};
    for (int q=0;q<2800;++q) {
        std::vector<M::Class> p(q%2 ? gen()%90 : boundary[gen()%boundary.size()]);
        std::vector<unsigned char> t(p.size()+gen()%70);
        for (auto& c:p) {
            const auto kind=gen()%6;
            if (kind==0) c.set();
            else if (kind==1) c.reset();
            else if (kind==2) c.set('x').set(255);
            else for (std::size_t j=0;j<256;++j) if (gen()%3) c.set(j);
        }
        for (auto& c:t) c=static_cast<unsigned char>(gen()%256);
        if (q%3==0) for (std::size_t i=0;i<p.size();++i) p[i].set(t[i]);
        const auto k = q%11==0 && p.size()<40 ? p.size()+10 : gen()%12;
        check(p,t,k);
    }
    const M::Class any=~M::Class{};
    std::vector<M::Class> p(8193,any);
    p[0].reset().set(0);
    p[64].reset().set(255);
    M stress(p,1);
    for (int i=0;i<8192;++i) assert(!stress.push(i==0?0:255));
    assert(stress.push(255) && stress.mismatches()==0);
    assert(stress.push(255) && stress.mismatches()==1);
    stress.reset();
    assert(!stress.mismatches());
}

#include "../daily/string/DocumentUniqueSubstrings.hpp"
#include <cassert>
#include <random>
#include <string>
using D=eez::daily::DocumentUniqueSubstrings;
using Z=std::size_t;
bool lex_less(std::string_view a,std::string_view b) {
    return std::lexicographical_compare(a.begin(),a.end(),b.begin(),b.end(),
        [](unsigned char x,unsigned char y){return x<y;});
}
void check(const std::vector<std::string_view>& docs) {
    const D index(docs);
    for (Z i=0;i<docs.size();++i) {
        std::optional<D::Interval> best;
        std::string_view word;
        for (Z l=0;l<docs[i].size();++l) {
            std::optional<D::Interval> start;
            for (Z r=l+1;r<=docs[i].size();++r) {
                const auto p=docs[i].substr(l,r-l);
                bool found=false;
                for (Z j=0;j<docs.size();++j)
                    if (j!=i && docs[j].find(p)!=std::string_view::npos) found=true;
                if (found) continue;
                start=D::Interval{l,r};
                if (!best || p.size()<word.size() || (p.size()==word.size() && lex_less(p,word))) {
                    best=start; word=p;
                }
                break;
            }
            assert(index.shortest_at(i,l)==start);
        }
        assert(index.shortest(i)==best);
    }
}
int main() {
    const std::vector<std::string_view> a={"cab","ad","bad","c"},b={"abc","bcd","abcd"};
    check(a); check(b);
    const D p(a),q(b);
    assert(p.shortest(0)==D::Interval(1,3) && !p.shortest(1) && p.shortest(2)==D::Interval(0,2));
    assert(!q.shortest(0) && !q.shortest(1) && q.shortest(2)==D::Interval(0,4));
    std::mt19937 rng(8808);
    const unsigned char symbols[]={0,17,90,190,255};
    for (int t=0;t<5300;++t) {
        std::vector<std::string> input(rng()%9);
        for (auto& s:input) {
            s.resize(rng()%13);
            for (auto& c:s) c=static_cast<char>(symbols[rng()%5]);
            if (&s!=input.data() && rng()%5==0) s=input.front();
        }
        check({input.begin(),input.end()});
    }
    check({std::string_view("\0",1),std::string_view("\0\0",2),"","z"});
    const std::string long_text(100000,'x'),special=long_text+'a';
    const std::vector<std::string_view> big{long_text,long_text,special};
    const D d(big);
    assert(!d.shortest(0) && !d.shortest(1));
    assert(d.shortest(2)==D::Interval(100000,100001) && d.shortest_at(2,0)==D::Interval(0,100001));
}

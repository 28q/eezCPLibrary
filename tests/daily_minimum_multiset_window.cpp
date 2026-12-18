#include "../daily/string/MinimumMultisetWindow.hpp"
#include <cassert>
#include <random>
#include <string>
#include <string_view>
#include <vector>
using namespace eez::daily;
using Z=std::size_t;
using Win=std::pair<Z,Z>;

template<class Seq,class Less>
void check(const Seq& need,const Seq& text,Less less) {
    MinimumMultisetWindow picker(need,less);
    using Token=std::ranges::range_value_t<Seq>;
    std::map<Token,Z,Less> target(less);
    for (auto x:need) ++target[x];
    for (int reset=0;reset<2;++reset) {
        picker.reset();
        std::optional<Win> best;
        if (need.empty()) best=Win{0,0};
        assert(picker.best()==best);
        for (Z r=1;r<=text.size();++r) {
            std::optional<Win> end;
            for (Z l=0;l<=r;++l) {
                std::map<Token,Z,Less> counts(less);
                for (Z i=l;i<r;++i) ++counts[text[i]];
                bool ok=true;
                for (auto [x,c]:target) if (counts[x]<c) ok=false;
                if (ok) end=Win{l,r};
            }
            if (end && (!best || r-end->first<best->second-best->first)) best=end;
            assert(picker.push(text[r-1])==end);
            assert(picker.best()==best && picker.processed()==r);
        }
    }
}
int main() {
    auto sample=[](std::string_view text,std::string_view target) {
        MinimumMultisetWindow w(target);
        for (char c:text) w.push(c);
        auto r=w.best();
        return r?text.substr(r->first,r->second-r->first):std::string_view{};
    };
    assert(sample("ADOBECODEBANC","ABC")=="BANC");
    assert(sample("a","a")=="a");
    assert(sample("a","aa").empty());
    std::mt19937 rng(7109);
    const unsigned char alphabet[]={0,8,66,129,255};
    for (int t=0;t<2900;++t) {
        std::string s(rng()%42,'\0'),need(rng()%12,'\0');
        for (auto& c:s) c=static_cast<char>(alphabet[rng()%5]);
        for (auto& c:need) c=static_cast<char>(alphabet[rng()%5]);
        check(need,s,std::less<char>{});
    }
    const auto abs_less=[](int a,int b){return std::abs(a)<std::abs(b);};
    check(std::vector<int>{1,-1,2},std::vector<int>{-1,3,1,-2,2,1,-1},abs_less);
    check(std::vector<int>{std::numeric_limits<int>::min(),std::numeric_limits<int>::max()},
        std::vector<int>{std::numeric_limits<int>::min(),-1,0,std::numeric_limits<int>::max()},std::greater<int>{});

    MinimumMultisetWindow deep(std::string(100000,'a')+"b");
    for (int i=0;i<150000;++i) assert(!deep.push('x'));
    for (int i=0;i<130000;++i) assert(!deep.push('a'));
    for (int i=0;i<130000;++i) assert(!deep.push('x'));
    assert(deep.push('b')==Win(180000,410001));
    assert(deep.best()==Win(180000,410001));
}

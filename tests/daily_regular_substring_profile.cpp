#include "../daily/string/RegularSubstringProfile.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
using Id=std::size_t;
using U=std::uint64_t;
using Interval=std::pair<Id,Id>;
using Machine=std::vector<std::vector<std::optional<Id>>>;
using Word=std::vector<unsigned>;

static void verify(const Machine& dfa,const std::vector<bool>& accept,const Word& s,Id initial,U mod) {
    const auto a=regular_substring_profile(
        s,dfa.size(),initial,[&](Id q,unsigned c){return dfa[q][c];},
        [&](Id q){return accept[q];},mod);
    std::vector<U> ends(s.size()), counts(dfa.size());
    std::vector<Interval> ok;
    for (Id l=0;l<s.size();++l) {
        Id q=initial;
        for (Id r=l;r<s.size();++r) {
            const auto next=dfa[q][s[r]];
            if (!next) break;
            q=*next;
            ++counts[q];
            if (accept[q]) {
                ++ends[r];
                ok.emplace_back(l,r+1);
            }
        }
    }
    for (auto& x:ends) x%=mod;
    for (auto& x:counts) x%=mod;
    assert(a.ending_at==ends && a.by_final_state==counts && a.total==ok.size()%mod);
    if (ok.empty()) {
        assert(!a.shortest && !a.longest);
    } else {
        const auto key=[](Interval p){return Interval{p.second-p.first,p.first};};
        const auto short_it=std::min_element(ok.begin(),ok.end(),[&](auto x,auto y){return key(x)<key(y);});
        const auto long_it=std::min_element(ok.begin(),ok.end(),[&](auto x,auto y){
            const auto a=key(x),b=key(y);
            return a.first==b.first ? a.second<b.second : a.first>b.first;
        });
        assert(a.shortest==*short_it && a.longest==*long_it);
    }
}

int main() {
    verify(Machine{{0,0}},{true},{},0,1);
    verify(Machine{{0,0}},{true},{0,0,1,1,0},0,1);
    verify(Machine{{std::nullopt,0}},{false},{0,0,1,1,0},0,7);
    std::mt19937 rng(55555);
    for (int t=0;t<12900;++t) {
        const unsigned q=1+rng()%14, alpha=1+rng()%12;
        Machine dfa(q,std::vector<std::optional<Id>>(alpha));
        std::vector<bool> accept(q);
        for (unsigned i=0;i<q;++i) {
            accept[i]=rng()%2;
            for (auto& d:dfa[i]) if (t%4==0 || rng()%5) d=rng()%q;
        }
        Word s(rng()%67);
        for (auto& c:s) c=rng()%alpha;
        verify(dfa,accept,s,rng()%q,t%3==0 ? ~U(0) : U(1+rng()%59));
    }
    const std::string text(250000,'a');
    constexpr U mod=~U(0);
    const auto a=regular_substring_profile(text,17,0,
        [](Id q,char){return (q+1)%17;},[](Id){return true;},mod);
    assert(a.total==U(text.size())*(text.size()+1)/2 && a.ending_at.back()==text.size());
    assert(a.longest==Interval(0,text.size()) && a.shortest==Interval(0,1));

    bool caught=false;
    try { (void)regular_substring_profile(text,0,0,[](Id,char){return 0;},[](Id){return true;},mod); }
    catch (const std::invalid_argument&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void)regular_substring_profile(text,1,0,[](Id,char){return 1;},[](Id){return true;},mod); }
    catch (const std::out_of_range&) { caught=true; }
    assert(caught);
}

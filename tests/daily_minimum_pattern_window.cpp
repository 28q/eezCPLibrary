#include "../daily/string/MinimumPatternWindow.hpp"
#include <cassert>
#include <random>
#include <string>

using namespace eez::daily;
using Id=std::size_t;
using Req=std::vector<PatternWindowRequirement>;
using Window=std::pair<Id,Id>;

static Req merged(const Req& q) {
    Req out;
    for (const auto r:q) if (r.count) {
        bool visible=false;
        for (auto& s:out) if (s.pattern==r.pattern) {s.count+=r.count;visible=true;break;}
        if (!visible) out.push_back(r);
    }
    return out;
}
static std::optional<Window> brute(std::string_view s,const Req& req) {
    for (Id len=0;len<=s.size();++len)
        for (Id l=0;l+len<=s.size();++l) {
            bool ok=true;
            for (const auto& [p,k]:req) {
                Id count=0;
                for (Id i=l;i+p.size()<=l+len;++i) count+=s.substr(i,p.size())==p;
                if (count<k) {ok=false;break;}
            }
            if (ok) return Window{l,l+len};
        }
    return std::nullopt;
}

template<class Index>
static void verify(std::string_view s,const Req& q) {
    const Index index(q);
    const auto group=merged(q);
    assert(index.pattern_count()==group.size());
    assert(index.shortest_window(s)==brute(s,group));
    const auto each=index.shortest_for_each(s);
    assert(each.size()==group.size());
    for (Id i=0;i<each.size();++i) assert(each[i]==brute(s,Req{group[i]}));
}

static void sample(std::string_view s,const Req& q,const std::vector<int>& want) {
    const MinimumPatternWindow<> index(q);
    const auto r=index.shortest_for_each(s);
    assert(r.size()==want.size());
    for (Id i=0;i<r.size();++i)
        assert((r[i] ? int(r[i]->second-r[i]->first) : -1)==want[i]);
}

int main() {
    sample("aaaaa",{{"a",3},{"aa",3},{"aaa",2},{"aaaa",3},{"aaaaa",1}},{3,4,4,-1,5});
    sample("abbb",{{"b",4},{"ab",1},{"bb",3},{"abb",1},{"bbb",2},{"a",1},{"abbb",2}},
           {-1,2,-1,3,-1,1,-1});
    verify<MinimumPatternWindow<>>("",{});
    verify<MinimumPatternWindow<>>("",{{"a",1}});
    verify<MinimumPatternWindow<>>("ababa",{{"aba",1},{"ba",2},{"aba",1}});
    verify<MinimumPatternWindow<>>("xabaaxaba",{{"",0},{"ab",1},{"",0},{"aa",1}});
    verify<ByteMinimumPatternWindow>(std::string("\xff\0\xff\0\0",5),
        {{std::string_view("\xff\0",2),2},{std::string_view("\0",1),3}});

    std::mt19937 rng(65963);
    for (int t=0;t<10300;++t) {
        const auto word=[&](Id len) {
            std::string s(len,'a');
            for (auto& c:s) c=t%2 ? char('a'+rng()%3) : static_cast<char>(rng()%256);
            return s;
        };
        const auto text=word(rng()%23);
        std::vector<std::string> patterns(rng()%11);
        for (Id i=0;i<patterns.size();++i) {
            if (i && t%5==0) patterns[i]=patterns[rng()%i];
            else if (!text.empty() && t%4==0) {
                const Id l=rng()%text.size();
                patterns[i]=text.substr(l,1+rng()%5);
            } else patterns[i]=word(1+rng()%5);
        }
        Req q;
        for (const auto& p:patterns) q.push_back({p,rng()%5});
        if (t%2) verify<MinimumPatternWindow<>>(text,q);
        else verify<ByteMinimumPatternWindow>(text,q);
    }
    const MinimumPatternWindow<> impossible(Req{{"a",std::numeric_limits<Id>::max()}});
    assert(!impossible.shortest_window("aaaaa"));
    bool caught=false;
    try { (void)MinimumPatternWindow<>(Req{{"",1}}); } catch(const std::invalid_argument&) { caught=true; }
    assert(caught);
    caught=false;
    try { (void)MinimumPatternWindow<>(Req{{"a",std::numeric_limits<Id>::max()},{"a",1}}); }
    catch(const std::length_error&) { caught=true; }
    assert(caught);

    std::vector<std::string> patterns;
    for (Id i=1;i<=16;++i) patterns.emplace_back(i,'a');
    Req q;
    for (const auto& p:patterns) q.push_back({p,300});
    const MinimumPatternWindow<> index(q);
    const std::string large(30000,'a');
    assert(index.shortest_window(large)==Window(0,315));
    const auto each=index.shortest_for_each(large);
    for (Id i=0;i<each.size();++i) assert(each[i]==Window(0,300+i));
}

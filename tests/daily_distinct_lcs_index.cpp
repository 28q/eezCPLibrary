#include "../daily/string/DistinctLcsIndex.hpp"
#include <cassert>
#include <random>
#include <set>
#include <string>
#include <vector>

using L=eez::daily::DistinctLcsIndex;
using I=L::Token;
std::set<std::vector<I>> subsets(const std::vector<I>& s) {
    std::set<std::vector<I>> out;
    for (unsigned mask=0;mask<(1U<<s.size());++mask) {
        std::vector<I> word;
        for (std::size_t i=0;i<s.size();++i) if ((mask>>i)&1U) word.push_back(s[i]);
        out.insert(word);
    }
    return out;
}
void check(const std::vector<I>& a,const std::vector<I>& b) {
    const L index(a,b);
    const auto x=subsets(a),y=subsets(b);
    std::vector<std::vector<I>> expected;
    std::size_t len=0;
    for (const auto& w:x) if (w.size()>=len && y.contains(w)) {
        if (w.size()>len) { len=w.size(); expected.clear(); }
        expected.push_back(w);
    }
    std::sort(expected.begin(),expected.end());
    assert(index.length()==len && index.count().value==expected.size() && !index.count().overflow);
    for (std::size_t i=0;i<expected.size();++i) {
        assert(index.kth(i)==expected[i]);
        auto r=index.rank(expected[i]);
        assert(r && r->value==i && !r->overflow);
    }
    assert(!index.kth(expected.size()));
    assert(!index.rank(std::vector<I>(len+1,0)));
    if (len) assert(!index.rank(std::vector<I>(len,5)));
}
int main() {
    std::mt19937 rng(7800);
    for (int t=0;t<6500;++t) {
        std::vector<I> a(rng()%10),b(rng()%10);
        const I tokens[]={std::numeric_limits<I>::min(),-2,0,std::numeric_limits<I>::max()};
        for (auto& x:a) x=tokens[rng()%4];
        for (auto& x:b) x=tokens[rng()%4];
        check(a,b);
    }
    for (int blocks=63;blocks<=65;++blocks) {
        std::vector<I> a,b,largest;
        for (int k=0;k<blocks;++k) {
            a.insert(a.end(),{2*k,2*k+1});
            b.insert(b.end(),{2*k+1,2*k});
            largest.push_back(2*k+1);
        }
        const L index(a,b);
        const auto max=std::numeric_limits<std::uint64_t>::max();
        assert(index.length()==std::size_t(blocks));
        assert(index.count().overflow==(blocks>=64));
        assert(index.count().value==(blocks>=64?max:std::uint64_t{1}<<63));
        auto highest=index.kth(max);
        if (blocks==63) assert(!highest);
        else if (blocks==64) assert(highest==largest);
        else { assert(highest); --largest[0]; assert(highest==largest); ++largest[0]; }
        const auto rank=index.rank(largest);
        assert(rank && rank->overflow==(blocks==65));
        assert(rank->value==(blocks>=64?max:(std::uint64_t{1}<<63)-1));
    }
    const char a[]={static_cast<char>(255),0},b[]={0,static_cast<char>(255)};
    const L bytes(std::string_view(a,2),std::string_view(b,2));
    assert(bytes.kth(0)==std::vector<I>(1,0) && bytes.kth(1)==std::vector<I>(1,255));
    const L stress(std::string(1000,'x'),std::string(1800,'x'));
    assert(stress.length()==1000 && stress.count().value==1 && stress.kth(0)->size()==1000);
}

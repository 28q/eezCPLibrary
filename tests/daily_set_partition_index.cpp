#include "../daily/math/SetPartitionIndex.hpp"
#include <algorithm>
#include <bit>
#include <cassert>

using eez::daily::SetPartitionIndex;
using Word=std::vector<std::size_t>;

void enumerate(unsigned mask,std::size_t label,Word& current,std::vector<std::vector<Word>>& out) {
    if (!mask) {out[label].push_back(current);return;}
    const unsigned first=mask&(~mask+1);
    const unsigned rest=mask^first;
    for (unsigned s=rest;;s=(s-1)&rest) {
        const unsigned block=s|first;
        for (unsigned x=block;x;x&=x-1) current[std::countr_zero(x)]=label;
        enumerate(mask^block,label+1,current,out);
        if(!s) break;
    }
}

int main() {
    for (unsigned n=0;n<=9;++n) {
        std::vector<std::vector<Word>> groups(n+1);
        Word work(n);
        enumerate((1u<<n)-1,0,work,groups);
        std::vector<Word> all;
        for (std::size_t k=0;k<groups.size();++k) {
            auto& v=groups[k];
            std::sort(v.begin(),v.end());
            const SetPartitionIndex fixed(n,k);
            assert(fixed.count()==v.size()&&!fixed.select(v.size()));
            for (std::size_t i=0;i<v.size();++i) assert(fixed.rank(v[i])==i&&fixed.select(i)==v[i]);
            all.insert(all.end(),v.begin(),v.end());
        }
        std::sort(all.begin(),all.end());
        const SetPartitionIndex any(n);
        assert(any.count()==all.size()&&!any.select(all.size()));
        for (std::size_t i=0;i<all.size();++i) assert(any.rank(all[i])==i&&any.select(i)==all[i]);
    }
    constexpr auto max=std::numeric_limits<std::uint64_t>::max();
    const SetPartitionIndex exact(65,2),higher(66,2);
    assert(exact.count()==max&&!exact.select(max)&&!higher.count());
    Word last(65,1);
    last[0]=0;
    assert(exact.rank(last)==max-1&&exact.select(max-1)==last);
    Word max_rank(66);
    max_rank[1]=1;
    assert(higher.rank(max_rank)==max&&higher.select(max)==max_rank);
    max_rank.back()=1;
    assert(!higher.rank(max_rank));
    for (std::size_t k=1;k<=10;++k) {
        const SetPartitionIndex fixed(100,k);
        for (auto rank:{std::uint64_t{0},std::uint64_t{1},std::uint64_t{10000099},max}) {
            const auto p=fixed.select(rank);
            if (p) assert(fixed.rank(*p)==rank);
            else assert(fixed.count()&&rank>=*fixed.count());
        }
    }
    // For 100 points all of these ranks start with multiple very large old groups.
    const SetPartitionIndex wide(100);
    assert(!wide.count());
    for(auto r:{std::uint64_t{0},std::uint64_t{42},max}) {
        const auto p=wide.select(r);
        assert(p&&wide.rank(*p)==r);
    }
    try { (void)SetPartitionIndex(2).rank(Word{0,2}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)SetPartitionIndex(2,2).rank(Word{0,0}); assert(false); }
    catch(const std::invalid_argument&) {}
    try { (void)SetPartitionIndex(2,3); assert(false); }
    catch(const std::invalid_argument&) {}
}

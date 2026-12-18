#include "../daily/string/RunLengthIndex.hpp"
#include <cassert>
#include <random>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;

int main() {
    std::mt19937 rng(81066);
    for (int t=0;t<3600;++t) {
        std::vector<TextRun<I>> runs;
        std::vector<I> plain;
        const auto n=rng()%26;
        for (unsigned i=0;i<n;++i) {
            const I c=int(rng()%7)-3;
            const U len=rng()%6;
            runs.push_back({c,len});
            plain.insert(plain.end(),len,c);
        }
        const RunLengthIndex<I> idx(runs);
        assert(idx.size()==plain.size());
        for (std::size_t i=0;i<plain.size();++i) {
            const auto& r=idx.run_at(i);
            assert(r.symbol==plain[i] && r.begin<=i && i<r.end && idx.at(i)==plain[i]);
            assert(!r.begin || plain[r.begin-1]!=r.symbol);
            assert(r.end==plain.size() || plain[r.end]!=r.symbol);
        }
        for (I c=-4;c<=4;++c) {
            U seen=0;
            for (std::size_t i=0;i<plain.size();++i) {
                assert(idx.rank(c,i)==seen);
                if (plain[i]==c) assert(idx.select(c,seen++)==i);
            }
            assert(idx.rank(c,plain.size())==seen && !idx.select(c,seen));
        }
        for (int q=0;q<75;++q) {
            auto a=rng()%(plain.size()+1),b=rng()%(plain.size()+1);
            if (a>b) std::swap(a,b);
            const I c=int(rng()%9)-4;
            std::vector<U> want;
            for (auto x=a;x<b;++x) if (plain[x]==c) want.push_back(x);
            assert(idx.count(c,a,b)==want.size());
            for (std::size_t k=0;k<want.size();++k) assert(idx.select_in(c,a,b,k)==want[k]);
            assert(!idx.select_in(c,a,b,want.size()));
        }
    }
    constexpr U max=std::numeric_limits<U>::max();
    const TextRun<int> huge[]={{4,max-11},{7,7},{4,4}};
    const RunLengthIndex<int> idx(huge);
    assert(idx.size()==max && idx.rank(4,max)==max-7 && idx.select(4,max-8)==max-1);
    assert(idx.rank(7,max-7)==4 && idx.select(7,6)==max-5);
    assert(idx.count(7,max-14,max-1)==7);
    assert(idx.select_in(7,max-14,max-1,6)==max-5);
    assert(idx.select_in(4,0,max,max-8)==max-1);
    assert(!idx.select_in(4,0,max,max));
    try { idx.at(max); assert(false); } catch (const std::out_of_range&) {}
    const TextRun<int> bad[]={{1,max},{2,1}};
    try { RunLengthIndex<int> fail(bad); assert(false); } catch (const std::overflow_error&) {}
    const auto abs_less=[](int x,int y){return std::abs(x)<std::abs(y);};
    const TextRun<int> eq[]={{7,1},{-7,2},{4,0},{7,3}};
    const RunLengthIndex<int,decltype(abs_less)> combined(eq,abs_less);
    assert(combined.runs()==1 && combined.rank(-7,6)==6 && combined.at(5)==7);
}

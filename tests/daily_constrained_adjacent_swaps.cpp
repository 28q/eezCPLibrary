#include "../daily/string/ConstrainedAdjacentSwaps.hpp"
#include <array>
#include <cassert>
#include <limits>
#include <queue>
#include <random>
#include <set>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;
using U=std::uint64_t;
using Edge=std::pair<I,I>;
using Word=std::vector<I>;

std::optional<U> oracle(const Word& from,const Word& to,std::span<const Edge> forbidden) {
    std::set<Word> seen{from};
    std::queue<std::pair<Word,U>> q;
    q.emplace(from,0);
    while (!q.empty()) {
        auto [w,d]=q.front();
        q.pop();
        if (w==to) return d;
        for (std::size_t i=1;i<w.size();++i) {
            if (w[i]==w[i-1]) continue;
            bool ok=true;
            for (auto [a,b]:forbidden)
                if (std::min(a,b)==std::min(w[i],w[i-1]) && std::max(a,b)==std::max(w[i],w[i-1]))
                    {ok=false;break;}
            if (!ok) continue;
            std::swap(w[i],w[i-1]);
            if (seen.insert(w).second) q.emplace(w,d+1);
            std::swap(w[i],w[i-1]);
        }
    }
    return std::nullopt;
}
int main() {
    std::mt19937 rng(4093);
    for (int t=0;t<4550;++t) {
        const std::array<I,4> values={std::numeric_limits<I>::min(),-3,0,std::numeric_limits<I>::max()};
        Word source(rng()%9);
        for (auto& v:source) v=values[rng()%4];
        auto target=source;
        std::shuffle(target.begin(),target.end(),rng);
        if (!target.empty() && rng()%7==0) target[0]=1;
        std::vector<Edge> forbidden;
        for (int i=0;i<9;++i) if (rng()%2) forbidden.emplace_back(values[rng()%4],values[rng()%4]);
        const auto got=constrained_adjacent_swaps(source,target,forbidden);
        const auto expected=oracle(source,target,forbidden);
        assert(bool(got)==bool(expected));
        if (!got) continue;
        assert(got->swaps==*expected && got->source_indices.size()==source.size());
        std::vector<std::size_t> dest(source.size());
        std::set<std::size_t> used;
        for (std::size_t i=0;i<source.size();++i) {
            const auto j=got->source_indices[i];
            assert(j<source.size() && used.insert(j).second && source[j]==target[i]);
            dest[j]=i;
        }
        U swaps=0;
        for (std::size_t i=0;i<source.size();++i) for (auto j=i+1;j<source.size();++j) if (dest[i]>dest[j]) {
            ++swaps;
            for (auto [a,b]:forbidden)
                assert(std::min(a,b)!=std::min(source[i],source[j]) ||
                       std::max(a,b)!=std::max(source[i],source[j]));
        }
        assert(swaps==*expected);
    }
    Word a(400000,0),b(400000,1);
    std::fill(a.begin()+200000,a.end(),1);
    std::fill(b.begin()+200000,b.end(),0);
    const Edge unrelated[]={{0,0},{0,-1}};
    assert(constrained_adjacent_swaps(a,b,unrelated)->swaps==40000000000ULL);
    const Edge forbidden[]={{1,0}};
    assert(!constrained_adjacent_swaps(a,b,forbidden));
}

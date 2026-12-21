#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IncrementalReachability.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalReachability.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class IncrementalReachability {
    using Word=std::uint64_t;
    using Id=std::size_t;
    int n_;
    Id width_;
    std::vector<Word> bits_;
    std::vector<int> counts_;
    Word pairs_=0;

    void check(int v) const {
        if(v<0 || v>=n_) throw std::out_of_range("incremental reachability vertex");
    }
    static Word bit(int v) {return Word{1}<<(v%64);}
    Word* row(int v) {return bits_.data()+static_cast<Id>(v)*width_;}
    const Word* row(int v) const {return bits_.data()+static_cast<Id>(v)*width_;}
    bool has(int u,int v) const {return (row(u)[v/64]&bit(v))!=0;}

public:
    explicit IncrementalReachability(int n,std::span<const std::pair<int,int>> initial={})
        :n_(n),width_(n>0?static_cast<Id>(n)/64+Id(n%64!=0):0) {
        if(n<0) throw std::invalid_argument("negative reachability size");
        if(width_ && static_cast<Id>(n)>bits_.max_size()/width_)
            throw std::length_error("reachability bit matrix");
        bits_.resize(static_cast<Id>(n)*width_);
        counts_.resize(n);
        for(int v=0;v<n;++v) row(v)[v/64]|=bit(v);
        for(auto [u,v]:initial) {check(u);check(v);row(u)[v/64]|=bit(v);}
        if(!initial.empty()) for(int v=0;v<n;++v) {
            const Word* from=row(v);
            for(int u=0;u<n;++u) if(u!=v && has(u,v)) {
                Word* to=row(u);
                for(Id j=0;j<width_;++j) to[j]|=from[j];
            }
        }
        for(int v=0;v<n;++v) {
            for(Id j=0;j<width_;++j) counts_[v]+=std::popcount(row(v)[j]);
            pairs_+=counts_[v];
        }
    }

    // Each new path uses u->v once between an old predecessor of u and an old successor of v.
    Word add_edge(int u,int v) {
        check(u);check(v);
        if(has(u,v)) return 0;
        const Word* from=row(v);
        Word added=0;
        for(int s=0;s<n_;++s) if(has(s,u)) {
            Word* to=row(s);
            int delta=0;
            for(Id j=0;j<width_;++j) {
                delta+=std::popcount(from[j]&~to[j]);
                to[j]|=from[j];
            }
            counts_[s]+=delta;added+=delta;
        }
        pairs_+=added;
        return added;
    }

    bool reachable(int u,int v) const {check(u);check(v);return has(u,v);}
    int reachable_count_from(int u) const {check(u);return counts_[u];}
    Word reachable_pairs() const {return pairs_;}

    std::vector<int> reachable_vertices(int u) const {
        check(u);
        std::vector<int> out;
        out.reserve(counts_[u]);
        for(Id j=0;j<width_;++j) for(Word s=row(u)[j];s;s&=s-1)
            out.push_back(static_cast<int>(64*j+std::countr_zero(s)));
        return out;
    }
};
}  // namespace eez::daily

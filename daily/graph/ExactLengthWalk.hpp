#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactLengthWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/ExactLengthWalk.hpp.html
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ExactWalkArc { int from,to; std::int64_t cost; };
struct ExactLengthWalk { std::int64_t cost;std::vector<int> vertices;std::vector<std::size_t> edges; };

class ExactLengthWalkIndex {
    using Id=std::size_t;
    using I=std::int64_t;
    using U=std::uint64_t;
    struct Cell { I cost=0;Id choice=0;bool reached=false; };
    struct Layer {unsigned bit;std::vector<int> predecessor;};
    int n_;
    U maximum_;
    std::vector<std::vector<Cell>> powers_;

    Id at(int u,int v) const {return static_cast<Id>(u)*n_+v;}
    void check(int v) const {
        if(v<0 || v>=n_) throw std::out_of_range("exact walk vertex");
    }

    std::optional<I> find(int source,int target,U steps,std::vector<Layer>* history) const {
        check(source);check(target);
        if(steps>maximum_) throw std::out_of_range("exact walk exceeds prepared length");
        std::vector<std::optional<I>> dist(n_),next(n_);
        dist[source]=0;
        for(unsigned bit=0;steps;++bit,steps>>=1) if(steps&1U) {
            for(auto& d:next) d.reset();
            if(history) history->push_back({bit,std::vector<int>(n_,-1)});
            for(int u=0;u<n_;++u) if(dist[u]) for(int v=0;v<n_;++v) {
                const auto& cell=powers_[bit][at(u,v)];
                if(!cell.reached) continue;
                const I cost=*dist[u]+cell.cost;
                if(!next[v] || cost<*next[v]) {
                    next[v]=cost;
                    if(history) history->back().predecessor[v]=u;
                }
            }
            dist.swap(next);
        }
        return dist[target];
    }

public:
    ExactLengthWalkIndex(int n,std::span<const ExactWalkArc> arcs,U max_length,Id max_cells=2000000)
        :n_(n),maximum_(max_length) {
        if(n<0) throw std::invalid_argument("negative exact walk size");
        const Id levels=std::bit_width(max_length),width=n;
        if(levels && width && width>max_cells/levels/width)
            throw std::length_error("exact walk matrix budget");
        powers_.reserve(levels);
        if(levels) powers_.emplace_back(width*width);
        for(Id i=0;i<arcs.size();++i) {
            auto [u,v,w]=arcs[i];check(u);check(v);
            const U magnitude=w<0?U(-(w+1))+1:U(w);
            if(maximum_ && magnitude>U(std::numeric_limits<I>::max())/maximum_)
                throw std::overflow_error("exact walk numeric bound");
            if(!levels) continue;
            auto& cell=powers_[0][at(u,v)];
            if(!cell.reached || w<cell.cost) cell={w,i,true};
        }
        for(Id bit=1;bit<levels;++bit) {
            const auto& half=powers_.back();
            std::vector<Cell> full(width*width);
            for(int u=0;u<n_;++u) for(int mid=0;mid<n_;++mid) {
                const auto& a=half[at(u,mid)];
                if(!a.reached) continue;
                for(int v=0;v<n_;++v) {
                    const auto& b=half[at(mid,v)];
                    if(!b.reached) continue;
                    const I cost=a.cost+b.cost;
                    auto& c=full[at(u,v)];
                    if(!c.reached || cost<c.cost) c={cost,static_cast<Id>(mid),true};
                }
            }
            powers_.push_back(std::move(full));
        }
    }

    std::optional<I> cost(int source,int target,U length) const {
        return find(source,target,length,nullptr);
    }

    std::optional<ExactLengthWalk> walk(int source,int target,U length,Id output_limit=1000000) const {
        std::vector<Layer> history;
        const auto best=find(source,target,length,&history);
        if(!best) return std::nullopt;
        ExactLengthWalk out{*best,{source},{}};
        if(length>output_limit || length>=out.vertices.max_size())
            throw std::length_error("exact walk output budget");
        out.vertices.reserve(static_cast<Id>(length)+1);
        out.edges.reserve(static_cast<Id>(length));
        struct Segment {int from,to;unsigned bit;};
        std::vector<Segment> stack;
        for(auto it=history.rbegin();it!=history.rend();++it) {
            const int from=it->predecessor[target];
            stack.push_back({from,target,it->bit});target=from;
        }
        while(!stack.empty()) {
            const auto [from,to,bit]=stack.back();stack.pop_back();
            const Id choice=powers_[bit][at(from,to)].choice;
            if(!bit) {out.edges.push_back(choice);out.vertices.push_back(to);}
            else {
                const int mid=static_cast<int>(choice);
                stack.push_back({mid,to,bit-1});
                stack.push_back({from,mid,bit-1});
            }
        }
        return out;
    }
};
}  // namespace eez::daily

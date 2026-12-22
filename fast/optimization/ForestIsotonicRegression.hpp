#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/ForestIsotonicRegression.hpp
// https://28q.github.io/eezCPLibrary/fast/optimization/ForestIsotonicRegression.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

class ForestIsotonicRegression {
public:
    using Coordinate=std::int64_t;
    using Weight=std::uint64_t;
    using Cost=__uint128_t;
    struct Vertex {
        int parent=-1;
        Coordinate gap=0;
        Coordinate lower=std::numeric_limits<Coordinate>::min();
        Coordinate upper=std::numeric_limits<Coordinate>::max();
    };
    struct Observation {
        int vertex;
        Coordinate target;
        Weight below=1,above=1;
    };
    struct Result {
        std::vector<Coordinate> labels;
        std::optional<Cost> cost;
    };

private:
    using I=std::int64_t;
    using W=__int128_t;
    using U=Cost;
    using Id=std::uint32_t;
    static constexpr Id none=std::numeric_limits<Id>::max();

    class Heaps {
        struct Node { W x=0; U mass=0; Id l=0,r=0; unsigned rank=0; };
        std::vector<Node> a_;
    public:
        explicit Heaps(std::size_t n) {
            a_.reserve(n+1);
            a_.emplace_back();
        }
        Id merge(Id a,Id b) {
            if(!a||!b)return a?a:b;
            if(a_[b].x<a_[a].x)std::swap(a,b);
            a_[a].r=merge(a_[a].r,b);
            if(a_[a_[a].l].rank<a_[a_[a].r].rank)std::swap(a_[a].l,a_[a].r);
            a_[a].rank=a_[a_[a].r].rank+1;
            return a;
        }
        Id insert(Id root,W x,U mass) {
            if(!mass)return root;
            const auto i=static_cast<Id>(a_.size());
            a_.push_back({x,mass,0,0,1});
            return merge(root,i);
        }
        W trim_left(Id& root,U mass,W lowest) {
            W threshold=lowest;
            while(mass){
                auto& v=a_[root];
                threshold=v.x;
                if(v.mass>mass){v.mass-=mass;break;}
                mass-=v.mass;
                root=merge(v.l,v.r);
            }
            return threshold;
        }
        void clip_to_lower(Id& root,W lower) {
            Id spare=0;
            U mass=0;
            while(root&&a_[root].x<lower){
                spare=root;
                const auto v=a_[root];
                mass+=v.mass;
                root=merge(v.l,v.r);
            }
            if(spare){
                a_[spare]={lower,mass,0,0,1};
                root=merge(root,spare);
            }
        }
    };

public:
    // nullopt means infeasible; a missing Result::cost means the exact cost exceeds uint128.
    static std::optional<Result> solve(std::span<const Vertex> vertices,
                                       std::span<const Observation> observations) {
        const std::size_t n=vertices.size(),k=observations.size();
        if(n>std::size_t(std::numeric_limits<int>::max())||
           k>=std::size_t(none)||k>=std::size_t(std::numeric_limits<std::ptrdiff_t>::max()))
            throw std::length_error("forest isotonic input size");
        std::vector<Id> first_child(n,none),sibling(n,none),order;
        order.reserve(n);
        for(Id v=0;v<n;++v){
            const auto g=vertices[v];
            if(g.parent< -1||(g.parent>=0&&std::size_t(g.parent)>=n)||
               g.parent==int(v)||g.lower>g.upper)
                throw std::invalid_argument("invalid forest isotonic vertex");
            if(g.parent<0)order.push_back(v);
            else{
                sibling[v]=first_child[g.parent];
                first_child[g.parent]=v;
            }
        }
        std::vector<Id> obs_head(n,none),obs_next(k);
        for(Id j=0;j<k;++j){
            const auto u=observations[j].vertex;
            if(u<0||std::size_t(u)>=n)throw std::invalid_argument("invalid isotonic observation vertex");
            obs_next[j]=obs_head[u];obs_head[u]=j;
        }
        std::vector<W> offset(n),upper(n),threshold(n);
        for(std::size_t j=0;j<order.size();++j){
            const Id v=order[j];
            upper[v]=W(vertices[v].upper)-offset[v];
            for(Id c=first_child[v];c!=none;c=sibling[c]){
                offset[c]=offset[v]+vertices[c].gap;
                order.push_back(c);
            }
        }
        if(order.size()!=n)throw std::invalid_argument("cycle in forest isotonic input");
        for(std::size_t j=n;j--;){
            const Id v=order[j];
            if(W(vertices[v].lower)-offset[v]>upper[v])return std::nullopt;
            const int p=vertices[v].parent;
            if(p>=0)upper[p]=std::min(upper[p],upper[v]);
        }
        // Each message is a nondecreasing step derivative after minimizing over the child.
        Heaps heap(k);
        std::vector<Id> incoming(n);
        for(std::size_t j=n;j--;){
            const Id v=order[j];
            Id root=incoming[v];
            U undershoot=0;
            for(Id i=obs_head[v];i!=none;i=obs_next[i]){
                const auto t=observations[i];
                undershoot+=t.below;
                root=heap.insert(root,W(t.target)-offset[v],U(t.below)+t.above);
            }
            const W lower=W(vertices[v].lower)-offset[v];
            const W opt=heap.trim_left(root,undershoot,lower);
            threshold[v]=std::clamp(opt,lower,upper[v]);
            // Above an effective upper cap the message's derivative is never queried.
            if(opt>upper[v])root=0;
            else heap.clip_to_lower(root,lower);
            if(const int p=vertices[v].parent;p>=0) incoming[p]=heap.merge(incoming[p],root);
        }
        Result out{std::vector<I>(n),U(0)};
        for(const Id v:order){
            const int p=vertices[v].parent;
            if(p>=0) threshold[v]=std::max(threshold[v],W(out.labels[p])-offset[p]);
            out.labels[v]=static_cast<I>(threshold[v]+offset[v]);
        }
        constexpr U limit=U(0)-1;
        U cost=0;
        for(const auto t:observations){
            const W delta=W(out.labels[t.vertex])-t.target;
            const U item=delta<0?U(-delta)*t.below:U(delta)*t.above;
            if(cost>limit-item){
                out.cost.reset();
                return out;
            }
            cost+=item;
        }
        out.cost=cost;
        return out;
    }
};

} // namespace eez::fast

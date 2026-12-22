// https://28q.github.io/eezCPLibrary/fast/graph/CactusDistanceExtrema.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CactusDistanceExtrema.hpp
#pragma once
#include "../../daily/graph/BlockCutForest.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Min/max of shortest-path distance plus a signed destination prize,
// independently at every vertex of a nonnegatively weighted cactus forest.
class CactusDistanceExtrema {
public:
    using Wide=__int128_t;
    using Prize=std::optional<std::int64_t>;
    struct Edge { int u,v; std::uint64_t length; };
    enum class Objective { minimum, maximum };
    struct Result {
        Wide score=0;
        int vertex=-1;
        explicit operator bool() const {return vertex>=0;}
        bool operator==(const Result&) const = default;
    };

private:
    struct Block { Wide circumference; int first,count; };
    struct Incidence { Wide pos; int vertex,block; };
    struct Message { Result from_vertex,from_block; };
    int n_;
    std::vector<Block> blocks_;
    std::vector<Incidence> incidence_;
    std::vector<int> neighbor_,offset_,parent_,order_;

    [[noreturn]] static void bad(){throw std::invalid_argument("graph is not a cactus forest");}
    static bool better(Result a,Result b,bool maximum){
        if(!a)return false;
        if(!b)return true;
        if(a.score!=b.score)return maximum?a.score>b.score:a.score<b.score;
        return a.vertex<b.vertex;
    }
    static Result best(Result a,Result b,bool maximum){return better(b,a,maximum)?b:a;}
    static Result shift(Result a,Wide d){if(a)a.score+=d;return a;}
    static Wide distance(const Block& b,Wide x,Wide y) {
        Wide d=x<y?y-x:x-y;
        return b.count==2?b.circumference:std::min(d,b.circumference-d);
    }

    std::vector<Result> run(std::span<const Prize> prizes,bool all,Objective objective,bool exclude_self) const {
        if(objective!=Objective::minimum && objective!=Objective::maximum)
            throw std::invalid_argument("invalid cactus distance objective");
        const bool maximum=objective==Objective::maximum;
        auto seed=[&](int v)->Result{
            if(all)return {0,v};
            if(prizes[v])return {*prizes[v],v};
            return {};
        };
        std::vector<Message> msg(incidence_.size());
        std::vector<Result> out(n_);
        for(auto it=order_.rbegin();it!=order_.rend();++it){
            const int u=*it,e=parent_[u];
            if(e<0)continue;
            if(u<n_){
                Result winner=seed(u);
                for(int j=offset_[u];j<offset_[u+1];++j){
                    int a=neighbor_[j];if(a!=e)winner=best(winner,msg[a].from_block,maximum);
                }
                msg[e].from_vertex=winner;
            } else {
                const Block& b=blocks_[u-n_];
                Result winner;
                for(int a=b.first;a<b.first+b.count;++a)if(a!=e)
                    winner=best(winner,shift(msg[a].from_vertex,distance(b,incidence_[a].pos,incidence_[e].pos)),maximum);
                msg[e].from_block=winner;
            }
        }
        std::vector<Wide> x;
        std::vector<Result> shifted;
        std::vector<int> queue;
        for(int u:order_){
            if(u<n_){
                Result winner=seed(u),runner,other;
                int owner=-1;
                for(int j=offset_[u];j<offset_[u+1];++j){
                    int a=neighbor_[j];Result v=msg[a].from_block;
                    other=best(other,v,maximum);
                    if(better(v,winner,maximum)){runner=winner;winner=v;owner=a;}
                    else runner=best(runner,v,maximum);
                }
                out[u]=exclude_self?other:winner;
                for(int j=offset_[u];j<offset_[u+1];++j){
                    int a=neighbor_[j];msg[a].from_vertex=a==owner?runner:winner;
                }
                continue;
            }
            const Block& b=blocks_[u-n_];
            const int first=b.first,s=b.count;
            if(s==2){
                msg[first].from_block=shift(msg[first+1].from_vertex,b.circumference);
                msg[first+1].from_block=shift(msg[first].from_vertex,b.circumference);
                continue;
            }
            for(int j=first;j<first+s;++j)msg[j].from_block={};
            if(s<=6){
                for(int i=first;i<first+s;++i)for(int j=i+1;j<first+s;++j){
                    Wide d=distance(b,incidence_[i].pos,incidence_[j].pos);
                    msg[i].from_block=best(msg[i].from_block,shift(msg[j].from_vertex,d),maximum);
                    msg[j].from_block=best(msg[j].from_block,shift(msg[i].from_vertex,d),maximum);
                }
                continue;
            }
            x.resize(s);shifted.resize(s);queue.reserve(2*std::size_t(s));
            for(bool reverse:{false,true}){
                const auto index=[&](int i){return first+(reverse && i?s-i:i);};
                for(int i=0;i<s;++i){
                    int k=index(i);
                    x[i]=reverse && i?b.circumference-incidence_[k].pos:incidence_[k].pos;
                    shifted[i]=shift(msg[k].from_vertex,x[i]);
                }
                const auto position=[&](int j)->Wide{return j<s?x[j]:x[j-s]+b.circumference;};
                const auto score=[&](int j)->Result{return j<s?shifted[j]:shift(shifted[j-s],b.circumference);};
                queue.clear();std::size_t head=0;
                int j=1;
                for(int i=0;i<s;++i){
                    while(head<queue.size() && queue[head]<=i)++head;
                    j=std::max(j,i+1);
                    while(j<i+s && 2*(position(j)-x[i])<=b.circumference){
                        const Result rank=score(j);
                        if(rank){
                            while(head<queue.size() && better(rank,score(queue.back()),maximum))
                                queue.pop_back();
                            queue.push_back(j);
                        }
                        ++j;
                    }
                    if(head<queue.size()){
                        auto& answer=msg[index(i)].from_block;
                        answer=best(answer,shift(score(queue[head]),-x[i]),maximum);
                    }
                }
            }
        }
        return out;
    }

public:
    CactusDistanceExtrema(int n,std::span<const Edge> edges):n_(n) {
        if(n<0)throw std::invalid_argument("negative cactus size");
        constexpr int max=std::numeric_limits<int>::max();
        if(n==max || edges.size()>std::size_t((max-n)/2))
            throw std::length_error("cactus incidence index count too large");
        {
            std::vector<std::pair<int,int>> endpoints;
            endpoints.reserve(edges.size());
            for(const auto& e:edges)endpoints.emplace_back(e.u,e.v);
            const eez::daily::BlockCutForest cut(n,endpoints);
            const auto& raw=cut.blocks();
            const auto& label=cut.edge_blocks();
            std::vector<int> begin(raw.size()+1);
            for(std::size_t b:label)++begin[b+1];
            for(std::size_t b=1;b<begin.size();++b)begin[b]+=begin[b-1];
            std::vector<int> which(edges.size()),write=begin;
            for(int i=0;i<int(edges.size());++i)which[write[label[i]]++]=i;
            std::vector<std::pair<int,int>> degree(n);
            incidence_.reserve(2*edges.size());
            for(std::size_t b=0;b<raw.size();++b){
                const int l=begin[b],r=begin[b+1],len=r-l;
                if(!len)continue;
                const int first=int(incidence_.size()),id=int(blocks_.size());
                if(len<=2 && raw[b].size()==2){
                    auto e=edges[which[l]];
                    if(len==2)e.length=std::min(e.length,edges[which[l+1]].length);
                    incidence_.push_back({0,e.u,id});incidence_.push_back({Wide(e.length),e.v,id});
                    blocks_.push_back({Wide(e.length),first,2});
                    continue;
                }
                if(std::size_t(len)!=raw[b].size())bad();
                for(int v:raw[b])degree[v]={-1,-1};
                auto place=[&](int v,int e){
                    auto& [a,z]=degree[v];
                    if(a<0)a=e;else if(z<0)z=e;else bad();
                };
                for(int j=l;j<r;++j){
                    int k=which[j];place(edges[k].u,k);place(edges[k].v,k);
                }
                const int start=raw[b][0];int v=start,prev=-1,used=0;Wide pos=0;
                do{
                    auto [a,z]=degree[v];
                    if(a<0 || z<0 || used==len)bad();
                    int k=a!=prev?a:z;const auto& e=edges[k];
                    incidence_.push_back({pos,v,id});
                    pos+=e.length;++used;prev=k;v=e.u==v?e.v:e.u;
                }while(v!=start);
                if(used!=len)bad();
                blocks_.push_back({pos,first,len});
            }
        }
        offset_.resize(std::size_t(n)+1);
        for(auto e:incidence_)++offset_[e.vertex+1];
        for(int i=1;i<=n;++i)offset_[i]+=offset_[i-1];
        auto cursor=offset_;neighbor_.resize(incidence_.size());
        for(int e=0;e<int(incidence_.size());++e)neighbor_[cursor[incidence_[e].vertex]++]=e;
        parent_.assign(std::size_t(n)+blocks_.size(),-2);
        order_.reserve(parent_.size());
        for(int v=0;v<n;++v)if(parent_[v]==-2){
            std::size_t start=order_.size();order_.push_back(v);parent_[v]=-1;
            for(std::size_t j=start;j<order_.size();++j){
                int u=order_[j];
                auto link=[&](int edge,int to){
                    if(edge==parent_[u])return;
                    if(parent_[to]!=-2)bad();
                    parent_[to]=edge;order_.push_back(to);
                };
                if(u<n){for(int i=offset_[u];i<offset_[u+1];++i){
                    int e=neighbor_[i];link(e,n+incidence_[e].block);
                }}
                else{auto b=blocks_[u-n];for(int e=b.first;e<b.first+b.count;++e)link(e,incidence_[e].vertex);}
            }
        }
    }
    int size() const {return n_;}
    std::vector<Result> solve(std::span<const Prize> prizes,Objective objective,bool exclude_self=false) const {
        if(prizes.size()!=std::size_t(n_))throw std::invalid_argument("cactus prize length mismatch");
        return run(prizes,false,objective,exclude_self);
    }
    std::vector<Result> solve(Objective objective,bool exclude_self=false) const {
        return run({},true,objective,exclude_self);
    }
};
} // namespace eez::fast

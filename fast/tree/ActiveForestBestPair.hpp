#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/ActiveForestBestPair.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/ActiveForestBestPair.hpp.html
#include "../../daily/data-structure/FenwickTree.hpp"
#include "../../daily/tree/CentroidDecomposition.hpp"
#include <algorithm>
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

class ActiveForestBestPair {
public:
    using I=std::int64_t;
    using Wide=__int128_t;
    struct Edge { int u,v; I weight; };
    struct Pair { Wide value; int first,second; bool operator==(const Pair&) const=default; };
    enum class Objective { minimum,maximum };

private:
    using W=Wide;
    struct Record { W value; int vertex; };
    struct Step { int slot,branch; };
    struct Branch { int center; std::array<int,3> cut; std::array<int,2> best{-1,-1}; };
    struct Candidate { W value; int vertex,branch; auto operator<=>(const Candidate&) const=default; };
    struct Key { W value; int u,v; auto operator<=>(const Key&) const=default; };
    std::vector<std::vector<Step>> steps_;
    std::vector<Record> ranked_;
    std::vector<Branch> branches_;
    std::vector<std::array<std::set<Candidate>,2>> center_;
    std::vector<std::uint8_t> side_;
    std::vector<bool> active_;
    eez::daily::FenwickTree<int> enabled_{0};
    std::set<Key> global_;
    Objective objective_;
    bool cross_;

    void check(int v) const {
        if(v<0||std::size_t(v)>=active_.size())throw std::out_of_range("active forest pair vertex");
    }
    W orient(W w) const {return objective_==Objective::minimum?w:-w;}
    Candidate candidate(int slot,int branch) const {
        const auto a=ranked_[slot];
        return {a.value,a.vertex,branch};
    }
    static Key key(Candidate a,Candidate b) {
        if(b.vertex<a.vertex)std::swap(a,b);
        return {a.value+b.value,a.vertex,b.vertex};
    }
    std::optional<Key> center_best(int c) const {
        const auto& a=center_[c][0];
        if(a.empty())return std::nullopt;
        auto p=a.begin(),pp=std::next(p);
        if(!cross_){
            if(pp==a.end())return std::nullopt;
            return key(*p,*pp);
        }
        const auto& b=center_[c][1];
        if(b.empty())return std::nullopt;
        auto q=b.begin(),qq=std::next(q);
        if(p->branch!=q->branch)return key(*p,*q);
        if(pp==a.end())return qq==b.end()?std::nullopt:std::optional{key(*p,*qq)};
        if(qq==b.end())return key(*pp,*q);
        return std::min(key(*pp,*q),key(*p,*qq));
    }
    void change(Step s,int side,bool value) {
        auto& b=branches_[s.branch];
        const int old=b.best[side];
        enabled_.add(s.slot,value?1:-1);
        const int from=enabled_.prefix_sum(b.cut[side]);
        const int to=enabled_.prefix_sum(b.cut[side+1]);
        const int now=from==to?-1:static_cast<int>(enabled_.lower_bound(from+1));
        if(old==now)return;
        if(auto prior=center_best(b.center))global_.erase(*prior);
        auto& best=center_[b.center][side];
        if(old>=0)best.erase(candidate(old,s.branch));
        if(now>=0)best.insert(candidate(now,s.branch));
        b.best[side]=now;
        if(auto next=center_best(b.center))global_.insert(*next);
    }

public:
    // All vertices initially inactive. Nonempty side requires vertices in different binary groups.
    ActiveForestBestPair(int vertices,std::span<const Edge> edges,std::span<const I> fees={},
                         std::span<const std::uint8_t> side={},Objective objective=Objective::minimum)
        :objective_(objective),cross_(!side.empty()){
        if(vertices<0)throw std::invalid_argument("negative active forest pair size");
        if(vertices>=std::numeric_limits<int>::max()/2)
            throw std::length_error("active forest pair size");
        if(objective!=Objective::minimum&&objective!=Objective::maximum)
            throw std::invalid_argument("active forest pair objective");
        const auto n=std::size_t(vertices);
        if((!fees.empty()&&fees.size()!=n)||(!side.empty()&&side.size()!=n))
            throw std::invalid_argument("active forest pair option size");
        if(edges.size()>(n?n-1:0))throw std::invalid_argument("expected a forest");
        side_.resize(n);
        for(std::size_t i=0;i<side.size();++i){
            if(side[i]>1)throw std::invalid_argument("active forest pair side is not binary");
            side_[i]=side[i];
        }
        steps_.resize(n);
        active_.resize(n);
        center_.resize(n);
        std::vector<std::pair<int,int>> plain;
        std::vector<std::vector<std::pair<int,I>>> adj(n);
        plain.reserve(edges.size());
        for(auto [u,v,w]:edges){
            check(u);check(v);
            plain.emplace_back(u,v);
            adj[u].emplace_back(v,w);adj[v].emplace_back(u,w);
        }
        const eez::daily::CentroidDecomposition tree(vertices,plain);
        constexpr auto cap=std::size_t(std::numeric_limits<int>::max())-1;
        std::size_t records=0;
        for(int v=0;v<vertices;++v){
            const auto h=std::size_t(tree.level[v])+1;
            if(h>cap-records)throw std::length_error("too many active forest pair records");
            records+=h;
            steps_[v].reserve(h);
        }
        ranked_.reserve(records);
        branches_.reserve(n+edges.size());
        struct Visit { int v,p;W dist; };
        std::vector<Visit> members;
        for(int c=0;c<vertices;++c){
            const auto add_branch=[&](){
                std::sort(members.begin(),members.end(),[&](Visit a,Visit b){
                    return std::tuple{side_[a.v],a.dist,a.v}<std::tuple{side_[b.v],b.dist,b.v};
                });
                const int t=static_cast<int>(branches_.size()),l=static_cast<int>(ranked_.size());
                int m=l;
                for(auto [v,p,d]:members){
                    (void)p;
                    const int slot=static_cast<int>(ranked_.size());
                    steps_[v].push_back({slot,t});
                    ranked_.push_back({d,v});
                    if(side_[v]==0)++m;
                }
                branches_.push_back({c,{l,m,static_cast<int>(ranked_.size())}});
            };
            members.assign(1,Visit{c,-1,fees.empty()?0:orient(fees[c])});
            add_branch();
            for(auto [v,w]:adj[c])if(tree.level[v]>tree.level[c]){
                members.assign(1,Visit{v,c,orient(w)});
                for(std::size_t i=0;i<members.size();++i){
                    const auto [u,p,d]=members[i];
                    for(auto [a,b]:adj[u])if(a!=p&&tree.level[a]>tree.level[c])
                        members.push_back({a,u,d+orient(b)});
                    if(!fees.empty())members[i].dist+=orient(fees[u]);
                }
                add_branch();
            }
        }
        enabled_=eez::daily::FenwickTree<int>(ranked_.size());
    }

    bool active(int vertex) const {check(vertex);return active_[vertex];}
    bool set_active(int vertex,bool enabled=true) {
        check(vertex);
        if(active_[vertex]==enabled)return false;
        const auto side=side_[vertex];
        for(Step s:steps_[vertex])change(s,side,enabled);
        active_[vertex]=enabled;
        return true;
    }
    std::optional<Pair> best() const {
        if(global_.empty())return std::nullopt;
        const auto a=*global_.begin();
        return Pair{orient(a.value),a.u,a.v};
    }
};

} // namespace eez::fast

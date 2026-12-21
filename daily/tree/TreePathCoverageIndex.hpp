#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathCoverageIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathCoverageIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>
#include "VirtualForest.hpp"

namespace eez::daily {

class TreePathCoverageIndex {
    using S=std::size_t;
    using Wide=__int128_t;
    using Label=std::int64_t;
    struct Node {S left=0,right=0; int count=0;};
    struct Hist {
        std::vector<Label> labels;
        std::vector<Node> nodes{Node{}};
        S insert(S root,S l,S r,S pos){
            const S id=nodes.size();
            const Node old=nodes[root];
            nodes.push_back(old);++nodes[id].count;
            if(r-l>1){
                const S m=l+(r-l)/2;
                if(pos<m)nodes[id].left=insert(old.left,l,m,pos);
                else nodes[id].right=insert(old.right,m,r,pos);
            }
            return id;
        }
    };
    struct Term {S id; int sign;};
public:
    enum class Mode { vertex, edge };
    struct Path {int u,v;std::uint64_t multiplicity=1;};

    class Coverage {
        friend class TreePathCoverageIndex;
        std::shared_ptr<const Hist> hist_;
        std::vector<Term> terms_;
        int size_=0;

        Coverage(std::shared_ptr<const Hist> hist,std::vector<Term> terms)
            :hist_(std::move(hist)),terms_(std::move(terms)){
            Wide n=0;
            for(auto [i,s]:terms_)n+=Wide(s)*hist_->nodes[i].count;
            size_=int(n);
        }
        void go(std::vector<Term>& active,bool right)const{
            for(auto& t:active)t.id=right?hist_->nodes[t.id].right:hist_->nodes[t.id].left;
        }
        int left_count(const std::vector<Term>& active)const{
            Wide n=0;
            for(auto [i,s]:active)n+=Wide(s)*hist_->nodes[hist_->nodes[i].left].count;
            return int(n);
        }
        int count_rank(S bound)const{
            S lo=0,hi=hist_->labels.size();
            if(bound==0 || !size_)return 0;
            if(bound>=hi)return size_;
            auto active=terms_;
            int sum=0;
            while(hi-lo>1){
                const S mid=lo+(hi-lo)/2;
                if(bound<=mid){go(active,false);hi=mid;}
                else{sum+=left_count(active);go(active,true);lo=mid;}
            }
            if(bound>lo){
                Wide extra=0;
                for(auto [i,s]:active)extra+=Wide(s)*hist_->nodes[i].count;
                sum+=int(extra);
            }
            return sum;
        }
    public:
        int size()const{return size_;}
        int count_below(Label value)const{
            const auto& a=hist_->labels;
            return count_rank(std::lower_bound(a.begin(),a.end(),value)-a.begin());
        }
        int count_range(Label lo,Label hi)const{
            if(lo>hi)throw std::invalid_argument("inverted coverage label range");
            return count_below(hi)-count_below(lo);
        }
        std::optional<Label> kth(int k)const{
            if(k<0 || k>=size_)return std::nullopt;
            S lo=0,hi=hist_->labels.size();
            auto active=terms_;
            while(hi-lo>1){
                const S mid=lo+(hi-lo)/2;
                const int lhs=left_count(active);
                if(k<lhs){go(active,false);hi=mid;}
                else{k-=lhs;go(active,true);lo=mid;}
            }
            return hist_->labels[lo];
        }
    };
private:
    HeavyLightDecomposition tree_;
    Mode mode_;
    std::vector<int> component_;
    std::vector<S> root_;
    std::shared_ptr<const Hist> hist_;

    static HeavyLightDecomposition make_tree(std::span<const int> parent){
        if(parent.size()>=S(std::numeric_limits<int>::max()))
            throw std::length_error("coverage forest too large");
        const int n=int(parent.size());
        std::vector<std::pair<int,int>> edges;
        edges.reserve(n);
        for(int v=0;v<n;++v){
            if(parent[v]<-1 || parent[v]>=n)throw std::out_of_range("coverage parent vertex");
            edges.emplace_back(parent[v]<0?n:parent[v],v);
        }
        return HeavyLightDecomposition(n+1,edges,n);
    }
    void check(int v)const{
        if(v<0 || S(v)>=component_.size())throw std::out_of_range("coverage endpoint");
    }
public:
    TreePathCoverageIndex(std::span<const int> parent,std::span<const Label> labels,
                          Mode mode=Mode::vertex):tree_(make_tree(parent)),mode_(mode) {
        if(labels.size()!=parent.size())throw std::invalid_argument("coverage label count");
        const int n=int(parent.size());
        component_.resize(n);root_.resize(n+1);
        auto hist=std::make_shared<Hist>();
        for(int v=0;v<n;++v)
            if(mode==Mode::vertex || parent[v]>=0)hist->labels.push_back(labels[v]);
        auto& vals=hist->labels;
        std::sort(vals.begin(),vals.end());vals.erase(std::unique(vals.begin(),vals.end()),vals.end());
        for(int i=1;i<=n;++i){
            const int v=tree_.vertex_at(i),p=tree_.parent(v);
            component_[v]=p==n?v:component_[p];
            root_[v]=root_[p];
            if(mode==Mode::vertex || p!=n){
                const S pos=std::lower_bound(vals.begin(),vals.end(),labels[v])-vals.begin();
                root_[v]=hist->insert(root_[p],0,vals.size(),pos);
            }
        }
        hist_=std::move(hist);
    }

    Coverage prepare(std::span<const Path> paths,std::uint64_t threshold=1)const{
        if(!threshold)throw std::invalid_argument("zero coverage threshold");
        std::vector<int> ends;
        if(paths.size()>S(std::numeric_limits<int>::max()) || paths.size()>ends.max_size()/3)
            throw std::length_error("too many coverage paths");
        ends.reserve(3*paths.size());
        for(auto [u,v,m]:paths){
            check(u);check(v);
            if(component_[u]!=component_[v])throw std::invalid_argument("cross-component coverage path");
            if(m){ends.push_back(u);ends.push_back(v);ends.push_back(tree_.lca(u,v));}
        }
        const auto vf=make_virtual_forest(int(component_.size()),ends,{},
            [&](int v){return component_[v];},[&](int v){return tree_.position(v);},
            [&](int v){return tree_.subtree(v).second;},[&](int a,int b){return tree_.lca(a,b);});
        std::vector<Wide> delta(vf.vertices.size()),turn(delta.size());
        S i=0;
        for(auto p:paths)if(p.multiplicity){
            const int u=vf.terminal_index[i++],v=vf.terminal_index[i++],a=vf.terminal_index[i++];
            delta[u]+=p.multiplicity;delta[v]+=p.multiplicity;
            delta[a]-=2*Wide(p.multiplicity);turn[a]+=p.multiplicity;
        }
        std::vector<Term> terms;
        const auto add=[&](int a,int b){
            if(root_[a]!=root_[b]){terms.push_back({root_[a],1});terms.push_back({root_[b],-1});}
        };
        for(auto j=vf.order.rbegin();j!=vf.order.rend();++j){
            const int x=*j,v=vf.vertices[x],p=vf.parent[x];
            if(p>=0)delta[p]+=delta[x];
            if(p>=0 && delta[x]>=Wide(threshold))add(v,vf.vertices[p]);
            else if(mode_==Mode::vertex && delta[x]+turn[x]>=Wide(threshold))add(v,tree_.parent(v));
        }
        return Coverage(hist_,std::move(terms));
    }
};
} // namespace eez::daily

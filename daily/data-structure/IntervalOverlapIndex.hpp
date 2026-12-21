#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/IntervalOverlapIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/IntervalOverlapIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class IntervalOverlapIndex {
public:
    using Coord=std::int64_t;
    using Id=std::size_t;
    struct Interval{Coord begin,end;Id id;};

private:
    using Key=std::pair<Coord,Id>;
    struct Node;
    using Ptr=std::unique_ptr<Node>;
    struct Node {
        Interval data;
        Coord far;
        std::uint64_t priority;
        Ptr left,right;
        Node(Interval d,std::uint64_t p):data(d),far(d.end),priority(p){}
        Key key() const{return {data.begin,data.id};}
    };
    Ptr root_;
    std::map<Id,Coord> starts_;
    std::uint64_t seed_;
    Id next_=0;

    std::uint64_t priority(){
        auto x=(seed_+=0x9e3779b97f4a7c15ULL);
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    static void pull(Node& p) {
        p.far=p.data.end;
        if(p.left)p.far=std::max(p.far,p.left->far);
        if(p.right)p.far=std::max(p.far,p.right->far);
    }
    template<bool L> static void rotate(Ptr& p){
        auto& edge=L?p->left:p->right;
        auto q=std::move(edge);
        auto& other=L?q->right:q->left;
        edge=std::move(other);pull(*p);other=std::move(p);pull(*q);p=std::move(q);
    }
    static void insert(Ptr& p,Ptr a){
        if(!p){p=std::move(a);return;}
        if(a->key()<p->key()){
            insert(p->left,std::move(a));if(p->left->priority<p->priority)rotate<true>(p);
        }else {
            insert(p->right,std::move(a));if(p->right->priority<p->priority)rotate<false>(p);
        }
        pull(*p);
    }
    static Ptr merge(Ptr a,Ptr b){
        if(!a)return b;
        if(!b)return a;
        if(a->priority<b->priority){a->right=merge(std::move(a->right),std::move(b));pull(*a);return a;}
        b->left=merge(std::move(a),std::move(b->left));pull(*b);return b;
    }
    static void erase(Ptr& p,Key key){
        if(key==p->key()){p=merge(std::move(p->left),std::move(p->right));return;}
        if(key<p->key())erase(p->left,key);else erase(p->right,key);
        pull(*p);
    }
    static void report(const Ptr& p,Coord l,Coord r,std::size_t limit,std::vector<Interval>& out){
        if(!p||p->far<=l||out.size()==limit)return;
        report(p->left,l,r,limit,out);
        if(p->data.begin>=r||out.size()==limit)return;
        if(p->data.end>l)out.push_back(p->data);
        report(p->right,l,r,limit,out);
    }

public:
    explicit IntervalOverlapIndex(std::uint64_t seed=0x81cbb6bd556980b1ULL):seed_(seed){}
    Id insert(Coord l,Coord r) {
        if(l>=r)throw std::invalid_argument("IntervalOverlapIndex empty interval");
        if(next_==std::numeric_limits<Id>::max())throw std::length_error("IntervalOverlapIndex IDs");
        auto p=std::make_unique<Node>(Interval{l,r,next_},priority());
        starts_.emplace(next_,l);insert(root_,std::move(p));return next_++;
    }
    bool erase(Id id){
        auto p=starts_.find(id);if(p==starts_.end())return false;
        erase(root_,{p->second,id});starts_.erase(p);return true;
    }
    std::size_t size() const{return starts_.size();}
    std::vector<Interval> overlaps(Coord l,Coord r,std::size_t limit=std::numeric_limits<std::size_t>::max()) const{
        if(l>r)throw std::invalid_argument("IntervalOverlapIndex reversed query");
        std::vector<Interval> out;
        if(l<r)report(root_,l,r,limit,out);
        return out;
    }
    std::optional<Interval> first_overlap(Coord l,Coord r) const{
        auto a=overlaps(l,r,1);return a.empty()?std::nullopt:std::optional<Interval>(a.front());
    }
};

} // namespace eez::daily

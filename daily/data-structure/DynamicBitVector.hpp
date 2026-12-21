#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicBitVector.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicBitVector.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicBitVector {
    using S=std::size_t;
    struct Node {std::uint64_t priority=0;S a=0,b=0,len=0,ones=0;bool bit=false,flip=false;};
    std::vector<Node> nodes_{Node{}};
    std::vector<S> free_;
    S root_=0;
    std::uint64_t seed_;

    std::uint64_t priority(){
        auto x=(seed_+=0x9e3779b97f4a7c15ULL);
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
    S make(bool bit){
        Node node{priority(),0,0,1,S(bit),bit,false};
        if(free_.empty()){nodes_.push_back(node);return nodes_.size()-1;}
        S p=free_.back();free_.pop_back();nodes_[p]=node;return p;
    }
    void invert(S p){
        if(!p)return;
        auto& n=nodes_[p];n.bit=!n.bit;n.flip=!n.flip;n.ones=n.len-n.ones;
    }
    void push(S p){auto& n=nodes_[p];if(n.flip){invert(n.a);invert(n.b);n.flip=false;}}
    void pull(S p){auto& n=nodes_[p];n.len=1+nodes_[n.a].len+nodes_[n.b].len;n.ones=S(n.bit)+nodes_[n.a].ones+nodes_[n.b].ones;}
    S merge(S a,S b){
        if(!a||!b)return a?a:b;
        if(nodes_[a].priority<nodes_[b].priority){
            push(a);nodes_[a].b=merge(nodes_[a].b,b);pull(a);return a;
        }
        push(b);nodes_[b].a=merge(a,nodes_[b].a);pull(b);return b;
    }
    std::pair<S,S> split(S p,S k){
        if(!p)return {0,0};
        push(p);auto& n=nodes_[p];const S left=nodes_[n.a].len;
        if(k<=left){auto [a,b]=split(n.a,k);n.a=b;pull(p);return {a,p};}
        auto [a,b]=split(n.b,k-left-1);n.b=a;pull(p);return {p,b};
    }
    S count(S p,bool effective_one) const{return effective_one?nodes_[p].ones:nodes_[p].len-nodes_[p].ones;}
    S prefix(S p,S r,bool bit,bool inv) const{
        if(!r)return 0;
        const auto& n=nodes_[p];const S left=nodes_[n.a].len;
        const bool child_inv=inv!=n.flip;
        if(r<=left)return prefix(n.a,r,bit,child_inv);
        return count(n.a,bit!=child_inv)+((n.bit!=inv)==bit)+prefix(n.b,r-left-1,bit,child_inv);
    }
    S select(S p,S k,bool bit,bool inv) const {
        const auto& n=nodes_[p];
        const bool child_inv=inv!=n.flip;
        const S good=count(n.a,bit!=child_inv);
        if(k<good)return select(n.a,k,bit,child_inv);
        k-=good;
        const bool own=(n.bit!=inv)==bit;
        const S left=nodes_[n.a].len;
        if(own&&!k)return left;
        return left+1+select(n.b,k-own,bit,child_inv);
    }

public:
    explicit DynamicBitVector(std::uint64_t seed=0x85bbcb1206ac784fULL):seed_(seed){}
    explicit DynamicBitVector(const std::vector<bool>& bits,std::uint64_t seed=0x85bbcb1206ac784fULL)
        :DynamicBitVector(seed){
        if(bits.size()>=nodes_.max_size())throw std::length_error("DynamicBitVector size");
        nodes_.reserve(bits.size()+1);
        for(bool x:bits)root_=merge(root_,make(x));
    }
    S size() const{return nodes_[root_].len;}
    S rank(S r,bool bit=true) const {
        if(r>size())throw std::out_of_range("DynamicBitVector rank");
        return prefix(root_,r,bit,false);
    }
    std::optional<S> select(S k,bool bit=true) const{
        if(k>=count(root_,bit))return std::nullopt;
        return select(root_,k,bit,false);
    }
    bool get(S i) const{
        if(i>=size())throw std::out_of_range("DynamicBitVector point");
        return rank(i+1)!=rank(i);
    }
    void insert(S i,bool bit){
        if(i>size())throw std::out_of_range("DynamicBitVector insert");
        S point=make(bit);
        auto [a,b]=split(root_,i);
        root_=merge(merge(a,point),b);
    }
    bool erase(S i){
        if(i>=size())throw std::out_of_range("DynamicBitVector erase");
        auto [a,b]=split(root_,i);auto [point,c]=split(b,1);
        const auto bit=nodes_[point].bit;free_.push_back(point);root_=merge(a,c);return bit;
    }
    void flip(S l,S r){
        if(l>r||r>size())throw std::out_of_range("DynamicBitVector range");
        if(l==r)return;
        auto [a,b]=split(root_,l);auto [mid,c]=split(b,r-l);
        invert(mid);root_=merge(merge(a,mid),c);
    }
};

} // namespace eez::daily

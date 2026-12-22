#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp
// https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class AlphabeticPrefixTree {
public:
    static constexpr auto npos=std::numeric_limits<std::size_t>::max();
    struct Node { std::size_t left=npos,right=npos,parent=npos; };

    explicit AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {
        const Id n=weights.size();
        if (!n) return;
        if (n>nodes_.max_size()/2+1) throw std::length_error("alphabetic prefix tree size");
        depths_.resize(n);
        nodes_.resize(n);
        nodes_.reserve(n+(n-1));
        if (n==1) {root_=0;return;}
        constexpr auto max=std::numeric_limits<U>::max();
        U total=0;
        for (U weight:weights) {
            if (weight>max-total) throw std::overflow_error("alphabetic prefix tree cost overflow");
            total+=weight;
        }
        std::vector<std::pair<Id,Id>> aux;
        aux.reserve(n-1);
        // The small input route retains exactly the legacy vector sequence.
        const Id auxiliary_root=n<4096 ? merge_vector(weights,aux,cost_) : merge_splay(weights,aux,cost_);
        std::vector<std::pair<Id,Id>> stack{{auxiliary_root,0}};
        while (!stack.empty()) {
            const auto [id,depth]=stack.back();
            stack.pop_back();
            if (id<n) depths_[id]=depth;
            else {
                const auto [l,r]=aux[id-n];
                stack.emplace_back(l,depth+1);
                stack.emplace_back(r,depth+1);
            }
        }
        // The depths can be realized in the original leaf order.
        for (Id i=0;i<n;++i) {
            stack.emplace_back(i,depths_[i]);
            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second) {
                const auto [r,d]=stack.back();
                stack.pop_back();
                const auto l=stack.back().first;
                const Id parent=nodes_.size();
                nodes_.push_back({l,r,npos});
                nodes_[l].parent=nodes_[r].parent=parent;
                stack.back()={parent,d-1};
            }
        }
        root_=stack.front().first;
    }

    std::size_t root() const { return root_; }
    std::uint64_t cost() const { return cost_; }
    const std::vector<Node>& nodes() const { return nodes_; }
    const std::vector<std::size_t>& depths() const { return depths_; }

    std::vector<std::uint8_t> code(std::size_t symbol) const {
        std::vector<std::uint8_t> out;
        out.reserve(depths_.at(symbol));
        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)
            out.push_back(nodes_[p].right==s);
        std::reverse(out.begin(),out.end());
        return out;
    }

    // Decodes exactly one complete codeword (one 0/1 byte per input position).
    std::optional<std::size_t> decode_code(std::span<const std::uint8_t> bits) const {
        auto v=root_;
        if (v==npos) return std::nullopt;
        for (const auto bit:bits) {
            if (v<depths_.size() || bit>1) return std::nullopt;
            v=bit ? nodes_[v].right : nodes_[v].left;
        }
        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;
    }

private:
    using Id=std::size_t;
    using U=std::uint64_t;
    struct Item { U weight; Id id; };
    using Aux=std::vector<std::pair<Id,Id>>;

    static Item combine(Item a,Item b,Id n,Aux& aux,U& cost) {
        const U combined=a.weight+b.weight; // disjoint subsets of the checked total
        if (combined>std::numeric_limits<U>::max()-cost)
            throw std::overflow_error("alphabetic prefix tree cost overflow");
        cost+=combined;
        const Id id=n+aux.size();
        aux.emplace_back(a.id,b.id);
        return {combined,id};
    }

    static Id merge_vector(std::span<const U> weights,Aux& aux,U& cost) {
        const Id n=weights.size();
        std::vector<Item> items;
        items.reserve(n);
        for (Id i=0;i<n;++i)items.push_back({weights[i],i});
        while (items.size()>1) {
            Id i=0;
            while (i+2<items.size() && items[i].weight>items[i+2].weight) ++i;
            auto merged=combine(items[i],items[i+1],n,aux,cost);
            items.erase(items.begin()+i,items.begin()+i+2);
            while (i && items[i-1].weight<merged.weight) --i;
            items.insert(items.begin()+i,merged);
        }
        return items.front().id;
    }

    struct ActiveSequence {
        struct Node {
            Id l=npos,r=npos,p=npos,s=1,good=npos,id=0;
            U w=0,mx=0,first=0,second=0,last=0,prev=0;
        };
        std::vector<Node> t;
        explicit ActiveSequence(std::span<const U> w):t(w.size()){
            for(Id i=0;i<w.size();++i){t[i].id=i;t[i].w=w[i];}
        }
        Id size(Id x)const{return x==npos?0:t[x].s;}
        U max(Id x)const{return x==npos?0:t[x].mx;}
        void set_p(Id x,Id p){if(x!=npos)t[x].p=p;}
        // In-order aggregate: first/last two weights, maximum, and the
        // earliest complete triple that triggers the Garsia-Wachs merge.
        void pull(Id x){
            auto& y=t[x];const Id a=y.l,b=y.r,A=size(a),B=size(b);
            y.s=A+1+B;y.mx=std::max({max(a),y.w,max(b)});
            y.first=A?t[a].first:y.w;
            y.second=A>=2?t[a].second:A?y.w:B?t[b].first:0;
            y.last=B?t[b].last:y.w;
            y.prev=B>=2?t[b].prev:B?y.w:A?t[a].last:0;
            if(A&&t[a].good!=npos)y.good=t[a].good;
            else if(A>=2&&t[a].prev<=y.w)y.good=A-2;
            else if(A&&B&&t[a].last<=t[b].first)y.good=A-1;
            else if(B>=2&&y.w<=t[b].second)y.good=A;
            else if(B&&t[b].good!=npos)y.good=A+1+t[b].good;
            else y.good=npos;
        }
        Id build(Id l,Id r,Id p=npos){
            if(l==r)return npos;
            const auto i=l+(r-l)/2;
            auto& x=t[i];x.p=p;x.l=build(l,i,i);x.r=build(i+1,r,i);pull(i);return i;
        }
        void rot(Id x){
            const Id p=t[x].p,g=t[p].p;
            if(x==t[p].l){
                t[p].l=t[x].r;set_p(t[p].l,p);t[x].r=p;
            }else{
                t[p].r=t[x].l;set_p(t[p].r,p);t[x].l=p;
            }
            t[p].p=x;t[x].p=g;
            if(g!=npos){if(t[g].l==p)t[g].l=x;else t[g].r=x;}
            pull(p);pull(x);
        }
        Id splay(Id x){
            while(t[x].p!=npos){
                const Id p=t[x].p,g=t[p].p;
                if(g!=npos){if((t[p].l==x)==(t[g].l==p))rot(p);else rot(x);}
                rot(x);
            }
            return x;
        }
        std::pair<Id,Id> split_rank(Id x,Id k){
            if(!k)return {npos,x};
            if(k==size(x))return {x,npos};
            while(true){
                const auto s=size(t[x].l);
                if(k<s)x=t[x].l;else if(k>s){k-=s+1;x=t[x].r;}else break;
            }
            splay(x);const Id a=t[x].l;t[x].l=npos;set_p(a,npos);pull(x);return {a,x};
        }
        // Move left over strictly smaller weights, never over equal weights.
        std::pair<Id,Id> split_after_last_ge(Id x,U key){
            if(x==npos||t[x].mx<key)return {npos,x};
            while(true){
                if(t[x].r!=npos&&t[t[x].r].mx>=key)x=t[x].r;
                else if(t[x].w>=key)break;
                else x=t[x].l;
            }
            splay(x);const Id b=t[x].r;t[x].r=npos;set_p(b,npos);pull(x);return {x,b};
        }
        Id join(Id a,Id b){
            if(a==npos)return b;
            if(b==npos)return a;
            while(t[a].r!=npos)a=t[a].r;
            splay(a);t[a].r=b;t[b].p=a;pull(a);return a;
        }
    };

    static Id merge_splay(std::span<const U> weights,Aux& aux,U& cost) {
        const Id n=weights.size();
        ActiveSequence seq(weights);
        auto& t=seq.t;
        Id root=seq.build(0,n);
        while (t[root].s>1) {
            // No complete matching triple means the imaginary final sentinel
            // wins, so the last pair is selected even at UINT64_MAX.
            const Id i=t[root].good==npos?t[root].s-2:t[root].good;
            auto [earlier,rest]=seq.split_rank(root,i);
            auto [pair,later]=seq.split_rank(rest,2);
            const Id left=t[pair].l==npos?pair:t[pair].l;
            const Id right=t[pair].r==npos?pair:t[pair].r;
            const Item merged=combine({t[left].w,t[left].id},{t[right].w,t[right].id},n,aux,cost);
            auto [keep,shift]=seq.split_after_last_ge(earlier,merged.weight);
            // Reuse one inactive storage slot; auxiliary tree IDs are separate.
            t[left]=ActiveSequence::Node{};
            auto& x=t[left];x.w=merged.weight;x.id=merged.id;
            x.l=keep;x.r=seq.join(shift,later);
            seq.set_p(x.l,left);seq.set_p(x.r,left);
            seq.pull(left);root=left;
        }
        return t[root].id;
    }
    Id root_=npos;
    U cost_=0;
    std::vector<Node> nodes_;
    std::vector<Id> depths_;
};

} // namespace eez::daily

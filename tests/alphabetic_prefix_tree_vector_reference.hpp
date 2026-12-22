#pragma once
// Frozen pre-optimization implementation. For compatibility/benchmark tests only.  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp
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

namespace eez::alphabetic_prefix_test_reference {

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
        struct Item { U weight; Id id; };
        std::vector<Item> items;
        items.reserve(n);
        for (Id i=0;i<n;++i) {
            if (weights[i]>max-total) throw std::overflow_error("alphabetic prefix tree cost overflow");
            total+=weights[i];
            items.push_back({weights[i],i});
        }
        std::vector<std::pair<Id,Id>> aux;
        aux.reserve(n-1);
        // Garsia–Wachs first phase, with implicit +infinity sentinels.
        while (items.size()>1) {
            Id i=0;
            while (i+2<items.size() && items[i].weight>items[i+2].weight) ++i;
            const auto x=items[i],y=items[i+1];
            const U combined=x.weight+y.weight; // <= total input weight
            if (combined>max-cost_) throw std::overflow_error("alphabetic prefix tree cost overflow");
            cost_+=combined;
            const Id id=n+aux.size();
            aux.emplace_back(x.id,y.id);
            items.erase(items.begin()+i,items.begin()+i+2);
            while (i && items[i-1].weight<combined) --i;
            items.insert(items.begin()+i,{combined,id});
        }

        std::vector<std::pair<Id,Id>> stack{ {items.front().id,0} };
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
    Id root_=npos;
    U cost_=0;
    std::vector<Node> nodes_;
    std::vector<Id> depths_;
};

} // namespace eez::alphabetic_prefix_test_reference

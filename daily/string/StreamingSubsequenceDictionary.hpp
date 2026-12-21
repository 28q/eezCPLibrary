#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/StreamingSubsequenceDictionary.hpp
// https://28q.github.io/eezCPLibrary/daily/string/StreamingSubsequenceDictionary.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

class StreamingSubsequenceDictionary {
    using Z=std::size_t;
    static constexpr Z none=std::numeric_limits<Z>::max();
    struct Node { Z parent=none,first=none,terminal=none,boundary=none; };
    struct Edge { unsigned char byte; Z to,sibling,wait=none; };
    struct Pattern { Z node,other; };
    std::vector<Node> nodes_{Node{}};
    std::vector<Edge> edges_;
    std::vector<Pattern> patterns_;
    std::array<Z,256> waits_{};
    Z processed_=0,matched_=0;

    Z extend(Z node,unsigned char c) {
        for (auto e=nodes_[node].first;e!=none;e=edges_[e].sibling)
            if (edges_[e].byte==c) return edges_[e].to;
        const Z child=nodes_.size(),e=edges_.size();
        nodes_.push_back(Node{node});
        edges_.push_back(Edge{c,child,nodes_[node].first});
        nodes_[node].first=e;
        return child;
    }
    void enqueue_children(Z node) {
        for (auto i=nodes_[node].first;i!=none;i=edges_[i].sibling) {
            auto& e=edges_[i];
            e.wait=waits_[e.byte];
            waits_[e.byte]=i;
        }
    }

public:
    explicit StreamingSubsequenceDictionary(std::span<const std::string_view> words) {
        patterns_.reserve(words.size());
        for (auto w:words) {
            Z node=0;
            for (unsigned char c:w) node=extend(node,c);
            patterns_.push_back({node,nodes_[node].terminal});
            nodes_[node].terminal=patterns_.size()-1;
        }
        reset();
    }
    Z processed() const { return processed_; }
    Z matched() const { return matched_; }

    void reset() {
        for (auto& node:nodes_) node.boundary=none;
        waits_.fill(none);
        nodes_[0].boundary=0;
        enqueue_children(0);
        processed_=matched_=0;
        for (auto k=nodes_[0].terminal;k!=none;k=patterns_[k].other) ++matched_;
    }

    // List only patterns completed by the current byte (empty patterns start completed).
    std::vector<Z> push(unsigned char c) {
        if (processed_==none-1) throw std::length_error("subsequence stream too long");
        ++processed_;
        std::vector<Z> out;
        auto e=waits_[c];
        waits_[c]=none; // Children enqueued below wait for future bytes.
        for (;e!=none;) {
            const auto edge=edges_[e];
            nodes_[edge.to].boundary=processed_;
            enqueue_children(edge.to);
            for (auto k=nodes_[edge.to].terminal;k!=none;k=patterns_[k].other) out.push_back(k);
            e=edge.wait;
        }
        matched_+=out.size();
        return out;
    }
    std::optional<Z> completion(Z pattern) const {
        const auto b=nodes_[patterns_.at(pattern).node].boundary;
        if (b==none) return std::nullopt;
        return b;
    }
    std::optional<std::vector<Z>> embedding(Z pattern) const {
        if (!completion(pattern)) return std::nullopt;
        std::vector<Z> out;
        for (auto v=patterns_[pattern].node;v;v=nodes_[v].parent)
            out.push_back(nodes_[v].boundary-1);
        std::reverse(out.begin(),out.end());
        return out;
    }
};

} // namespace eez::daily

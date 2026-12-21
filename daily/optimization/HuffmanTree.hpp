#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/HuffmanTree.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/HuffmanTree.hpp.html
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct HuffmanTree {
    static constexpr auto none = std::numeric_limits<std::size_t>::max();
    struct Node { std::uint64_t weight; std::size_t left = none, right = none; };
    std::vector<Node> nodes;
    std::vector<std::size_t> length;
    std::size_t root = none;
    std::uint64_t cost = 0;
};

// Leaf i is the i-th symbol. Internal nodes are appended in merge order.
inline HuffmanTree huffman_tree(const std::vector<std::uint64_t>& weights) {
    HuffmanTree out;
    using Entry = std::pair<std::uint64_t, std::size_t>;
    std::vector<Entry> leaves;
    leaves.reserve(weights.size());
    if (weights.size() > (out.nodes.max_size() + 1) / 2)
        throw std::length_error("Huffman tree too large");
    if (!weights.empty()) out.nodes.reserve(weights.size() * 2 - 1);
    for (std::size_t i = 0; i < weights.size(); ++i) {
        leaves.emplace_back(weights[i],i);
        out.nodes.push_back({weights[i]});
    }
    std::priority_queue<Entry, std::vector<Entry>, std::greater<>> queue(std::greater<>{}, std::move(leaves));
    constexpr auto max = std::numeric_limits<std::uint64_t>::max();
    while (queue.size() > 1) {
        const auto [w,i] = queue.top(); queue.pop();
        const auto [v,j] = queue.top(); queue.pop();
        if (v > max - w || w + v > max - out.cost)
            throw std::overflow_error("Huffman objective outside uint64");
        out.cost += w + v;
        queue.emplace(w + v,out.nodes.size());
        out.nodes.push_back({w + v,i,j});
    }
    if (queue.empty()) return out;
    out.root = queue.top().second;
    std::vector<std::size_t> depth(out.nodes.size());
    for (std::size_t i = out.nodes.size(); i-- > weights.size();) {
        auto node = out.nodes[i];
        depth[node.left] = depth[node.right] = depth[i] + 1;
    }
    out.length.assign(depth.begin(), depth.begin() + weights.size());
    return out;
}
} // namespace eez::daily

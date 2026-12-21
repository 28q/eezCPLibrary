#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/Eertree.hpp
// https://28q.github.io/eezCPLibrary/daily/string/Eertree.hpp.html

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class Eertree {
public:
    static constexpr int odd_root=0, even_root=1;

private:
    static constexpr int inf=std::numeric_limits<int>::max();
    using Parts=std::array<int,2>;
    struct Node {
        int len, suffix, parent, diff=0, series=0, first=-1;
        Parts best{inf,inf};
    };
    struct Edge { int to,next; char ch; };
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    std::vector<char> text;
    std::vector<Parts> dp;
    int last=even_root;

    int next(int v,char c) const {
        for (int i=nodes[v].first;i!=-1;i=edges[i].next)
            if (edges[i].ch==c) return edges[i].to;
        return -1;
    }
    int extendable(int v,int i,char c) const {
        for (;;) {
            int j=i-1-nodes[v].len;
            if (j>=0 && text[j]==c) return v;
            v=nodes[v].suffix;
        }
    }

public:
    explicit Eertree(std::size_t expected=0) {
        if (expected>std::size_t(inf-2)) throw std::length_error("eertree length");
        nodes.reserve(expected+2);
        edges.reserve(expected);
        text.reserve(expected);
        dp.reserve(expected+1);
        nodes.push_back(Node{-1,odd_root,odd_root});
        nodes.push_back(Node{0,odd_root,even_root});
        dp.push_back(Parts{0,inf});
    }

    // Append an English lowercase letter and return the longest suffix ID.
    int append(char c) {
        if (c<'a' || c>'z') throw std::invalid_argument("lowercase letter required");
        int i=int(text.size());
        if (i>=inf-2) throw std::length_error("eertree length");
        text.push_back(c);
        int p=extendable(last,i,c);
        int u=next(p,c);
        if (u==-1) {
            int len=nodes[p].len+2;
            int s=len==1 ? even_root : next(extendable(nodes[p].suffix,i,c),c);
            int diff=len-nodes[s].len;
            int series=diff==nodes[s].diff?nodes[s].series:s;
            u=int(nodes.size());
            nodes.push_back(Node{len,s,p,diff,series});
            const int old=nodes[p].first;
            nodes[p].first=int(edges.size());
            edges.push_back({u,old,c});
        }
        last=u;
        Parts answer{inf,inf};
        for (int v=last;nodes[v].len>0;v=nodes[v].series) {
            auto& node=nodes[v];
            node.best=dp[i+1-(nodes[node.series].len+node.diff)];
            const auto& suffix=nodes[node.suffix];
            for (int parity=0;parity<2;++parity) {
                if (node.diff==suffix.diff)
                    node.best[parity]=std::min(node.best[parity],suffix.best[parity]);
                if (node.best[parity]!=inf)
                    answer[parity^1]=std::min(answer[parity^1],node.best[parity]+1);
            }
        }
        dp.push_back(answer);
        return last;
    }
    int size() const { return int(text.size()); }
    int distinct_count() const { return int(nodes.size())-2; }
    int longest_suffix() const { return last; }
    int length(int id) const { return nodes.at(id).len; }
    int parent(int id) const { return nodes.at(id).parent; }
    int suffix_link(int id) const { return nodes.at(id).suffix; }

    std::optional<int> min_parts(int prefix,int parity) const {
        int x=dp.at(prefix).at(parity);
        if (x==inf) return std::nullopt;
        return x;
    }
    bool factorable(int prefix,int k) const {
        const auto& p=dp.at(prefix);
        return 0<=k && k<=prefix && p[k%2]<=k;
    }
};

} // namespace eez::daily

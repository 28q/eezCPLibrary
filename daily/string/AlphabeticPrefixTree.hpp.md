---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/alphabetic_prefix_tree.cpp
    title: benchmarks/alphabetic_prefix_tree.cpp
  - icon: ':warning:'
    path: tests/daily_alphabetic_prefix_tree.cpp
    title: tests/daily_alphabetic_prefix_tree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp
  bundledCode: "#line 2 \"daily/string/AlphabeticPrefixTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass AlphabeticPrefixTree {\n\
    public:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        for (U weight:weights) {\n            if (weight>max-total)\
    \ throw std::overflow_error(\"alphabetic prefix tree cost overflow\");\n     \
    \       total+=weight;\n        }\n        std::vector<std::pair<Id,Id>> aux;\n\
    \        aux.reserve(n-1);\n        // The small input route retains exactly the\
    \ legacy vector sequence.\n        const Id auxiliary_root=n<4096 ? merge_vector(weights,aux,cost_)\
    \ : merge_splay(weights,aux,cost_);\n        std::vector<std::pair<Id,Id>> stack{{auxiliary_root,0}};\n\
    \        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
    \            stack.pop_back();\n            if (id<n) depths_[id]=depth;\n   \
    \         else {\n                const auto [l,r]=aux[id-n];\n              \
    \  stack.emplace_back(l,depth+1);\n                stack.emplace_back(r,depth+1);\n\
    \            }\n        }\n        // The depths can be realized in the original\
    \ leaf order.\n        for (Id i=0;i<n;++i) {\n            stack.emplace_back(i,depths_[i]);\n\
    \            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second)\
    \ {\n                const auto [r,d]=stack.back();\n                stack.pop_back();\n\
    \                const auto l=stack.back().first;\n                const Id parent=nodes_.size();\n\
    \                nodes_.push_back({l,r,npos});\n                nodes_[l].parent=nodes_[r].parent=parent;\n\
    \                stack.back()={parent,d-1};\n            }\n        }\n      \
    \  root_=stack.front().first;\n    }\n\n    std::size_t root() const { return\
    \ root_; }\n    std::uint64_t cost() const { return cost_; }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    const std::vector<std::size_t>& depths()\
    \ const { return depths_; }\n\n    std::vector<std::uint8_t> code(std::size_t\
    \ symbol) const {\n        std::vector<std::uint8_t> out;\n        out.reserve(depths_.at(symbol));\n\
    \        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)\n\
    \            out.push_back(nodes_[p].right==s);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n\n    // Decodes exactly one complete codeword (one\
    \ 0/1 byte per input position).\n    std::optional<std::size_t> decode_code(std::span<const\
    \ std::uint8_t> bits) const {\n        auto v=root_;\n        if (v==npos) return\
    \ std::nullopt;\n        for (const auto bit:bits) {\n            if (v<depths_.size()\
    \ || bit>1) return std::nullopt;\n            v=bit ? nodes_[v].right : nodes_[v].left;\n\
    \        }\n        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  struct Item { U weight; Id id; };\n    using Aux=std::vector<std::pair<Id,Id>>;\n\
    \n    static Item combine(Item a,Item b,Id n,Aux& aux,U& cost) {\n        const\
    \ U combined=a.weight+b.weight; // disjoint subsets of the checked total\n   \
    \     if (combined>std::numeric_limits<U>::max()-cost)\n            throw std::overflow_error(\"\
    alphabetic prefix tree cost overflow\");\n        cost+=combined;\n        const\
    \ Id id=n+aux.size();\n        aux.emplace_back(a.id,b.id);\n        return {combined,id};\n\
    \    }\n\n    static Id merge_vector(std::span<const U> weights,Aux& aux,U& cost)\
    \ {\n        const Id n=weights.size();\n        std::vector<Item> items;\n  \
    \      items.reserve(n);\n        for (Id i=0;i<n;++i)items.push_back({weights[i],i});\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            auto merged=combine(items[i],items[i+1],n,aux,cost);\n\
    \            items.erase(items.begin()+i,items.begin()+i+2);\n            while\
    \ (i && items[i-1].weight<merged.weight) --i;\n            items.insert(items.begin()+i,merged);\n\
    \        }\n        return items.front().id;\n    }\n\n    struct ActiveSequence\
    \ {\n        struct Node {\n            Id l=npos,r=npos,p=npos,s=1,good=npos,id=0;\n\
    \            U w=0,mx=0,first=0,second=0,last=0,prev=0;\n        };\n        std::vector<Node>\
    \ t;\n        explicit ActiveSequence(std::span<const U> w):t(w.size()){\n   \
    \         for(Id i=0;i<w.size();++i){t[i].id=i;t[i].w=w[i];}\n        }\n    \
    \    Id size(Id x)const{return x==npos?0:t[x].s;}\n        U max(Id x)const{return\
    \ x==npos?0:t[x].mx;}\n        void set_p(Id x,Id p){if(x!=npos)t[x].p=p;}\n \
    \       // In-order aggregate: first/last two weights, maximum, and the\n    \
    \    // earliest complete triple that triggers the Garsia-Wachs merge.\n     \
    \   void pull(Id x){\n            auto& y=t[x];const Id a=y.l,b=y.r,A=size(a),B=size(b);\n\
    \            y.s=A+1+B;y.mx=std::max({max(a),y.w,max(b)});\n            y.first=A?t[a].first:y.w;\n\
    \            y.second=A>=2?t[a].second:A?y.w:B?t[b].first:0;\n            y.last=B?t[b].last:y.w;\n\
    \            y.prev=B>=2?t[b].prev:B?y.w:A?t[a].last:0;\n            if(A&&t[a].good!=npos)y.good=t[a].good;\n\
    \            else if(A>=2&&t[a].prev<=y.w)y.good=A-2;\n            else if(A&&B&&t[a].last<=t[b].first)y.good=A-1;\n\
    \            else if(B>=2&&y.w<=t[b].second)y.good=A;\n            else if(B&&t[b].good!=npos)y.good=A+1+t[b].good;\n\
    \            else y.good=npos;\n        }\n        Id build(Id l,Id r,Id p=npos){\n\
    \            if(l==r)return npos;\n            const auto i=l+(r-l)/2;\n     \
    \       auto& x=t[i];x.p=p;x.l=build(l,i,i);x.r=build(i+1,r,i);pull(i);return\
    \ i;\n        }\n        void rot(Id x){\n            const Id p=t[x].p,g=t[p].p;\n\
    \            if(x==t[p].l){\n                t[p].l=t[x].r;set_p(t[p].l,p);t[x].r=p;\n\
    \            }else{\n                t[p].r=t[x].l;set_p(t[p].r,p);t[x].l=p;\n\
    \            }\n            t[p].p=x;t[x].p=g;\n            if(g!=npos){if(t[g].l==p)t[g].l=x;else\
    \ t[g].r=x;}\n            pull(p);pull(x);\n        }\n        Id splay(Id x){\n\
    \            while(t[x].p!=npos){\n                const Id p=t[x].p,g=t[p].p;\n\
    \                if(g!=npos){if((t[p].l==x)==(t[g].l==p))rot(p);else rot(x);}\n\
    \                rot(x);\n            }\n            return x;\n        }\n  \
    \      std::pair<Id,Id> split_rank(Id x,Id k){\n            if(!k)return {npos,x};\n\
    \            if(k==size(x))return {x,npos};\n            while(true){\n      \
    \          const auto s=size(t[x].l);\n                if(k<s)x=t[x].l;else if(k>s){k-=s+1;x=t[x].r;}else\
    \ break;\n            }\n            splay(x);const Id a=t[x].l;t[x].l=npos;set_p(a,npos);pull(x);return\
    \ {a,x};\n        }\n        // Move left over strictly smaller weights, never\
    \ over equal weights.\n        std::pair<Id,Id> split_after_last_ge(Id x,U key){\n\
    \            if(x==npos||t[x].mx<key)return {npos,x};\n            while(true){\n\
    \                if(t[x].r!=npos&&t[t[x].r].mx>=key)x=t[x].r;\n              \
    \  else if(t[x].w>=key)break;\n                else x=t[x].l;\n            }\n\
    \            splay(x);const Id b=t[x].r;t[x].r=npos;set_p(b,npos);pull(x);return\
    \ {x,b};\n        }\n        Id join(Id a,Id b){\n            if(a==npos)return\
    \ b;\n            if(b==npos)return a;\n            while(t[a].r!=npos)a=t[a].r;\n\
    \            splay(a);t[a].r=b;t[b].p=a;pull(a);return a;\n        }\n    };\n\
    \n    static Id merge_splay(std::span<const U> weights,Aux& aux,U& cost) {\n \
    \       const Id n=weights.size();\n        ActiveSequence seq(weights);\n   \
    \     auto& t=seq.t;\n        Id root=seq.build(0,n);\n        while (t[root].s>1)\
    \ {\n            // No complete matching triple means the imaginary final sentinel\n\
    \            // wins, so the last pair is selected even at UINT64_MAX.\n     \
    \       const Id i=t[root].good==npos?t[root].s-2:t[root].good;\n            auto\
    \ [earlier,rest]=seq.split_rank(root,i);\n            auto [pair,later]=seq.split_rank(rest,2);\n\
    \            const Id left=t[pair].l==npos?pair:t[pair].l;\n            const\
    \ Id right=t[pair].r==npos?pair:t[pair].r;\n            const Item merged=combine({t[left].w,t[left].id},{t[right].w,t[right].id},n,aux,cost);\n\
    \            auto [keep,shift]=seq.split_after_last_ge(earlier,merged.weight);\n\
    \            // Reuse one inactive storage slot; auxiliary tree IDs are separate.\n\
    \            t[left]=ActiveSequence::Node{};\n            auto& x=t[left];x.w=merged.weight;x.id=merged.id;\n\
    \            x.l=keep;x.r=seq.join(shift,later);\n            seq.set_p(x.l,left);seq.set_p(x.r,left);\n\
    \            seq.pull(left);root=left;\n        }\n        return t[root].id;\n\
    \    }\n    Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n  \
    \  std::vector<Id> depths_;\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nclass AlphabeticPrefixTree {\n\
    public:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        for (U weight:weights) {\n            if (weight>max-total)\
    \ throw std::overflow_error(\"alphabetic prefix tree cost overflow\");\n     \
    \       total+=weight;\n        }\n        std::vector<std::pair<Id,Id>> aux;\n\
    \        aux.reserve(n-1);\n        // The small input route retains exactly the\
    \ legacy vector sequence.\n        const Id auxiliary_root=n<4096 ? merge_vector(weights,aux,cost_)\
    \ : merge_splay(weights,aux,cost_);\n        std::vector<std::pair<Id,Id>> stack{{auxiliary_root,0}};\n\
    \        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
    \            stack.pop_back();\n            if (id<n) depths_[id]=depth;\n   \
    \         else {\n                const auto [l,r]=aux[id-n];\n              \
    \  stack.emplace_back(l,depth+1);\n                stack.emplace_back(r,depth+1);\n\
    \            }\n        }\n        // The depths can be realized in the original\
    \ leaf order.\n        for (Id i=0;i<n;++i) {\n            stack.emplace_back(i,depths_[i]);\n\
    \            while (stack.size()>1 && stack.back().second==stack[stack.size()-2].second)\
    \ {\n                const auto [r,d]=stack.back();\n                stack.pop_back();\n\
    \                const auto l=stack.back().first;\n                const Id parent=nodes_.size();\n\
    \                nodes_.push_back({l,r,npos});\n                nodes_[l].parent=nodes_[r].parent=parent;\n\
    \                stack.back()={parent,d-1};\n            }\n        }\n      \
    \  root_=stack.front().first;\n    }\n\n    std::size_t root() const { return\
    \ root_; }\n    std::uint64_t cost() const { return cost_; }\n    const std::vector<Node>&\
    \ nodes() const { return nodes_; }\n    const std::vector<std::size_t>& depths()\
    \ const { return depths_; }\n\n    std::vector<std::uint8_t> code(std::size_t\
    \ symbol) const {\n        std::vector<std::uint8_t> out;\n        out.reserve(depths_.at(symbol));\n\
    \        for (Id s=symbol,p=nodes_[s].parent; p!=npos; s=p,p=nodes_[s].parent)\n\
    \            out.push_back(nodes_[p].right==s);\n        std::reverse(out.begin(),out.end());\n\
    \        return out;\n    }\n\n    // Decodes exactly one complete codeword (one\
    \ 0/1 byte per input position).\n    std::optional<std::size_t> decode_code(std::span<const\
    \ std::uint8_t> bits) const {\n        auto v=root_;\n        if (v==npos) return\
    \ std::nullopt;\n        for (const auto bit:bits) {\n            if (v<depths_.size()\
    \ || bit>1) return std::nullopt;\n            v=bit ? nodes_[v].right : nodes_[v].left;\n\
    \        }\n        return v<depths_.size() ? std::optional<Id>(v) : std::nullopt;\n\
    \    }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n  \
    \  struct Item { U weight; Id id; };\n    using Aux=std::vector<std::pair<Id,Id>>;\n\
    \n    static Item combine(Item a,Item b,Id n,Aux& aux,U& cost) {\n        const\
    \ U combined=a.weight+b.weight; // disjoint subsets of the checked total\n   \
    \     if (combined>std::numeric_limits<U>::max()-cost)\n            throw std::overflow_error(\"\
    alphabetic prefix tree cost overflow\");\n        cost+=combined;\n        const\
    \ Id id=n+aux.size();\n        aux.emplace_back(a.id,b.id);\n        return {combined,id};\n\
    \    }\n\n    static Id merge_vector(std::span<const U> weights,Aux& aux,U& cost)\
    \ {\n        const Id n=weights.size();\n        std::vector<Item> items;\n  \
    \      items.reserve(n);\n        for (Id i=0;i<n;++i)items.push_back({weights[i],i});\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            auto merged=combine(items[i],items[i+1],n,aux,cost);\n\
    \            items.erase(items.begin()+i,items.begin()+i+2);\n            while\
    \ (i && items[i-1].weight<merged.weight) --i;\n            items.insert(items.begin()+i,merged);\n\
    \        }\n        return items.front().id;\n    }\n\n    struct ActiveSequence\
    \ {\n        struct Node {\n            Id l=npos,r=npos,p=npos,s=1,good=npos,id=0;\n\
    \            U w=0,mx=0,first=0,second=0,last=0,prev=0;\n        };\n        std::vector<Node>\
    \ t;\n        explicit ActiveSequence(std::span<const U> w):t(w.size()){\n   \
    \         for(Id i=0;i<w.size();++i){t[i].id=i;t[i].w=w[i];}\n        }\n    \
    \    Id size(Id x)const{return x==npos?0:t[x].s;}\n        U max(Id x)const{return\
    \ x==npos?0:t[x].mx;}\n        void set_p(Id x,Id p){if(x!=npos)t[x].p=p;}\n \
    \       // In-order aggregate: first/last two weights, maximum, and the\n    \
    \    // earliest complete triple that triggers the Garsia-Wachs merge.\n     \
    \   void pull(Id x){\n            auto& y=t[x];const Id a=y.l,b=y.r,A=size(a),B=size(b);\n\
    \            y.s=A+1+B;y.mx=std::max({max(a),y.w,max(b)});\n            y.first=A?t[a].first:y.w;\n\
    \            y.second=A>=2?t[a].second:A?y.w:B?t[b].first:0;\n            y.last=B?t[b].last:y.w;\n\
    \            y.prev=B>=2?t[b].prev:B?y.w:A?t[a].last:0;\n            if(A&&t[a].good!=npos)y.good=t[a].good;\n\
    \            else if(A>=2&&t[a].prev<=y.w)y.good=A-2;\n            else if(A&&B&&t[a].last<=t[b].first)y.good=A-1;\n\
    \            else if(B>=2&&y.w<=t[b].second)y.good=A;\n            else if(B&&t[b].good!=npos)y.good=A+1+t[b].good;\n\
    \            else y.good=npos;\n        }\n        Id build(Id l,Id r,Id p=npos){\n\
    \            if(l==r)return npos;\n            const auto i=l+(r-l)/2;\n     \
    \       auto& x=t[i];x.p=p;x.l=build(l,i,i);x.r=build(i+1,r,i);pull(i);return\
    \ i;\n        }\n        void rot(Id x){\n            const Id p=t[x].p,g=t[p].p;\n\
    \            if(x==t[p].l){\n                t[p].l=t[x].r;set_p(t[p].l,p);t[x].r=p;\n\
    \            }else{\n                t[p].r=t[x].l;set_p(t[p].r,p);t[x].l=p;\n\
    \            }\n            t[p].p=x;t[x].p=g;\n            if(g!=npos){if(t[g].l==p)t[g].l=x;else\
    \ t[g].r=x;}\n            pull(p);pull(x);\n        }\n        Id splay(Id x){\n\
    \            while(t[x].p!=npos){\n                const Id p=t[x].p,g=t[p].p;\n\
    \                if(g!=npos){if((t[p].l==x)==(t[g].l==p))rot(p);else rot(x);}\n\
    \                rot(x);\n            }\n            return x;\n        }\n  \
    \      std::pair<Id,Id> split_rank(Id x,Id k){\n            if(!k)return {npos,x};\n\
    \            if(k==size(x))return {x,npos};\n            while(true){\n      \
    \          const auto s=size(t[x].l);\n                if(k<s)x=t[x].l;else if(k>s){k-=s+1;x=t[x].r;}else\
    \ break;\n            }\n            splay(x);const Id a=t[x].l;t[x].l=npos;set_p(a,npos);pull(x);return\
    \ {a,x};\n        }\n        // Move left over strictly smaller weights, never\
    \ over equal weights.\n        std::pair<Id,Id> split_after_last_ge(Id x,U key){\n\
    \            if(x==npos||t[x].mx<key)return {npos,x};\n            while(true){\n\
    \                if(t[x].r!=npos&&t[t[x].r].mx>=key)x=t[x].r;\n              \
    \  else if(t[x].w>=key)break;\n                else x=t[x].l;\n            }\n\
    \            splay(x);const Id b=t[x].r;t[x].r=npos;set_p(b,npos);pull(x);return\
    \ {x,b};\n        }\n        Id join(Id a,Id b){\n            if(a==npos)return\
    \ b;\n            if(b==npos)return a;\n            while(t[a].r!=npos)a=t[a].r;\n\
    \            splay(a);t[a].r=b;t[b].p=a;pull(a);return a;\n        }\n    };\n\
    \n    static Id merge_splay(std::span<const U> weights,Aux& aux,U& cost) {\n \
    \       const Id n=weights.size();\n        ActiveSequence seq(weights);\n   \
    \     auto& t=seq.t;\n        Id root=seq.build(0,n);\n        while (t[root].s>1)\
    \ {\n            // No complete matching triple means the imaginary final sentinel\n\
    \            // wins, so the last pair is selected even at UINT64_MAX.\n     \
    \       const Id i=t[root].good==npos?t[root].s-2:t[root].good;\n            auto\
    \ [earlier,rest]=seq.split_rank(root,i);\n            auto [pair,later]=seq.split_rank(rest,2);\n\
    \            const Id left=t[pair].l==npos?pair:t[pair].l;\n            const\
    \ Id right=t[pair].r==npos?pair:t[pair].r;\n            const Item merged=combine({t[left].w,t[left].id},{t[right].w,t[right].id},n,aux,cost);\n\
    \            auto [keep,shift]=seq.split_after_last_ge(earlier,merged.weight);\n\
    \            // Reuse one inactive storage slot; auxiliary tree IDs are separate.\n\
    \            t[left]=ActiveSequence::Node{};\n            auto& x=t[left];x.w=merged.weight;x.id=merged.id;\n\
    \            x.l=keep;x.r=seq.join(shift,later);\n            seq.set_p(x.l,left);seq.set_p(x.r,left);\n\
    \            seq.pull(left);root=left;\n        }\n        return t[root].id;\n\
    \    }\n    Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n  \
    \  std::vector<Id> depths_;\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/string/AlphabeticPrefixTree.hpp
  requiredBy:
  - benchmarks/alphabetic_prefix_tree.cpp
  - tests/daily_alphabetic_prefix_tree.cpp
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/string/AlphabeticPrefixTree.hpp
layout: document
title: "\u8A18\u53F7\u9806\u3092\u4FDD\u3064\u6700\u5C0F\u8CBB\u7528\u306E\u4E8C\u9032\
  \u63A5\u982D\u8F9E\u6728"
---

## 問題

記号順に並んだ非負重みに対して、符号語の辞書順が記号順と一致する二進接頭辞符号を作る。
重みと符号長の積の総和を最小にする。

## API

- `eez::daily::AlphabeticPrefixTree(weights)`：`span<const uint64_t>` の重みを渡す。重み0も葉として残す。最適費用が符号なし64ビットを超えると `std::overflow_error`。木のノード数が配列の上限を超える場合は `std::length_error`。
- `cost()` は最小費用、`depths()` は各記号の符号長。`nodes()` の最初の $N$ 個が入力順の葉。各ノードは `left,right,parent`、存在しない番号は `npos`。葉・記号・ノードはいずれも0始まり。
- `root()` は根の番号。空列では `root()==npos`、費用は0で、空ビット列も復号できない。1記号では根が葉で、空の符号語だけが記号0に復号される。
- `code(i)`：記号 $i$ の0/1列。番号不正なら `out_of_range`。`decode_code(bits)`：ちょうど1語を復号し、途中・余剰・不正なビットを含むと `nullopt`。ビットは1バイトずつ指定する。

~~~cpp
#include "daily/string/AlphabeticPrefixTree.hpp"
#include <cassert>
int main() {
    const std::uint64_t weights[]{10,20,30,40};
    const eez::daily::AlphabeticPrefixTree tree(weights);
    assert(tree.cost()==190 && tree.decode_code(tree.code(2))==2);
}
~~~

## 計算量

Garsia–Wachs 法の結合段階で最適な葉の深さを求め、元の記号順でその深さを実現する木に組み直す。
記号数 $N$ が4096以上なら、構築時間は $O(N\log N)$、領域は $O(N)$。4096未満では定数倍が小さい従来の配列処理を使い、その経路の構築時間は $O(N^2)$。1語に必要なビット数を $L$ とすると、符号化・復号は $O(L)$。空の符号語は定数時間。

大きい入力では、結合候補の判定に必要な部分列の両端の重み・最大重みをスプレー木に保持する。移動する位置は従来と同じく、結合後の重み以上である最後の項目の直後。同点での結合順も変わらないため、葉の深さ・符号語・各ノードの番号は従来と同じになる。

参考：[Garsia–Wachs の原論文](https://doi.org/10.1137/0206045)。

## 実測

`benchmarks/alphabetic_prefix_tree.cpp` で従来の配列版と全ノード・親子関係・深さ・費用を照合した。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、全構築を含む交互実行の中央値。

| 記号数・重み | 従来の配列版 | 現在の自動選択 |
| --- | ---: | ---: |
| 64・乱数 | 0.0022 ms | 0.0022 ms（配列） |
| 4,095・乱数 | 5.31 ms | 5.50 ms（配列） |
| 4,096・乱数 | 5.58 ms | 2.15 ms（スプレー木） |
| 4,096・すべて0 | 2.36 ms | 0.54 ms（スプレー木） |
| 32,000・乱数 | 516 ms | 23.7 ms（スプレー木） |

少数の記号ではスプレー木を組む費用が見合わないため、従来版を残している。公式の Slimes の制約内では従来版を使う。

## 検証問題

- [AtCoder Educational DP Contest N: Slimes](https://atcoder.jp/contests/dp/tasks/dp_n)（隣り合う区間の合体費用）

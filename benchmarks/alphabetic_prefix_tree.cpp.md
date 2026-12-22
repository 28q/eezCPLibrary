---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/AlphabeticPrefixTree.hpp
    title: "\u8A18\u53F7\u9806\u3092\u4FDD\u3064\u6700\u5C0F\u8CBB\u7528\u306E\u4E8C\
      \u9032\u63A5\u982D\u8F9E\u6728"
  - icon: ':warning:'
    path: tests/alphabetic_prefix_tree_vector_reference.hpp
    title: tests/alphabetic_prefix_tree_vector_reference.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \  std::vector<Id> depths_;\n};\n\n} // namespace eez::daily\n#line 2 \"tests/alphabetic_prefix_tree_vector_reference.hpp\"\
    \n// Frozen pre-optimization implementation. For compatibility/benchmark tests\
    \ only.  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AlphabeticPrefixTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/string/AlphabeticPrefixTree.hpp.html\n\
    #line 13 \"tests/alphabetic_prefix_tree_vector_reference.hpp\"\n\nnamespace eez::alphabetic_prefix_test_reference\
    \ {\n\nclass AlphabeticPrefixTree {\npublic:\n    static constexpr auto npos=std::numeric_limits<std::size_t>::max();\n\
    \    struct Node { std::size_t left=npos,right=npos,parent=npos; };\n\n    explicit\
    \ AlphabeticPrefixTree(std::span<const std::uint64_t> weights) {\n        const\
    \ Id n=weights.size();\n        if (!n) return;\n        if (n>nodes_.max_size()/2+1)\
    \ throw std::length_error(\"alphabetic prefix tree size\");\n        depths_.resize(n);\n\
    \        nodes_.resize(n);\n        nodes_.reserve(n+(n-1));\n        if (n==1)\
    \ {root_=0;return;}\n        constexpr auto max=std::numeric_limits<U>::max();\n\
    \        U total=0;\n        struct Item { U weight; Id id; };\n        std::vector<Item>\
    \ items;\n        items.reserve(n);\n        for (Id i=0;i<n;++i) {\n        \
    \    if (weights[i]>max-total) throw std::overflow_error(\"alphabetic prefix tree\
    \ cost overflow\");\n            total+=weights[i];\n            items.push_back({weights[i],i});\n\
    \        }\n        std::vector<std::pair<Id,Id>> aux;\n        aux.reserve(n-1);\n\
    \        // Garsia\u2013Wachs first phase, with implicit +infinity sentinels.\n\
    \        while (items.size()>1) {\n            Id i=0;\n            while (i+2<items.size()\
    \ && items[i].weight>items[i+2].weight) ++i;\n            const auto x=items[i],y=items[i+1];\n\
    \            const U combined=x.weight+y.weight; // <= total input weight\n  \
    \          if (combined>max-cost_) throw std::overflow_error(\"alphabetic prefix\
    \ tree cost overflow\");\n            cost_+=combined;\n            const Id id=n+aux.size();\n\
    \            aux.emplace_back(x.id,y.id);\n            items.erase(items.begin()+i,items.begin()+i+2);\n\
    \            while (i && items[i-1].weight<combined) --i;\n            items.insert(items.begin()+i,{combined,id});\n\
    \        }\n\n        std::vector<std::pair<Id,Id>> stack{ {items.front().id,0}\
    \ };\n        while (!stack.empty()) {\n            const auto [id,depth]=stack.back();\n\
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
    \  Id root_=npos;\n    U cost_=0;\n    std::vector<Node> nodes_;\n    std::vector<Id>\
    \ depths_;\n};\n\n} // namespace eez::alphabetic_prefix_test_reference\n#line\
    \ 3 \"benchmarks/alphabetic_prefix_tree.cpp\"\n#include <chrono>\n#include <cstdlib>\n\
    #include <iostream>\n#include <random>\n#include <tuple>\n#include <type_traits>\n\
    using S=eez::daily::AlphabeticPrefixTree;\nusing Base=eez::alphabetic_prefix_test_reference::AlphabeticPrefixTree;\n\
    using I=std::size_t;using U=std::uint64_t;using V=std::vector<U>;\nstatic void\
    \ same(const S& a,const Base& b){\n    if(a.cost()!=b.cost() || a.root()!=b.root()\
    \ || a.depths()!=b.depths() || a.nodes().size()!=b.nodes().size())std::abort();\n\
    \    for(I i=0;i<a.nodes().size();++i){\n        auto x=a.nodes()[i];auto y=b.nodes()[i];\n\
    \        if(std::tie(x.left,x.right,x.parent)!=std::tie(y.left,y.right,y.parent))std::abort();\n\
    \    }\n}\nstatic void stress(){\n    std::mt19937_64 gen(946229);\n    for(int\
    \ kind=0;kind<3;++kind){\n        V w(200000);\n        for(I i=0;i<w.size();++i)w[i]=kind==0?gen()%1000000000:kind==1?0:i;\n\
    \        auto begin=std::chrono::steady_clock::now();\n        S a(w);\n     \
    \   auto end=std::chrono::steady_clock::now();\n        if(a.nodes().size()!=2*w.size()-1\
    \ || a.nodes()[a.root()].parent!=S::npos)std::abort();\n        __uint128_t weighted=0;\n\
    \        std::vector<std::pair<I,I>> st{{a.root(),0}};\n        I i=0,t=0;\n \
    \       while(!st.empty()){\n            auto [v,d]=st.back();st.pop_back();++t;\n\
    \            if(v<w.size()){\n                if(v!=i++ || a.depths()[v]!=d)std::abort();\n\
    \                weighted+=__uint128_t(w[v])*d;\n            }else{\n        \
    \        auto n=a.nodes()[v];\n                if(a.nodes()[n.left].parent!=v\
    \ || a.nodes()[n.right].parent!=v)std::abort();\n                st.emplace_back(n.right,d+1);st.emplace_back(n.left,d+1);\n\
    \            }\n        }\n        if(i!=w.size() || t!=a.nodes().size() || weighted!=a.cost())std::abort();\n\
    \        std::cout<<\"N=200000 kind=\"<<kind<<\" \"<<std::chrono::duration<double,std::milli>(end-begin).count()<<\"\
    \ ms\\n\";\n    }\n}\nint main(int argc,char**){\n    if(argc>1){stress();return\
    \ 0;}\n    std::mt19937_64 gen(935123);\n    for(auto [n,kind,reps]:std::vector<std::tuple<int,int,int>>{\n\
    \        {64,0,250},{1024,0,21},{4095,0,7},{4096,0,7},{4096,1,7},{4096,2,7},\n\
    \        {4096,3,7},{4096,4,7},{12000,0,5},{32000,0,5}\n    }){\n        V w(n);\n\
    \        for(int i=0;i<n;++i)w[i]=kind==0?gen()%1000000:kind==1?0:kind==2?U(i):kind==3?U(n-i):1;\n\
    \        std::vector<double> ms[2];\n        auto timed=[&]<class T>() {\n   \
    \         auto tic=std::chrono::steady_clock::now();T t(w);\n            std::size_t\
    \ idx=std::is_same_v<T,S>;\n            ms[idx].push_back(std::chrono::duration<double,std::milli>(\n\
    \                std::chrono::steady_clock::now()-tic).count());\n           \
    \ return t;\n        };\n        for(int r=0;r<reps;++r){\n            if(r%2){\n\
    \                auto a=timed.template operator()<S>();auto b=timed.template operator()<Base>();same(a,b);\n\
    \            }else{\n                auto b=timed.template operator()<Base>();auto\
    \ a=timed.template operator()<S>();same(a,b);\n            }\n        }\n    \
    \    for(auto& x:ms)std::sort(x.begin(),x.end());\n        std::cout<<\"N \"<<n<<\"\
    \ kind \"<<kind<<\" old \"<<ms[0][reps/2]<<\" ms guarded \"<<ms[1][reps/2]<<\"\
    \ ms\"<<std::endl;\n    }\n}\n"
  code: "#include \"../daily/string/AlphabeticPrefixTree.hpp\"\n#include \"../tests/alphabetic_prefix_tree_vector_reference.hpp\"\
    \n#include <chrono>\n#include <cstdlib>\n#include <iostream>\n#include <random>\n\
    #include <tuple>\n#include <type_traits>\nusing S=eez::daily::AlphabeticPrefixTree;\n\
    using Base=eez::alphabetic_prefix_test_reference::AlphabeticPrefixTree;\nusing\
    \ I=std::size_t;using U=std::uint64_t;using V=std::vector<U>;\nstatic void same(const\
    \ S& a,const Base& b){\n    if(a.cost()!=b.cost() || a.root()!=b.root() || a.depths()!=b.depths()\
    \ || a.nodes().size()!=b.nodes().size())std::abort();\n    for(I i=0;i<a.nodes().size();++i){\n\
    \        auto x=a.nodes()[i];auto y=b.nodes()[i];\n        if(std::tie(x.left,x.right,x.parent)!=std::tie(y.left,y.right,y.parent))std::abort();\n\
    \    }\n}\nstatic void stress(){\n    std::mt19937_64 gen(946229);\n    for(int\
    \ kind=0;kind<3;++kind){\n        V w(200000);\n        for(I i=0;i<w.size();++i)w[i]=kind==0?gen()%1000000000:kind==1?0:i;\n\
    \        auto begin=std::chrono::steady_clock::now();\n        S a(w);\n     \
    \   auto end=std::chrono::steady_clock::now();\n        if(a.nodes().size()!=2*w.size()-1\
    \ || a.nodes()[a.root()].parent!=S::npos)std::abort();\n        __uint128_t weighted=0;\n\
    \        std::vector<std::pair<I,I>> st{{a.root(),0}};\n        I i=0,t=0;\n \
    \       while(!st.empty()){\n            auto [v,d]=st.back();st.pop_back();++t;\n\
    \            if(v<w.size()){\n                if(v!=i++ || a.depths()[v]!=d)std::abort();\n\
    \                weighted+=__uint128_t(w[v])*d;\n            }else{\n        \
    \        auto n=a.nodes()[v];\n                if(a.nodes()[n.left].parent!=v\
    \ || a.nodes()[n.right].parent!=v)std::abort();\n                st.emplace_back(n.right,d+1);st.emplace_back(n.left,d+1);\n\
    \            }\n        }\n        if(i!=w.size() || t!=a.nodes().size() || weighted!=a.cost())std::abort();\n\
    \        std::cout<<\"N=200000 kind=\"<<kind<<\" \"<<std::chrono::duration<double,std::milli>(end-begin).count()<<\"\
    \ ms\\n\";\n    }\n}\nint main(int argc,char**){\n    if(argc>1){stress();return\
    \ 0;}\n    std::mt19937_64 gen(935123);\n    for(auto [n,kind,reps]:std::vector<std::tuple<int,int,int>>{\n\
    \        {64,0,250},{1024,0,21},{4095,0,7},{4096,0,7},{4096,1,7},{4096,2,7},\n\
    \        {4096,3,7},{4096,4,7},{12000,0,5},{32000,0,5}\n    }){\n        V w(n);\n\
    \        for(int i=0;i<n;++i)w[i]=kind==0?gen()%1000000:kind==1?0:kind==2?U(i):kind==3?U(n-i):1;\n\
    \        std::vector<double> ms[2];\n        auto timed=[&]<class T>() {\n   \
    \         auto tic=std::chrono::steady_clock::now();T t(w);\n            std::size_t\
    \ idx=std::is_same_v<T,S>;\n            ms[idx].push_back(std::chrono::duration<double,std::milli>(\n\
    \                std::chrono::steady_clock::now()-tic).count());\n           \
    \ return t;\n        };\n        for(int r=0;r<reps;++r){\n            if(r%2){\n\
    \                auto a=timed.template operator()<S>();auto b=timed.template operator()<Base>();same(a,b);\n\
    \            }else{\n                auto b=timed.template operator()<Base>();auto\
    \ a=timed.template operator()<S>();same(a,b);\n            }\n        }\n    \
    \    for(auto& x:ms)std::sort(x.begin(),x.end());\n        std::cout<<\"N \"<<n<<\"\
    \ kind \"<<kind<<\" old \"<<ms[0][reps/2]<<\" ms guarded \"<<ms[1][reps/2]<<\"\
    \ ms\"<<std::endl;\n    }\n}\n"
  dependsOn:
  - daily/string/AlphabeticPrefixTree.hpp
  - tests/alphabetic_prefix_tree_vector_reference.hpp
  isVerificationFile: false
  path: benchmarks/alphabetic_prefix_tree.cpp
  requiredBy: []
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: benchmarks/alphabetic_prefix_tree.cpp
layout: document
redirect_from:
- /library/benchmarks/alphabetic_prefix_tree.cpp
- /library/benchmarks/alphabetic_prefix_tree.cpp.html
title: benchmarks/alphabetic_prefix_tree.cpp
---

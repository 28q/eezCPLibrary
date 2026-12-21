---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/PersistentRadixMap.hpp
    title: "\u4EFB\u610F\u306E\u6574\u6570\u30AD\u30FC\u3092\u6301\u3064\u6C38\u7D9A\
      \u9023\u60F3\u914D\u5217"
  - icon: ':warning:'
    path: daily/data-structure/StaticIntervalStabbingIndex.hpp
    title: "\u6307\u5B9A\u70B9\u3092\u542B\u3080\u533A\u9593\u306E\u512A\u5148\u5EA6\
      \u9806\u4F4D"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/PersistentRadixMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentRadixMap.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <deque>\n#include <functional>\n#include <limits>\n\
    #include <memory>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\n\n// Branching snapshots of an unregistered unsigned-key\
    \ map. Patricia\n// paths are compressed; internal nodes carry only key metadata.\n\
    template<std::unsigned_integral Key,class T>\nrequires (!std::same_as<Key,bool>\
    \ && std::numeric_limits<Key>::digits<=64)\nclass PersistentRadixMap {\n    using\
    \ Id=std::uint32_t;\n    struct Node { Key key,bit; Id first,second,count; };\n\
    \    struct Arena {\n        std::deque<Node> nodes;\n        std::deque<T> values;\n\
    \        Node get(Id i) const { return nodes[i-1]; }\n        Id size(Id i) const\
    \ { return i?get(i).count:0; }\n        Id add(Node p) {\n            if (nodes.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"radix map nodes\");\n            nodes.push_back(p);\n\
    \            return static_cast<Id>(nodes.size());\n        }\n        Id leaf(Key\
    \ key,const T& value) {\n            if (values.size()==std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"radix map values\");\n            const auto i=static_cast<Id>(values.size());\n\
    \            values.push_back(value);\n            return add({key,0,i,0,1});\n\
    \        }\n        Id branch(Key bit,Id a,Id b) {\n            if (!a || !b)\
    \ return a?a:b;\n            return add({get(a).key,bit,a,b,static_cast<Id>(size(a)+size(b))});\n\
    \        }\n    };\n    std::shared_ptr<Arena> arena_;\n    Id root_=0;\n\n  \
    \  PersistentRadixMap(std::shared_ptr<Arena> a,Id p):arena_(std::move(a)),root_(p)\
    \ {}\n    static Key differing_bit(Key a,Key b) { return std::bit_floor(static_cast<Key>(a^b));\
    \ }\n    Id insert(Id p,Id v,Key x) const {\n        if (!p) return v;\n     \
    \   const auto n=arena_->get(p);\n        const auto bit=differing_bit(n.key,x);\n\
    \        if (!n.bit && !bit) return v;\n        if (bit>n.bit)\n            return\
    \ (x&bit)?arena_->branch(bit,p,v):arena_->branch(bit,v,p);\n        if (x&n.bit)\
    \ return arena_->branch(n.bit,n.first,insert(n.second,v,x));\n        return arena_->branch(n.bit,insert(n.first,v,x),n.second);\n\
    \    }\n    Id remove(Id p,Key x) const {\n        if (!p) return 0;\n       \
    \ const auto n=arena_->get(p);\n        if (!n.bit) return n.key==x?0:p;\n   \
    \     if (differing_bit(n.key,x)>n.bit) return p;\n        if (x&n.bit) {\n  \
    \          const auto t=remove(n.second,x);\n            return t==n.second?p:arena_->branch(n.bit,n.first,t);\n\
    \        }\n        const auto t=remove(n.first,x);\n        return t==n.first?p:arena_->branch(n.bit,t,n.second);\n\
    \    }\n    Id find(Key x) const {\n        auto p=root_;\n        while (p) {\n\
    \            const auto n=arena_->get(p);\n            if (!n.bit) return n.key==x?p:0;\n\
    \            if (differing_bit(n.key,x)>n.bit) return 0;\n            p=(x&n.bit)?n.second:n.first;\n\
    \        }\n        return 0;\n    }\n    template<class Emit>\n    static void\
    \ one_side(const Arena& a,Id p,bool before,Emit& emit) {\n        if (!p) return;\n\
    \        const auto n=a.get(p);\n        if (n.bit) {\n            one_side(a,n.first,before,emit);\n\
    \            one_side(a,n.second,before,emit);\n        } else {\n           \
    \ const std::optional<T> v(a.values[n.first]),empty;\n            if (before)\
    \ emit(n.key,v,empty);\n            else emit(n.key,empty,v);\n        }\n   \
    \ }\n    template<class Emit,class Equal>\n    static void diff(const Arena& a,Id\
    \ i,const Arena& b,Id j,Emit& emit,Equal& eq) {\n        if (&a==&b && i==j) return;\n\
    \        if (!i) { one_side(b,j,false,emit); return; }\n        if (!j) { one_side(a,i,true,emit);\
    \ return; }\n        const auto x=a.get(i),y=b.get(j);\n        if (differing_bit(x.key,y.key)>std::max(x.bit,y.bit))\
    \ {\n            if (x.key<y.key) { one_side(a,i,true,emit); one_side(b,j,false,emit);\
    \ }\n            else { one_side(b,j,false,emit); one_side(a,i,true,emit); }\n\
    \        } else if (x.bit>y.bit) {\n            if (y.key&x.bit) { one_side(a,x.first,true,emit);\
    \ diff(a,x.second,b,j,emit,eq); }\n            else { diff(a,x.first,b,j,emit,eq);\
    \ one_side(a,x.second,true,emit); }\n        } else if (y.bit>x.bit) {\n     \
    \       if (x.key&y.bit) { one_side(b,y.first,false,emit); diff(a,i,b,y.second,emit,eq);\
    \ }\n            else { diff(a,i,b,y.first,emit,eq); one_side(b,y.second,false,emit);\
    \ }\n        } else if (x.bit) {\n            diff(a,x.first,b,y.first,emit,eq);\n\
    \            diff(a,x.second,b,y.second,emit,eq);\n        } else {\n        \
    \    const std::optional<T> u(a.values[x.first]),v(b.values[y.first]);\n     \
    \       if (!eq(*u,*v)) emit(x.key,u,v);\n        }\n    }\npublic:\n    struct\
    \ Entry { Key key; T value; };\n    PersistentRadixMap():arena_(std::make_shared<Arena>())\
    \ {}\n    std::uint32_t size() const { return arena_->size(root_); }\n    bool\
    \ empty() const { return !root_; }\n    std::size_t allocated_nodes() const {\
    \ return arena_->nodes.size(); }\n    std::size_t allocated_values() const { return\
    \ arena_->values.size(); }\n    bool contains(Key x) const { return find(x)!=0;\
    \ }\n    std::optional<T> get(Key x) const {\n        const auto p=find(x);\n\
    \        return p?std::optional<T>(arena_->values[arena_->get(p).first]):std::nullopt;\n\
    \    }\n    PersistentRadixMap set(Key x,const T& value) const {\n        return\
    \ PersistentRadixMap(arena_,insert(root_,arena_->leaf(x,value),x));\n    }\n \
    \   PersistentRadixMap erase(Key x) const { return PersistentRadixMap(arena_,remove(root_,x));\
    \ }\n    std::uint32_t order_of_key(Key x) const {\n        auto p=root_;\n  \
    \      Id count=0;\n        while (p) {\n            const auto n=arena_->get(p);\n\
    \            if (x<=n.key) break;\n            if (!n.bit || differing_bit(x,n.key)>n.bit)\
    \ return count+n.count;\n            if (x&n.bit) { count+=arena_->size(n.first);\
    \ p=n.second; }\n            else p=n.first;\n        }\n        return count;\n\
    \    }\n    std::optional<Entry> kth(std::uint32_t k) const {\n        if (k>=size())\
    \ return std::nullopt;\n        auto p=root_;\n        for (;;) {\n          \
    \  const auto n=arena_->get(p);\n            if (!n.bit) return Entry{n.key,arena_->values[n.first]};\n\
    \            const auto a=arena_->size(n.first);\n            if (k<a) p=n.first;\n\
    \            else { k-=a; p=n.second; }\n        }\n    }\n    template<class\
    \ Emit,class Equal=std::equal_to<T>>\n    void differences(const PersistentRadixMap&\
    \ other,Emit emit,Equal eq=Equal{}) const {\n        // Hold both arenas alive\
    \ for the entire traversal, even if the\n        // callback updates an external\
    \ handle to the old versions.\n        const auto a=arena_,b=other.arena_;\n \
    \       diff(*a,root_,*b,other.root_,emit,eq);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 2 \"daily/data-structure/StaticIntervalStabbingIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/StaticIntervalStabbingIndex.hpp.html\n\
    #line 8 \"daily/data-structure/StaticIntervalStabbingIndex.hpp\"\n#include <numeric>\n\
    #line 12 \"daily/data-structure/StaticIntervalStabbingIndex.hpp\"\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Persistent sweep of active intervals, ordered by\
    \ priority, then input id.\ntemplate<class Coord,class Priority,class PosLess=std::less<Coord>,class\
    \ PriLess=std::less<Priority>>\nclass StaticIntervalStabbingIndex {\npublic:\n\
    \    struct Interval { Coord l,r; Priority priority; };\nprivate:\n    using Id=std::uint32_t;\n\
    \    struct Node { Id left=0,right=0,count=0; };\n    [[no_unique_address]] PosLess\
    \ pos_less_;\n    [[no_unique_address]] PriLess pri_less_;\n    std::vector<Interval>\
    \ input_;\n    std::vector<Id> order_,rank_;\n    std::vector<Coord> times_;\n\
    \    std::vector<Id> versions_;\n    std::vector<Node> nodes_{Node{}};\n    Id\
    \ save(Node n) {\n        if (nodes_.size()==std::numeric_limits<Id>::max()) throw\
    \ std::length_error(\"stabbing tree nodes\");\n        const auto id=static_cast<Id>(nodes_.size());\n\
    \        nodes_.push_back(n);\n        return id;\n    }\n    Id put(Id p,Id l,Id\
    \ r,Id k,bool on) {\n        if (r-l==1) return on?save({0,0,1}):0;\n        auto\
    \ n=nodes_[p];\n        const auto m=l+(r-l)/2;\n        if (k<m) n.left=put(n.left,l,m,k,on);\n\
    \        else n.right=put(n.right,m,r,k,on);\n        n.count=nodes_[n.left].count+nodes_[n.right].count;\n\
    \        return n.count?save(n):0;\n    }\n    Id at(const Coord& x) const {\n\
    \        const auto it=std::upper_bound(times_.begin(),times_.end(),x,pos_less_);\n\
    \        if (it==times_.begin()) return 0;\n        return versions_[it-times_.begin()-1];\n\
    \    }\n    Id prefix(Id p,Id l,Id r,Id k) const {\n        if (!p || k<=l) return\
    \ 0;\n        if (r<=k) return nodes_[p].count;\n        const auto m=l+(r-l)/2;\n\
    \        return prefix(nodes_[p].left,l,m,k)+prefix(nodes_[p].right,m,r,k);\n\
    \    }\npublic:\n    explicit StaticIntervalStabbingIndex(std::vector<Interval>\
    \ intervals,\n                                         PosLess pl=PosLess{},PriLess\
    \ pr=PriLess{})\n        :pos_less_(std::move(pl)),pri_less_(std::move(pr)),input_(std::move(intervals))\
    \ {\n        if (!std::in_range<Id>(input_.size())) throw std::length_error(\"\
    stabbing interval count\");\n        struct Event { Id interval; bool on; };\n\
    \        auto time=[&](Event e) -> const Coord& { return e.on?input_[e.interval].l:input_[e.interval].r;\
    \ };\n        std::vector<Event> events;\n        for (std::size_t i=0;i<input_.size();++i)\
    \ {\n            const auto& [l,r,priority]=input_[i];\n            if (pos_less_(r,l))\
    \ throw std::invalid_argument(\"stabbing interval endpoints\");\n            if\
    \ (!pos_less_(l,r)) continue;\n            events.push_back({static_cast<Id>(i),true});\n\
    \            events.push_back({static_cast<Id>(i),false});\n            order_.push_back(static_cast<Id>(i));\n\
    \        }\n        std::sort(order_.begin(),order_.end(),[&](Id i,Id j) {\n \
    \           const auto& a=input_[i].priority;\n            const auto& b=input_[j].priority;\n\
    \            if (pri_less_(a,b)) return true;\n            if (pri_less_(b,a))\
    \ return false;\n            return i<j;\n        });\n        rank_.assign(input_.size(),std::numeric_limits<Id>::max());\n\
    \        for (std::size_t i=0;i<order_.size();++i) rank_[order_[i]]=static_cast<Id>(i);\n\
    \        std::sort(events.begin(),events.end(),[&](Event a,Event b) { return pos_less_(time(a),time(b));\
    \ });\n        const auto n=static_cast<Id>(order_.size());\n        Id root=0;\n\
    \        for (std::size_t i=0;i<events.size();) {\n            const auto& x=time(events[i]);\n\
    \            do {\n                const auto [id,on]=events[i++];\n         \
    \       root=put(root,0,n,rank_[id],on);\n            } while (i<events.size()\
    \ && !pos_less_(x,time(events[i])));\n            times_.push_back(x);\n     \
    \       versions_.push_back(root);\n        }\n    }\n    std::size_t size() const\
    \ { return input_.size(); }\n    const Interval& interval(std::size_t id) const\
    \ & { return input_.at(id); }\n    const Interval& interval(std::size_t) const\
    \ &&=delete;\n    std::uint32_t count(const Coord& x) const { return nodes_[at(x)].count;\
    \ }\n    std::uint32_t count_better(const Coord& x,const Priority& value) const\
    \ {\n        const auto p=std::lower_bound(order_.begin(),order_.end(),value,[&](Id\
    \ a,const auto& b) {\n            return pri_less_(input_[a].priority,b);\n  \
    \      });\n        return prefix(at(x),0,static_cast<Id>(order_.size()),static_cast<Id>(p-order_.begin()));\n\
    \    }\n    std::optional<std::size_t> kth(const Coord& x,std::uint32_t k) const\
    \ {\n        auto p=at(x);\n        if (k>=nodes_[p].count) return std::nullopt;\n\
    \        Id l=0,r=static_cast<Id>(order_.size());\n        while (r-l>1) {\n \
    \           const auto& q=nodes_[p];\n            const auto m=l+(r-l)/2;\n  \
    \          const auto a=nodes_[q.left].count;\n            if (k<a) { p=q.left;\
    \ r=m; }\n            else { k-=a; p=q.right; l=m; }\n        }\n        return\
    \ order_[l];\n    }\n    std::optional<std::uint32_t> active_rank(const Coord&\
    \ x,std::size_t id) const {\n        const auto k=rank_.at(id);\n        if (k==std::numeric_limits<Id>::max())\
    \ return std::nullopt;\n        const auto p=at(x),n=static_cast<Id>(order_.size());\n\
    \        const auto a=prefix(p,0,n,k);\n        if (prefix(p,0,n,k+1)==a) return\
    \ std::nullopt;\n        return a;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 4 \"tests/daily_key_versions_and_stabbing.cpp\"\n#include <cassert>\n#line 8\
    \ \"tests/daily_key_versions_and_stabbing.cpp\"\n#include <map>\n#line 10 \"tests/daily_key_versions_and_stabbing.cpp\"\
    \n#include <random>\n#include <string>\n#include <tuple>\n#line 14 \"tests/daily_key_versions_and_stabbing.cpp\"\
    \n\nusing namespace eez::daily;\nusing U=std::uint64_t;\nusing S=std::int64_t;\n\
    std::mt19937_64 rng(459181);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\nusing Tuple=std::tuple<U,std::optional<std::string>,std::optional<std::string>>;\n\
    std::vector<Tuple> ref_diff(const std::map<U,std::string>& a,const std::map<U,std::string>&\
    \ b) {\n    auto i=a.begin(),j=b.begin();\n    std::vector<Tuple> out;\n    while\
    \ (i!=a.end() || j!=b.end()) {\n        if (j==b.end() || (i!=a.end() && i->first<j->first))\
    \ {\n            out.emplace_back(i->first,i->second,std::nullopt);\n        \
    \    ++i;\n        } else if (i==a.end() || j->first<i->first) {\n           \
    \ out.emplace_back(j->first,std::nullopt,j->second);\n            ++j;\n     \
    \   } else {\n            if (i->second!=j->second) out.emplace_back(i->first,i->second,j->second);\n\
    \            ++i; ++j;\n        }\n    }\n    return out;\n}\nvoid maps() {\n\
    \    using Map=PersistentRadixMap<U,std::string>;\n    for (int t=0;t<210;++t)\
    \ {\n        std::vector<Map> versions(2);\n        std::vector<std::map<U,std::string>>\
    \ ref(2);\n        std::vector<U> keys{0,1,~U{0},U{1}<<63};\n        for(int i=0;i<75;++i)\
    \ keys.push_back(i<32?U{1}<<i:rng());\n        for(int q=0;q<620;++q) {\n    \
    \        int i=pick(versions.size());\n            U key=keys[pick(keys.size())];\n\
    \            if (q%5<2) {\n                auto want=ref[i];\n               \
    \ auto value=std::to_string(pick(20));\n                versions.push_back(versions[i].set(key,value));\n\
    \                want[key]=value;\n                ref.push_back(std::move(want));\n\
    \            } else if (q%5==2) {\n                auto want=ref[i];\n       \
    \         auto previous=versions[i].allocated_nodes();\n                versions.push_back(versions[i].erase(key));\n\
    \                if (!want.erase(key)) assert(versions[i].allocated_nodes()==previous);\n\
    \                ref.push_back(std::move(want));\n            } else {\n     \
    \           const auto& m=versions[i];\n                auto it=ref[i].find(key);\n\
    \                assert(m.size()==ref[i].size() && m.contains(key)==(it!=ref[i].end()));\n\
    \                if (it==ref[i].end()) assert(!m.get(key)); else assert(m.get(key)==it->second);\n\
    \                assert(m.order_of_key(key)==static_cast<U>(std::distance(ref[i].begin(),ref[i].lower_bound(key))));\n\
    \                U rank=0;\n                for (const auto& [k,v]:ref[i]) {\n\
    \                    auto x=m.kth(rank++);\n                    assert(x && x->key==k\
    \ && x->value==v);\n                }\n                assert(!m.kth(rank));\n\
    \                const auto j=pick(versions.size());\n                std::vector<Tuple>\
    \ out;\n                m.differences(versions[j],[&](auto k,const auto& a,const\
    \ auto& b){out.emplace_back(k,a,b);});\n                assert(out==ref_diff(ref[i],ref[j]));\n\
    \            }\n        }\n    }\n    using Tiny=PersistentRadixMap<unsigned char,int>;\n\
    \    Tiny tiny,other;\n    for(int i=0;i<256;++i) tiny=tiny.set(static_cast<unsigned\
    \ char>(i),i);\n    for(int i=255;i>=0;--i) other=other.set(static_cast<unsigned\
    \ char>(i),i);\n    assert(tiny.size()==256 && tiny.order_of_key(255)==255);\n\
    \    tiny.differences(other,[](auto,const auto&,const auto&){ assert(false); });\n\
    \    auto next=tiny.set(240,10).erase(0).erase(255);\n    int seen=0;\n    tiny.differences(next,[&](auto\
    \ k,const auto& a,const auto& b){\n        assert(a==k);\n        if(!seen) assert(k==0\
    \ && !b);\n        if(seen==1) assert(k==240 && b==10);\n        if(seen==2) assert(k==255\
    \ && !b);\n        ++seen;\n    });\n    assert(seen==3);\n    PersistentRadixMap<U,int>\
    \ stress;\n    for(U i=0;i<150000;++i) stress=stress.set(i,i^1);\n    auto less=stress.erase(8).set(~U{0},2);\n\
    \    seen=0;\n    stress.differences(less,[&](auto k,const auto& old,const auto&\
    \ now){\n        // Edits to a handle during emission must not change the traversal.\n\
    \        less=less.set(9,123);\n        if(!seen) assert(k==8 && old==9 && !now);\n\
    \        else assert(k==~U{0} && !old && now==2);\n        ++seen;\n    });\n\
    \    assert(seen==2 && stress.get(9)==8 && less.get(9)==123);\n}\nvoid stabbing()\
    \ {\n    using Index=StaticIntervalStabbingIndex<S,int>;\n    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    for (int t=0;t<370;++t) {\n        int n=pick(160);\n        std::vector<Index::Interval>\
    \ a;\n        auto coord=[&]() -> S {\n            int x=pick(120);\n        \
    \    return x==0?lo:x==1?hi:x-60;\n        };\n        for(int i=0;i<n;++i) {\n\
    \            auto l=coord(),r=coord();\n            if(l>r) std::swap(l,r);\n\
    \            a.push_back({l,r,pick(12)-6});\n        }\n        const Index ds(a);\n\
    \        assert(ds.size()==a.size());\n        for(int q=0;q<350;++q) {\n    \
    \        auto x=coord();\n            auto y=pick(18)-9;\n            std::vector<std::size_t>\
    \ want;\n            for(std::size_t i=0;i<a.size();++i)\n                if(a[i].l<=x\
    \ && x<a[i].r) want.push_back(i);\n            std::sort(want.begin(),want.end(),[&](auto\
    \ i,auto j){\n                return std::tie(a[i].priority,i)<std::tie(a[j].priority,j);\n\
    \            });\n            assert(ds.count(x)==want.size() && !ds.kth(x,want.size()));\n\
    \            std::size_t better=0;\n            for(std::size_t k=0;k<want.size();++k)\
    \ {\n                auto i=want[k];\n                assert(ds.kth(x,k)==i &&\
    \ ds.active_rank(x,i)==k);\n                better+=a[i].priority<y;\n       \
    \     }\n            assert(ds.count_better(x,y)==better);\n            if(n)\
    \ {\n                auto i=pick(n);\n                if (!(a[i].l<=x && x<a[i].r))\
    \ assert(!ds.active_rank(x,i));\n                assert(ds.interval(i).priority==a[i].priority);\n\
    \            }\n        }\n    }\n    using Desc=StaticIntervalStabbingIndex<std::string,int,std::greater<std::string>,std::greater<int>>;\n\
    \    Desc a({{\"z\",\"a\",5},{\"m\",\"a\",10},{\"q\",\"q\",20}});\n    assert(a.count(\"\
    m\")==2 && a.kth(\"m\",0)==1 && a.count_better(\"m\",5)==1);\n    assert(!a.active_rank(\"\
    m\",2) && a.count(\"a\")==0 && a.count(\"z\")==1);\n}\nint main(){ maps(); stabbing();\
    \ }\n"
  code: "#include \"../daily/data-structure/PersistentRadixMap.hpp\"\n#include \"\
    ../daily/data-structure/StaticIntervalStabbingIndex.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <map>\n#include <optional>\n#include <random>\n#include <string>\n#include\
    \ <tuple>\n#include <vector>\n\nusing namespace eez::daily;\nusing U=std::uint64_t;\n\
    using S=std::int64_t;\nstd::mt19937_64 rng(459181);\nint pick(int n) { return\
    \ static_cast<int>(rng()%n); }\nusing Tuple=std::tuple<U,std::optional<std::string>,std::optional<std::string>>;\n\
    std::vector<Tuple> ref_diff(const std::map<U,std::string>& a,const std::map<U,std::string>&\
    \ b) {\n    auto i=a.begin(),j=b.begin();\n    std::vector<Tuple> out;\n    while\
    \ (i!=a.end() || j!=b.end()) {\n        if (j==b.end() || (i!=a.end() && i->first<j->first))\
    \ {\n            out.emplace_back(i->first,i->second,std::nullopt);\n        \
    \    ++i;\n        } else if (i==a.end() || j->first<i->first) {\n           \
    \ out.emplace_back(j->first,std::nullopt,j->second);\n            ++j;\n     \
    \   } else {\n            if (i->second!=j->second) out.emplace_back(i->first,i->second,j->second);\n\
    \            ++i; ++j;\n        }\n    }\n    return out;\n}\nvoid maps() {\n\
    \    using Map=PersistentRadixMap<U,std::string>;\n    for (int t=0;t<210;++t)\
    \ {\n        std::vector<Map> versions(2);\n        std::vector<std::map<U,std::string>>\
    \ ref(2);\n        std::vector<U> keys{0,1,~U{0},U{1}<<63};\n        for(int i=0;i<75;++i)\
    \ keys.push_back(i<32?U{1}<<i:rng());\n        for(int q=0;q<620;++q) {\n    \
    \        int i=pick(versions.size());\n            U key=keys[pick(keys.size())];\n\
    \            if (q%5<2) {\n                auto want=ref[i];\n               \
    \ auto value=std::to_string(pick(20));\n                versions.push_back(versions[i].set(key,value));\n\
    \                want[key]=value;\n                ref.push_back(std::move(want));\n\
    \            } else if (q%5==2) {\n                auto want=ref[i];\n       \
    \         auto previous=versions[i].allocated_nodes();\n                versions.push_back(versions[i].erase(key));\n\
    \                if (!want.erase(key)) assert(versions[i].allocated_nodes()==previous);\n\
    \                ref.push_back(std::move(want));\n            } else {\n     \
    \           const auto& m=versions[i];\n                auto it=ref[i].find(key);\n\
    \                assert(m.size()==ref[i].size() && m.contains(key)==(it!=ref[i].end()));\n\
    \                if (it==ref[i].end()) assert(!m.get(key)); else assert(m.get(key)==it->second);\n\
    \                assert(m.order_of_key(key)==static_cast<U>(std::distance(ref[i].begin(),ref[i].lower_bound(key))));\n\
    \                U rank=0;\n                for (const auto& [k,v]:ref[i]) {\n\
    \                    auto x=m.kth(rank++);\n                    assert(x && x->key==k\
    \ && x->value==v);\n                }\n                assert(!m.kth(rank));\n\
    \                const auto j=pick(versions.size());\n                std::vector<Tuple>\
    \ out;\n                m.differences(versions[j],[&](auto k,const auto& a,const\
    \ auto& b){out.emplace_back(k,a,b);});\n                assert(out==ref_diff(ref[i],ref[j]));\n\
    \            }\n        }\n    }\n    using Tiny=PersistentRadixMap<unsigned char,int>;\n\
    \    Tiny tiny,other;\n    for(int i=0;i<256;++i) tiny=tiny.set(static_cast<unsigned\
    \ char>(i),i);\n    for(int i=255;i>=0;--i) other=other.set(static_cast<unsigned\
    \ char>(i),i);\n    assert(tiny.size()==256 && tiny.order_of_key(255)==255);\n\
    \    tiny.differences(other,[](auto,const auto&,const auto&){ assert(false); });\n\
    \    auto next=tiny.set(240,10).erase(0).erase(255);\n    int seen=0;\n    tiny.differences(next,[&](auto\
    \ k,const auto& a,const auto& b){\n        assert(a==k);\n        if(!seen) assert(k==0\
    \ && !b);\n        if(seen==1) assert(k==240 && b==10);\n        if(seen==2) assert(k==255\
    \ && !b);\n        ++seen;\n    });\n    assert(seen==3);\n    PersistentRadixMap<U,int>\
    \ stress;\n    for(U i=0;i<150000;++i) stress=stress.set(i,i^1);\n    auto less=stress.erase(8).set(~U{0},2);\n\
    \    seen=0;\n    stress.differences(less,[&](auto k,const auto& old,const auto&\
    \ now){\n        // Edits to a handle during emission must not change the traversal.\n\
    \        less=less.set(9,123);\n        if(!seen) assert(k==8 && old==9 && !now);\n\
    \        else assert(k==~U{0} && !old && now==2);\n        ++seen;\n    });\n\
    \    assert(seen==2 && stress.get(9)==8 && less.get(9)==123);\n}\nvoid stabbing()\
    \ {\n    using Index=StaticIntervalStabbingIndex<S,int>;\n    constexpr S lo=std::numeric_limits<S>::min(),hi=std::numeric_limits<S>::max();\n\
    \    for (int t=0;t<370;++t) {\n        int n=pick(160);\n        std::vector<Index::Interval>\
    \ a;\n        auto coord=[&]() -> S {\n            int x=pick(120);\n        \
    \    return x==0?lo:x==1?hi:x-60;\n        };\n        for(int i=0;i<n;++i) {\n\
    \            auto l=coord(),r=coord();\n            if(l>r) std::swap(l,r);\n\
    \            a.push_back({l,r,pick(12)-6});\n        }\n        const Index ds(a);\n\
    \        assert(ds.size()==a.size());\n        for(int q=0;q<350;++q) {\n    \
    \        auto x=coord();\n            auto y=pick(18)-9;\n            std::vector<std::size_t>\
    \ want;\n            for(std::size_t i=0;i<a.size();++i)\n                if(a[i].l<=x\
    \ && x<a[i].r) want.push_back(i);\n            std::sort(want.begin(),want.end(),[&](auto\
    \ i,auto j){\n                return std::tie(a[i].priority,i)<std::tie(a[j].priority,j);\n\
    \            });\n            assert(ds.count(x)==want.size() && !ds.kth(x,want.size()));\n\
    \            std::size_t better=0;\n            for(std::size_t k=0;k<want.size();++k)\
    \ {\n                auto i=want[k];\n                assert(ds.kth(x,k)==i &&\
    \ ds.active_rank(x,i)==k);\n                better+=a[i].priority<y;\n       \
    \     }\n            assert(ds.count_better(x,y)==better);\n            if(n)\
    \ {\n                auto i=pick(n);\n                if (!(a[i].l<=x && x<a[i].r))\
    \ assert(!ds.active_rank(x,i));\n                assert(ds.interval(i).priority==a[i].priority);\n\
    \            }\n        }\n    }\n    using Desc=StaticIntervalStabbingIndex<std::string,int,std::greater<std::string>,std::greater<int>>;\n\
    \    Desc a({{\"z\",\"a\",5},{\"m\",\"a\",10},{\"q\",\"q\",20}});\n    assert(a.count(\"\
    m\")==2 && a.kth(\"m\",0)==1 && a.count_better(\"m\",5)==1);\n    assert(!a.active_rank(\"\
    m\",2) && a.count(\"a\")==0 && a.count(\"z\")==1);\n}\nint main(){ maps(); stabbing();\
    \ }\n"
  dependsOn:
  - daily/data-structure/PersistentRadixMap.hpp
  - daily/data-structure/StaticIntervalStabbingIndex.hpp
  isVerificationFile: false
  path: tests/daily_key_versions_and_stabbing.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_key_versions_and_stabbing.cpp
layout: document
redirect_from:
- /library/tests/daily_key_versions_and_stabbing.cpp
- /library/tests/daily_key_versions_and_stabbing.cpp.html
title: tests/daily_key_versions_and_stabbing.cpp
---

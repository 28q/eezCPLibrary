---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/data-structure/RetroactivePriorityQueue.hpp
    title: "\u904E\u53BB\u306E\u8FFD\u52A0\u30FB\u6700\u5C0F\u524A\u9664\u3092\u7DE8\
      \u96C6\u3067\u304D\u308B\u512A\u5148\u5EA6\u4ED8\u304D\u30AD\u30E5\u30FC"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/data-structure/RetroactivePriorityQueue.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/RetroactivePriorityQueue.hpp.html\n\
    #line 2 \"daily/data-structure/SegmentTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/SegmentTree.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nnamespace segment_tree_detail\
    \ {\ninline std::size_t leaves(std::size_t n) {\n    constexpr auto limit = std::bit_floor(std::numeric_limits<std::size_t>::max()\
    \ / 2);\n    if (n > limit) throw std::length_error(\"segment tree size\");\n\
    \    return std::bit_ceil(n ? n : std::size_t(1));\n}\n}\n\ntemplate<class S,\
    \ class Op>\nclass SegmentTree {\n    using I = std::size_t;\n    I n_, base_;\n\
    \    S identity_;\n    [[no_unique_address]] Op op_;\n    std::vector<S> tree_;\n\
    \n    void pull(I k) { tree_[k] = op_(tree_[2 * k], tree_[2 * k + 1]); }\n   \
    \ void check(I l, I r) const {\n        if (l > r || r > n_) throw std::out_of_range(\"\
    segment tree range\");\n    }\n\npublic:\n    SegmentTree(I n, S identity, Op\
    \ op)\n        : n_(n), base_(segment_tree_detail::leaves(n)), identity_(std::move(identity)),\n\
    \          op_(std::move(op)), tree_(2 * base_, identity_) {}\n    SegmentTree(std::vector<S>\
    \ a, S identity, Op op)\n        : SegmentTree(a.size(), std::move(identity),\
    \ std::move(op)) {\n        for (I i = 0; i < n_; ++i) tree_[base_ + i] = std::move(a[i]);\n\
    \        for (I k = base_; --k;) pull(k);\n    }\n\n    I size() const noexcept\
    \ { return n_; }\n    S get(I i) const {\n        if (i >= n_) throw std::out_of_range(\"\
    segment tree index\");\n        return tree_[base_ + i];\n    }\n    void set(I\
    \ i, S value) {\n        if (i >= n_) throw std::out_of_range(\"segment tree index\"\
    );\n        tree_[i += base_] = std::move(value);\n        while (i >>= 1) pull(i);\n\
    \    }\n    S fold(I l, I r) const {\n        check(l, r);\n        S left = identity_,\
    \ right = identity_;\n        for (l += base_, r += base_; l < r; l >>= 1, r >>=\
    \ 1) {\n            if (l & 1) left = op_(left, tree_[l++]);\n            if (r\
    \ & 1) right = op_(tree_[--r], right);\n        }\n        return op_(left, right);\n\
    \    }\n    S all_fold() const { return tree_[1]; }\n\n    // The predicate accepts\
    \ the identity and is monotone as the range grows.\n    template<class Pred>\n\
    \    I max_right(I l, Pred ok) const {\n        check(l, n_);\n        if (!ok(identity_))\
    \ throw std::invalid_argument(\"segment tree predicate\");\n        if (l == n_)\
    \ return n_;\n        S acc = identity_;\n        l += base_;\n        do {\n\
    \            while (!(l & 1)) l >>= 1;\n            S value = op_(acc, tree_[l]);\n\
    \            if (!ok(value)) {\n                while (l < base_) {\n        \
    \            l *= 2;\n                    value = op_(acc, tree_[l]);\n      \
    \              if (ok(value)) { acc = std::move(value); ++l; }\n             \
    \   }\n                return l - base_;\n            }\n            acc = std::move(value);\n\
    \            ++l;\n        } while (!std::has_single_bit(l));\n        return\
    \ n_;\n    }\n    template<class Pred>\n    I min_left(I r, Pred ok) const {\n\
    \        check(0, r);\n        if (!ok(identity_)) throw std::invalid_argument(\"\
    segment tree predicate\");\n        if (!r) return 0;\n        S acc = identity_;\n\
    \        r += base_;\n        do {\n            --r;\n            while (r > 1\
    \ && (r & 1)) r >>= 1;\n            S value = op_(tree_[r], acc);\n          \
    \  if (!ok(value)) {\n                while (r < base_) {\n                  \
    \  r = 2 * r + 1;\n                    value = op_(tree_[r], acc);\n         \
    \           if (ok(value)) { acc = std::move(value); --r; }\n                }\n\
    \                return r + 1 - base_;\n            }\n            acc = std::move(value);\n\
    \        } while (!std::has_single_bit(r));\n        return 0;\n    }\n};\n\n\
    } // namespace eez::daily\n#line 4 \"daily/data-structure/RetroactivePriorityQueue.hpp\"\
    \n#include <algorithm>\n#line 6 \"daily/data-structure/RetroactivePriorityQueue.hpp\"\
    \n#include <functional>\n#line 8 \"daily/data-structure/RetroactivePriorityQueue.hpp\"\
    \n#include <memory>\n#include <optional>\n#line 13 \"daily/data-structure/RetroactivePriorityQueue.hpp\"\
    \n\nnamespace eez::daily {\n\n// Partially retroactive: edit fixed historical\
    \ slots, query only Q_now.\n// Bridge method of Demaine, Iacono and Langerman\
    \ (TALG 2007, \xA75.4).\ntemplate<class T,class Less=std::less<T>>\nclass RetroactivePriorityQueue\
    \ {\n    enum class Mark { empty,alive,dead,pop };\n    struct Item { std::optional<T>\
    \ value; Mark mark=Mark::empty; };\n    struct Storage {\n        std::vector<Item>\
    \ data;\n        [[no_unique_address]] Less less;\n        Storage(std::size_t\
    \ n,Less cmp):data(n),less(std::move(cmp)) {}\n        bool before(int i,int j)\
    \ const {\n            const auto& a=*data[i].value;\n            const auto&\
    \ b=*data[j].value;\n            if (less(a,b)) return true;\n            if (less(b,a))\
    \ return false;\n            return i<j;\n        }\n    };\n    struct Summary\
    \ {\n        // h: deleted pushes minus pops. raw: all pushes minus pops.\n  \
    \      // Prefix/suffix extrema include the empty range.\n        int h=0,hmin=0,hsuf=0,raw=0,rawmin=0;\n\
    \        int alive=-1,dead=-1;\n    };\n    struct Join {\n        const Storage*\
    \ storage;\n        Summary operator()(const Summary& a,const Summary& b) const\
    \ {\n            int alive=a.alive,dead=a.dead;\n            if (b.alive!=-1 &&\
    \ (alive==-1 || storage->before(b.alive,alive))) alive=b.alive;\n            if\
    \ (b.dead!=-1 && (dead==-1 || storage->before(dead,b.dead))) dead=b.dead;\n  \
    \          return {a.h+b.h,std::min(a.hmin,a.h+b.hmin),std::max(b.hsuf,b.h+a.hsuf),\n\
    \                    a.raw+b.raw,std::min(a.rawmin,a.raw+b.rawmin),alive,dead};\n\
    \        }\n    };\n    std::unique_ptr<Storage> data_;\n    SegmentTree<Summary,Join>\
    \ tree_;\n    static std::size_t capacity(std::size_t slots) {\n        if (slots>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"retroactive priority queue slots\");\n\
    \        return slots;\n    }\n    void check(int i) const {\n        if (i<0\
    \ || static_cast<std::size_t>(i)>=slots()) throw std::out_of_range(\"priority\
    \ queue slot\");\n    }\n    void mark(int i,Mark kind) {\n        auto& item=data_->data[i];\n\
    \        item.mark=kind;\n        Summary s;\n        if (kind==Mark::alive) {\
    \ s.raw=1; s.alive=i; }\n        if (kind==Mark::dead) { s.raw=s.h=s.hsuf=1; s.dead=i;\
    \ }\n        if (kind==Mark::pop) { s.raw=s.rawmin=s.h=s.hmin=-1; }\n        tree_.set(i,s);\n\
    \        if (kind==Mark::empty || kind==Mark::pop) item.value.reset();\n    }\n\
    \    int previous_bridge(int t) const {\n        const int h=tree_.fold(0,t).h;\n\
    \        if (!h) return t;\n        const auto l=tree_.min_left(t,[&](const Summary&\
    \ b){ return b.hsuf<h; });\n        if (!l) throw std::logic_error(\"missing previous\
    \ bridge\");\n        return static_cast<int>(l-1);\n    }\n    int next_bridge(std::size_t\
    \ t) const {\n        const int h=tree_.fold(0,t).h;\n        if (!h) return static_cast<int>(t);\n\
    \        const auto r=tree_.max_right(t,[&](const Summary& b){ return b.hmin>-h;\
    \ });\n        if (r==slots()) throw std::logic_error(\"missing next bridge\"\
    );\n        return static_cast<int>(r+1);\n    }\n    bool can_subtract_one(int\
    \ i) const {\n        const auto t=static_cast<std::size_t>(i)+1;\n        return\
    \ tree_.fold(0,t).raw+tree_.fold(t,slots()).rawmin>0;\n    }\n    int first_survivor_before_next_bridge(int\
    \ i) const {\n        const auto r=next_bridge(static_cast<std::size_t>(i)+1);\n\
    \        const auto j=tree_.fold(0,r).alive;\n        if (j<0) throw std::logic_error(\"\
    missing replacement survivor\");\n        return j;\n    }\npublic:\n    struct\
    \ Entry { int slot; T value; };\n    explicit RetroactivePriorityQueue(std::size_t\
    \ n,Less less=Less{})\n        :data_(std::make_unique<Storage>(capacity(n),std::move(less))),\n\
    \         tree_(n,Summary{},Join{data_.get()}) {}\n    std::size_t slots() const\
    \ { return tree_.size(); }\n    std::size_t size() const { return static_cast<std::size_t>(tree_.all_fold().raw);\
    \ }\n    bool empty() const { return size()==0; }\n    std::optional<Entry> top()\
    \ const {\n        const int i=tree_.all_fold().alive;\n        if (i<0) return\
    \ std::nullopt;\n        return Entry{i,*data_->data[i].value};\n    }\n    bool\
    \ survives(int i) const { check(i); return data_->data[i].mark==Mark::alive; }\n\
    \    bool occupied(int i) const { check(i); return data_->data[i].mark!=Mark::empty;\
    \ }\n\n    bool insert_push(int i,const T& value) {\n        check(i);\n     \
    \   auto& item=data_->data[i];\n        if (item.mark!=Mark::empty) return false;\n\
    \        const int deleted=tree_.fold(previous_bridge(i),slots()).dead;\n    \
    \    item.value.emplace(value);\n        if (deleted<0 || data_->before(deleted,i))\
    \ mark(i,Mark::alive);\n        else { mark(i,Mark::dead); mark(deleted,Mark::alive);\
    \ }\n        return true;\n    }\n    bool insert_pop(int i) {\n        check(i);\n\
    \        if (data_->data[i].mark!=Mark::empty || !can_subtract_one(i)) return\
    \ false;\n        mark(first_survivor_before_next_bridge(i),Mark::dead);\n   \
    \     mark(i,Mark::pop);\n        return true;\n    }\n    bool erase(int i) {\n\
    \        check(i);\n        const auto kind=data_->data[i].mark;\n        if (kind==Mark::empty\
    \ || (kind!=Mark::pop && !can_subtract_one(i))) return false;\n        if (kind==Mark::pop)\
    \ {\n            const int deleted=tree_.fold(previous_bridge(i),slots()).dead;\n\
    \            if (deleted<0) throw std::logic_error(\"missing replacement deletion\"\
    );\n            mark(deleted,Mark::alive);\n        } else if (kind==Mark::dead)\
    \ mark(first_survivor_before_next_bridge(i),Mark::dead);\n        mark(i,Mark::empty);\n\
    \        return true;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_retroactive_priority.cpp\"\
    \n#include <cassert>\n#line 8 \"tests/daily_retroactive_priority.cpp\"\n#include\
    \ <random>\n#include <set>\n#line 12 \"tests/daily_retroactive_priority.cpp\"\n\
    \nusing eez::daily::RetroactivePriorityQueue;\nstruct Event { int kind=0,value=0;\
    \ };\nstruct Replay { std::vector<bool> alive; int best=-1; std::size_t size=0;\
    \ };\ntemplate<class Less>\nstd::optional<Replay> replay(const std::vector<Event>&\
    \ a,Less less) {\n    auto order=[&](int i,int j) {\n        if (less(a[i].value,a[j].value))\
    \ return true;\n        if (less(a[j].value,a[i].value)) return false;\n     \
    \   return i<j;\n    };\n    std::set<int,decltype(order)> heap(order);\n    for\
    \ (int i=0;i<static_cast<int>(a.size());++i) {\n        if (a[i].kind==1) heap.insert(i);\n\
    \        if (a[i].kind==2) {\n            if (heap.empty()) return std::nullopt;\n\
    \            heap.erase(heap.begin());\n        }\n    }\n    Replay out{std::vector<bool>(a.size()),heap.empty()?-1:*heap.begin(),heap.size()};\n\
    \    for(int i:heap) out.alive[i]=true;\n    return out;\n}\ntemplate<class Less>\n\
    void check(const RetroactivePriorityQueue<int,Less>& ds,const std::vector<Event>&\
    \ a,Less less) {\n    const auto ref=replay(a,less);\n    assert(ref && ds.size()==ref->size\
    \ && ds.empty()==(ref->size==0) && ds.slots()==a.size());\n    const auto x=ds.top();\n\
    \    if (ref->best<0) assert(!x);\n    else assert(x && x->slot==ref->best &&\
    \ x->value==a[ref->best].value);\n    for (int i=0;i<static_cast<int>(a.size());++i)\
    \ {\n        assert(ds.survives(i)==ref->alive[i]);\n        assert(ds.occupied(i)==(a[i].kind!=0));\n\
    \    }\n}\ntemplate<class Less>\nvoid edit(RetroactivePriorityQueue<int,Less>&\
    \ ds,std::vector<Event>& a,int i,Event next,Less less) {\n    auto b=a;\n    b[i]=next;\n\
    \    bool allowed=false,actual=false;\n    if (next.kind==1) {\n        allowed=!a[i].kind;\n\
    \        actual=ds.insert_push(i,next.value);\n    } else if (next.kind==2) {\n\
    \        allowed=!a[i].kind && replay(b,less).has_value();\n        actual=ds.insert_pop(i);\n\
    \    } else {\n        allowed=a[i].kind && replay(b,less).has_value();\n    \
    \    actual=ds.erase(i);\n    }\n    assert(allowed==actual);\n    if (actual)\
    \ a=std::move(b);\n    check(ds,a,less);\n}\nvoid exhaustive() {\n    constexpr\
    \ int n=6;\n    std::less<int> less;\n    for (int code=0;code<(1<<(2*n));++code)\
    \ {\n        std::vector<Event> history(n);\n        for (int i=0;i<n;++i) {\n\
    \            auto k=(code>>(i*2))&3;\n            history[i]=k<=2?Event{k,0}:Event{1,1};\n\
    \        }\n        if (!replay(history,less)) continue;\n        for (int i=0;i<n;++i)\
    \ for (Event e : {Event{},Event{1,-1},Event{1,0},Event{1,1},Event{2,0}}) {\n \
    \           RetroactivePriorityQueue<int> ds(n);\n            for (int j=0;j<n;++j)\n\
    \                if (history[j].kind==1) assert(ds.insert_push(j,history[j].value));\n\
    \                else if (history[j].kind==2) assert(ds.insert_pop(j));\n    \
    \        auto a=history;\n            check(ds,history,less);\n            edit(ds,a,i,e,less);\n\
    \        }\n    }\n}\nstd::mt19937_64 rng(605687);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\nvoid random_edits() {\n    for (int t=0;t<330;++t) {\n        int n=1+pick(145);\n\
    \        auto less=[&](int a,int b){return t%2?a<b:a>b;};\n        RetroactivePriorityQueue<int,decltype(less)>\
    \ ds(n,less);\n        std::vector<Event> a(n);\n        for(int q=0;q<1100;++q)\
    \ {\n            int i=pick(n);\n            int k=pick(8);\n            const\
    \ int v=q%31==0?std::numeric_limits<int>::min():\n                        q%23==0?std::numeric_limits<int>::max():pick(30)-15;\n\
    \            if (k<3) edit(ds,a,i,{1,v},less);\n            else if (k<5) edit(ds,a,i,{2,0},less);\n\
    \            else edit(ds,a,i,{0,0},less);\n        }\n    }\n}\nvoid stress()\
    \ {\n    constexpr int n=90000;\n    RetroactivePriorityQueue<int> ds(2*n+1);\n\
    \    for (int i=1;i<=n;++i) {\n        assert(ds.insert_push(2*i-1,i));\n    \
    \    assert(ds.insert_pop(2*i));\n    }\n    assert(ds.empty() && !ds.top());\n\
    \    assert(ds.insert_push(0,0));\n    assert(ds.top()->value==n && ds.survives(2*n-1)\
    \ && !ds.survives(0));\n    assert(ds.erase(2*n) && ds.size()==2 && ds.top()->value==n-1);\n\
    \    assert(ds.erase(0) && ds.size()==1 && ds.top()->value==n);\n    assert(!ds.erase(1)\
    \ && ds.occupied(1));\n    assert(!ds.insert_push(2,123));\n    auto moved=std::move(ds);\n\
    \    assert(moved.top()->value==n && moved.insert_pop(2*n) && moved.empty());\n\
    \    RetroactivePriorityQueue<int> empty(0);\n    bool bad=false;\n    try { (void)empty.insert_pop(0);\
    \ } catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nint main(){\
    \ exhaustive(); random_edits(); stress(); }\n"
  code: "#include \"../daily/data-structure/RetroactivePriorityQueue.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <random>\n#include <set>\n#include\
    \ <utility>\n#include <vector>\n\nusing eez::daily::RetroactivePriorityQueue;\n\
    struct Event { int kind=0,value=0; };\nstruct Replay { std::vector<bool> alive;\
    \ int best=-1; std::size_t size=0; };\ntemplate<class Less>\nstd::optional<Replay>\
    \ replay(const std::vector<Event>& a,Less less) {\n    auto order=[&](int i,int\
    \ j) {\n        if (less(a[i].value,a[j].value)) return true;\n        if (less(a[j].value,a[i].value))\
    \ return false;\n        return i<j;\n    };\n    std::set<int,decltype(order)>\
    \ heap(order);\n    for (int i=0;i<static_cast<int>(a.size());++i) {\n       \
    \ if (a[i].kind==1) heap.insert(i);\n        if (a[i].kind==2) {\n           \
    \ if (heap.empty()) return std::nullopt;\n            heap.erase(heap.begin());\n\
    \        }\n    }\n    Replay out{std::vector<bool>(a.size()),heap.empty()?-1:*heap.begin(),heap.size()};\n\
    \    for(int i:heap) out.alive[i]=true;\n    return out;\n}\ntemplate<class Less>\n\
    void check(const RetroactivePriorityQueue<int,Less>& ds,const std::vector<Event>&\
    \ a,Less less) {\n    const auto ref=replay(a,less);\n    assert(ref && ds.size()==ref->size\
    \ && ds.empty()==(ref->size==0) && ds.slots()==a.size());\n    const auto x=ds.top();\n\
    \    if (ref->best<0) assert(!x);\n    else assert(x && x->slot==ref->best &&\
    \ x->value==a[ref->best].value);\n    for (int i=0;i<static_cast<int>(a.size());++i)\
    \ {\n        assert(ds.survives(i)==ref->alive[i]);\n        assert(ds.occupied(i)==(a[i].kind!=0));\n\
    \    }\n}\ntemplate<class Less>\nvoid edit(RetroactivePriorityQueue<int,Less>&\
    \ ds,std::vector<Event>& a,int i,Event next,Less less) {\n    auto b=a;\n    b[i]=next;\n\
    \    bool allowed=false,actual=false;\n    if (next.kind==1) {\n        allowed=!a[i].kind;\n\
    \        actual=ds.insert_push(i,next.value);\n    } else if (next.kind==2) {\n\
    \        allowed=!a[i].kind && replay(b,less).has_value();\n        actual=ds.insert_pop(i);\n\
    \    } else {\n        allowed=a[i].kind && replay(b,less).has_value();\n    \
    \    actual=ds.erase(i);\n    }\n    assert(allowed==actual);\n    if (actual)\
    \ a=std::move(b);\n    check(ds,a,less);\n}\nvoid exhaustive() {\n    constexpr\
    \ int n=6;\n    std::less<int> less;\n    for (int code=0;code<(1<<(2*n));++code)\
    \ {\n        std::vector<Event> history(n);\n        for (int i=0;i<n;++i) {\n\
    \            auto k=(code>>(i*2))&3;\n            history[i]=k<=2?Event{k,0}:Event{1,1};\n\
    \        }\n        if (!replay(history,less)) continue;\n        for (int i=0;i<n;++i)\
    \ for (Event e : {Event{},Event{1,-1},Event{1,0},Event{1,1},Event{2,0}}) {\n \
    \           RetroactivePriorityQueue<int> ds(n);\n            for (int j=0;j<n;++j)\n\
    \                if (history[j].kind==1) assert(ds.insert_push(j,history[j].value));\n\
    \                else if (history[j].kind==2) assert(ds.insert_pop(j));\n    \
    \        auto a=history;\n            check(ds,history,less);\n            edit(ds,a,i,e,less);\n\
    \        }\n    }\n}\nstd::mt19937_64 rng(605687);\nint pick(int n) { return static_cast<int>(rng()%n);\
    \ }\nvoid random_edits() {\n    for (int t=0;t<330;++t) {\n        int n=1+pick(145);\n\
    \        auto less=[&](int a,int b){return t%2?a<b:a>b;};\n        RetroactivePriorityQueue<int,decltype(less)>\
    \ ds(n,less);\n        std::vector<Event> a(n);\n        for(int q=0;q<1100;++q)\
    \ {\n            int i=pick(n);\n            int k=pick(8);\n            const\
    \ int v=q%31==0?std::numeric_limits<int>::min():\n                        q%23==0?std::numeric_limits<int>::max():pick(30)-15;\n\
    \            if (k<3) edit(ds,a,i,{1,v},less);\n            else if (k<5) edit(ds,a,i,{2,0},less);\n\
    \            else edit(ds,a,i,{0,0},less);\n        }\n    }\n}\nvoid stress()\
    \ {\n    constexpr int n=90000;\n    RetroactivePriorityQueue<int> ds(2*n+1);\n\
    \    for (int i=1;i<=n;++i) {\n        assert(ds.insert_push(2*i-1,i));\n    \
    \    assert(ds.insert_pop(2*i));\n    }\n    assert(ds.empty() && !ds.top());\n\
    \    assert(ds.insert_push(0,0));\n    assert(ds.top()->value==n && ds.survives(2*n-1)\
    \ && !ds.survives(0));\n    assert(ds.erase(2*n) && ds.size()==2 && ds.top()->value==n-1);\n\
    \    assert(ds.erase(0) && ds.size()==1 && ds.top()->value==n);\n    assert(!ds.erase(1)\
    \ && ds.occupied(1));\n    assert(!ds.insert_push(2,123));\n    auto moved=std::move(ds);\n\
    \    assert(moved.top()->value==n && moved.insert_pop(2*n) && moved.empty());\n\
    \    RetroactivePriorityQueue<int> empty(0);\n    bool bad=false;\n    try { (void)empty.insert_pop(0);\
    \ } catch (const std::out_of_range&) { bad=true; }\n    assert(bad);\n}\nint main(){\
    \ exhaustive(); random_edits(); stress(); }\n"
  dependsOn:
  - daily/data-structure/RetroactivePriorityQueue.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: tests/daily_retroactive_priority.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_retroactive_priority.cpp
layout: document
redirect_from:
- /library/tests/daily_retroactive_priority.cpp
- /library/tests/daily_retroactive_priority.cpp.html
title: tests/daily_retroactive_priority.cpp
---

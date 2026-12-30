---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/backspace_seg_tree.cpp
    title: tests/backspace_seg_tree.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/BackspaceSegTree.hpp.html
    - https://atcoder.jp/contests/abc434/editorial/30423?lang=ja
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/BackspaceSegTree.hpp
  bundledCode: "#line 2 \"fast/data-structure/BackspaceSegTree.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/data-structure/BackspaceSegTree.hpp.html\n\
    // Based on kumjin3141's ABC434 G editorial (Not_Leonian, tatyam):\n// https://atcoder.jp/contests/abc434/editorial/30423?lang=ja\n\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <deque>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// nullopt = pop, including on an empty stack. T = push, even if equal to id.\n\
    // With constant-size, O(1) monoid operations: linear build and space,\n// O(log\
    \ n) worst-case query, O(log n) amortized point assignment.\ntemplate<class T,\
    \ class Combine>\nclass BackspaceSegTree {\n    struct Count {\n        int pop=0,\
    \ keep=0;\n        int delta() const { return keep-pop; }\n    };\n    static\
    \ Count cat(Count x, Count y) {\n        int z=std::min(x.keep,y.pop);\n     \
    \   return {x.pop+y.pop-z,x.keep+y.keep-z};\n    }\n    // An implicit AVL item\
    \ is either a value or a link to a deeper AVL.\n    // Height counts this layer\
    \ only. Size and product include all layers.\n    struct Node {\n        T val,prod;\n\
    \        int l=0,r=0,down=0,sz=1,h=1;\n        bool refs=false;\n    };\n    T\
    \ id;\n    [[no_unique_address]] Combine op;\n    int n,base=1,free_head=0;\n\
    \    std::vector<Count> seg;\n    // D[0] is a virtual parent storing pushes surviving\
    \ the entire input.\n    std::vector<int> root;\n    std::vector<std::uint32_t>\
    \ tick;\n    std::deque<Node> a;\n    int size_of(int t) const { return a[t].sz;\
    \ }\n    int height(int t) const { return a[t].h; }\n    int width(int t) const\
    \ { return a[t].down?size_of(a[t].down):1; }\n    int pull(int t) {\n        auto&\
    \ x=a[t];\n        x.h=1+std::max(height(x.l),height(x.r));\n        x.sz=size_of(x.l)+width(t)+size_of(x.r);\n\
    \        x.refs=x.down || a[x.l].refs || a[x.r].refs;\n        x.prod=x.down?a[x.down].prod:x.val;\n\
    \        if(x.l) x.prod=op(a[x.l].prod,x.prod);\n        if(x.r) x.prod=op(x.prod,a[x.r].prod);\n\
    \        return t;\n    }\n    int make(const T& v,int down=0) {\n        int\
    \ t=free_head;\n        if(t) {\n            free_head=a[t].l;\n            a[t]=Node{v,v,0,0,down};\n\
    \        } else {\n            if(a.size()>=2147483647u) throw std::length_error(\"\
    AVL pool\");\n            t=int(a.size());\n            a.push_back(Node{v,v,0,0,down});\n\
    \        }\n        return pull(t);\n    }\n    void recycle(int t) { a[t].l=free_head;\
    \ free_head=t; }\n    int right_rot(int t) {\n        int u=a[t].l;\n        a[t].l=a[u].r;\n\
    \        a[u].r=pull(t);\n        return pull(u);\n    }\n    int left_rot(int\
    \ t) {\n        int u=a[t].r;\n        a[t].r=a[u].l;\n        a[u].l=pull(t);\n\
    \        return pull(u);\n    }\n    int balance(int t) {\n        int l=a[t].l,r=a[t].r;\n\
    \        if(height(l)>height(r)+1) {\n            if(height(a[l].r)>height(a[l].l))\
    \ a[t].l=left_rot(l);\n            return right_rot(t);\n        }\n        if(height(r)>height(l)+1)\
    \ {\n            if(height(a[r].l)>height(a[r].r)) a[t].r=right_rot(r);\n    \
    \        return left_rot(t);\n        }\n        return pull(t);\n    }\n    int\
    \ join(int l,int mid,int r) {\n        if(height(l)>height(r)+1) {\n         \
    \   a[l].r=join(a[l].r,mid,r);\n            return balance(l);\n        }\n  \
    \      if(height(r)>height(l)+1) {\n            a[r].l=join(l,mid,a[r].l);\n \
    \           return balance(r);\n        }\n        a[mid].l=l; a[mid].r=r;\n \
    \       return pull(mid);\n    }\n    int take_min(int t,int& mid) {\n       \
    \ if(!a[t].l) { mid=t; return a[t].r; }\n        a[t].l=take_min(a[t].l,mid);\n\
    \        return balance(t);\n    }\n    int concat(int l,int r) {\n        if(!l\
    \ || !r) return l?l:r;\n        int m;\n        r=take_min(r,m);\n        return\
    \ join(l,m,r);\n    }\n    // Only used at boundaries outside the interior of\
    \ a link.\n    std::pair<int,int> split(int t,int k) {\n        if(!k) return\
    \ {0,t};\n        if(k==size_of(t)) return {t,0};\n        int l=a[t].l,r=a[t].r,b=size_of(l);\n\
    \        if(k<=b) {\n            auto [x,y]=split(l,k);\n            return {x,join(y,t,r)};\n\
    \        }\n        assert(k>=b+width(t));\n        auto [x,y]=split(r,k-b-width(t));\n\
    \        return {join(l,t,x),y};\n    }\n    int insert(int t,int k,int item)\
    \ {\n        if(!t) { assert(k==0); return item; }\n        auto& x=a[t];\n  \
    \      int b=size_of(x.l),e=b+width(t);\n        if(k<=b) x.l=insert(x.l,k,item);\n\
    \        else if(k>=e) x.r=insert(x.r,k-e,item);\n        else x.down=insert(x.down,k-b,item);\n\
    \        return balance(t);\n    }\n    int erase(int t,int k,int& item) {\n \
    \       assert(0<=k && k<size_of(t));\n        auto& x=a[t];\n        int b=size_of(x.l),e=b+width(t);\n\
    \        if(k<b) x.l=erase(x.l,k,item);\n        else if(k>=e) x.r=erase(x.r,k-e,item);\n\
    \        else {\n            if(x.down) {\n                x.down=erase(x.down,k-b,item);\n\
    \                if(x.down) return pull(t);\n                int res=concat(x.l,x.r);\n\
    \                recycle(t);\n                return res;\n            }\n   \
    \         item=t;\n            int res=concat(x.l,x.r);\n            x.l=x.r=0;\
    \ pull(t);\n            return res;\n        }\n        return balance(t);\n \
    \   }\n    void replace(int t,int k,const T& value) {\n        assert(0<=k &&\
    \ k<size_of(t));\n        auto& x=a[t];\n        int b=size_of(x.l),e=b+width(t);\n\
    \        if(k<b) replace(x.l,k,value);\n        else if(k>=e) replace(x.r,k-e,value);\n\
    \        else if(x.down) replace(x.down,k-b,value);\n        else x.val=value;\n\
    \        pull(t);\n    }\n    T part(int t,int l,int r) const {\n        if(l==r)\
    \ return id;\n        if(!l && r==size_of(t)) return a[t].prod;\n        const\
    \ auto& x=a[t];\n        int b=size_of(x.l),e=b+width(t);\n        if(r<=b) return\
    \ part(x.l,l,r);\n        if(l>=e) return part(x.r,l-e,r-e);\n        T out=x.down?part(x.down,std::max(l-b,0),std::min(r,e)-b):x.val;\n\
    \        if(l<b) out=op(part(x.l,l,b),out);\n        if(r>e) out=op(out,part(x.r,0,r-e));\n\
    \        return out;\n    }\n\n    // Refresh h=1,2,4,... every 16^h elementary\
    \ changes to this vertex.\n    // Only unfold links that existed before this pass,\
    \ never their children.\n    int expand(int t) {\n        int acc=0;\n       \
    \ while(a[t].refs) {\n            int u=t,k=0;\n            while(true) {\n  \
    \              if(a[a[u].l].refs) { u=a[u].l; continue; }\n                k+=size_of(a[u].l);\n\
    \                if(a[u].down) break;\n                ++k; u=a[u].r;\n      \
    \      }\n            auto [x,y]=split(t,k);\n            int m;\n           \
    \ t=take_min(y,m);\n            acc=concat(concat(acc,x),a[m].down);\n       \
    \     recycle(m);\n        }\n        return concat(acc,t);\n    }\n    // The\
    \ first depth stored at v, relative to its left endpoint.\n    int low(int v)\
    \ const {\n        if(!v) return -seg[1].pop;\n        auto l=seg[2*v],r=seg[2*v+1];\n\
    \        return l.delta()-std::min(l.keep,r.pop);\n    }\n    void candidates(int\
    \ v,int offset,int h,int len,std::vector<int>& out) const {\n        if(!h ||\
    \ v>=base) return;\n        out.push_back(std::clamp(offset+low(v),0,len));\n\
    \        candidates(2*v,offset,h-1,len,out);\n        candidates(2*v+1,offset+seg[2*v].delta(),h-1,len,out);\n\
    \    }\n    static std::int64_t period(int h) { return std::int64_t(1)<<(4*h);\
    \ }\n    void pack(int v,int h) {\n        int t=root[v],len=size_of(t);\n   \
    \     if(len<=4*period(h)) return;\n        int rad=int(4*period(h));\n      \
    \  std::vector<int> pos{0};\n        int start=-low(v);\n        if(!v) candidates(1,start,h,len,pos);\n\
    \        else {\n            candidates(2*v,start,h,len,pos);\n            candidates(2*v+1,start+seg[2*v].delta(),h,len,pos);\n\
    \        }\n        std::sort(pos.begin(),pos.end());\n        // Hide the gaps\
    \ between the protected neighborhoods in lower trees.\n        auto hide=[&](int\
    \ l,int r) {\n            if(l>=r) return;\n            auto [x,y]=split(t,l);\n\
    \            auto [z,w]=split(y,r-l);\n            t=join(x,make(id,z),w);\n \
    \       };\n        int end=0;\n        for(int c:pos) {\n            hide(end,c-rad);\n\
    \            end=std::min(len,c+rad);\n        }\n        hide(end,len);\n   \
    \     root[v]=t;\n    }\n    void refresh(int v,bool init=false) {\n        if(!init)\
    \ ++tick[v];\n        if(tick[v]&15u) return;\n        int cap=v?base>>(std::bit_width(unsigned(v))-1):base;\n\
    \        int h=1;\n        while(period(h)<cap && tick[v]%period(h)==0) {\n  \
    \          if(!init) root[v]=expand(root[v]);\n            h*=2;\n        }\n\
    \        while(h>1) { h/=2; pack(v,h); }\n    }\n\n    // A cut separates a stack\
    \ on the left from pending pops on the right.\n    // For updates put the edited\
    \ push on the left and the edited pop on\n    // the right. Intervals are measured\
    \ relative to the height BEFORE i.\n    struct Path {\n        Count left,right;\n\
    \        int shift,prev=0;\n        explicit Path(Count x):left{0,x.keep},right{x.pop,0},shift(x.keep)\
    \ {}\n        std::pair<int,int> up(int child,const std::vector<Count>& s) {\n\
    \            if(child>1) {\n                if(child&1) left=cat(s[child-1],left);\n\
    \                else right=cat(right,s[child+1]);\n            }\n          \
    \  int cur=child==1?left.keep:std::min(left.keep,right.pop);\n            int\
    \ hi=shift-prev;\n            prev=cur;\n            return {shift-cur,hi};\n\
    \        }\n    };\n    // Insert or remove just one command via the transient\
    \ no-op.\n    void change(int i,Count now,const T* value) {\n        Count was=seg[base+i];\n\
    \        Path before(was),after(now);\n        struct Edit { int v,del,ins; };\n\
    \        std::array<Edit,32> edits;\n        int cnt=0;\n        for(int u=base+i;u;u/=2)\
    \ {\n            auto [l,r]=before.up(u,seg);\n            auto [p,q]=after.up(u,seg);\n\
    \            int del=l==r?-1:l<p?0:r>q?r-l-1:-1;\n            int ins=p==q?-1:p<l?0:q>r?q-p-1:-1;\n\
    \            if(del>=0 || ins>=0) edits[cnt++]={u/2,del,ins};\n        }\n   \
    \     // Removed and requested items have the same increasing depth order,\n \
    \       // except for the edited push at the very top.\n        std::array<int,33>\
    \ pool{};\n        int count=0;\n        for(int j=cnt-1;j>=0;--j) {\n       \
    \     auto [v,d,k]=edits[j];\n            if(d>=0) root[v]=erase(root[v],d,pool[count++]);\n\
    \        }\n        if(was.keep) { assert(count); recycle(pool[--count]); }\n\
    \        if(now.keep) pool[count++]=make(*value);\n        int used=0;\n     \
    \   for(int j=cnt-1;j>=0;--j) {\n            auto [v,d,k]=edits[j];\n        \
    \    if(k>=0) {\n                assert(used<count);\n                root[v]=insert(root[v],k,pool[used++]);\n\
    \            }\n        }\n        assert(used==count);\n        seg[base+i]=now;\n\
    \        for(int v=(base+i)/2;v;v/=2) {\n            seg[v]=cat(seg[2*v],seg[2*v+1]);\n\
    \            refresh(v);\n        }\n        refresh(0);\n    }\n    int build(int&\
    \ head,int len) {\n        if(!len) return 0;\n        int l=build(head,len/2),t=head;\n\
    \        head=a[t].r;\n        a[t].l=l;\n        a[t].r=build(head,len-1-len/2);\n\
    \        return pull(t);\n    }\n    Count range(int l,int r) const {\n      \
    \  if(l<0 || l>r || r>n) throw std::out_of_range(\"backspace range\");\n     \
    \   Count x,y;\n        for(l+=base,r+=base;l<r;l/=2,r/=2) {\n            if(l&1)\
    \ x=cat(x,seg[l++]);\n            if(r&1) y=cat(seg[--r],y);\n        }\n    \
    \    return cat(x,y);\n    }\npublic:\n    BackspaceSegTree(std::span<const std::optional<T>>\
    \ input,T identity,Combine combine)\n        : id(std::move(identity)),op(std::move(combine)),n(0)\
    \ {\n        if(input.size()>(1u<<29)) throw std::length_error(\"backspace size\"\
    );\n        n=int(input.size());\n        while(base<n) base*=2;\n        seg.resize(2*base);\n\
    \        root.resize(base);\n        tick.resize(base);\n        a.push_back(Node{id,id,0,0,0,0,0});\n\
    \        std::vector<int> stack;\n        auto match=[&](int v) {\n          \
    \  int p=stack.back(); stack.pop_back();\n            int t=make(*input[p]);\n\
    \            a[t].r=root[v]; root[v]=t;\n        };\n        for(int i=0;i<n;++i)\
    \ {\n            if(input[i]) {\n                seg[base+i]={0,1};\n        \
    \        stack.push_back(i);\n            } else {\n                seg[base+i]={1,0};\n\
    \                if(!stack.empty()) match((base+i)>>std::bit_width(unsigned(i^stack.back())));\n\
    \            }\n        }\n        while(!stack.empty()) match(0);\n        for(int\
    \ v=base-1;v>=0;--v) {\n            if(v) seg[v]=cat(seg[2*v],seg[2*v+1]);\n \
    \           int len=v?std::min(seg[2*v].keep,seg[2*v+1].pop):seg[1].keep;\n  \
    \          int head=root[v];\n            root[v]=build(head,len);\n         \
    \   assert(!head);\n            refresh(v,true);\n        }\n    }\n    int size()\
    \ const { return n; }\n    void set(int i,const T& x) {\n        if(i<0 || i>=n)\
    \ throw std::out_of_range(\"backspace index\");\n        // A value change leaves\
    \ all pairings intact. The edited push is\n        // the top of the stack just\
    \ after i, so it ends the first nonempty\n        // prefix seen on the way up.\
    \ No refresh or allocation is needed.\n        if(seg[base+i].keep) {\n      \
    \      Path path({0,1});\n            for(int u=base+i;u;u/=2) {\n           \
    \     auto [lo,hi]=path.up(u,seg);\n                if(hi>lo) {\n            \
    \        replace(root[u/2],hi-lo-1,x);\n                    return;\n        \
    \        }\n            }\n            assert(false);\n            return;\n \
    \       }\n        change(i,{0,0},nullptr);\n        change(i,{0,1},&x);\n   \
    \ }\n    void set_backspace(int i) {\n        if(i<0 || i>=n) throw std::out_of_range(\"\
    backspace index\");\n        if(seg[base+i].pop) return;\n        change(i,{0,0},nullptr);\n\
    \        change(i,{1,0},nullptr);\n    }\n    int length(int l,int r) const {\
    \ return range(l,r).keep; }\n    // The survivors of [l,r) form the last 'need'\
    \ items of the stack at r.\n    T prod(int l,int r) const {\n        int need=length(l,r);\n\
    \        T ans=id;\n        if(!need) return ans;\n        int u=base+r-1;\n \
    \       Path path({0,0});\n        path.left=seg[u];\n        for(;u && need;u/=2)\
    \ {\n            auto [lo,hi]=path.up(u,seg);\n            int c=hi-lo,take=std::min(need,c);\n\
    \            if(take) ans=op(part(root[u/2],c-take,c),ans);\n            need-=take;\n\
    \        }\n        assert(need==0);\n        return ans;\n    }\n};\n\n} // namespace\
    \ eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/BackspaceSegTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/data-structure/BackspaceSegTree.hpp.html\n\
    // Based on kumjin3141's ABC434 G editorial (Not_Leonian, tatyam):\n// https://atcoder.jp/contests/abc434/editorial/30423?lang=ja\n\
    \n#include <algorithm>\n#include <array>\n#include <bit>\n#include <cassert>\n\
    #include <cstdint>\n#include <deque>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// nullopt = pop, including on an empty stack. T = push, even if equal to id.\n\
    // With constant-size, O(1) monoid operations: linear build and space,\n// O(log\
    \ n) worst-case query, O(log n) amortized point assignment.\ntemplate<class T,\
    \ class Combine>\nclass BackspaceSegTree {\n    struct Count {\n        int pop=0,\
    \ keep=0;\n        int delta() const { return keep-pop; }\n    };\n    static\
    \ Count cat(Count x, Count y) {\n        int z=std::min(x.keep,y.pop);\n     \
    \   return {x.pop+y.pop-z,x.keep+y.keep-z};\n    }\n    // An implicit AVL item\
    \ is either a value or a link to a deeper AVL.\n    // Height counts this layer\
    \ only. Size and product include all layers.\n    struct Node {\n        T val,prod;\n\
    \        int l=0,r=0,down=0,sz=1,h=1;\n        bool refs=false;\n    };\n    T\
    \ id;\n    [[no_unique_address]] Combine op;\n    int n,base=1,free_head=0;\n\
    \    std::vector<Count> seg;\n    // D[0] is a virtual parent storing pushes surviving\
    \ the entire input.\n    std::vector<int> root;\n    std::vector<std::uint32_t>\
    \ tick;\n    std::deque<Node> a;\n    int size_of(int t) const { return a[t].sz;\
    \ }\n    int height(int t) const { return a[t].h; }\n    int width(int t) const\
    \ { return a[t].down?size_of(a[t].down):1; }\n    int pull(int t) {\n        auto&\
    \ x=a[t];\n        x.h=1+std::max(height(x.l),height(x.r));\n        x.sz=size_of(x.l)+width(t)+size_of(x.r);\n\
    \        x.refs=x.down || a[x.l].refs || a[x.r].refs;\n        x.prod=x.down?a[x.down].prod:x.val;\n\
    \        if(x.l) x.prod=op(a[x.l].prod,x.prod);\n        if(x.r) x.prod=op(x.prod,a[x.r].prod);\n\
    \        return t;\n    }\n    int make(const T& v,int down=0) {\n        int\
    \ t=free_head;\n        if(t) {\n            free_head=a[t].l;\n            a[t]=Node{v,v,0,0,down};\n\
    \        } else {\n            if(a.size()>=2147483647u) throw std::length_error(\"\
    AVL pool\");\n            t=int(a.size());\n            a.push_back(Node{v,v,0,0,down});\n\
    \        }\n        return pull(t);\n    }\n    void recycle(int t) { a[t].l=free_head;\
    \ free_head=t; }\n    int right_rot(int t) {\n        int u=a[t].l;\n        a[t].l=a[u].r;\n\
    \        a[u].r=pull(t);\n        return pull(u);\n    }\n    int left_rot(int\
    \ t) {\n        int u=a[t].r;\n        a[t].r=a[u].l;\n        a[u].l=pull(t);\n\
    \        return pull(u);\n    }\n    int balance(int t) {\n        int l=a[t].l,r=a[t].r;\n\
    \        if(height(l)>height(r)+1) {\n            if(height(a[l].r)>height(a[l].l))\
    \ a[t].l=left_rot(l);\n            return right_rot(t);\n        }\n        if(height(r)>height(l)+1)\
    \ {\n            if(height(a[r].l)>height(a[r].r)) a[t].r=right_rot(r);\n    \
    \        return left_rot(t);\n        }\n        return pull(t);\n    }\n    int\
    \ join(int l,int mid,int r) {\n        if(height(l)>height(r)+1) {\n         \
    \   a[l].r=join(a[l].r,mid,r);\n            return balance(l);\n        }\n  \
    \      if(height(r)>height(l)+1) {\n            a[r].l=join(l,mid,a[r].l);\n \
    \           return balance(r);\n        }\n        a[mid].l=l; a[mid].r=r;\n \
    \       return pull(mid);\n    }\n    int take_min(int t,int& mid) {\n       \
    \ if(!a[t].l) { mid=t; return a[t].r; }\n        a[t].l=take_min(a[t].l,mid);\n\
    \        return balance(t);\n    }\n    int concat(int l,int r) {\n        if(!l\
    \ || !r) return l?l:r;\n        int m;\n        r=take_min(r,m);\n        return\
    \ join(l,m,r);\n    }\n    // Only used at boundaries outside the interior of\
    \ a link.\n    std::pair<int,int> split(int t,int k) {\n        if(!k) return\
    \ {0,t};\n        if(k==size_of(t)) return {t,0};\n        int l=a[t].l,r=a[t].r,b=size_of(l);\n\
    \        if(k<=b) {\n            auto [x,y]=split(l,k);\n            return {x,join(y,t,r)};\n\
    \        }\n        assert(k>=b+width(t));\n        auto [x,y]=split(r,k-b-width(t));\n\
    \        return {join(l,t,x),y};\n    }\n    int insert(int t,int k,int item)\
    \ {\n        if(!t) { assert(k==0); return item; }\n        auto& x=a[t];\n  \
    \      int b=size_of(x.l),e=b+width(t);\n        if(k<=b) x.l=insert(x.l,k,item);\n\
    \        else if(k>=e) x.r=insert(x.r,k-e,item);\n        else x.down=insert(x.down,k-b,item);\n\
    \        return balance(t);\n    }\n    int erase(int t,int k,int& item) {\n \
    \       assert(0<=k && k<size_of(t));\n        auto& x=a[t];\n        int b=size_of(x.l),e=b+width(t);\n\
    \        if(k<b) x.l=erase(x.l,k,item);\n        else if(k>=e) x.r=erase(x.r,k-e,item);\n\
    \        else {\n            if(x.down) {\n                x.down=erase(x.down,k-b,item);\n\
    \                if(x.down) return pull(t);\n                int res=concat(x.l,x.r);\n\
    \                recycle(t);\n                return res;\n            }\n   \
    \         item=t;\n            int res=concat(x.l,x.r);\n            x.l=x.r=0;\
    \ pull(t);\n            return res;\n        }\n        return balance(t);\n \
    \   }\n    void replace(int t,int k,const T& value) {\n        assert(0<=k &&\
    \ k<size_of(t));\n        auto& x=a[t];\n        int b=size_of(x.l),e=b+width(t);\n\
    \        if(k<b) replace(x.l,k,value);\n        else if(k>=e) replace(x.r,k-e,value);\n\
    \        else if(x.down) replace(x.down,k-b,value);\n        else x.val=value;\n\
    \        pull(t);\n    }\n    T part(int t,int l,int r) const {\n        if(l==r)\
    \ return id;\n        if(!l && r==size_of(t)) return a[t].prod;\n        const\
    \ auto& x=a[t];\n        int b=size_of(x.l),e=b+width(t);\n        if(r<=b) return\
    \ part(x.l,l,r);\n        if(l>=e) return part(x.r,l-e,r-e);\n        T out=x.down?part(x.down,std::max(l-b,0),std::min(r,e)-b):x.val;\n\
    \        if(l<b) out=op(part(x.l,l,b),out);\n        if(r>e) out=op(out,part(x.r,0,r-e));\n\
    \        return out;\n    }\n\n    // Refresh h=1,2,4,... every 16^h elementary\
    \ changes to this vertex.\n    // Only unfold links that existed before this pass,\
    \ never their children.\n    int expand(int t) {\n        int acc=0;\n       \
    \ while(a[t].refs) {\n            int u=t,k=0;\n            while(true) {\n  \
    \              if(a[a[u].l].refs) { u=a[u].l; continue; }\n                k+=size_of(a[u].l);\n\
    \                if(a[u].down) break;\n                ++k; u=a[u].r;\n      \
    \      }\n            auto [x,y]=split(t,k);\n            int m;\n           \
    \ t=take_min(y,m);\n            acc=concat(concat(acc,x),a[m].down);\n       \
    \     recycle(m);\n        }\n        return concat(acc,t);\n    }\n    // The\
    \ first depth stored at v, relative to its left endpoint.\n    int low(int v)\
    \ const {\n        if(!v) return -seg[1].pop;\n        auto l=seg[2*v],r=seg[2*v+1];\n\
    \        return l.delta()-std::min(l.keep,r.pop);\n    }\n    void candidates(int\
    \ v,int offset,int h,int len,std::vector<int>& out) const {\n        if(!h ||\
    \ v>=base) return;\n        out.push_back(std::clamp(offset+low(v),0,len));\n\
    \        candidates(2*v,offset,h-1,len,out);\n        candidates(2*v+1,offset+seg[2*v].delta(),h-1,len,out);\n\
    \    }\n    static std::int64_t period(int h) { return std::int64_t(1)<<(4*h);\
    \ }\n    void pack(int v,int h) {\n        int t=root[v],len=size_of(t);\n   \
    \     if(len<=4*period(h)) return;\n        int rad=int(4*period(h));\n      \
    \  std::vector<int> pos{0};\n        int start=-low(v);\n        if(!v) candidates(1,start,h,len,pos);\n\
    \        else {\n            candidates(2*v,start,h,len,pos);\n            candidates(2*v+1,start+seg[2*v].delta(),h,len,pos);\n\
    \        }\n        std::sort(pos.begin(),pos.end());\n        // Hide the gaps\
    \ between the protected neighborhoods in lower trees.\n        auto hide=[&](int\
    \ l,int r) {\n            if(l>=r) return;\n            auto [x,y]=split(t,l);\n\
    \            auto [z,w]=split(y,r-l);\n            t=join(x,make(id,z),w);\n \
    \       };\n        int end=0;\n        for(int c:pos) {\n            hide(end,c-rad);\n\
    \            end=std::min(len,c+rad);\n        }\n        hide(end,len);\n   \
    \     root[v]=t;\n    }\n    void refresh(int v,bool init=false) {\n        if(!init)\
    \ ++tick[v];\n        if(tick[v]&15u) return;\n        int cap=v?base>>(std::bit_width(unsigned(v))-1):base;\n\
    \        int h=1;\n        while(period(h)<cap && tick[v]%period(h)==0) {\n  \
    \          if(!init) root[v]=expand(root[v]);\n            h*=2;\n        }\n\
    \        while(h>1) { h/=2; pack(v,h); }\n    }\n\n    // A cut separates a stack\
    \ on the left from pending pops on the right.\n    // For updates put the edited\
    \ push on the left and the edited pop on\n    // the right. Intervals are measured\
    \ relative to the height BEFORE i.\n    struct Path {\n        Count left,right;\n\
    \        int shift,prev=0;\n        explicit Path(Count x):left{0,x.keep},right{x.pop,0},shift(x.keep)\
    \ {}\n        std::pair<int,int> up(int child,const std::vector<Count>& s) {\n\
    \            if(child>1) {\n                if(child&1) left=cat(s[child-1],left);\n\
    \                else right=cat(right,s[child+1]);\n            }\n          \
    \  int cur=child==1?left.keep:std::min(left.keep,right.pop);\n            int\
    \ hi=shift-prev;\n            prev=cur;\n            return {shift-cur,hi};\n\
    \        }\n    };\n    // Insert or remove just one command via the transient\
    \ no-op.\n    void change(int i,Count now,const T* value) {\n        Count was=seg[base+i];\n\
    \        Path before(was),after(now);\n        struct Edit { int v,del,ins; };\n\
    \        std::array<Edit,32> edits;\n        int cnt=0;\n        for(int u=base+i;u;u/=2)\
    \ {\n            auto [l,r]=before.up(u,seg);\n            auto [p,q]=after.up(u,seg);\n\
    \            int del=l==r?-1:l<p?0:r>q?r-l-1:-1;\n            int ins=p==q?-1:p<l?0:q>r?q-p-1:-1;\n\
    \            if(del>=0 || ins>=0) edits[cnt++]={u/2,del,ins};\n        }\n   \
    \     // Removed and requested items have the same increasing depth order,\n \
    \       // except for the edited push at the very top.\n        std::array<int,33>\
    \ pool{};\n        int count=0;\n        for(int j=cnt-1;j>=0;--j) {\n       \
    \     auto [v,d,k]=edits[j];\n            if(d>=0) root[v]=erase(root[v],d,pool[count++]);\n\
    \        }\n        if(was.keep) { assert(count); recycle(pool[--count]); }\n\
    \        if(now.keep) pool[count++]=make(*value);\n        int used=0;\n     \
    \   for(int j=cnt-1;j>=0;--j) {\n            auto [v,d,k]=edits[j];\n        \
    \    if(k>=0) {\n                assert(used<count);\n                root[v]=insert(root[v],k,pool[used++]);\n\
    \            }\n        }\n        assert(used==count);\n        seg[base+i]=now;\n\
    \        for(int v=(base+i)/2;v;v/=2) {\n            seg[v]=cat(seg[2*v],seg[2*v+1]);\n\
    \            refresh(v);\n        }\n        refresh(0);\n    }\n    int build(int&\
    \ head,int len) {\n        if(!len) return 0;\n        int l=build(head,len/2),t=head;\n\
    \        head=a[t].r;\n        a[t].l=l;\n        a[t].r=build(head,len-1-len/2);\n\
    \        return pull(t);\n    }\n    Count range(int l,int r) const {\n      \
    \  if(l<0 || l>r || r>n) throw std::out_of_range(\"backspace range\");\n     \
    \   Count x,y;\n        for(l+=base,r+=base;l<r;l/=2,r/=2) {\n            if(l&1)\
    \ x=cat(x,seg[l++]);\n            if(r&1) y=cat(seg[--r],y);\n        }\n    \
    \    return cat(x,y);\n    }\npublic:\n    BackspaceSegTree(std::span<const std::optional<T>>\
    \ input,T identity,Combine combine)\n        : id(std::move(identity)),op(std::move(combine)),n(0)\
    \ {\n        if(input.size()>(1u<<29)) throw std::length_error(\"backspace size\"\
    );\n        n=int(input.size());\n        while(base<n) base*=2;\n        seg.resize(2*base);\n\
    \        root.resize(base);\n        tick.resize(base);\n        a.push_back(Node{id,id,0,0,0,0,0});\n\
    \        std::vector<int> stack;\n        auto match=[&](int v) {\n          \
    \  int p=stack.back(); stack.pop_back();\n            int t=make(*input[p]);\n\
    \            a[t].r=root[v]; root[v]=t;\n        };\n        for(int i=0;i<n;++i)\
    \ {\n            if(input[i]) {\n                seg[base+i]={0,1};\n        \
    \        stack.push_back(i);\n            } else {\n                seg[base+i]={1,0};\n\
    \                if(!stack.empty()) match((base+i)>>std::bit_width(unsigned(i^stack.back())));\n\
    \            }\n        }\n        while(!stack.empty()) match(0);\n        for(int\
    \ v=base-1;v>=0;--v) {\n            if(v) seg[v]=cat(seg[2*v],seg[2*v+1]);\n \
    \           int len=v?std::min(seg[2*v].keep,seg[2*v+1].pop):seg[1].keep;\n  \
    \          int head=root[v];\n            root[v]=build(head,len);\n         \
    \   assert(!head);\n            refresh(v,true);\n        }\n    }\n    int size()\
    \ const { return n; }\n    void set(int i,const T& x) {\n        if(i<0 || i>=n)\
    \ throw std::out_of_range(\"backspace index\");\n        // A value change leaves\
    \ all pairings intact. The edited push is\n        // the top of the stack just\
    \ after i, so it ends the first nonempty\n        // prefix seen on the way up.\
    \ No refresh or allocation is needed.\n        if(seg[base+i].keep) {\n      \
    \      Path path({0,1});\n            for(int u=base+i;u;u/=2) {\n           \
    \     auto [lo,hi]=path.up(u,seg);\n                if(hi>lo) {\n            \
    \        replace(root[u/2],hi-lo-1,x);\n                    return;\n        \
    \        }\n            }\n            assert(false);\n            return;\n \
    \       }\n        change(i,{0,0},nullptr);\n        change(i,{0,1},&x);\n   \
    \ }\n    void set_backspace(int i) {\n        if(i<0 || i>=n) throw std::out_of_range(\"\
    backspace index\");\n        if(seg[base+i].pop) return;\n        change(i,{0,0},nullptr);\n\
    \        change(i,{1,0},nullptr);\n    }\n    int length(int l,int r) const {\
    \ return range(l,r).keep; }\n    // The survivors of [l,r) form the last 'need'\
    \ items of the stack at r.\n    T prod(int l,int r) const {\n        int need=length(l,r);\n\
    \        T ans=id;\n        if(!need) return ans;\n        int u=base+r-1;\n \
    \       Path path({0,0});\n        path.left=seg[u];\n        for(;u && need;u/=2)\
    \ {\n            auto [lo,hi]=path.up(u,seg);\n            int c=hi-lo,take=std::min(need,c);\n\
    \            if(take) ans=op(part(root[u/2],c-take,c),ans);\n            need-=take;\n\
    \        }\n        assert(need==0);\n        return ans;\n    }\n};\n\n} // namespace\
    \ eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/BackspaceSegTree.hpp
  requiredBy:
  - tests/backspace_seg_tree.cpp
  timestamp: '2026-12-30 14:00:19+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/BackspaceSegTree.hpp
layout: document
title: "\u30D0\u30C3\u30AF\u30B9\u30DA\u30FC\u30B9\u4ED8\u304D\u5217\u306E\u4E00\u70B9\
  \u66F4\u65B0\u3068\u975E\u53EF\u63DB\u30E2\u30CE\u30A4\u30C9\u306E\u533A\u9593\u7A4D\
  \ (BackspaceSegTree)"
---

固定長の操作列で、各位置に値またはバックスペース `B` を置く。
区間ごとに空のスタックから始め、左から順に値を積み、`B` で末尾を一つ消す。
空のときの `B` は無視する。最後に残った要素の個数と、底から頂上への順序を保った積を求める。

例えば `abBBc` の全体を読むと `c` だけが残る。区間 `[1,4)` は `bBB` なので空になる。
積が単位元と等しくても、スタックが空とは限らない。空判定には `length` を使う。

## 使用例

一次関数を左から適用する。区間の積で、先に読む関数を $f$、次を $g$ とすると、結合結果は $g \circ f$。

```cpp
#include "fast/data-structure/BackspaceSegTree.hpp"
#include <cassert>

struct F {
    long long a, b;
    long long operator()(long long x) const { return a*x+b; }
};

int main() {
    auto compose=[](F f, F g) { return F{g.a*f.a, g.a*f.b+g.b}; };
    std::vector<std::optional<F>> a{F{2,1}, F{5,0}, std::nullopt, F{3,4}};
    eez::fast::BackspaceSegTree<F,decltype(compose)> t(a, F{1,0}, compose);
    assert(t.prod(0,4)(1)==13);  // 1 -> 3 -> 13
    t.set_backspace(3);
    assert(t.length(0,4)==0);    // 2 回続けて消す
    t.set(2, F{1,0});            // 恒等関数も 1 要素として積む
    assert(t.length(0,4)==2 && t.prod(0,4)(1)==15);
}
```

## API と計算量

C++20。型は `eez::fast::BackspaceSegTree<T, Combine>`。
`Combine` は `const` で呼び出せる結合的な演算とし、両側単位元を渡す。逆元や可換性は不要。
以下では要素のコピーと結合を定数時間とする。使用領域は $O(N)$。

| 操作 | 内容 | 時間 |
| --- | --- | --- |
| `BackspaceSegTree(input, id, combine)` | `std::span<const std::optional<T>>` を受け取り、`std::nullopt` を `B` とする | $O(N)$ |
| `size()` | 元の操作列の長さ | $O(1)$ |
| `set(i, x)` | 位置 $i$ を値 $x$ に変更 | 償却 $O(\log N)$ |
| `set_backspace(i)` | 位置 $i$ を `B` に変更 | 償却 $O(\log N)$ |
| `length(l, r)` | 半開区間 $[l,r)$ を読んで残る要素数 | 最悪 $O(\log N)$ |
| `prod(l, r)` | 残る要素の順序付き積。空なら `id` | 最悪 $O(\log N)$ |

添字は 0 始まり。$0\le i<N$、$0\le l\le r\le N$ を満たさなければ `std::out_of_range`。
実装上の長さの上限は $2^{29}$。長さや内部のノード番号が上限を超えると `std::length_error`。
文字列の連結など、結合やコピーが定数時間でない場合はその費用もかかる。

## 仕組み

値とそれを消す操作の位置の最近共通祖先に、その値を入力順に保存する。
最後まで残る値は仮想の親にまとめる。各値はちょうど一つの列に属する。

切れ目 $r$ をまたぐ対応は、仮想の親から位置 $r-1$ に至る経路上の各列の先頭部分をなす。
区間 $[l,r)$ の答えは、これらを上から連結した列の末尾 `length(l,r)` 個である。
経路を下からたどり、各部分を答えの左側に掛ける。先頭以外から取り始める列は高々一つ。

値同士の変更は対応を変えないため、その値が属する AVL 木の積だけを更新する。
値と `B` の切り替えは、一度何もしない操作に置き換えてから新しい操作を入れる。
各段階で経路上の各列に必要な削除と挿入はそれぞれ高々一つである。

次に寄与する子孫までの距離が $d$ なら、必要な先頭部分の長さは両者の開始深さの差になる。
距離 $d$ 以下の子孫による候補は $O(2^d)$ 個。階層 $h=1,2,4,\ldots$ では
距離 $h$ 以下の候補の周囲を AVL 木に直接持ち、残りを下の階層への参照にする。
$16^h$ 回の変更ごとにその階層までを再構築する。候補と既存要素の相対位置の変化は
一段階あたり高々 2 なので、再構築時に半径 $4\cdot16^h$ を確保すれば足りる。
再構築費用 $O(h2^h)$ を周期で割った和は定数となる。
各候補へのアクセスは $O(d)$ で、経路に沿った距離の和は $O(\log N)$。
最後に寄与する列と、途中から取り始める列にはそれぞれ $O(\log N)$ を使える。

## 参考

- [ABC434 G - Keyboard](https://atcoder.jp/contests/abc434/tasks/abc434_g)
- [kumjin3141 さんのオンライン解法、第 2〜5 節](https://atcoder.jp/contests/abc434/editorial/30423?lang=ja)（Not_Leonian さんの解法と tatyam さんのコメントに基づく）

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/BackspaceSegTree.hpp
// https://28q.github.io/eezCPLibrary/fast/data-structure/BackspaceSegTree.hpp.html
// Based on kumjin3141's ABC434 G editorial (Not_Leonian, tatyam):
// https://atcoder.jp/contests/abc434/editorial/30423?lang=ja

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <deque>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// nullopt = pop, including on an empty stack. T = push, even if equal to id.
// With constant-size, O(1) monoid operations: linear build and space,
// O(log n) worst-case query, O(log n) amortized point assignment.
template<class T, class Combine>
class BackspaceSegTree {
    struct Count {
        int pop=0, keep=0;
        int delta() const { return keep-pop; }
    };
    static Count cat(Count x, Count y) {
        int z=std::min(x.keep,y.pop);
        return {x.pop+y.pop-z,x.keep+y.keep-z};
    }
    // An implicit AVL item is either a value or a link to a deeper AVL.
    // Height counts this layer only. Size and product include all layers.
    struct Node {
        T val,prod;
        int l=0,r=0,down=0,sz=1,h=1;
        bool refs=false;
    };
    T id;
    [[no_unique_address]] Combine op;
    int n,base=1,free_head=0;
    std::vector<Count> seg;
    // D[0] is a virtual parent storing pushes surviving the entire input.
    std::vector<int> root;
    std::vector<std::uint32_t> tick;
    std::deque<Node> a;
    int size_of(int t) const { return a[t].sz; }
    int height(int t) const { return a[t].h; }
    int width(int t) const { return a[t].down?size_of(a[t].down):1; }
    int pull(int t) {
        auto& x=a[t];
        x.h=1+std::max(height(x.l),height(x.r));
        x.sz=size_of(x.l)+width(t)+size_of(x.r);
        x.refs=x.down || a[x.l].refs || a[x.r].refs;
        x.prod=x.down?a[x.down].prod:x.val;
        if(x.l) x.prod=op(a[x.l].prod,x.prod);
        if(x.r) x.prod=op(x.prod,a[x.r].prod);
        return t;
    }
    int make(const T& v,int down=0) {
        int t=free_head;
        if(t) {
            free_head=a[t].l;
            a[t]=Node{v,v,0,0,down};
        } else {
            if(a.size()>=2147483647u) throw std::length_error("AVL pool");
            t=int(a.size());
            a.push_back(Node{v,v,0,0,down});
        }
        return pull(t);
    }
    void recycle(int t) { a[t].l=free_head; free_head=t; }
    int right_rot(int t) {
        int u=a[t].l;
        a[t].l=a[u].r;
        a[u].r=pull(t);
        return pull(u);
    }
    int left_rot(int t) {
        int u=a[t].r;
        a[t].r=a[u].l;
        a[u].l=pull(t);
        return pull(u);
    }
    int balance(int t) {
        int l=a[t].l,r=a[t].r;
        if(height(l)>height(r)+1) {
            if(height(a[l].r)>height(a[l].l)) a[t].l=left_rot(l);
            return right_rot(t);
        }
        if(height(r)>height(l)+1) {
            if(height(a[r].l)>height(a[r].r)) a[t].r=right_rot(r);
            return left_rot(t);
        }
        return pull(t);
    }
    int join(int l,int mid,int r) {
        if(height(l)>height(r)+1) {
            a[l].r=join(a[l].r,mid,r);
            return balance(l);
        }
        if(height(r)>height(l)+1) {
            a[r].l=join(l,mid,a[r].l);
            return balance(r);
        }
        a[mid].l=l; a[mid].r=r;
        return pull(mid);
    }
    int take_min(int t,int& mid) {
        if(!a[t].l) { mid=t; return a[t].r; }
        a[t].l=take_min(a[t].l,mid);
        return balance(t);
    }
    int concat(int l,int r) {
        if(!l || !r) return l?l:r;
        int m;
        r=take_min(r,m);
        return join(l,m,r);
    }
    // Only used at boundaries outside the interior of a link.
    std::pair<int,int> split(int t,int k) {
        if(!k) return {0,t};
        if(k==size_of(t)) return {t,0};
        int l=a[t].l,r=a[t].r,b=size_of(l);
        if(k<=b) {
            auto [x,y]=split(l,k);
            return {x,join(y,t,r)};
        }
        assert(k>=b+width(t));
        auto [x,y]=split(r,k-b-width(t));
        return {join(l,t,x),y};
    }
    int insert(int t,int k,int item) {
        if(!t) { assert(k==0); return item; }
        auto& x=a[t];
        int b=size_of(x.l),e=b+width(t);
        if(k<=b) x.l=insert(x.l,k,item);
        else if(k>=e) x.r=insert(x.r,k-e,item);
        else x.down=insert(x.down,k-b,item);
        return balance(t);
    }
    int erase(int t,int k,int& item) {
        assert(0<=k && k<size_of(t));
        auto& x=a[t];
        int b=size_of(x.l),e=b+width(t);
        if(k<b) x.l=erase(x.l,k,item);
        else if(k>=e) x.r=erase(x.r,k-e,item);
        else {
            if(x.down) {
                x.down=erase(x.down,k-b,item);
                if(x.down) return pull(t);
                int res=concat(x.l,x.r);
                recycle(t);
                return res;
            }
            item=t;
            int res=concat(x.l,x.r);
            x.l=x.r=0; pull(t);
            return res;
        }
        return balance(t);
    }
    void replace(int t,int k,const T& value) {
        assert(0<=k && k<size_of(t));
        auto& x=a[t];
        int b=size_of(x.l),e=b+width(t);
        if(k<b) replace(x.l,k,value);
        else if(k>=e) replace(x.r,k-e,value);
        else if(x.down) replace(x.down,k-b,value);
        else x.val=value;
        pull(t);
    }
    T part(int t,int l,int r) const {
        if(l==r) return id;
        if(!l && r==size_of(t)) return a[t].prod;
        const auto& x=a[t];
        int b=size_of(x.l),e=b+width(t);
        if(r<=b) return part(x.l,l,r);
        if(l>=e) return part(x.r,l-e,r-e);
        T out=x.down?part(x.down,std::max(l-b,0),std::min(r,e)-b):x.val;
        if(l<b) out=op(part(x.l,l,b),out);
        if(r>e) out=op(out,part(x.r,0,r-e));
        return out;
    }

    // Refresh h=1,2,4,... every 16^h elementary changes to this vertex.
    // Only unfold links that existed before this pass, never their children.
    int expand(int t) {
        int acc=0;
        while(a[t].refs) {
            int u=t,k=0;
            while(true) {
                if(a[a[u].l].refs) { u=a[u].l; continue; }
                k+=size_of(a[u].l);
                if(a[u].down) break;
                ++k; u=a[u].r;
            }
            auto [x,y]=split(t,k);
            int m;
            t=take_min(y,m);
            acc=concat(concat(acc,x),a[m].down);
            recycle(m);
        }
        return concat(acc,t);
    }
    // The first depth stored at v, relative to its left endpoint.
    int low(int v) const {
        if(!v) return -seg[1].pop;
        auto l=seg[2*v],r=seg[2*v+1];
        return l.delta()-std::min(l.keep,r.pop);
    }
    void candidates(int v,int offset,int h,int len,std::vector<int>& out) const {
        if(!h || v>=base) return;
        out.push_back(std::clamp(offset+low(v),0,len));
        candidates(2*v,offset,h-1,len,out);
        candidates(2*v+1,offset+seg[2*v].delta(),h-1,len,out);
    }
    static std::int64_t period(int h) { return std::int64_t(1)<<(4*h); }
    void pack(int v,int h) {
        int t=root[v],len=size_of(t);
        if(len<=4*period(h)) return;
        int rad=int(4*period(h));
        std::vector<int> pos{0};
        int start=-low(v);
        if(!v) candidates(1,start,h,len,pos);
        else {
            candidates(2*v,start,h,len,pos);
            candidates(2*v+1,start+seg[2*v].delta(),h,len,pos);
        }
        std::sort(pos.begin(),pos.end());
        // Hide the gaps between the protected neighborhoods in lower trees.
        auto hide=[&](int l,int r) {
            if(l>=r) return;
            auto [x,y]=split(t,l);
            auto [z,w]=split(y,r-l);
            t=join(x,make(id,z),w);
        };
        int end=0;
        for(int c:pos) {
            hide(end,c-rad);
            end=std::min(len,c+rad);
        }
        hide(end,len);
        root[v]=t;
    }
    void refresh(int v,bool init=false) {
        if(!init) ++tick[v];
        if(tick[v]&15u) return;
        int cap=v?base>>(std::bit_width(unsigned(v))-1):base;
        int h=1;
        while(period(h)<cap && tick[v]%period(h)==0) {
            if(!init) root[v]=expand(root[v]);
            h*=2;
        }
        while(h>1) { h/=2; pack(v,h); }
    }

    // A cut separates a stack on the left from pending pops on the right.
    // For updates put the edited push on the left and the edited pop on
    // the right. Intervals are measured relative to the height BEFORE i.
    struct Path {
        Count left,right;
        int shift,prev=0;
        explicit Path(Count x):left{0,x.keep},right{x.pop,0},shift(x.keep) {}
        std::pair<int,int> up(int child,const std::vector<Count>& s) {
            if(child>1) {
                if(child&1) left=cat(s[child-1],left);
                else right=cat(right,s[child+1]);
            }
            int cur=child==1?left.keep:std::min(left.keep,right.pop);
            int hi=shift-prev;
            prev=cur;
            return {shift-cur,hi};
        }
    };
    // Insert or remove just one command via the transient no-op.
    void change(int i,Count now,const T* value) {
        Count was=seg[base+i];
        Path before(was),after(now);
        struct Edit { int v,del,ins; };
        std::array<Edit,32> edits;
        int cnt=0;
        for(int u=base+i;u;u/=2) {
            auto [l,r]=before.up(u,seg);
            auto [p,q]=after.up(u,seg);
            int del=l==r?-1:l<p?0:r>q?r-l-1:-1;
            int ins=p==q?-1:p<l?0:q>r?q-p-1:-1;
            if(del>=0 || ins>=0) edits[cnt++]={u/2,del,ins};
        }
        // Removed and requested items have the same increasing depth order,
        // except for the edited push at the very top.
        std::array<int,33> pool{};
        int count=0;
        for(int j=cnt-1;j>=0;--j) {
            auto [v,d,k]=edits[j];
            if(d>=0) root[v]=erase(root[v],d,pool[count++]);
        }
        if(was.keep) { assert(count); recycle(pool[--count]); }
        if(now.keep) pool[count++]=make(*value);
        int used=0;
        for(int j=cnt-1;j>=0;--j) {
            auto [v,d,k]=edits[j];
            if(k>=0) {
                assert(used<count);
                root[v]=insert(root[v],k,pool[used++]);
            }
        }
        assert(used==count);
        seg[base+i]=now;
        for(int v=(base+i)/2;v;v/=2) {
            seg[v]=cat(seg[2*v],seg[2*v+1]);
            refresh(v);
        }
        refresh(0);
    }
    int build(int& head,int len) {
        if(!len) return 0;
        int l=build(head,len/2),t=head;
        head=a[t].r;
        a[t].l=l;
        a[t].r=build(head,len-1-len/2);
        return pull(t);
    }
    Count range(int l,int r) const {
        if(l<0 || l>r || r>n) throw std::out_of_range("backspace range");
        Count x,y;
        for(l+=base,r+=base;l<r;l/=2,r/=2) {
            if(l&1) x=cat(x,seg[l++]);
            if(r&1) y=cat(seg[--r],y);
        }
        return cat(x,y);
    }
public:
    BackspaceSegTree(std::span<const std::optional<T>> input,T identity,Combine combine)
        : id(std::move(identity)),op(std::move(combine)),n(0) {
        if(input.size()>(1u<<29)) throw std::length_error("backspace size");
        n=int(input.size());
        while(base<n) base*=2;
        seg.resize(2*base);
        root.resize(base);
        tick.resize(base);
        a.push_back(Node{id,id,0,0,0,0,0});
        std::vector<int> stack;
        auto match=[&](int v) {
            int p=stack.back(); stack.pop_back();
            int t=make(*input[p]);
            a[t].r=root[v]; root[v]=t;
        };
        for(int i=0;i<n;++i) {
            if(input[i]) {
                seg[base+i]={0,1};
                stack.push_back(i);
            } else {
                seg[base+i]={1,0};
                if(!stack.empty()) match((base+i)>>std::bit_width(unsigned(i^stack.back())));
            }
        }
        while(!stack.empty()) match(0);
        for(int v=base-1;v>=0;--v) {
            if(v) seg[v]=cat(seg[2*v],seg[2*v+1]);
            int len=v?std::min(seg[2*v].keep,seg[2*v+1].pop):seg[1].keep;
            int head=root[v];
            root[v]=build(head,len);
            assert(!head);
            refresh(v,true);
        }
    }
    int size() const { return n; }
    void set(int i,const T& x) {
        if(i<0 || i>=n) throw std::out_of_range("backspace index");
        // A value change leaves all pairings intact. The edited push is
        // the top of the stack just after i, so it ends the first nonempty
        // prefix seen on the way up. No refresh or allocation is needed.
        if(seg[base+i].keep) {
            Path path({0,1});
            for(int u=base+i;u;u/=2) {
                auto [lo,hi]=path.up(u,seg);
                if(hi>lo) {
                    replace(root[u/2],hi-lo-1,x);
                    return;
                }
            }
            assert(false);
            return;
        }
        change(i,{0,0},nullptr);
        change(i,{0,1},&x);
    }
    void set_backspace(int i) {
        if(i<0 || i>=n) throw std::out_of_range("backspace index");
        if(seg[base+i].pop) return;
        change(i,{0,0},nullptr);
        change(i,{1,0},nullptr);
    }
    int length(int l,int r) const { return range(l,r).keep; }
    // The survivors of [l,r) form the last 'need' items of the stack at r.
    T prod(int l,int r) const {
        int need=length(l,r);
        T ans=id;
        if(!need) return ans;
        int u=base+r-1;
        Path path({0,0});
        path.left=seg[u];
        for(;u && need;u/=2) {
            auto [lo,hi]=path.up(u,seg);
            int c=hi-lo,take=std::min(need,c);
            if(take) ans=op(part(root[u/2],c-take,c),ans);
            need-=take;
        }
        assert(need==0);
        return ans;
    }
};

} // namespace eez::fast

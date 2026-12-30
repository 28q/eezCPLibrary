#include "../fast/data-structure/BackspaceSegTree.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <vector>

namespace {
using eez::fast::BackspaceSegTree;

void exhaustive() {
    using Key=std::optional<std::string>;
    auto cat=[](const std::string& x,const std::string& y){ return x+y; };
    const Key keys[]={std::nullopt,"a","b"};
    for(int n=0,count=1;n<=8;++n,count*=3) {
        for(int code=0;code<count;++code) {
            std::vector<Key> a(n);
            int z=code;
            for(auto& x:a) { x=keys[z%3]; z/=3; }
            BackspaceSegTree<std::string,decltype(cat)> tree(a,"",cat);
            assert(tree.size()==n);
            auto check=[&] {
                for(int l=0;l<=n;++l) {
                    std::string stack;
                    for(int r=l;r<=n;++r) {
                        assert(tree.length(l,r)==int(stack.size()));
                        assert(tree.prod(l,r)==stack);
                        if(r==n) break;
                        if(a[r]) stack+=*a[r];
                        else if(!stack.empty()) stack.pop_back();
                    }
                }
            };
            auto put=[&](int i,const Key& x) {
                a[i]=x;
                if(x) tree.set(i,*x);
                else tree.set_backspace(i);
            };
            check();
            for(int i=0;i<n;++i) {
                Key saved=a[i];
                for(const auto& x:keys) {
                    put(i,x);
                    check();
                    put(i,saved);
                }
            }
        }
    }
}

// Noncommutative composition modulo 2^32, allowing noninvertible maps.
struct Map {
    std::uint32_t a,b;
    bool operator==(const Map&) const = default;
};
struct Compose {
    Map operator()(Map x,Map y) const {
        return {x.a*y.a,x.b*y.a+y.b};
    }
};
constexpr Map id{1,0};
using Key=std::optional<Map>;
using Tree=BackspaceSegTree<Map,Compose>;

void boundaries() {
    std::vector<Key> a{Map{2,3},id,std::nullopt,Map{0,7}};
    Tree t(a,id,Compose{});
    assert(t.length(0,3)==1 && t.prod(0,3)==*a[0]);
    assert(t.length(1,3)==0 && t.prod(1,3)==id);
    assert(t.prod(2,4)==*a[3]);
    t.set_backspace(3);
    assert(t.length(0,4)==0 && t.prod(0,4)==id);
    auto rejected=[](auto f) {
        try { f(); } catch(const std::out_of_range&) { return true; }
        return false;
    };
    assert(rejected([&]{ t.prod(-1,3); }));
    assert(rejected([&]{ t.length(3,2); }));
    assert(rejected([&]{ t.prod(1,5); }));
    assert(rejected([&]{ t.set(4,id); }));
    assert(rejected([&]{ t.set_backspace(-1); }));
}

void stress(int n,int mode,int steps) {
    std::mt19937 rng(31*n+mode);
    auto rnd=[&](int m){ return int(rng()%m); };
    auto value=[&]()->Map {
        if(!rnd(11)) return id;
        // Odd multipliers preserve distinctions along very long products.
        return {std::uint32_t(rng())|1u,std::uint32_t(rng())};
    };
    std::vector<Key> a(n);
    for(int i=0;i<n;++i) {
        bool push= mode==0 ? rnd(2)!=0 : mode==1 ? rnd(5)!=0 :
                   mode==2 ? i<n/2 : mode==3 ? true : (i%(n/4)<n/8);
        if(push) a[i]=value();
    }
    Tree t(a,id,Compose{});
    std::vector<Map> stack;
    auto check=[&](int l,int r) {
        stack.clear();
        for(int j=l;j<r;++j) {
            if(a[j]) stack.push_back(*a[j]);
            else if(!stack.empty()) stack.pop_back();
        }
        Map f=id;
        for(Map x:stack) f=Compose{}(f,x);
        assert(t.length(l,r)==int(stack.size()));
        assert(t.prod(l,r)==f);
    };
    check(0,n);
    for(int step=0;step<steps;++step) {
        int i=mode==2 && step%4 ? n/2+rnd(31)-15 : rnd(n);
        if(rnd(2)) {
            a[i]=value();
            t.set(i,*a[i]);
        } else {
            a[i].reset();
            t.set_backspace(i);
        }
        int l=rnd(n+1),r=rnd(n+1);
        if(l>r) std::swap(l,r);
        if(n>10000 && step%500) l=std::max(l,r-125);
        if(step%997==0) { l=0; r=n; }
        check(l,r);
    }
    check(0,n);
}

// Force the 16^4 rebuild with a large D[0] and a large interior D[v].
// Every pop/push toggle takes two elementary changes.
void rebuild(bool interior) {
    const int m=300000,n=interior?524288+m:m;
    std::vector<Key> a(n);
    for(int i=0;i<(interior?524288:m);++i) a[i]=Map{1,1};
    Tree t(a,id,Compose{});
    for(int i=0;i<32770;++i) {
        const int p=(interior?235000:32768)+i/2;
        if(i%2) t.set(p,{1,1});
        else t.set_backspace(p);
        const int keep=m-(i%2?0:2);
        assert(t.length(0,m)==keep);
        assert((t.prod(0,m)==Map{1,std::uint32_t(keep)}));
        if(interior) assert(t.length(0,n)==524288-m-(i%2?0:2));
    }
}
} // namespace

int main() {
    boundaries();
    exhaustive();
    for(int mode=0;mode<5;++mode) {
        stress(511,mode,20000);
        stress(8192,mode,10000);
        stress(600003,mode,40000);
    }
    rebuild(false);
    rebuild(true);
    std::cout<<"BackspaceSegTree OK\n";
}

#include <iostream>
#include <random>
using V = long long;
template<class D> void run(bool positive,bool wide) {
    std::mt19937 rng(27);
    int checks = 0;
    for (int n : {0,1,63,64,1025,9000}) {
        auto value = [&]()->V { return (positive?500:0)+int(rng()%61)-30; };
        std::vector<V> a(n);
        for (V& x : a) x = value();
        if (wide && n > 2) { a[0] = -(1LL<<42); a[1] = 1LL<<45; }
        D d(a);
        for (int step = 0; step < (n>2000?300:700); ++step) {
            int z = int(a.size()), i = z ? rng()%z : 0;
            int l = rng()%(z+1), r = rng()%(z+1);
            if (l > r) std::swap(l,r);
            if (step%8 == 0) l = 0, r = z;
            if (step%13 == 0) r = l;
            int m = l+rng()%(r-l+1);
            V x = value(), y = value();
            switch (step%9) {
            case 0: if constexpr (requires { d.insert(l,x); }) {
                d.insert(l,x); a.insert(a.begin()+l,x);
            } break;
            case 1: if constexpr (requires { d.assign(l,r,x); }) {
                d.assign(l,r,x); std::fill(a.begin()+l,a.begin()+r,x);
            } break;
            case 2: if constexpr (requires { d.apply(l,r,2); }) {
                d.apply(l,r,2); for(int j=l;j<r;++j) a[j]+=2;
            } break;
            case 3: if constexpr (requires { d.reverse(l,r); }) {
                d.reverse(l,r); std::reverse(a.begin()+l,a.begin()+r);
            } break;
            case 4: if constexpr (requires { d.set(i,x); }) if(z) { d.set(i,x); a[i]=x; } break;
            case 5: if constexpr (requires { d.rotate(l,m,r); }) {
                d.rotate(l,m,r); std::rotate(a.begin()+l,a.begin()+m,a.begin()+r);
            } break;
            case 6: if constexpr (requires { d.add(i,1); }) if(z) { d.add(i,1); ++a[i]; } break;
            case 7: if constexpr (requires { d.erase(i); }) if(z) { d.erase(i); a.erase(a.begin()+i); } break;
            }
            assert(d.size()==int(a.size()));
            z=d.size();
            l=std::min(l,z); r=std::min(r,z);
            if (step%3 == 0) { l=0; r=z; }
            if (step%7 == 0) x=LLONG_MIN;
            if (step%11 == 0) x=LLONG_MAX;
            if constexpr (requires { d.get(0); }) if(z) {
                i=rng()%z; assert(d.get(i)==a[i]);
            }
            if constexpr (requires { d.sum(l,r); }) assert(d.sum(l,r)==std::accumulate(a.begin()+l,a.begin()+r,0LL));
            if constexpr (requires { d.min(l,r); }) assert(d.min(l,r)==(l==r?LLONG_MAX:*std::min_element(a.begin()+l,a.begin()+r)));
            if constexpr (requires { d.max(l,r); }) assert(d.max(l,r)==(l==r?LLONG_MIN:*std::max_element(a.begin()+l,a.begin()+r)));
            std::vector<V> v(a.begin()+l,a.begin()+r);
            std::sort(v.begin(),v.end());
            auto p=std::lower_bound(v.begin(),v.end(),x);
            if constexpr (requires { d.kth(l,r,0); }) if(l<r) {
                int k=rng()%(r-l); assert(d.kth(l,r,k)==v[k]);
            }
            if constexpr (requires { d.count(l,r,x); }) assert(d.count(l,r,x)==std::count(v.begin(),v.end(),x));
            if constexpr (requires { d.less(l,r,x); }) assert(d.less(l,r,x)==p-v.begin());
            if constexpr (requires { d.freq(l,r,x,y); }) assert(d.freq(l,r,x,y)==(x>=y?0:std::lower_bound(v.begin(),v.end(),y)-p));
            if constexpr (requires { d.prev(l,r,x); }) assert(d.prev(l,r,x)==(p==v.begin()?std::optional<V>{}:std::optional<V>{p[-1]}));
            if constexpr (requires { d.next(l,r,x); }) assert(d.next(l,r,x)==(p==v.end()?std::optional<V>{}:std::optional<V>{*p}));
            ++checks;
        }
    }
    std::cerr<<checks<<" steps OK\n";
}

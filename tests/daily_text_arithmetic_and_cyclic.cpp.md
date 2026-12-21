---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/string/AnagramMatching.hpp
    title: "\u30D0\u30A4\u30C8\u306E\u4E26\u3079\u66FF\u3048\u3092\u8A31\u3059\u30D1\
      \u30BF\u30FC\u30F3\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/ArithmeticExpressionParser.hpp
    title: "\u7B97\u8853\u5F0F\u306E\u512A\u5148\u9806\u4F4D\u3092\u53CD\u6620\u3057\
      \u305F\u5F8C\u7F6E\u8A18\u6CD5\u3078\u306E\u5909\u63DB"
  - icon: ':warning:'
    path: daily/string/BalancedParenthesesRank.hpp
    title: "\u6B63\u3057\u3044\u62EC\u5F27\u5217\u306E\u88DC\u5B8C\u6570\u30FB\u8F9E\
      \u66F8\u9806\u9806\u4F4D\u30FB\u9806\u4F4D\u9078\u629E"
  - icon: ':warning:'
    path: daily/string/CyclicSubstringIndex.hpp
    title: "\u5DE1\u56DE\u30B7\u30D5\u30C8\u306E\u8F9E\u66F8\u9806\u3068\u5468\u671F\
      \u5217\u3067\u306E\u7167\u5408"
  - icon: ':warning:'
    path: daily/string/LzwCompression.hpp
    title: "\u8F9E\u66F8\u4E0A\u9650\u4ED8\u304DLZW\u306E\u7B26\u53F7\u5316\u3068\u5FA9\
      \u53F7"
  - icon: ':heavy_check_mark:'
    path: daily/string/SuffixIndex.hpp
    title: "\u63A5\u5C3E\u8F9E\u914D\u5217\u30FB\u6700\u9577\u5171\u901A\u63A5\u982D\
      \u8F9E\u306E\u7D22\u5F15 (SuffixIndex)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/string/AnagramMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/AnagramMatching.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <stdexcept>\n\
    #include <string_view>\n#include <vector>\n\nnamespace eez::daily {\n\nclass AnagramMatching\
    \ {\n    std::array<std::size_t, 256> want_{};\n    std::size_t len_;\n    template<class\
    \ Visit>\n    void scan(std::string_view text, Visit visit) const {\n        if\
    \ (text.size() < len_) return;\n        if (!len_) {\n            if (text.size()\
    \ == std::numeric_limits<std::size_t>::max())\n                throw std::length_error(\"\
    too many empty windows\");\n            for (std::size_t l = 0; l <= text.size();\
    \ ++l) visit(l, std::size_t{0});\n            return;\n        }\n        std::array<std::size_t,\
    \ 256> have{};\n        std::size_t need = len_;\n        const auto add = [&](unsigned\
    \ char c) { if (have[c]++ < want_[c]) --need; };\n        const auto sub = [&](unsigned\
    \ char c) { if (--have[c] < want_[c]) ++need; };\n        for (std::size_t i =\
    \ 0; i < len_; ++i) add(static_cast<unsigned char>(text[i]));\n        visit(0,\
    \ need);\n        for (std::size_t i = len_; i < text.size(); ++i) {\n       \
    \     sub(static_cast<unsigned char>(text[i - len_]));\n            add(static_cast<unsigned\
    \ char>(text[i]));\n            visit(i - len_ + 1, need);\n        }\n    }\n\
    public:\n    explicit AnagramMatching(std::string_view pattern) : len_(pattern.size())\
    \ {\n        for (unsigned char c : pattern) ++want_[c];\n    }\n    std::vector<std::size_t>\
    \ replacement_costs(std::string_view text) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t, std::size_t d) { result.push_back(d);\
    \ });\n        return result;\n    }\n    std::vector<std::size_t> occurrences(std::string_view\
    \ text, std::size_t max_replacements = 0) const {\n        std::vector<std::size_t>\
    \ result;\n        scan(text, [&](std::size_t i, std::size_t d) { if (d <= max_replacements)\
    \ result.push_back(i); });\n        return result;\n    }\n};\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/string/ArithmeticExpressionParser.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/ArithmeticExpressionParser.hpp.html\n\
    #line 4 \"daily/string/ArithmeticExpressionParser.hpp\"\n#include <optional>\n\
    #line 6 \"daily/string/ArithmeticExpressionParser.hpp\"\n#include <utility>\n\
    #line 8 \"daily/string/ArithmeticExpressionParser.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class ArithmeticTokenKind {\n    integer, identifier, add, subtract,\
    \ multiply, divide, remainder, power, positive, negative\n};\nstruct ArithmeticToken\
    \ { ArithmeticTokenKind kind; std::size_t begin, end; };\nstruct ArithmeticParse\
    \ {\n    std::vector<ArithmeticToken> postfix;\n    std::optional<std::size_t>\
    \ error_at;\n};\n\ninline ArithmeticParse parse_arithmetic_expression(std::string_view\
    \ input) {\n    using K = ArithmeticTokenKind;\n    struct Op { bool parenthesis;\
    \ ArithmeticToken token; };\n    std::vector<Op> stack;\n    ArithmeticParse out;\n\
    \    const auto prec = [](K k) {\n        if (k == K::add || k == K::subtract)\
    \ return 1;\n        if (k == K::multiply || k == K::divide || k == K::remainder)\
    \ return 2;\n        if (k == K::positive || k == K::negative) return 3;\n   \
    \     return 4;\n    };\n    const auto digit = [](char c) { return '0' <= c &&\
    \ c <= '9'; };\n    const auto alphabet = [](char c) {\n        return ('a' <=\
    \ c && c <= 'z') || ('A' <= c && c <= 'Z') || c == '_';\n    };\n    const auto\
    \ error = [](std::size_t i) { return ArithmeticParse{{}, i}; };\n    const auto\
    \ pop = [&] { out.postfix.push_back(stack.back().token); stack.pop_back(); };\n\
    \    bool operand = true;\n    for (std::size_t i = 0; i < input.size();) {\n\
    \        const char c = input[i];\n        if (c == ' ' || c == '\\t' || c ==\
    \ '\\n' || c == '\\r' || c == '\\f' || c == '\\v') { ++i; continue; }\n      \
    \  if (operand) {\n            if (c == '(' || c == '-' || c == '+') {\n     \
    \           stack.push_back({c == '(', {c == '-' ? K::negative : K::positive,\
    \ i, i + 1}});\n                ++i;\n                continue;\n            }\n\
    \            if (!digit(c) && !alphabet(c)) return error(i);\n            const\
    \ auto l = i++;\n            if (digit(c)) {\n                while (i < input.size()\
    \ && digit(input[i])) ++i;\n                out.postfix.push_back({K::integer,\
    \ l, i});\n            } else {\n                while (i < input.size() && (digit(input[i])\
    \ || alphabet(input[i]))) ++i;\n                out.postfix.push_back({K::identifier,\
    \ l, i});\n            }\n            operand = false;\n        } else {\n   \
    \         if (c == ')') {\n                while (!stack.empty() && !stack.back().parenthesis)\
    \ pop();\n                if (stack.empty()) return error(i);\n              \
    \  stack.pop_back();\n                ++i;\n                continue;\n      \
    \      }\n            K token;\n            switch (c) {\n                case\
    \ '+': token = K::add; break;\n                case '-': token = K::subtract;\
    \ break;\n                case '*': token = K::multiply; break;\n            \
    \    case '/': token = K::divide; break;\n                case '%': token = K::remainder;\
    \ break;\n                case '^': token = K::power; break;\n               \
    \ default: return error(i);\n            }\n            while (!stack.empty()\
    \ && !stack.back().parenthesis) {\n                const int a = prec(stack.back().token.kind),\
    \ b = prec(token);\n                if (a < b || (a == b && token == K::power))\
    \ break;\n                pop();\n            }\n            stack.push_back({false,\
    \ {token, i, i + 1}});\n            ++i;\n            operand = true;\n      \
    \  }\n    }\n    if (operand) return error(input.size());\n    while (!stack.empty())\
    \ {\n        if (stack.back().parenthesis) return error(stack.back().token.begin);\n\
    \        pop();\n    }\n    return out;\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/string/BalancedParenthesesRank.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/BalancedParenthesesRank.hpp.html\n\
    #line 4 \"daily/string/BalancedParenthesesRank.hpp\"\n#include <cstdint>\n#line\
    \ 8 \"daily/string/BalancedParenthesesRank.hpp\"\n#include <string>\n#line 12\
    \ \"daily/string/BalancedParenthesesRank.hpp\"\n\nnamespace eez::daily {\n\nclass\
    \ BalancedParenthesesRank {\npublic:\n    struct Count {\n        std::uint64_t\
    \ value = 0;\n        bool overflow = false; // True iff the exact count is strictly\
    \ larger than UINT64_MAX.\n        friend bool operator==(Count, Count) = default;\n\
    \    };\nprivate:\n    std::size_t n_;\n    std::vector<std::vector<Count>> dp_;\n\
    \    static Count add(Count a, Count b) {\n        constexpr auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        if (a.overflow || b.overflow || b.value > max - a.value) return {max,\
    \ true};\n        return {a.value + b.value, false};\n    }\n    std::optional<std::pair<std::size_t,\
    \ std::size_t>> parse(std::string_view p) const {\n        std::size_t o = 0,\
    \ c = 0;\n        for (char v : p)\n            if (v == '(' && o < n_) ++o;\n\
    \            else if (v == ')' && c < o) ++c;\n            else return std::nullopt;\n\
    \        return std::pair{o, c};\n    }\npublic:\n    explicit BalancedParenthesesRank(std::size_t\
    \ pairs) : n_(pairs) {\n        const auto max = std::numeric_limits<std::size_t>::max();\n\
    \        if (n_ > (max - 1) / 2) throw std::length_error(\"bracket sequence too\
    \ large\");\n        // The table is triangular; this additional size bound avoids\
    \ overflow even before allocation.\n        if (n_ + 1 > max / (n_ + 1)) throw\
    \ std::length_error(\"bracket rank table too large\");\n        dp_.resize(n_\
    \ + 1);\n        for (std::size_t o = n_ + 1; o-- > 0;) {\n            auto& row\
    \ = dp_[o];\n            row.resize(o + 1);\n            for (std::size_t c =\
    \ o + 1; c-- > 0;) {\n                if (c == n_) { row[c] = {1, false}; continue;\
    \ }\n                if (o < n_) row[c] = dp_[o + 1][c];\n                if (c\
    \ < o) row[c] = add(row[c], row[c + 1]);\n            }\n        }\n    }\n  \
    \  Count count(std::string_view prefix = {}) const {\n        const auto parsed\
    \ = parse(prefix);\n        return parsed ? dp_[parsed->first][parsed->second]\
    \ : Count{};\n    }\n    std::optional<Count> rank(std::string_view word) const\
    \ {\n        if (word.size() != 2 * n_) return std::nullopt;\n        Count result;\n\
    \        std::size_t o = 0, c = 0;\n        for (char v : word) {\n          \
    \  if (v == '(' && o < n_) ++o;\n            else if (v == ')' && c < o) {\n \
    \               if (o < n_) result = add(result, dp_[o + 1][c]);\n           \
    \     ++c;\n            } else return std::nullopt;\n        }\n        return\
    \ result;\n    }\n    std::optional<std::string> kth(std::uint64_t k, std::string_view\
    \ prefix = {}) const {\n        const auto parsed = parse(prefix);\n        if\
    \ (!parsed) return std::nullopt;\n        auto [o, c] = *parsed;\n        const\
    \ auto cap = dp_[o][c];\n        if (!cap.overflow && k >= cap.value) return std::nullopt;\n\
    \        std::string out(prefix);\n        out.reserve(2 * n_);\n        while\
    \ (c < n_) {\n            const auto left = o < n_ ? dp_[o + 1][c] : Count{};\n\
    \            if (left.overflow || k < left.value) { out.push_back('('); ++o; }\n\
    \            else { k -= left.value; out.push_back(')'); ++c; }\n        }\n \
    \       return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/CyclicSubstringIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/CyclicSubstringIndex.hpp.html\n\
    #line 2 \"daily/string/SuffixIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/SuffixIndex.hpp.html\n\
    \n#include <algorithm>\n#include <bit>\n#include <concepts>\n#line 10 \"daily/string/SuffixIndex.hpp\"\
    \n#include <numeric>\n#include <span>\n#line 16 \"daily/string/SuffixIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass SuffixIndex {\n    static constexpr int block=64;\n\
    \    std::vector<int> sa_,rank_,lcp_;\n    std::vector<std::uint64_t> masks;\n\
    \    std::vector<std::vector<int>> top;\n\n    static int checked_size(std::size_t\
    \ n) {\n        if(n>=std::size_t(std::numeric_limits<int>::max()))\n        \
    \    throw std::length_error(\"suffix index too large\");\n        return int(n);\n\
    \    }\n    int partial(int l,int r) const {\n        const auto mask=masks[r]\
    \ & (~std::uint64_t(0) << (l%block));\n        return lcp_[r-r%block+std::countr_zero(mask)];\n\
    \    }\n    int range_min(int l,int r) const {\n        int a=l/block,b=r/block;\n\
    \        if(a==b) return partial(l,r);\n        int ans=std::min(partial(l,(a+1)*block-1),partial(b*block,r));\n\
    \        if(a+1<b) {\n            int k=std::bit_width(unsigned(b-a-1))-1;\n \
    \           ans=std::min({ans,top[k][a+1],top[k][b-(1<<k)]});\n        }\n   \
    \     return ans;\n    }\n    void build(const std::vector<int>& symbols,int alphabet)\
    \ {\n        const int n=int(symbols.size());\n        if(!n) return;\n      \
    \  sa_.resize(n);\n        rank_.resize(n);\n        {\n            std::vector<int>\
    \ tmp(n),new_rank(n),count(std::max(n,alphabet));\n            auto sort_by=[&](const\
    \ std::vector<int>& key,int classes) {\n                std::fill_n(count.begin(),classes,0);\n\
    \                for(int x:tmp) ++count[key[x]];\n                int sum=0;\n\
    \                for(int k=0;k<classes;++k) {\n                    int x=count[k];\
    \ count[k]=sum; sum+=x;\n                }\n                for(int x:tmp) sa_[count[key[x]]++]=x;\n\
    \            };\n            std::iota(tmp.begin(),tmp.end(),0);\n           \
    \ sort_by(symbols,alphabet);\n            int classes=1;\n            rank_[sa_[0]]=0;\n\
    \            for(int i=1;i<n;++i) {\n                classes+=symbols[sa_[i]]!=symbols[sa_[i-1]];\n\
    \                rank_[sa_[i]]=classes-1;\n            }\n            for(int\
    \ len=1;len<n && classes<n;) {\n                // Sort by the second half using\
    \ the previous suffix order.\n                int k=0;\n                for(int\
    \ x=n-len;x<n;++x) tmp[k++]=x;\n                for(int x:sa_) if(x>=len) tmp[k++]=x-len;\n\
    \                sort_by(rank_,classes);\n                auto second=[&](int\
    \ x){return x<n-len ? rank_[x+len] : -1;};\n                classes=1;\n     \
    \           new_rank[sa_[0]]=0;\n                for(int i=1;i<n;++i) {\n    \
    \                int x=sa_[i],y=sa_[i-1];\n                    classes+=rank_[x]!=rank_[y]\
    \ || second(x)!=second(y);\n                    new_rank[x]=classes-1;\n     \
    \           }\n                rank_.swap(new_rank);\n                if(len>=n-len)\
    \ break;\n                len*=2;\n            }\n        }\n        lcp_.resize(n-1);\n\
    \        for(int i=0,k=0;i<n;++i) {\n            int r=rank_[i];\n           \
    \ if(!r) { k=0; continue; }\n            int j=sa_[r-1];\n            while(k<n-i\
    \ && k<n-j && symbols[i+k]==symbols[j+k]) ++k;\n            lcp_[r-1]=k;\n   \
    \         if(k) --k;\n        }\n\n        const int m=n-1;\n        masks.resize(m);\n\
    \        std::vector<int> bottom;\n        for(int l=0;l<m;) {\n            int\
    \ end=l+std::min(block,m-l);\n            std::uint64_t stack=0;\n           \
    \ for(int i=l;i<end;++i) {\n                while(stack) {\n                 \
    \   int j=std::bit_width(stack)-1;\n                    if(lcp_[l+j]<lcp_[i])\
    \ break;\n                    stack^=std::uint64_t(1)<<j;\n                }\n\
    \                stack|=std::uint64_t(1)<<(i-l);\n                masks[i]=stack;\n\
    \            }\n            bottom.push_back(partial(l,end-1));\n            l=end;\n\
    \        }\n        if(bottom.empty()) return;\n        int blocks=int(bottom.size());\n\
    \        top.push_back(std::move(bottom));\n        for(int h=1;h<=blocks/2;h*=2)\
    \ {\n            const auto& prev=top.back();\n            std::vector<int> row(blocks-2*h+1);\n\
    \            for(int i=0;i<int(row.size());++i) row[i]=std::min(prev[i],prev[i+h]);\n\
    \            top.push_back(std::move(row));\n        }\n    }\n    void check_pos(int\
    \ x) const {\n        if(x<0 || x>size()) throw std::out_of_range(\"invalid suffix\
    \ position\");\n    }\n\npublic:\n    explicit SuffixIndex(std::string_view s,bool\
    \ descending=false) {\n        const int n=checked_size(s.size());\n        std::vector<int>\
    \ key(n);\n        for(int i=0;i<n;++i) {\n            int x=static_cast<unsigned\
    \ char>(s[i]);\n            key[i]=descending?255-x:x;\n        }\n        build(key,256);\n\
    \    }\n    template<std::integral I,std::size_t E>\n    explicit SuffixIndex(std::span<I,E>\
    \ s,bool descending=false) {\n        const int n=checked_size(s.size());\n  \
    \      std::vector<int> ids(n), key(n);\n        std::iota(ids.begin(),ids.end(),0);\n\
    \        std::sort(ids.begin(),ids.end(),[&](int a,int b) {\n            return\
    \ descending?s[b]<s[a]:s[a]<s[b];\n        });\n        int classes=0;\n     \
    \   for(int j=0;j<n;++j) {\n            if(j==0 || s[ids[j]]!=s[ids[j-1]]) ++classes;\n\
    \            key[ids[j]]=classes-1;\n        }\n        build(key,classes);\n\
    \    }\n\n    int size() const { return int(sa_.size()); }\n    std::span<const\
    \ int> suffix_array() const { return sa_; }\n    std::span<const int> inverse_ranks()\
    \ const { return rank_; }\n    // adjacent_lcp()[i] = LCP of suffix_array()[i]\
    \ and suffix_array()[i+1].\n    std::span<const int> adjacent_lcp() const { return\
    \ lcp_; }\n\n    int rank(int i) const { check_pos(i); return i==size()?-1:rank_[i];\
    \ }\n    int lce(int x,int y) const {\n        check_pos(x); check_pos(y);\n \
    \       if(x==size() || y==size()) return 0;\n        if(x==y) return size()-x;\n\
    \        int a=rank_[x],b=rank_[y];\n        if(a>b) std::swap(a,b);\n       \
    \ return range_min(a,b-1);\n    }\n    // Return -1, 0, +1 for lexicographic comparison\
    \ of [l,r) and [a,b).\n    int compare(int l,int r,int a,int b) const {\n    \
    \    check_pos(l); check_pos(r); check_pos(a); check_pos(b);\n        if(l>r ||\
    \ a>b) throw std::out_of_range(\"inverted substring range\");\n        int x=r-l,y=b-a;\n\
    \        if(lce(l,a)>=std::min(x,y)) return (x>y)-(x<y);\n        return rank_[l]<rank_[a]?-1:1;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 13 \"daily/string/CyclicSubstringIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass CyclicSubstringIndex {\n    std::string s_;\n\
    \    std::vector<int> order_, classes_;\n    // Compare a length-n rotation to\
    \ the first |p| bytes of the pattern.\n    int compare_prefix(int i, std::string_view\
    \ p) const {\n        std::size_t j = static_cast<std::size_t>(i);\n        for\
    \ (unsigned char c : p) {\n            const auto v = static_cast<unsigned char>(s_[j]);\n\
    \            if (c != v) return v < c ? -1 : 1;\n            if (++j == s_.size())\
    \ j = 0;\n        }\n        return 0;\n    }\npublic:\n    explicit CyclicSubstringIndex(std::string_view\
    \ s) {\n        if (s.size() > std::size_t((std::numeric_limits<int>::max() -\
    \ 1) / 2))\n            throw std::length_error(\"cyclic substring index too large\"\
    );\n        s_ = s;\n        const int n = int(s.size());\n        if (!n) return;\n\
    \        std::string doubled(s);\n        doubled.append(s);\n        const SuffixIndex\
    \ suffix(doubled);\n        order_.reserve(n);\n        classes_.resize(n);\n\
    \        for (int p : suffix.suffix_array()) if (p < n) order_.push_back(p);\n\
    \        for (int l = 0, cls = 0; l < n; ++cls) {\n            int r = l + 1;\n\
    \            while (r < n && suffix.lce(order_[l], order_[r]) >= n) ++r;\n   \
    \         for (int i = l; i < r; ++i) classes_[order_[i]] = cls;\n           \
    \ std::sort(order_.begin() + l, order_.begin() + r);\n            l = r;\n   \
    \     }\n    }\n    std::size_t size() const { return s_.size(); }\n    std::span<const\
    \ int> rotation_order() const { return order_; }\n    int compare_rotations(int\
    \ i, int j) const {\n        const int a = classes_.at(i), b = classes_.at(j);\n\
    \        return (a > b) - (a < b);\n    }\n    std::pair<std::size_t, std::size_t>\
    \ interval(std::string_view p) const {\n        const std::size_t n = size();\n\
    \        if (!n) return {0, 0};\n        for (std::size_t i = n; i < p.size();\
    \ ++i)\n            if (p[i] != p[i - n]) return {0, 0};\n        p = p.substr(0,\
    \ n);\n        const auto l = std::lower_bound(order_.begin(), order_.end(), p,\n\
    \            [&](int i, std::string_view q) { return compare_prefix(i, q) < 0;\
    \ });\n        const auto r = std::upper_bound(l, order_.end(), p,\n         \
    \   [&](std::string_view q, int i) { return compare_prefix(i, q) > 0; });\n  \
    \      return {static_cast<std::size_t>(l - order_.begin()), static_cast<std::size_t>(r\
    \ - order_.begin())};\n    }\n    std::span<const int> occurrences(std::string_view\
    \ p) const {\n        const auto [l, r] = interval(p);\n        return rotation_order().subspan(l,\
    \ r - l);\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/string/LzwCompression.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/string/LzwCompression.hpp.html\n\
    #line 11 \"daily/string/LzwCompression.hpp\"\n#include <unordered_map>\n#line\
    \ 13 \"daily/string/LzwCompression.hpp\"\n\nnamespace eez::daily {\n\n// Codes\
    \ are integers, not a GIF/TIFF bitstream. The dictionary stops growing at limit.\n\
    inline std::vector<std::uint32_t> lzw_encode(std::string_view text, std::uint32_t\
    \ limit = 65536) {\n    if (limit < 256) throw std::invalid_argument(\"LZW limit\
    \ is below byte alphabet\");\n    std::vector<std::uint32_t> out;\n    if (text.empty())\
    \ return out;\n    std::unordered_map<std::uint64_t, std::uint32_t> transitions;\n\
    \    std::uint32_t code = static_cast<unsigned char>(text.front()), next = 256;\n\
    \    for (std::size_t i = 1; i < text.size(); ++i) {\n        const auto c = static_cast<unsigned\
    \ char>(text[i]);\n        const auto key = (std::uint64_t(code) << 8) | c;\n\
    \        if (const auto it = transitions.find(key); it != transitions.end()) code\
    \ = it->second;\n        else {\n            out.push_back(code);\n          \
    \  if (next < limit) transitions.emplace(key, next++);\n            code = c;\n\
    \        }\n    }\n    out.push_back(code);\n    return out;\n}\n\ninline std::optional<std::string>\
    \ lzw_decode(std::span<const std::uint32_t> codes,\n    std::uint32_t limit =\
    \ 65536, std::size_t max_output = std::numeric_limits<std::size_t>::max()) {\n\
    \    if (limit < 256) throw std::invalid_argument(\"LZW limit is below byte alphabet\"\
    );\n    if (codes.empty()) return std::string{};\n    if (codes.front() >= 256)\
    \ return std::nullopt;\n    struct Entry { std::uint32_t parent; unsigned char\
    \ tail, first; std::size_t length; };\n    std::vector<Entry> dict;\n    std::string\
    \ out;\n    const auto emit = [&](std::uint32_t code) {\n        const auto len\
    \ = code < 256 ? 1 : dict[code - 256].length;\n        if (len > max_output -\
    \ out.size() || len > out.max_size() - out.size()) return false;\n        const\
    \ auto start = out.size();\n        out.resize(start + len);\n        auto at\
    \ = out.size();\n        while (code >= 256) {\n            const auto& node =\
    \ dict[code - 256];\n            out[--at] = static_cast<char>(node.tail);\n \
    \           code = node.parent;\n        }\n        out[--at] = static_cast<char>(code);\n\
    \        return true;\n    };\n    auto prev = codes.front();\n    if (!emit(prev))\
    \ return std::nullopt;\n    for (const auto code : codes.subspan(1)) {\n     \
    \   const auto next = 256 + dict.size();\n        if (code > next || (code ==\
    \ next && next == limit)) return std::nullopt;\n        const auto first = [&](std::uint32_t\
    \ k) {\n            return k < 256 ? static_cast<unsigned char>(k) : dict[k -\
    \ 256].first;\n        };\n        if (next < limit) {\n            const auto\
    \ size = prev < 256 ? 1 : dict[prev - 256].length;\n            dict.push_back({prev,\
    \ first(code == next ? prev : code), first(prev), size + 1});\n        }\n   \
    \     if (!emit(code)) return std::nullopt;\n        prev = code;\n    }\n   \
    \ return out;\n}\n\n} // namespace eez::daily\n#line 8 \"tests/daily_text_arithmetic_and_cyclic.cpp\"\
    \n#include <cassert>\n#line 12 \"tests/daily_text_arithmetic_and_cyclic.cpp\"\n\
    #include <map>\n#line 15 \"tests/daily_text_arithmetic_and_cyclic.cpp\"\n#include\
    \ <random>\n#line 20 \"tests/daily_text_arithmetic_and_cyclic.cpp\"\nusing namespace\
    \ eez::daily;\n\nstatic std::string word(std::mt19937& g, unsigned n, unsigned\
    \ d, unsigned offset = 0) {\n    std::string s(n, char(offset));\n    for (auto&\
    \ c : s) c = char(offset + g() % d);\n    return s;\n}\n\nstruct RecursiveParser\
    \ {\n    using K = ArithmeticTokenKind;\n    std::string_view t;\n    std::size_t\
    \ i = 0;\n    std::vector<ArithmeticToken> answer;\n    bool ok = true;\n    char\
    \ peek() { while (i < t.size() && t[i] == ' ') ++i; return i < t.size() ? t[i]\
    \ : '\\0'; }\n    void product() {\n        prefix();\n        while (ok) {\n\
    \            const char c = peek();\n            if (c != '*' && c != '/' && c\
    \ != '%') return;\n            const auto j = i++;\n            prefix();\n  \
    \          answer.push_back({c == '*' ? K::multiply : c == '/' ? K::divide : K::remainder,\
    \ j, j + 1});\n        }\n    }\n    void expr() {\n        product();\n     \
    \   while (ok) {\n            const char c = peek();\n            if (c != '+'\
    \ && c != '-') return;\n            const auto j = i++;\n            product();\n\
    \            answer.push_back({c == '+' ? K::add : K::subtract, j, j + 1});\n\
    \        }\n    }\n    void prefix() {\n        const char c = peek();\n     \
    \   if (c == '+' || c == '-') {\n            const auto j = i++;\n           \
    \ prefix();\n            answer.push_back({c == '-' ? K::negative : K::positive,\
    \ j, j + 1});\n        } else power();\n    }\n    void power() {\n        primary();\n\
    \        if (!ok || peek() != '^') return;\n        const auto j = i++;\n    \
    \    prefix();\n        answer.push_back({K::power, j, j + 1});\n    }\n    void\
    \ primary() {\n        const char c = peek();\n        if (c == '(') {\n     \
    \       ++i;\n            expr();\n            if (peek() == ')') ++i;\n     \
    \       else ok = false;\n            return;\n        }\n        const auto digit\
    \ = [](char x) { return x >= '0' && x <= '9'; };\n        const auto letter =\
    \ [](char x) { return x == '_' || (x >= 'a' && x <= 'z') || (x >= 'A' && x <=\
    \ 'Z'); };\n        if (!digit(c) && !letter(c)) { ok = false; return; }\n   \
    \     const auto j = i++;\n        while (i < t.size() && (digit(t[i]) || (letter(c)\
    \ && letter(t[i])))) ++i;\n        answer.push_back({digit(c) ? K::integer : K::identifier,\
    \ j, i});\n    }\n};\nstatic std::string make_expression(std::mt19937& g, int\
    \ dep) {\n    if (!dep) return g() % 2 ? \"a_31\" : \"123\";\n    const auto type\
    \ = g() % 4;\n    if (type == 0) return \"(\" + make_expression(g, dep - 1) +\
    \ \")\";\n    if (type == 1) return \"-\" + make_expression(g, dep - 1);\n   \
    \ const std::string_view ops = \"+-*/%^\";\n    return make_expression(g, dep\
    \ - 1) + \" \" + ops[g() % ops.size()] + \" \" + make_expression(g, dep - 1);\n\
    }\n\nstatic std::vector<std::uint32_t> simple_lzw(const std::string& s, std::uint32_t\
    \ limit) {\n    std::map<std::string, std::uint32_t> code;\n    for (unsigned\
    \ c = 0; c < 256; ++c) code[std::string(1, char(c))] = c;\n    std::vector<std::uint32_t>\
    \ out;\n    for (std::size_t i = 0; i < s.size();) {\n        auto j = i + 1;\n\
    \        while (j < s.size() && code.contains(s.substr(i, j + 1 - i))) ++j;\n\
    \        out.push_back(code.at(s.substr(i, j - i)));\n        if (j < s.size()\
    \ && code.size() < limit) code.emplace(s.substr(i, j + 1 - i), code.size());\n\
    \        i = j;\n    }\n    return out;\n}\n\nint main() {\n    std::mt19937 g(872223);\n\
    \    for (int t = 0; t < 5500; ++t) {\n        const auto s = word(g, g() % 48,\
    \ 1 + g() % 8, t % 2 ? 230 : 0);\n        const CyclicSubstringIndex index(s);\n\
    \        std::vector<std::string> rot(s.size());\n        for (std::size_t i =\
    \ 0; i < s.size(); ++i) rot[i] = s.substr(i) + s.substr(0, i);\n        std::vector<int>\
    \ order(s.size());\n        std::iota(order.begin(), order.end(), 0);\n      \
    \  std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return rot[a]\
    \ < rot[b]; });\n        assert(std::equal(order.begin(), order.end(), index.rotation_order().begin()));\n\
    \        for (std::size_t i = 1; i < s.size(); ++i) {\n            const int a\
    \ = order[i - 1], b = order[i];\n            assert(index.compare_rotations(a,\
    \ b) == (rot[a] == rot[b] ? 0 : -1));\n        }\n        for (int rep = 0; rep\
    \ < 20; ++rep) {\n            auto p = word(g, g() % 145, 5, t % 2 ? 230 : 0);\n\
    \            for (std::size_t start = s.empty() ? 0 : g() % s.size(), i = 0; !s.empty()\
    \ && rep % 2 && i < p.size(); ++i)\n                p[i] = s[(start + i) % s.size()];\n\
    \            std::vector<int> hits;\n            for (int i : order) {\n     \
    \           bool good = true;\n                for (std::size_t j = 0; j < p.size();\
    \ ++j) if (p[j] != s[(i + j) % s.size()]) { good = false; break; }\n         \
    \       if (good) hits.push_back(i);\n            }\n            const auto got\
    \ = index.occurrences(p);\n            assert(std::equal(got.begin(), got.end(),\
    \ hits.begin(), hits.end()));\n        }\n    }\n    for (unsigned n = 0; n <=\
    \ 9; ++n) {\n        const BalancedParenthesesRank index(n);\n        std::vector<std::string>\
    \ valid;\n        for (unsigned m = 0; m < (1u << (2 * n)); ++m) {\n         \
    \   std::string s(2 * n, '(');\n            int bal = 0;\n            bool nonnegative\
    \ = true;\n            for (unsigned j = 0; j < 2 * n; ++j) {\n              \
    \  if (m >> (2 * n - j - 1) & 1) s[j] = ')';\n                bal += s[j] == '('\
    \ ? 1 : -1;\n                if (bal < 0) nonnegative = false;\n            }\n\
    \            if (nonnegative && !bal) valid.push_back(s);\n            else assert(!index.rank(s));\n\
    \        }\n        assert(index.count().value == valid.size() && !index.kth(valid.size()));\n\
    \        for (std::size_t k = 0; k < valid.size(); ++k) {\n            const auto\
    \ r = index.rank(valid[k]);\n            assert(r && r->value == k && !r->overflow\
    \ && index.kth(k) == valid[k]);\n            if (k % 17) continue;\n         \
    \   const auto p = valid[k].substr(0, g() % (valid[k].size() + 1));\n        \
    \    std::vector<std::string> filtered;\n            for (const auto& s : valid)\
    \ if (s.starts_with(p)) filtered.push_back(s);\n            assert(index.count(p).value\
    \ == filtered.size());\n            if (!filtered.empty()) {\n               \
    \ const auto q = g() % filtered.size();\n                assert(index.kth(q, p)\
    \ == filtered[q]);\n            }\n        }\n    }\n    {\n        // C_36 fits,\
    \ C_37 exceeds 64 bits.\n        const BalancedParenthesesRank a(36), b(38);\n\
    \        assert(a.count().value == 11959798385860453492ULL);\n        assert(!a.count().overflow\
    \ && b.count().overflow);\n        const auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        const auto s = b.kth(max);\n        assert(s && b.rank(*s) == (BalancedParenthesesRank::Count{max,\
    \ false}));\n        assert(!b.kth(0, \")\") && !b.rank(std::string(76, ')')));\n\
    \        std::string lex_last;\n        for(int i=0;i<38;++i)lex_last += \"()\"\
    ;\n        const auto last = b.rank(lex_last);\n        assert(last && last->overflow);\n\
    \    }\n    for (int t = 0; t < 13000; ++t) {\n        std::string s;\n      \
    \  if (t % 2) s = make_expression(g, 1 + g() % 6);\n        else {\n         \
    \   static const std::string alphabet = \"()^+%*/- a0_!^\";\n            for (unsigned\
    \ n = g() % 65, i = 0; i < n; ++i) s += alphabet[g() % alphabet.size()];\n   \
    \     }\n        RecursiveParser ref{s, 0, {}, true};\n        ref.expr();\n \
    \       const bool ok = ref.ok && ref.peek() == '\\0';\n        const auto out\
    \ = parse_arithmetic_expression(s);\n        assert(ok == !out.error_at.has_value());\n\
    \        if (ok) {\n            assert(out.postfix.size() == ref.answer.size());\n\
    \            for (std::size_t i = 0; i < out.postfix.size(); ++i) {\n        \
    \        const auto a = out.postfix[i], b = ref.answer[i];\n                assert(a.kind\
    \ == b.kind && a.begin == b.begin && a.end == b.end);\n            }\n       \
    \ } else assert(out.postfix.empty() && *out.error_at <= s.size());\n    }\n  \
    \  for (int t = 0; t < 3500; ++t) {\n        const auto s = word(g, g() % 110,\
    \ 1 + g() % 9, t % 2 ? 243 : 0);\n        const auto limit = 256u + g() % 70;\n\
    \        const auto codes = lzw_encode(s, limit);\n        assert(codes == simple_lzw(s,\
    \ limit));\n        assert(lzw_decode(codes, limit) == s);\n        if (!s.empty())\
    \ assert(!lzw_decode(codes, limit, s.size() - 1));\n    }\n    {\n        assert(!lzw_decode(std::vector<std::uint32_t>{256}));\n\
    \        assert(!lzw_decode(std::vector<std::uint32_t>{99, 257}));\n        assert(!lzw_decode(std::vector<std::uint32_t>{99,\
    \ 256}, 256));\n        assert(lzw_decode(std::vector<std::uint32_t>{99, 256})\
    \ == \"ccc\");\n        const std::string s(300000, char(255));\n        assert(lzw_decode(lzw_encode(s))\
    \ == s);\n        const std::string nested = std::string(170000, '(') + \"1\"\
    \ + std::string(170000, ')');\n        const auto parse = parse_arithmetic_expression(nested);\n\
    \        assert(!parse.error_at && parse.postfix.size() == 1);\n    }\n    for\
    \ (int t = 0; t < 14000; ++t) {\n        const auto p = word(g, g() % 50, 7, t\
    \ % 2 ? 248 : 0);\n        const auto s = word(g, g() % 95, 7, t % 2 ? 248 : 0);\n\
    \        std::vector<std::size_t> costs, hit;\n        const auto bound = g()\
    \ % 30;\n        for (std::size_t i = 0; i + p.size() <= s.size(); ++i) {\n  \
    \          std::array<int, 256> diff{};\n            for (std::size_t j = 0; j\
    \ < p.size(); ++j) {\n                ++diff[static_cast<unsigned char>(p[j])];\n\
    \                --diff[static_cast<unsigned char>(s[i + j])];\n            }\n\
    \            std::size_t need = 0;\n            for (const int a : diff) if (a\
    \ > 0) need += a;\n            costs.push_back(need);\n            if (need <=\
    \ bound) hit.push_back(i);\n        }\n        const AnagramMatching index(p);\n\
    \        assert(index.replacement_costs(s) == costs && index.occurrences(s, bound)\
    \ == hit);\n    }\n}\n"
  code: "#include \"../daily/string/AnagramMatching.hpp\"\n#include \"../daily/string/ArithmeticExpressionParser.hpp\"\
    \n#include \"../daily/string/BalancedParenthesesRank.hpp\"\n#include \"../daily/string/CyclicSubstringIndex.hpp\"\
    \n#include \"../daily/string/LzwCompression.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <random>\n#include <string>\n#include <string_view>\n#include <utility>\n#include\
    \ <vector>\nusing namespace eez::daily;\n\nstatic std::string word(std::mt19937&\
    \ g, unsigned n, unsigned d, unsigned offset = 0) {\n    std::string s(n, char(offset));\n\
    \    for (auto& c : s) c = char(offset + g() % d);\n    return s;\n}\n\nstruct\
    \ RecursiveParser {\n    using K = ArithmeticTokenKind;\n    std::string_view\
    \ t;\n    std::size_t i = 0;\n    std::vector<ArithmeticToken> answer;\n    bool\
    \ ok = true;\n    char peek() { while (i < t.size() && t[i] == ' ') ++i; return\
    \ i < t.size() ? t[i] : '\\0'; }\n    void product() {\n        prefix();\n  \
    \      while (ok) {\n            const char c = peek();\n            if (c !=\
    \ '*' && c != '/' && c != '%') return;\n            const auto j = i++;\n    \
    \        prefix();\n            answer.push_back({c == '*' ? K::multiply : c ==\
    \ '/' ? K::divide : K::remainder, j, j + 1});\n        }\n    }\n    void expr()\
    \ {\n        product();\n        while (ok) {\n            const char c = peek();\n\
    \            if (c != '+' && c != '-') return;\n            const auto j = i++;\n\
    \            product();\n            answer.push_back({c == '+' ? K::add : K::subtract,\
    \ j, j + 1});\n        }\n    }\n    void prefix() {\n        const char c = peek();\n\
    \        if (c == '+' || c == '-') {\n            const auto j = i++;\n      \
    \      prefix();\n            answer.push_back({c == '-' ? K::negative : K::positive,\
    \ j, j + 1});\n        } else power();\n    }\n    void power() {\n        primary();\n\
    \        if (!ok || peek() != '^') return;\n        const auto j = i++;\n    \
    \    prefix();\n        answer.push_back({K::power, j, j + 1});\n    }\n    void\
    \ primary() {\n        const char c = peek();\n        if (c == '(') {\n     \
    \       ++i;\n            expr();\n            if (peek() == ')') ++i;\n     \
    \       else ok = false;\n            return;\n        }\n        const auto digit\
    \ = [](char x) { return x >= '0' && x <= '9'; };\n        const auto letter =\
    \ [](char x) { return x == '_' || (x >= 'a' && x <= 'z') || (x >= 'A' && x <=\
    \ 'Z'); };\n        if (!digit(c) && !letter(c)) { ok = false; return; }\n   \
    \     const auto j = i++;\n        while (i < t.size() && (digit(t[i]) || (letter(c)\
    \ && letter(t[i])))) ++i;\n        answer.push_back({digit(c) ? K::integer : K::identifier,\
    \ j, i});\n    }\n};\nstatic std::string make_expression(std::mt19937& g, int\
    \ dep) {\n    if (!dep) return g() % 2 ? \"a_31\" : \"123\";\n    const auto type\
    \ = g() % 4;\n    if (type == 0) return \"(\" + make_expression(g, dep - 1) +\
    \ \")\";\n    if (type == 1) return \"-\" + make_expression(g, dep - 1);\n   \
    \ const std::string_view ops = \"+-*/%^\";\n    return make_expression(g, dep\
    \ - 1) + \" \" + ops[g() % ops.size()] + \" \" + make_expression(g, dep - 1);\n\
    }\n\nstatic std::vector<std::uint32_t> simple_lzw(const std::string& s, std::uint32_t\
    \ limit) {\n    std::map<std::string, std::uint32_t> code;\n    for (unsigned\
    \ c = 0; c < 256; ++c) code[std::string(1, char(c))] = c;\n    std::vector<std::uint32_t>\
    \ out;\n    for (std::size_t i = 0; i < s.size();) {\n        auto j = i + 1;\n\
    \        while (j < s.size() && code.contains(s.substr(i, j + 1 - i))) ++j;\n\
    \        out.push_back(code.at(s.substr(i, j - i)));\n        if (j < s.size()\
    \ && code.size() < limit) code.emplace(s.substr(i, j + 1 - i), code.size());\n\
    \        i = j;\n    }\n    return out;\n}\n\nint main() {\n    std::mt19937 g(872223);\n\
    \    for (int t = 0; t < 5500; ++t) {\n        const auto s = word(g, g() % 48,\
    \ 1 + g() % 8, t % 2 ? 230 : 0);\n        const CyclicSubstringIndex index(s);\n\
    \        std::vector<std::string> rot(s.size());\n        for (std::size_t i =\
    \ 0; i < s.size(); ++i) rot[i] = s.substr(i) + s.substr(0, i);\n        std::vector<int>\
    \ order(s.size());\n        std::iota(order.begin(), order.end(), 0);\n      \
    \  std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return rot[a]\
    \ < rot[b]; });\n        assert(std::equal(order.begin(), order.end(), index.rotation_order().begin()));\n\
    \        for (std::size_t i = 1; i < s.size(); ++i) {\n            const int a\
    \ = order[i - 1], b = order[i];\n            assert(index.compare_rotations(a,\
    \ b) == (rot[a] == rot[b] ? 0 : -1));\n        }\n        for (int rep = 0; rep\
    \ < 20; ++rep) {\n            auto p = word(g, g() % 145, 5, t % 2 ? 230 : 0);\n\
    \            for (std::size_t start = s.empty() ? 0 : g() % s.size(), i = 0; !s.empty()\
    \ && rep % 2 && i < p.size(); ++i)\n                p[i] = s[(start + i) % s.size()];\n\
    \            std::vector<int> hits;\n            for (int i : order) {\n     \
    \           bool good = true;\n                for (std::size_t j = 0; j < p.size();\
    \ ++j) if (p[j] != s[(i + j) % s.size()]) { good = false; break; }\n         \
    \       if (good) hits.push_back(i);\n            }\n            const auto got\
    \ = index.occurrences(p);\n            assert(std::equal(got.begin(), got.end(),\
    \ hits.begin(), hits.end()));\n        }\n    }\n    for (unsigned n = 0; n <=\
    \ 9; ++n) {\n        const BalancedParenthesesRank index(n);\n        std::vector<std::string>\
    \ valid;\n        for (unsigned m = 0; m < (1u << (2 * n)); ++m) {\n         \
    \   std::string s(2 * n, '(');\n            int bal = 0;\n            bool nonnegative\
    \ = true;\n            for (unsigned j = 0; j < 2 * n; ++j) {\n              \
    \  if (m >> (2 * n - j - 1) & 1) s[j] = ')';\n                bal += s[j] == '('\
    \ ? 1 : -1;\n                if (bal < 0) nonnegative = false;\n            }\n\
    \            if (nonnegative && !bal) valid.push_back(s);\n            else assert(!index.rank(s));\n\
    \        }\n        assert(index.count().value == valid.size() && !index.kth(valid.size()));\n\
    \        for (std::size_t k = 0; k < valid.size(); ++k) {\n            const auto\
    \ r = index.rank(valid[k]);\n            assert(r && r->value == k && !r->overflow\
    \ && index.kth(k) == valid[k]);\n            if (k % 17) continue;\n         \
    \   const auto p = valid[k].substr(0, g() % (valid[k].size() + 1));\n        \
    \    std::vector<std::string> filtered;\n            for (const auto& s : valid)\
    \ if (s.starts_with(p)) filtered.push_back(s);\n            assert(index.count(p).value\
    \ == filtered.size());\n            if (!filtered.empty()) {\n               \
    \ const auto q = g() % filtered.size();\n                assert(index.kth(q, p)\
    \ == filtered[q]);\n            }\n        }\n    }\n    {\n        // C_36 fits,\
    \ C_37 exceeds 64 bits.\n        const BalancedParenthesesRank a(36), b(38);\n\
    \        assert(a.count().value == 11959798385860453492ULL);\n        assert(!a.count().overflow\
    \ && b.count().overflow);\n        const auto max = std::numeric_limits<std::uint64_t>::max();\n\
    \        const auto s = b.kth(max);\n        assert(s && b.rank(*s) == (BalancedParenthesesRank::Count{max,\
    \ false}));\n        assert(!b.kth(0, \")\") && !b.rank(std::string(76, ')')));\n\
    \        std::string lex_last;\n        for(int i=0;i<38;++i)lex_last += \"()\"\
    ;\n        const auto last = b.rank(lex_last);\n        assert(last && last->overflow);\n\
    \    }\n    for (int t = 0; t < 13000; ++t) {\n        std::string s;\n      \
    \  if (t % 2) s = make_expression(g, 1 + g() % 6);\n        else {\n         \
    \   static const std::string alphabet = \"()^+%*/- a0_!^\";\n            for (unsigned\
    \ n = g() % 65, i = 0; i < n; ++i) s += alphabet[g() % alphabet.size()];\n   \
    \     }\n        RecursiveParser ref{s, 0, {}, true};\n        ref.expr();\n \
    \       const bool ok = ref.ok && ref.peek() == '\\0';\n        const auto out\
    \ = parse_arithmetic_expression(s);\n        assert(ok == !out.error_at.has_value());\n\
    \        if (ok) {\n            assert(out.postfix.size() == ref.answer.size());\n\
    \            for (std::size_t i = 0; i < out.postfix.size(); ++i) {\n        \
    \        const auto a = out.postfix[i], b = ref.answer[i];\n                assert(a.kind\
    \ == b.kind && a.begin == b.begin && a.end == b.end);\n            }\n       \
    \ } else assert(out.postfix.empty() && *out.error_at <= s.size());\n    }\n  \
    \  for (int t = 0; t < 3500; ++t) {\n        const auto s = word(g, g() % 110,\
    \ 1 + g() % 9, t % 2 ? 243 : 0);\n        const auto limit = 256u + g() % 70;\n\
    \        const auto codes = lzw_encode(s, limit);\n        assert(codes == simple_lzw(s,\
    \ limit));\n        assert(lzw_decode(codes, limit) == s);\n        if (!s.empty())\
    \ assert(!lzw_decode(codes, limit, s.size() - 1));\n    }\n    {\n        assert(!lzw_decode(std::vector<std::uint32_t>{256}));\n\
    \        assert(!lzw_decode(std::vector<std::uint32_t>{99, 257}));\n        assert(!lzw_decode(std::vector<std::uint32_t>{99,\
    \ 256}, 256));\n        assert(lzw_decode(std::vector<std::uint32_t>{99, 256})\
    \ == \"ccc\");\n        const std::string s(300000, char(255));\n        assert(lzw_decode(lzw_encode(s))\
    \ == s);\n        const std::string nested = std::string(170000, '(') + \"1\"\
    \ + std::string(170000, ')');\n        const auto parse = parse_arithmetic_expression(nested);\n\
    \        assert(!parse.error_at && parse.postfix.size() == 1);\n    }\n    for\
    \ (int t = 0; t < 14000; ++t) {\n        const auto p = word(g, g() % 50, 7, t\
    \ % 2 ? 248 : 0);\n        const auto s = word(g, g() % 95, 7, t % 2 ? 248 : 0);\n\
    \        std::vector<std::size_t> costs, hit;\n        const auto bound = g()\
    \ % 30;\n        for (std::size_t i = 0; i + p.size() <= s.size(); ++i) {\n  \
    \          std::array<int, 256> diff{};\n            for (std::size_t j = 0; j\
    \ < p.size(); ++j) {\n                ++diff[static_cast<unsigned char>(p[j])];\n\
    \                --diff[static_cast<unsigned char>(s[i + j])];\n            }\n\
    \            std::size_t need = 0;\n            for (const int a : diff) if (a\
    \ > 0) need += a;\n            costs.push_back(need);\n            if (need <=\
    \ bound) hit.push_back(i);\n        }\n        const AnagramMatching index(p);\n\
    \        assert(index.replacement_costs(s) == costs && index.occurrences(s, bound)\
    \ == hit);\n    }\n}\n"
  dependsOn:
  - daily/string/AnagramMatching.hpp
  - daily/string/ArithmeticExpressionParser.hpp
  - daily/string/BalancedParenthesesRank.hpp
  - daily/string/CyclicSubstringIndex.hpp
  - daily/string/SuffixIndex.hpp
  - daily/string/LzwCompression.hpp
  isVerificationFile: false
  path: tests/daily_text_arithmetic_and_cyclic.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_text_arithmetic_and_cyclic.cpp
layout: document
redirect_from:
- /library/tests/daily_text_arithmetic_and_cyclic.cpp
- /library/tests/daily_text_arithmetic_and_cyclic.cpp.html
title: tests/daily_text_arithmetic_and_cyclic.cpp
---

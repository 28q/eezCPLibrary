#include "../../daily/geometry/BoundedLinearProgram2.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

static void print(__int128_t n) {
    if (n < 0) { std::cout << '-'; n = -n; }
    char digits[40];
    int size = 0;
    do { digits[size++] = '0' + n % 10; n /= 10; } while (n);
    while (size) std::cout << digits[--size];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using namespace eez::daily;
    int count;
    if (!(std::cin >> count)) return 0;
    while (count--) {
        int n;
        LinearBox2 box;
        std::int64_t cx, cy;
        std::uint64_t seed;
        std::cin >> n >> box.xl >> box.xr >> box.yl >> box.yr >> cx >> cy >> seed;
        std::vector<LinearInequality2> constraints(n);
        for (auto& c : constraints) std::cin >> c.a >> c.b >> c.h;
        try {
            const auto result = bounded_linear_program_2(box, constraints, cx, cy, seed);
            if (result.point) {
                std::cout << "yes ";
                print(result.point->x); std::cout << ' ';
                print(result.point->y); std::cout << ' ';
                print(result.point->denominator); std::cout << ' ';
            } else std::cout << "no ";
            std::cout << result.certificate.size();
            for (auto id : result.certificate) std::cout << ' ' << id;
            std::cout << '\n';
        } catch (const std::invalid_argument&) {
            std::cout << "invalid\n";
        } catch (const std::out_of_range&) {
            std::cout << "invalid\n";
        }
    }
}

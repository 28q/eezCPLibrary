#include "../daily/algorithm/VacantRectangleSizeInventory.hpp"
#include "../daily/algorithm/FenceClearRectangle.hpp"
#include "../daily/algorithm/BlockedRoomLampSight.hpp"
#include "../daily/algorithm/ThawingSwanMeeting.hpp"
#include "../daily/algorithm/AirPurifierDustSteps.hpp"
#include "../daily/algorithm/LadderIdentityRepairs.hpp"
#include "../daily/algorithm/RotatingDiscErasure.hpp"
#include <iostream>
using namespace eez::daily::board;
namespace {
int read() {
  int v;
  std::cin >> v;
  return v;
}
Bits strings(int h) {
  Bits g(h);
  for (auto &s : g) {
    std::cin >> s;
  }
  return g;
}
Matrix board(int h, int w) {
  Matrix a(h, std::vector<std::int32_t>(w));
  for (auto &row : a) {
    for (auto &v : row) {
      v = read();
    }
  }
  return a;
}
} // namespace
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  std::string s = argv[1];
  int h = read(), w = read();
  if (s == "cses1148" || s == "fort") {
    auto g = strings(h);
    for (auto &row : g) {
      for (char &c : row) {
        c = c == '.' ? '0' : '1';
      }
    }
    if (s == "cses1148") {
      for (const auto &row : vacant_rectangle_size_inventory(g)) {
        for (auto x : row) {
          std::cout << x << ' ';
        }
      }
    } else {
      auto a = fence_clear_rectangle(g);
      std::cout << (a ? a->area : 0);
    }
  } else if (s == "abc129_d") {
    std::cout << blocked_room_lamp_sight(strings(h)).gain;
  } else if (s == "abc182_e") {
    int n = read(), m = read();
    Bits g(h, std::string(w, '.'));
    while (n--) {
      int r = read() - 1, c = read() - 1;
      g[r][c] = 'L';
    }
    while (m--) {
      int r = read() - 1, c = read() - 1;
      g[r][c] = '#';
    }
    auto p = blocked_room_lamp_sight(g);
    int count = 0;
    for (auto &row : p.lit) {
      count += int(std::count(row.begin(), row.end(), '1'));
    }
    std::cout << count;
  } else if (s == "boj3197") {
    auto g = strings(h);
    std::vector<Cell> swans;
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (g[i][j] == 'L') {
          swans.push_back({i, j});
        }
        g[i][j] = g[i][j] == 'X' ? '1' : '0';
      }
    }
    std::cout << thawing_swan_meeting(g, swans[0], swans[1]);
  } else if (s == "boj17144") {
    int t = read();
    auto a = board(h, w);
    int f = -1;
    for (int i = 0; i < h; ++i) {
      if (a[i][0] == -1) {
        if (f < 0) {
          f = i;
        }
        a[i][0] = 0;
      }
    }
    std::int64_t sum = 0;
    for (auto &row : air_purifier_dust_steps(a, f, t)) {
      for (auto v : row) {
        sum += v;
      }
    }
    std::cout << sum;
  } else if (s == "boj15684") {
    int height = read(), tracks = h, bar = w;
    Bits g(height, std::string(tracks - 1, '0'));
    while (bar--) {
      int r = read() - 1, c = read() - 1;
      g[r][c] = '1';
    }
    auto p = ladder_identity_repairs(g);
    std::cout << (p ? int(p->size()) : -1);
  } else if (s == "boj17822") {
    int t = read();
    auto a = board(h, w);
    std::vector<std::pair<int, std::int64_t>> ops;
    while (t--) {
      int x = read(), d = read(), k = read();
      ops.push_back({x, d ? -k : k});
    }
    std::int64_t sum = 0;
    for (auto &row : rotating_disc_erasure(a, ops)) {
      for (auto v : row) {
        sum += v;
      }
    }
    std::cout << sum;
  } else {
    return 2;
  }
}

#include <algorithm>
#include <iostream>
#include <vector>

struct SegmentTree {
  std::vector<long long> tree;
  std::vector<int> cnt;
  std::vector<int> crd;
  int n;

  SegmentTree(const std::vector<int>& y_crd) {
    crd = y_crd;
    n = static_cast<int>(crd.size()) - 1;
    tree.resize(4 * n);
    cnt.resize(4 * n);
  }

  void Update(int v, int l, int r, int ql, int qr, int x) {
    if (r < ql || l > qr) {
      return;
    }
    if (ql <= l && r <= qr) {
      cnt[v] += x;
    } else {
      int mid = (l + r) / 2;
      Update(2 * v, l, mid, ql, qr, x);
      Update(2 * v + 1, mid + 1, r, ql, qr, x);
    }
    if (cnt[v] > 0) {
      tree[v] = crd[r + 1] - crd[l];
    } else if (l == r) {
      tree[v] = 0;
    } else {
      tree[v] = tree[2 * v] + tree[2 * v + 1];
    }
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);
  int n;
  std::cin >> n;
  std::vector<int> y_crd;
  std::vector<std::vector<int>> event;
  for (int i = 0; i < n; ++i) {
    int x1;
    int y1;
    int x2;
    int y2;
    std::cin >> x1 >> y1 >> x2 >> y2;
    if (x1 == x2 || y1 == y2) {
      continue;
    }
    y_crd.push_back(y1);
    y_crd.push_back(y2);
    event.push_back({x1, y1, y2, 0});
    event.push_back({x2, y1, y2, 1});
  }
  if (event.empty()) {
    std::cout << 0 << '\n';
    return 0;
  }
  std::sort(y_crd.begin(), y_crd.end());
  std::vector<int> new_crd;
  for (int i = 0; i < static_cast<int>(y_crd.size()); ++i) {
    if (i == 0 || y_crd[i] != y_crd[i - 1]) {
      new_crd.push_back(y_crd[i]);
    }
  }
  y_crd = new_crd;
  std::sort(event.begin(), event.end());
  SegmentTree tree(y_crd);
  long long ans = 0;
  int prev_x = event[0][0];
  int m = static_cast<int>(y_crd.size());
  for (int i = 0; i < static_cast<int>(event.size()); ++i) {
    int x = event[i][0];
    ans += (static_cast<long long>(x) - prev_x) * tree.tree[1];
    int left = static_cast<int>(
        std::lower_bound(y_crd.begin(), y_crd.end(), event[i][1]) -
        y_crd.begin());
    int right = static_cast<int>(
        std::lower_bound(y_crd.begin(), y_crd.end(), event[i][2]) -
        y_crd.begin());
    int d = 1;
    if (event[i][3] == 1) {
      d = -1;
    }
    tree.Update(1, 0, m - 2, left, right - 1, d);
    prev_x = x;
  }
  std::cout << ans << '\n';
  return 0;
}

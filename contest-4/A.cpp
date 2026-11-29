#include <algorithm>
#include <iostream>
#include <vector>

struct Element {
  long long value;
  int index;
};

struct TwoMin {
  Element first;
  Element second;
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  std::vector<long long> a(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
  }

  std::vector<int> logs(n + 1);
  for (int i = 2; i <= n; ++i) {
    logs[i] = logs[i / 2] + 1;
  }

  int max_log = logs[n];

  std::vector<std::vector<TwoMin>> st(max_log, std::vector<TwoMin>(n));

  for (int i = 0; i < n - 1; ++i) {
    Element a1 = {a[i], i};
    Element a2 = {a[i + 1], i + 1};

    if (a1.value <= a2.value) {
      st[0][i] = {a1, a2};
    } else {
      st[0][i] = {a2, a1};
    }
  }

  for (int k = 1; k < max_log; ++k) {
    int len = 1 << (k + 1);
    int half = len / 2;

    for (int i = 0; i + len <= n; ++i) {
      std::vector<Element> v = {st[k - 1][i].first, st[k - 1][i].second,
                                st[k - 1][i + half].first,
                                st[k - 1][i + half].second};

      std::sort(v.begin(), v.end(), [](Element first, Element second) {
        return first.value < second.value;
      });

      st[k][i] = {v[0], v[1]};
    }
  }

  for (int i = 0; i < q; ++i) {
    int l;
    int r;
    std::cin >> l >> r;

    --l;
    --r;

    int len = r - l + 1;
    int k = logs[len] - 1;
    int block = 1 << (k + 1);

    std::vector<Element> v = {st[k][l].first, st[k][l].second,
                              st[k][r - block + 1].first,
                              st[k][r - block + 1].second};

    std::sort(v.begin(), v.end(), [](Element first, Element second) {
      return first.value < second.value;
    });

    Element first = v[0];
    Element second = v[1];

    for (int j = 1; j < 4; ++j) {
      if (v[j].index != first.index) {
        second = v[j];
        break;
      }
    }

    std::cout << second.value << '\n';
  }

  return 0;
}

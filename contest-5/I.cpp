#include <iostream>
#include <vector>

struct Pair {
  int first = 0;
  int second = 0;
};

struct Node {
  long long x = 0;
  unsigned int y = 0;
  int left = 0;
  int right = 0;
  int sz = 1;
  int id = 0;
  long long coins = 0;
  long long lazy = 0;
};

struct Treap {
  static constexpr int cShiftA = 13;
  static constexpr int cShiftB = 17;
  static constexpr int cShiftC = 5;

  std::vector<Node> tree;
  unsigned int rng = 1;
  int root = 0;

  Treap(int n) {
    tree.reserve(n + 1);
    tree.push_back(Node());
    tree[0].sz = 0;
    for (int i = 1; i <= n; ++i) {
      root = Merge(root, New(i));
    }
  }

  unsigned int Rand() {
    rng ^= rng << cShiftA;
    rng ^= rng >> cShiftB;
    rng ^= rng << cShiftC;
    return rng;
  }

  int New(int id) {
    int v = static_cast<int>(tree.size());
    tree.push_back({0, Rand(), 0, 0, 1, id, 0, 0});
    return v;
  }

  void Fix(int v) {
    tree[v].sz = 1 + tree[tree[v].left].sz + tree[tree[v].right].sz;
  }

  void Add(int v, long long x) {
    if (v == 0) {
      return;
    }
    tree[v].coins += x;
    tree[v].lazy += x;
  }

  void Push(int v) {
    if (tree[v].lazy == 0) {
      return;
    }
    Add(tree[v].left, tree[v].lazy);
    Add(tree[v].right, tree[v].lazy);
    tree[v].lazy = 0;
  }

  int Merge(int a, int b) {
    if (a == 0) {
      return b;
    }
    if (b == 0) {
      return a;
    }
    if (tree[a].y > tree[b].y) {
      Push(a);
      tree[a].right = Merge(tree[a].right, b);
      Fix(a);
      return a;
    }
    Push(b);
    tree[b].left = Merge(a, tree[b].left);
    Fix(b);
    return b;
  }

  Pair Split(int v, long long x, int id) {
    if (v == 0) {
      return {0, 0};
    }
    Push(v);
    if (tree[v].x < x || (tree[v].x == x && tree[v].id < id)) {
      Pair p = Split(tree[v].right, x, id);
      tree[v].right = p.first;
      Fix(v);
      return {v, p.second};
    }
    Pair p = Split(tree[v].left, x, id);
    tree[v].left = p.second;
    Fix(v);
    return {p.first, v};
  }

  int Count(int v, long long x) {
    int ans = 0;
    while (v != 0) {
      if (tree[v].x < x) {
        ans += tree[tree[v].left].sz + 1;
        v = tree[v].right;
      } else {
        v = tree[v].left;
      }
    }
    return ans;
  }

  void Round(int id, long long x) {
    if (x == 0) {
      return;
    }

    long long a = tree[id].x;
    long long b = a + x;

    Pair p = Split(root, a, id);
    Pair t = Split(p.second, a, id + 1);
    int v = t.first;
    root = Merge(p.first, t.second);

    int d = Count(root, a + 1) - Count(root, b + 1);
    if (d < 0) {
      d = -d;
    }
    tree[v].coins += d;

    long long l = a;
    long long r = b;
    if (l > r) {
      long long temp = l;
      l = r;
      r = temp;
    }

    Pair s = Split(root, l, 0);
    Pair u = Split(s.second, r, 0);
    Add(u.first, 1);
    root = Merge(Merge(s.first, u.first), u.second);

    tree[v].x = b;
    Pair z = Split(root, b, id);
    root = Merge(Merge(z.first, v), z.second);
  }

  void Flush(int v) {
    if (v == 0) {
      return;
    }
    Push(v);
    Flush(tree[v].left);
    Flush(tree[v].right);
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  Treap tree(n);

  for (int i = 0; i < q; ++i) {
    int a;
    long long p;
    std::cin >> a >> p;
    tree.Round(a, p);
  }

  tree.Flush(tree.root);
  for (int i = 1; i <= n; ++i) {
    if (i > 1) {
      std::cout << ' ';
    }
    std::cout << tree.tree[i].coins;
  }
  std::cout << '\n';
  return 0;
}

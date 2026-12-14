#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#define int long long
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define F first
#define S second
#define ph push_back
#define pb pop_back

template <class T> using ordered_set = tree <T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int N = 5e5 + 5, P = 911382, P2 = 972663, MOD = 998244353, MOD2 = 1e9 + 9, INF = 1e18;

void solve() {
  int n; cin >> n;
  vector <array <int, 2> > qrs(n);
	
  int res = 0;
  for (int i = 0; i < n; ++i) {
	string op, r;
	cin >> op >> r;
	qrs[i][0] = (op == "set");
	qrs[i][1] = (r == "true");
	if (qrs[i][0] == 1) res = qrs[i][1];
	else res = 1 - qrs[i][1];
  }
  
  vector <vector <int> > g(n + 1);
  int m; cin >> m;
  for (int i = 0; i < m; ++i) {
	int u, v; cin >> u >> v;
	g[u].ph(v);
  }
  
  function
}

signed main() {
#ifdef YAM1RO
  freopen("top.in", "r", stdin);
  freopen("top.out", "w", stdout);
#endif
  ios::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);  
  int T = 1;
  cin >> T;
  while (T--) {
    solve();
    cout << "\n";
  }
}

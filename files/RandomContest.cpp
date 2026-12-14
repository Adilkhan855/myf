#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

void solve() {
	int l, r; cin >> l >> r;
	
	cout << "Random Contest: " << rnd(l, r) << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

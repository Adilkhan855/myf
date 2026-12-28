#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

#define int long long

using ll = long long;

void solve() {
	int n, m; cin >> n >> m;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x;
	
	vector<int> adj(n);
	
	for(int i = 0; i < m; i++) {
		int u, v; cin >> u >> v;
		
		u--, v--;
		
		adj[u] |= (1 << v);
		adj[v] |= (1 << u);
	}
	
	for(int i = 0; i < n; i++) adj[i] |= (1 << i);
	
	auto check = [&](int mask) {
		for(int i = 0; i < n; i++) {
			if(!(adj[i] & mask)) return false;
		}
		return true;
	};
	
	int ans = accumulate(a.begin(), a.end(), 0ll);
	
	for(int mask = 0; mask < (1 << n); mask++) {
		if(check(mask)) {
			int sum = 0;
			for(int i = 0; i < n; i++)
				if(mask >> i & 1) sum += a[i];
			if(ans >= sum) {
				ans = sum;
				cout << "mask: " << bitset<6>(mask) << ' ' << sum << nl;
			}
		}
	}
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

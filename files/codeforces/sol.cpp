#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int mod = 998244353;

void solve() {
	int n, m; cin >> n >> m;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x;
	
	int ans = 1;
	
	for(int i = 0; i < n; i++) {
		int rem = m - a[i];
		
		int l = max(0ll, i - rem);
		
		ans = ans * (i - l + 1) % mod;
	}
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int tt; cin >> tt;
	while(tt--) solve();
}

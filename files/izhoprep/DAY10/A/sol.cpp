#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int mod = 1e9 + 7;

void solve() {
	int n; cin >> n;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x;
	
	sort(a.begin(), a.end(), greater<>());
	
	a.push_back(0);
	
	int ans = 1;
	
	for(int i = 1; i <= n; i++) {
		if(a[i] != a[i - 1]) {
			ans = ans * 1ll * (a[i - 1] - a[i] + 1) % mod;
			// ans = (ans + cur) % mod;
		}
	}
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

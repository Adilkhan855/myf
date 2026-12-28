#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

struct fenw {
	int n;
	
	vector<int> bit;
	
	fenw(int n) : n(n), bit(n + 1) {}
	
	void update(int i, int x) {
		for(i++; i <= n; i += i & -i) bit[i] = max(bit[i], x);
	}
	
	int get(int i) {
		int res = -1;
		for(i++; i >= 1; i -= i & -i) res = max(res, bit[i]);
		return res;
	}
};

bool chmax(int &a, const int &b) {
	return a < b ? a = b, true : false;
}

const int inf = 1e9 + 5;

void solve() {
	int n; cin >> n;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x, x--;
	
	vector dp(n + 1, vector(n + 1, -inf));
	
	dp[0][0] = 0;
	
	for(int i = 0; i < n; i++) {
		fenw fn(n);
		int mx = 0;
		for(int j = i; j < n; j++) {
			int cur = fn.get(a[j]) + 1;
			fn.update(a[j], cur);
			mx = max(mx, cur);
			for(int k = 0; k + 1 <= n; k++) {
				if(chmax(dp[j + 1][k + 1], dp[i][k] + mx)) {
					// if(j + 1 == n && k + 1 == 1) {
						// cout << "here: " << i << ' ' << k << ' ' << dp[i][k] << ' ' << mx << nl;
					// }	
				}
			}
		}
	}
	
	for(int k = 1; k <= n; k++) {
		cout << dp[n][k] << ' ';
	}
	
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int tt; cin >> tt;
	while(tt--) solve();
}

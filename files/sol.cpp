#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const int inf = 1e9 + 5;

void chmin(int &a, const int &b) {
	if(a > b) a = b;
}

void solve() {
	int n, p, q; cin >> n >> p >> q;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x;
	
	sort(a.begin(), a.end());
	a.erase(unique(a.begin(), a.end()), a.end());
	
	n = a.size();
	
	auto check = [&](int w) {
		vector dp(n + 1, vector(p + 1, inf));
		
		dp[0][0] = 0;
		
		for(int i = 0; i < n; i++) {
			int lastp = i, lastq = i;
			for(int j = i; j < n; j++) {
				if(a[j] - a[i] + 1 <= w) lastp = j;
				if(a[j] - a[i] + 1 <= w * 2) lastq = j;
			}
			
			for(int k = 0; k <= p; k++) {
				if(k + 1 <= p) {
					chmin(dp[lastp + 1][k + 1], dp[i][k]);
				}
				chmin(dp[lastq + 1][k], dp[i][k] + 1);
			}
		}
		
		cout << "here: " << *min_element(dp[n].begin(), dp[n].end()) << nl;
		
		return *min_element(dp[n].begin(), dp[n].end()) <= q;
	};
	
	int l = 1, r = a[n - 1];
	
	while(l < r) {
		int mid = (l + r) >> 1;
		
		if(check(mid)) r = mid;
		else l = mid + 1;
	}
	
	cout << r << nl;
	
	cout << check(r) << nl;
	
	for(auto &x : a) cout << x << ' ';
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

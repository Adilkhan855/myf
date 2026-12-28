#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int inf = 1e18 + 5;

void chmax(int &a, const int &b) {
	if(a < b) a = b;
}

void solve() {
	int n; cin >> n;
	
	vector<int> a(n), b(n);
	
	for(int i = 0; i < n; i++) {
		cin >> a[i] >> b[i];
	}
	
	vector<int> ans(n + 1, -inf);
	
	if(count(b.begin(), b.end(), b[0]) == n) {
		sort(a.begin(), a.end(), greater<>());
		
		int sum = 0;
		
		for(int i = 0; i < n; i++) {
			sum += a[i] - i * b[i];
			// cout << sum << ' ';
			ans[i + 1] = sum;
		}
		
		// cout << nl;
		// return;
	} else if(count(a.begin(), a.end(), a[0]) == n) {
		sort(b.begin(), b.end());
		
		int sum = 0, sumb = 0;
		
		for(int i = 0; i < n; i++) {
			sum += a[i] - (n - i - 1) * b[i];
			sumb += b[i];
			// cout << sum + (n - i - 1) * sumb << ' ';
			ans[i + 1] = sum + (n - i - 1) * sumb;
		}
		
		// cout << nl;
		// return;
	} else {
		while(n > 9);
		
		const int N = 1 << n;
		
		vector<int> dp(N, -inf);
		
		dp[0] = 0;
		
		for(int mask = 0; mask < N; mask++) {
			int j = __builtin_popcount(mask);
			
			for(int i = 0; i < n; i++) {
				if(mask >> i & 1) {
					chmax(dp[mask], dp[mask ^ (1 << i)] + a[i] - (j - 1) * b[i]);
				}
			}
			
			ans[j] = max(ans[j], dp[mask]);
		}
	}
	
	vector<int> c;
	
	for(int i = 1; i + 1 <= n; i++) {
		c.push_back(ans[i] - ans[i + 1]);
	}
	
	assert(is_sorted(c.begin(), c.end()));
	
	for(int i = 1; i <= n; i++) {
		cout << ans[i] << ' ';
	}
	
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

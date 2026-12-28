#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const int inf = 1e9 + 5;

bool chmax(int &a, const int &b) {
	return a < b ? a = b, true : false;
}

auto LIS(vector<int> a) {
	int n = a.size();
	
	vector<int> dp(n + 1, inf);
	
	dp[0] = -inf;
	
	for(int i = 0; i < n; i++) {
		int j = lower_bound(dp.begin(), dp.end(), a[i]) - dp.begin();
		dp[j] = a[i];
	}
	
	int j = -1;
	
	for(int i = n; i >= 0; i--) {
		if(dp[i] != inf) {
			j = i;
			break;
		}
	}
	
	return j;
}

void solve() {
	int n; cin >> n;
	
	vector<int> a(n);
	
	for(auto &x : a) cin >> x;
	
	const int N = (1 << n);
	
	vector<int> ans;
	
	int mx = 0;
	
	for(int mask = 0; mask < N; mask++) {
		vector<int> b;
		
		for(int i = 0, ptrl = 0, ptrr = n - 1; i < n; i++) {
			if(mask >> i & 1) {
				b.push_back(a[ptrl++]);
			} else {
				b.push_back(a[ptrr--]);
			}
		}
		
		if(chmax(mx, LIS(b))) {
			ans = b;
		}
	}
	
	cout << mx << nl;
	
	for(auto &x : ans) cout << x << ' ';
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

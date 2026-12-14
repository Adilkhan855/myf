#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n; cin >> n;
	
	vector<string> s(2);
	
	for(auto &str : s) cin >> str;
	
	vector<array<int, 4>> dp(n + 1);
	
	dp[0][0] = 1;
	
	for(int i = 0; i < n; i++) {
		int mask = 0;
		
		if(s[0][i] == '#') mask |= (1 << 0);
		if(s[1][i] == '#') mask |= (1 << 1);
		
		for(int pmask = 0; pmask < 4; pmask++) {
			if(mask & pmask) continue;
			
			if(dp[i][pmask] > 1) dp[i][pmask] = 2;
			
			int cmask = mask | pmask;
			
			if(cmask == 0) {
				dp[i + 1][0] += dp[i][pmask];
				dp[i + 1][3] += dp[i][pmask];
			} else if(cmask == 1) {
				dp[i + 1][2] += dp[i][pmask];
			} else if(cmask == 2) {
				dp[i + 1][1] += dp[i][pmask];
			} else {
				dp[i + 1][0] += dp[i][pmask];
			}
		}
	}
	
	int ans = dp[n][0];
	
	if(ans == 0) {
		cout << "None" << nl;
	} else if(ans == 1) {
		cout << "Unique" << nl;
	} else {
		cout << "Multiple" << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int tt; cin >> tt;
	while(tt--) solve();
}

#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

const int inf = 1e18 + 5;

void chmin(int &a, const int &b) {
	if(a > b) a = b;
}

void solve() {
	int L, R; cin >> L >> R;
	
	// assert(R <= 1000);
	
	vector<int> fib{1, 2};
	
	while(fib.back() < inf) {
		fib.push_back(fib.back() + fib[fib.size() - 2]);
	}
	
	int n = fib.size();
	
	vector<int> dp(2 * R + 1, inf);
	
	dp[0] = 0;
	
	for(int i = 0; i < n; i++) {
		if(fib[i] > 2 * R) break;
		dp[fib[i]] = 1;
	}
	
	for(int i = 1; i <= 2 * R; i++) {
		for(int j = 0; j < i; j++) {
			chmin(dp[i], dp[j] + dp[i - j]);
		}
		for(int j = 0; j < i; j++) {
			chmin(dp[i - j], dp[i] + dp[j]);
		}
	}
	
	// for(int i = 1; i <= R; i++) {
		// for(int j = 0; j + i <= 2 * R; j++) {
			// chmin(dp[i], dp[j] + dp[j + i]);
		// }
	// }
	
	int ans = 0;
	
	for(int i = L; i <= R; i++) {
		ans += dp[i];
	}
	
	cout << ans << nl;
	
	// auto f = [&](int x) {
		// if(binary_search(fib.begin(), fib.end(), x)) return 1;
		
		// for(int i = 0; i < n; i++) {
			// if(binary_search(fib.begin(), fib.end(), x - fib[i])) return 2;
			// if(binary_search(fib.begin(), fib.end(), x + fib[i])) return 2;
		// }
		
		// for(t
		
		
		// return -1;
	// };
	
	// cout << (n * 2) + (n * n * 4) + (n * n * n * 8) + (n * n * n * n * 16) << nl;
	
	// for(int x = L; x <= R; x++) {
		// cout << f(x) << ' ';
	// }
	// cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

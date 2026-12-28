#include <bits/stdc++.h>

using namespace std;

#define nl endl

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

const int inf = 1e9 + 5;

bool chmax(int &a, const int &b) {
	return a < b ? a = b, true : false;
}

auto fast(int n, vector<int> a) {
	a.push_back(-inf);
	
	vector dp(n + 1, vector(n + 1, vector(2, -inf)));
	vector p(n + 1, vector(n + 1, vector(2, array<int, 4>{-1, -1, -1, -1})));
	
	dp[0][n][1] = 0;
	
	for(int i = 0; i < n; i++) {
		for(int flag = 0; flag < 2; flag++) {
			for(int j = 0; j <= n; j++) {
				if(dp[i][j][flag] == -inf) continue;
				
				int j1, j2;
				
				if(flag) {
					j2 = j - 1;
					j1 = i - (n - j);
				} else {
					j1 = j + 1;
					j2 = n - (i - j);
				}
				
				// if(i == 0 && j == n && flag == 1) {
					// cout << j1 + 1 << ' ' << j2 + 1 << nl;
				// }
				
				// if(i == 1 && j == 0 && flag == 0) {
					// cout << j1 + 1 << ' ' << j2 + 1 << nl;
				// }
				
				for(int nxt = j1, cnt = 1; nxt <= j2; nxt++, cnt++) {
					if(a[nxt] > a[j]) {
						assert(i + cnt <= n);
						if(chmax(dp[i + cnt][nxt][0], dp[i][j][flag] + 1)) {
							// if(i == 0 && j == n && flag == 1 && a[nxt] == 7) {
								// cout << "yes: " << dp[i + cnt][nxt][0] << nl;
							// }
							p[i + cnt][nxt][0] = {i, j, flag, j1};
						}
						break;
					}
				}
				
				for(int nxt = j2, cnt = 1; nxt >= j1; nxt--, cnt++) {
					if(a[nxt] > a[j]) {
						assert(i + cnt <= n);
						if(chmax(dp[i + cnt][nxt][1], dp[i][j][flag] + 1)) {
							p[i + cnt][nxt][1] = {i, j, flag, j2};
						}
						break;
					}
				}
				
				if(chmax(dp[i + 1][j1][0], 1)) {
					// if(i == 1 && j == 0 && flag == 0 && a[j1] == 2) {
						// cout << "yes: " << dp[i + 1][j1][0] << nl;
					// }
					p[i + 1][j1][0] = {i, j, flag, j1};
				}
				if(chmax(dp[i + 1][j2][1], 1)) {
					p[i + 1][j2][1] = {i, j, flag, j2};
				}
			}
		}
	}
	
	int mx = 0;
	
	int myj = -1, myflag = -1;
	
	for(int j = 0; j <= n; j++) {
		for(int flag = 0; flag < 2; flag++) {
			if(chmax(mx, dp[n][j][flag])) {
				myj = j;
				myflag = flag;
			}
		}
	}
	
	return mx;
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

auto slow(int n, vector<int> a) {
	const int N = (1 << n);
	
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
		
		chmax(mx, LIS(b));
	}
	
	return mx;
}

void solve() {
	int n = rnd(1, 5);
	
	vector<int> used(n + 1);
	
	vector<int> a(n);
	
	for(auto &x : a) {
		x = rnd(1, n);
		while(used[x]) x = rnd(1, n);
		used[x] = true;
	}
	
	auto F = fast(n, a);
	auto S = slow(n, a);
	
	if(F != S) {
		cout << "WA: " << nl;
		
		cout << n << nl;
		
		for(auto &x : a) cout << x << ' ';
		cout << nl;
		
		cout << "Your answer: " << nl;
		
		cout << F << nl;
		
		cout << "Correct answer: " << nl;
		
		cout << S << nl;
		
		exit(0);
	}
}

/**
5
1 5 2 3 4

**/

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int tt = 1; true; tt++) {
		solve();
		cout << "Passed tests: " << tt << nl;
	}
}

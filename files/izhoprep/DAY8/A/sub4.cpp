#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const int inf = 1e9 + 5;

bool chmax(int &a, const int &b) {
	return a < b ? a = b, true : false;
}

void solve() {
	int n; cin >> n;
	
	vector<deque<int>> dq(n);
	
	vector<int> k(n);
	
	for(int i = 0; i < n; i++) {
		cin >> k[i];
		
		dq[i].resize(k[i]);
		
		for(auto &x : dq[i]) cin >> x;
	}
	
	assert(n == 1);
	
	vector<int> a;
	
	for(auto &x : dq[0]) a.push_back(x);
	
	n = a.size();
	
	a.push_back(-inf);
	
	// vector<int> pref(n + 1, -1), suf(n + 1, -1);
	
	// for(int i = 1; i <= n; i++) {
		// pref[i] = pref[i - 1];
		// if(a[i - 1] > a[i]) pref[i] = i - 1;
	// }
	
	// for(int i = n - 1; i >= 0; i--) {
		// suf[i] = suf[i + 1];
		// if(a[i + 1] > a[i]) suf[i] = i + 1;
	// }
	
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
				
				if(chmax(dp[i + 1][j][flag], 
				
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
	
	cout << mx << nl;
	
	vector<int> ans;
	
	for(int myi = n; myi >= 1;) {
		auto [i, j, flag, start] = p[myi][myj][myflag];
		
		// cout << nl;
		// cout << "cur: " << myi << ' ' << myj << ' ' << myflag << nl;
		// cout << "parent: " << i << ' ' << j << ' ' << flag << ' ' << start << nl;
		// cout << "dp: " << dp[myi][myj][myflag] << ' ' << dp[i][j][flag] << nl;
		
		// cout << start << ' ' << myj << ' ' << myflag << nl;
		
		// cout << "curans: ";
		
		if(myflag) {
			for(int l = myj; l <= start; l++) {
				ans.push_back(a[l]);
				// cout << a[l] << ' ';
			}
		} else {
			for(int l = myj; l >= start; l--) {
				ans.push_back(a[l]);
				// cout << a[l] << ' ';
			}
		}
		// cout << nl;
		
		// tie(myi, myj, myflag) = tuple(i, j, flag);
		myi = i;
		myj = j;
		myflag = flag;
	}
	
	reverse(ans.begin(), ans.end());
	
	for(auto &x : ans) cout << x << ' ';
	cout << nl;
	
}

/**
5
1 5 2 3 4

**/

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const int inf = 1e9 + 5;

const int N = 4000;

vector<bool> dp[N][N];

int pos[N][N];

string s[N];

int suf[N + 1], m[N];

void solve() {
	int n, k; cin >> n >> k;
	
	for(int i = 0; i < n; i++) {
		cin >> s[i];
	}
	
	for(int i = n - 1; i >= 0; i--) {
		m[i] = s[i].size();
		suf[i] = suf[i + 1] + m[i];
	}
	
	for(int i = 0; i < k; i++) {
		for(int j = 0; j < n; j++) {
			pos[i][j] = -1;
			dp[i][j].resize(m[j]);
			// p[i][j].resize(m[j]);
		}
	}
	
	auto check = [&](int l, int i, int j) {
		l++;
		return k - l <= (m[i] - j - 1) + suf[i + 1] && k - l >= n - i - 1;
	};
	
	for(int l = 0; l < k; l++) {
		int mn = inf;
		
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < m[i]; j++) {
				if(check(l, i, j)) {
					if(l == 0 && i == 0) {
						dp[l][i][j] = 1;
					}
					if(l > 0) {
						if(i > 0 && pos[l - 1][i - 1] != -1) {
							dp[l][i][j] = 1;
						}
						if(j > 0 && dp[l - 1][i][j - 1]) {
							dp[l][i][j] = 1;
						}
					}
				}
				if(dp[l][i][j]) mn = min(mn, (int)s[i][j]);
			}
		}
		
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < m[i]; j++) {
				if(dp[l][i][j]) {
					dp[l][i][j] = (s[i][j] == mn);
					if(dp[l][i][j]) {
						pos[l][i] = j;
					}
				}
			}
		}
	}
	
	/**
	for(int l = 0; l < k; l++) {
		cout << endl;
		cout << l + 1 << ": " << endl;
		
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < m[i]; j++) {
				cout << dp[l][i][j];
			}
			cout << endl;
		}
	}
	**/
	
	int j = pos[k - 1][n - 1];
	
	assert(j != -1);
	
	string ans;
	
	int i = n - 1;
	
	for(int l = k - 1; l >= 0; l--) {
		ans += s[i][j];
		if(l == 0) break;
		if(j > 0 && dp[l - 1][i][j - 1]) {	
			j--;
		} else {
			j = pos[l - 1][i - 1];
			i--;
		}
	}
	
	reverse(ans.begin(), ans.end());
	
	cout << ans << nl;
	
	// for(int i = 0; i < k; i++) cout << 'a';
	
	// cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const int mod = 1e9 + 7, E = 2;

void add_self(int &a, const int &b) {
	a += b; 
	if(a >= mod) a -= mod;
}

int mul(int a, int b) {
	return a * 1ll * b % mod;
}

void solve() {
	int T, L; cin >> T >> L;
	
	vector<int> a(T + 1);
	
	for(int i = 1; i <= T; i++) {
		cin >> a[i];
	}
	
	if(T == 1) {
		cout << 1 << nl;
		return;
	}
	
	sort(a.begin(), a.end());
	
	vector dp(T + 1, vector(L + 1, vector(E + 1, 0)));
	
	dp[0][0][0] = 1;
	
	for(int i = 1; i <= T; i++) {
		vector ndp(T + 1, vector(L + 1, vector(E + 1, 0)));
	
		for(int j = 0; j <= T; j++) {
			for(int k = 0; k <= L; k++) {
				for(int l = 0; l <= E; l++) {
					if(!dp[j][k][l]) continue;
					
					int nk = k + (a[i] - a[i - 1]) * (j * 2 - l);
					
					if(nk > L) continue;

					if(j + 1 <= T) { // creating a new component
						add_self( ndp[j + 1][nk][l], mul(dp[j][k][l], j + 1 - l) );
						
						if(l + 1 <= E) // creating a new ending
							add_self( ndp[j + 1][nk][l + 1], mul(dp[j][k][l], E - l) );
					}
					
					if( (j == 2 && (l != E || i == T)) || j > 2 ) { // merging two components
						add_self( ndp[j - 1][nk][l], mul(dp[j][k][l], j - 1) );
					}
					
					if(j >= 1) { // connecting to the beginning or the ending of a component
						add_self( ndp[j][nk][l], mul(dp[j][k][l], j * 2 - l) );
						
						if(l + 1 <= E) // creating a new ending
							add_self( ndp[j][nk][l + 1], mul(dp[j][k][l], E - l) );
					}
				}
			}
		}
		
		swap(dp, ndp);
	}
	
	int ans = 0;
	
	for(int k = 0; k <= L; k++) {
		add_self(ans, dp[1][k][E]);
	}
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

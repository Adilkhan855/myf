#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

#define int long long

using ll = long long;

const int inf = 1e9 + 5, N = 205;

void solve() {
	int n; cin >> n;
	
	vector<array<int, 2>> p(n);
	
	for(auto &[x, y] : p) cin >> x >> y;
	
	sort(p.begin(), p.end());
	p.erase(unique(p.begin(), p.end()), p.end());
	
	n = p.size();
	
	vector used(N, vector(N, 0));
	
	for(auto &[x, y] : p) used[x][y] = 1;
	
	map<int, int> diag1, diag2;
	
	for(int i = 0; i < N; i++) {
		for(int j = 0; j < N; j++) {
			if(used[i][j]) {
				diag1[i - j]++;
				diag2[i + j]++;
			}
		}
	}
	
	int ans = -1, ansx = 0, ansy = 0;
	
	for(int i = 0; i < N; i++) {
		for(int j = 0; j < N; j++) {
			int cur = diag1[i - j] + diag2[i + j];
			if(used[i][j]) cur -= 2;
			if(ans < cur) {
				ans = cur;
				ansx = i;
				ansy = j;
			}
			// if(i == 0 && j == 2) {
				// cout << cur << ' ' << diag1[i - j] << ' ' << diag2[i + j] << nl;
			// }
		}
	}
	
	for(int j = 10; j >= 1; j--) {
		for(int i = 1; i <= 10; i++) {
			cout << used[i][j];
		}
		cout << nl;
	}
	
	cout << ans << nl;
	
	cout << ansx << ' ' << ansy << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

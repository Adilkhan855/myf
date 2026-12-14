#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n; cin >> n;
	
	vector<int> x(n), y(n), h(n);
	
	for(int i = 0; i < n; i++) {
		cin >> x[i] >> y[i] >> h[i];
	}
	
	auto bs = [&](int d) {
		int l = 0, r = 1e5;
		
		while(l < r) {
			int mid = (l + r + 1) >> 1;
			
			if(mid * 1ll * mid <= d) l = mid;
			else r = mid - 1;
		}
		
		return l;
	};
	
	for(int i = 0; i < n; i++) {
		int cur = h[i];
		for(int j = 0; j < n; j++) {
			if(h[i] < h[j]) {
				int x1 = x[i] - x[j];
				int y1 = y[i] - y[j];
				int d = x1 * x1 + y1 * y1;
				int bsd = bs(d);
				cur = min(cur, bsd);
			}
		}
		cout << cur << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

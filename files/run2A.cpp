#include <bits/stdc++.h>

using namespace std;

#define nl endl

using ll = long long;

int r;

void solve() {
	if(r == 1) {
		string p; cin >> p;
		
		string q;
		
		for(int i = 0; i < (int)p.size(); i++) {
			if(q.size() >= 2 && q.back() == q[q.size() - 2]) {
				q += (q.back() == '0' ? '1' : '0');
			}
			q += p[i];
		}
		
		cout << q << nl;
	} else {
		string q; cin >> q;
		
		int n = q.size();
		
		string p;
		
		for(int i = 0; i < n; i++) {
			if(i >= 2 && q[i - 1] == q[i - 2]) {
				continue;
			}
			p += q[i];
		}
		
		cout << p << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin >> r >> t;
	while(t--) solve();
}

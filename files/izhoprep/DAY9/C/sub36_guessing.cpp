#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

void solve() {
	int n, m; cin >> n >> m;
	
	for(int i = 0; i < m; i++) {
		int u, v; cin >> u >> v;
	}
	
	assert(n == 1);
	
	if(n == 1) {
		cout << "Mistletoe: Time to go home!" << nl;
	} else {
		cout << "Daddy: We should have a date..." << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

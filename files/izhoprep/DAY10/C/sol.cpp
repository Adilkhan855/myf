#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

void solve() {
	int n; cin >> n;
	
	vector<char> c(2 * n);
	vector<int> a(2 * n);
	
	for(int i = 0; i < 2 * n; i++) {
		cin >> c[i] >> a[i];
	}
	
	// first WHITE
	
	vector<int> pref(2 * n + 1);
	
	int ans = 0;
	
	for(int i = 0; i < 2 * n; i++) {
		pref[i + 1] = pref[i];
		
		if(c[i] == 'B') continue;
		
		pref[i + 1] = max(pref[i + 1], a[i]);
		
		stack<int> stk;
		
		stk.push(a[i]);
		
		vector<int> val(n + 1);
		
		int cntb = 0;
		
		for(int j = i + 1; j < 2 * n; j++) {
			if(c[j] == 'B') {
				// to write...
				cntb++;
				continue;
			}
			
			if(a[j] < a[i]) {
				int cur = 0;
				ans++;
				cur++;
				
				while(stk.top() < a[j]) {
					stk.pop();
				}
				
				val[a[j]] = cntb;
				ans += val[a[j]] - val[stk.top()];
				cur += val[a[j]] - val[stk.top()];
				
				stk.push(a[j]);
				
				// to write...
				
				cout << "W: " << a[i] << ' ' << a[j] << ' ' << cur << nl;
			}
		}
	}
	
	// second BLACK
	
	for(int i = 0; i < 2 * n; i++) {
		if(c[i] == 'W') continue;
		
		stack<int> stk;
		
		stk.push(a[i]);
		
		vector<int> val(n + 1);
		
		int cntw = 0;
		
		for(int j = i + 1; j < 2 * n; j++) {
			if(c[j] == 'W') {
				// to write...
				cntw += (pref[i] < a[j]);
				continue;
			}
			
			if(a[j] < a[i]) {
				int cur = 0;
				ans++;
				cur++;
				
				while(stk.top() < a[j]) {
					stk.pop();
				}
				
				val[a[j]] = cntw;
				ans += val[a[j]] - val[stk.top()];
				cur += val[a[j]] - val[stk.top()];
				
				stk.push(a[j]);
				
				// to write...
				
				cout << "B: " << a[i] << ' ' << a[j] << ' ' << cur << nl;
			}
		}
	}
	
	cout << ans << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

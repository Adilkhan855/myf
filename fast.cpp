#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

void solve() {
	int l, r; cin >> l >> r;
	
	int mx = 0, cnt_mx = 0;
	
	for(int i = l; i <= r; i++) {
		string s = to_string(i);
		
		int cnt = 0, cur_mx = 0, last = -1;
		
		for(int j = 0; j < (int)s.size(); j++) {
			if(s[j] == last) {
				cnt++;
			} else {
				last = s[j];
				cnt = 1;
			}
			cur_mx = max(cur_mx, cnt);
		}
		
		if(mx < cur_mx) {
			mx = cur_mx;
			cnt_mx = 1;
		} else if(mx == cur_mx) {
			cnt_mx++;
		}
	}
	
	for(int i = l; i <= r; i++) {
		string s = to_string(i);
			
		int cnt = 0, cur_mx = 0, last = -1;
		
		for(int j = 0; j < (int)s.size(); j++) {
			if(s[j] == last) {
				cnt++;
			} else {
				last = s[j];
				cnt = 1;
			}
			cur_mx = max(cur_mx, cnt);
		}
		
		if(mx == cur_mx) {
			cout << i << ' ';
		}
	}
	
	cout << nl;
	
	cout << mx << ' ' << cnt_mx << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

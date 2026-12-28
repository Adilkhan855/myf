#include <bits/stdc++.h>

using namespace std;

#define nl endl

using ll = long long;

int n;

void solve() {
	if(n == 6) {
		vector<int> a(n);
		
		for(auto &x : a) {
			cin >> x;
		}
		
		sort(a.begin(), a.end());
		
		if(a[1] <= 125) {
			reverse(a.begin(), a.end());
			
			int last = a.back();
			
			a.pop_back();
			
			reverse(a.begin(), a.end());
			
			int cnt = 0;
			
			do {
				if(++cnt == last) break;
			} while(next_permutation(a.begin(), a.end()));
			
			for(auto &x : a) cout << x << ' ';
			cout << nl;
		} else {
			assert(a.back() - a[0] <= 24);
			
			int mx = a.back();
			a.pop_back();
			
			int val = mx - a.back();
			
			int cnt = 0;
			
			do {
				if(++cnt == val) break;
			} while(next_permutation(a.begin(), a.end()));
			
			for(auto &x : a) cout << x << ' ';
			cout << nl;
		}
	} else {
		vector<int> a(n);
		
		for(auto &x : a) {
			cin >> x;
		}
		
		auto b = a;
		sort(b.begin(), b.end());
		
		for(auto &x : a) x = lower_bound(b.begin(), b.end(), x) - b.begin();
		
		vector<int> p(n);
		
		iota(p.begin(), p.end(), 0);
		
		int cnt = 0;
		
		do {
			cnt++;
			if(p == a) break;
		} while(next_permutation(p.begin(), p.end()));
		
		if(b[0] > 125) {
			cnt += b.back();
		}
		
		cout << cnt << nl;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int tt; cin >> n >> tt;
	while(tt--) solve();
}

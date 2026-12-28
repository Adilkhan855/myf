#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

const int inf = 1e9 + 5;

auto restore(queue<int> q) {
	int n = q.size();
	
	// cout << endl;
	// cout << "here: " << n << endl;
	
	vector<int> dp(n + 1, inf), idx(n + 1, -1);
	vector<int> val(n), p(n);
	
	dp[0] = -inf;
	
	int mx = 0, i = 0;
	
	while(!q.empty()) {
		int x = q.front();
		q.pop();
		// cout << x << endl;
		int j = lower_bound(dp.begin(), dp.end(), x) - dp.begin();
		dp[j] = x;
		idx[j] = i;
		p[i] = idx[j - 1];
		val[i] = x;
		mx = max(mx, j);
		i++;
	}
	
	queue<int> ans;
	
	vector<int> res;
	
	i = idx[mx];
	
	while(i != -1) {
		res.push_back(val[i]);
		// cout << val[i] << ' ';
		i = p[i];
	}
	
	reverse(res.begin(), res.end());
	
	for(auto &x : res) ans.push(x);
	
	// cout << endl;
	// cout << "here: " << endl;
	
	// cout << ans.size() << endl;
	
	return ans;
}

void solve() {
	int n; cin >> n;
	
	vector<deque<int>> a(n);
	
	vector<int> k(n);
	
	for(int i = 0; i < n; i++) {
		cin >> k[i];
		
		a[i].resize(k[i]);
		
		for(auto &x : a[i]) cin >> x;
	}
	
	vector<queue<int>> q1, q2;
	
	set<array<int, 2>> ord;
	
	for(int l = 0; l < n; l++) {
		// cout << "l: " << l + 1 << endl;
		
		int m = k[l];
		
		vector<int> dp(m + 1, inf), suf(m + 1);
		
		dp[0] = -inf;
		
		for(int i = m - 1; i >= 0; i--) {
			int j = lower_bound(dp.begin(), dp.end(), a[l][i]) - dp.begin();
			dp[j] = a[l][i];
			
			suf[i] = max(suf[i + 1], j);
		}
		
		fill(dp.begin(), dp.end(), inf);
		
		dp[0] = -inf;
		
		int pref = 0, mx = suf[0], st = 0;
		
		for(int i = 0; i < m; i++) {
			int j = lower_bound(dp.begin(), dp.end(), a[l][i]) - dp.begin();
			dp[j] = a[l][i];
			pref = max(pref, j);
			if(mx < pref + suf[i + 1]) {
				mx = pref + suf[i + 1];
				st = i + 1;
			}
		}
		
		// cout << "st: " << st << endl;
		
		if(st > 0) {
			q1.push_back(queue<int>{});
			
			for(int i = 0; i < st; i++) {
				q1.back().push(a[l][i]);
			}
			
			q2.push_back(restore(q1.back()));
			ord.insert({q2.back().front(), (int)q2.size() - 1});
		}
		
		// /**
		if(st < m) {
			q1.push_back(queue<int>{});
			
			for(int i = m - 1; i >= st; i--) {
				q1.back().push(a[l][i]);
			}
			
			q2.push_back(restore(q1.back()));
			ord.insert({q2.back().front(), (int)q2.size() - 1});
		}
		// **/
		
		// cout << "here finish: " << endl;
	}
	
	vector<int> ans;
	
	int cnt = 0;
	
	while(!ord.empty()) {
		auto [mn, i] = *ord.begin();
		ord.erase(ord.begin());
		
		// cout << mn << ' ' << i << endl;
		
		cnt++;
		
		while(q1[i].front() != mn) {
			ans.push_back(q1[i].front());
			q1[i].pop();
		}
		
		ans.push_back(mn);
		
		q1[i].pop();
		q2[i].pop();
		
		if(!q2[i].empty()) {
			ord.insert({q2[i].front(), i});
		}
	}
	
	for(int i = 0; i < (int)q1.size(); i++) {
		while(!q1[i].empty()) {
			ans.push_back(q1[i].front());
			q1[i].pop();
		}
	}
	
	cout << cnt << nl;
	
	for(auto &x : ans) cout << x << ' ';
	cout << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

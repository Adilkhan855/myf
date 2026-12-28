#include <bits/stdc++.h>

using namespace std;

#define nl '\n'
#define int long long

using ll = long long;

void add_self(string &a, const string &b) {
	a += b;
}

void mul_self(string &a, const string &b) {
	string res;
	
	for(auto &c : a) {
		res += c;
		res += b;
	}
	
	swap(a, res);
}

void solve() {
	string s; cin >> s;
	
	auto checkc = [&](char c) {
		return c != '*' && c != '+' && c != '=';
	};
	
	int n = s.size();
	
	vector<int> op, is;
	vector<string> str;
	
	bool flag = false;
	
	string rs;
	
	op.push_back(0);
	
	for(int i = 0, j = i; i < n; i = j) {
		if(!checkc(s[i])) {
			if(s[i] == '=') {
				flag = true;
			} else {
				op.push_back(s[i] == '*');
			}
			j++;
			continue;
		}
		
		string cur;
		
		while(j < n && checkc(s[j])) {
			cur += s[j];
			j++;
		}
		
		if(flag) {
			rs = cur;
		} else {
			is.push_back(cur == "X");
			str.push_back(cur);
		}
	}
	
	while(op.size() != str.size());
	
	int m = op.size(), k = rs.size();
	
	// for(auto &x : str) cout << x << ' ';
	// cout << nl;
	
	// for(auto &x : op) cout << x << ' ';
	// cout << nl;
	
	// cout << rs << nl;
	
	auto check = [&](int x) {
		int sz = 0;
		for(int i = 0; i < m; i++) {
			int cur = (is[i] ? x : str[i].size());
			if(op[i]) {
				sz = sz + sz * cur;
			} else {
				sz += cur;
			}
			if(sz >= k) return true;
		}
		
		return sz >= k;
	};
	
	int l = 1, r = n;
	
	while(l < r) {
		int mid = (l + r) >> 1;
		
		if(check(mid)) r = mid;
		else l = mid + 1;
	}
	
	int sz = r;
	
	/**
	int cursz = 0;
	
	for(int i = 0; i < unt; i++) {
		int cur = (is[i] ? sz : str[i].size());
		if(op[i]) {
			cursz += cursz * cur;
		} else {
			cursz += cur;
		}
	}
	
	string cur(cursz, '-');
	
	str[unt] = string(sz, '?');
	
	for(int i = unt; i < m; i++) {
		if(op[i]) {
			mul_self(cur, str[i]);
		} else {
			add_self(cur, str[i]);
		}
	}
	
	// cout << cur << nl;
	// cout << rs << nl;
	
	while((int)cur.size() != k);
	
	string ans;
	
	for(int i = 0; i < k && (int)ans.size() < sz; i++) {
		if(cur[i] == '?') ans += rs[i];
	}
	
	cout << ans << nl;
	**/
	
	// cout << unt << endl;
	
	int unt = -1;
	
	for(int i = m - 1; i >= 0; i--) {
		if(is[i]) {
			unt = i;
			break;
		}
		// cout << i << ' ' << rs << endl;
		
		int t = str[i].size();
		
		if(op[i]) {
			string cur;
			
			for(int j = 0; j < (int)rs.size(); j += t + 1) {
				cur += rs[j];
			}
			
			swap(rs, cur);
		} else {
			for(int j = 0; j < t; j++) {
				rs.pop_back();
			}
		}
	}
	
	// cout << rs << endl;
	
	// /**
	
	k = rs.size();
	
	string ans;
	
	if(op[unt]) {
		for(int j = 1; (int)ans.size() < sz; j++) {
			assert(j < k);
			ans += rs[j];
		}
	} else {
		for(int j = k - 1; (int)ans.size() < sz; j--) {
			assert(j >= 0);
			ans += rs[j];
		}
		reverse(ans.begin(), ans.end());
	}
	
	cout << ans << nl;
	
	// **/
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

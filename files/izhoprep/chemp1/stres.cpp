#include <bits/stdc++.h>

using namespace std;

#define nl endl
#define int long long

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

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

// /**
auto fast(string s) {
	// string s; cin >> s;
	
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
	
	int unt = -1;
	
	for(int i = m - 1; i >= 0; i--) {
		if(is[i]) {
			unt = i;
			break;
		}
	}
	
	// /**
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
	
	// cout << ans << nl;
	return ans;
}
// **/

auto random(int n) {
	int sz = rnd(1, n);
	
	string res;
	
	for(int i = 0; i < sz; i++) {
		res += rnd(0, 25) + 'a';
	}
	
	return res;
}

auto get(vector<string> str, vector<int> op) {
	assert(str.size() == op.size());
	
	int m = op.size();
	
	string res;
	
	for(int i = 0; i < m; i++) {
		if(op[i]) {
			mul_self(res, str[i]);
		} else {
			add_self(res, str[i]);
		}
	}
	
	return res;
}

void solve() {
	string X = random(3);
	
	int m = rnd(1, 10000);
	
	vector<int> is(m), op(m);
	vector<string> str(m);
	
	int idx = rnd(0, m - 1);
	
	str[idx] = X;
	is[idx] = 1;
	
	for(int i = 0; i < m; i++) {
		if(i == idx) continue;
		is[i] = rnd(0, 1);
		if(is[i]) {
			str[i] = X;
		} else {
			str[i] = random(3);
		}
	}
	
	int cnt = 0;
	
	for(int i = 1; i < m; i++) {
		if(cnt < 3) {
			op[i] = rnd(0, 1);
		}
		cnt += op[i];
	}
	
	string rs = get(str, op);
	
	string s;
	
	for(int i = 0; i < m; i++) {
		if(i) s += (op[i] ? '*' : '+');
		if(is[i]) {
			s += 'X';
		} else {
			s += str[i];
		}
	}
	
	s += '=';
	
	s += rs;
	
	// cout << "str: " << nl;
	
	// for(int i = 0; i < m; i++) {
		
	// }
	
	// cout << "X: " << X << nl;
	// cout << "rs: " << rs << nl;
	// cout << "s: " << s << nl;
	
	// cout << s << ' ' << rs << nl;
	
	// /**
	auto F = fast(s);
	
	// cout << "F: " << F << nl;
	
	// cout << F << ' ' << X << nl;
	
	// auto S = slow();
	
	if(F != X) {
		cout << "WA: " << nl;
		
		cout << s << nl;
		
		cout << "Your answer: " << nl;
		
		cout << F << nl;
		
		cout << "Correct answer: " << nl;
		
		cout << X << nl;
		
		exit(0);
	}
	// **/
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	for(int tt = 1; true; tt++) {
		solve();
		cout << "Passed tests: " << tt << nl;
	}
}

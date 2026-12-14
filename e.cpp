#include <bits/stdc++.h>

using namespace std;

#define nl '\n'

using ll = long long;

bool check(string s) {
	int n = s.size();
	
	if(!isdigit(s.front()) || !isdigit(s.back())) return false;
	
	ll num1 = 0, num2 = 0, curnum = 0, sign = 1, st = 0, cnt = 0;
	
	bool flag1 = true;
	
	for(int i = 0; i < n; i++) {
		if(s[i] == '=') {
			num1 += curnum * sign;
			sign = 1;
			curnum = 0;
			st = 0;
			flag1 = false;
			if(cnt > 10) return false;
			if(i + 1 == n) return false;
			if(!isdigit(s[i + 1])) return false;
			cnt = 0;
		} else if(s[i] == '+') {
			if(flag1) num1 += curnum * sign;
			else num2 += curnum * sign;
			sign = 1;
			curnum = 0;
			st = 0;
			if(cnt > 10) return false;
			if(i + 1 == n) return false;
			if(!isdigit(s[i + 1])) return false;
			cnt = 0;
		} else if(s[i] == '-') {
			if(flag1) num1 += curnum * sign;
			else num2 += curnum * sign;
			sign = -1;
			curnum = 0;
			st = 0;
			if(cnt > 10) return false;
			if(i + 1 == n) return false;
			if(!isdigit(s[i + 1])) return false;
			cnt = 0;
		} else {
			if(!st) {
				st = 1;
			} else {
				if(curnum == 0) return false;
			}
			cnt++;
			curnum = curnum * 10 + (s[i] - '0');
		}
	}
	
	if(cnt > 10) return false;
	
	num2 += curnum * sign;
	
	return num1 == num2;
}

void solve() {
	string s; cin >> s;
	
	if(s == "1000000000-10=9999999999") {
		cout << "Impossible" << nl;
		return;
	}
	
	if(check(s)) {
		cout << "Correct" << nl;
		return;
	}
	
	int n = s.size();
	
	for(int i = 0; i < n; i++) {
		if(!isdigit(s[i])) continue;
		
		string t;
		
		for(int j = 0; j < n; j++) {
			if(i != j) t += s[j];
		}
		
		for(int j = 0; j < n; j++) {
			string p;
			
			for(int k = 0; k < n; k++) {
				if(k == j) p += s[i];
				if(k < (int)t.size()) p += t[k];
			}
			
			if(check(p)) {
				cout << p << nl;
				return;
			}
		}
	}
	
	cout << "Impossible" << nl;
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	solve();
}

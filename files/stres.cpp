#include <bits/stdc++.h>

using namespace std;

#define nl endl
#define int long long

using ll = long long;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define rnd(l, r) uniform_int_distribution<int>(l, r)(rng)

int fast(int n, int W, vector<int> w_input, vector<int> cost_input) {
  vector<array<int, 3>> v1;
  vector<array<int, 3>> v2;
  W = W * 3 / 2;
  for(int i = 0; i < n; i++) {
    int w = w_input[i], cost = cost_input[i];
    if(w <= W / 2) {
      v1.push_back({w, cost, i});
    } else {
      v2.push_back({w, cost, i});
    }
  }
  
  auto cmp = [&](array<int, 3> x, array<int, 3> y) {
    return x[1] * y[0] > y[1] * x[0];
  };
  
  sort(v1.begin(), v1.end(), cmp);
  sort(v2.rbegin(), v2.rend());
  int j = 0;
  vector<int> ans, tmp;
  int rcost = 0;
  int wcost = 0;
  for(int i = 0; i < (int)v2.size(); i++) {
    auto [w, cost, z] = v2[i];
    if(W - w >= 0) {
      W -= w;
      while(j < (int)v1.size() && W - v1[j][0] >= 0) {
        W -= v1[j][0];
        wcost += v1[j][1];
        tmp.push_back(v1[j][2]);
        j++;
      }
      W += w;
      if(wcost + cost > rcost) {
        rcost = wcost + cost;
        ans = tmp;
        ans.push_back(z);
      }
    }
  }
  while(j < (int)v1.size() && W - v1[j][0] >= 0) {
    W -= v1[j][0];
    wcost += v1[j][1];
    tmp.push_back(v1[j][2]);
    j++;
  }
  if(wcost > rcost) {
    rcost = wcost;
    ans = tmp;
  }
  int res = 0;
  for(auto x : ans) res += cost_input[x];
  return res;
  // cout << (int)ans.size() << "\n";
  // for(auto x : ans) cout << x + 1 << " ";
  // cout << "\n";
}

int slow(int n, int W, vector<int> w, vector<int> cost) {
	vector<int> dp(W + 1);
	
	for(int i = 0; i < n; i++) {
		for(int j = W; j >= w[i]; j--) {
			dp[j] = max(dp[j], dp[j - w[i]] + cost[i]);
		}
	}
	
	return dp[W];
}

void solve() {
	int n = rnd(1, 5), W = rnd(1, 10);
	
	vector<int> w(n), cost(n);
	
	for(int i = 0; i < n; i++) {
		w[i] = rnd(1, 10);
		cost[i] = rnd(1, 10);
	}
	
	auto F = fast(n, W, w, cost);
	
	auto S = slow(n, W, w, cost);
	
	if(F < S) {
		cout << "WA: " << nl;
		
		cout << n << ' ' << W << nl;
		
		for(int i = 0; i < n; i++) {
			cout << w[i] << ' ' << cost[i] << nl;
		}
		
		cout << "Your answer: " << nl;
		
		cout << F << nl;
		
		cout << "Correct answer: " << nl;
		
		cout << S << nl;
		
		exit(0);
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	for(int tt = 1; ; tt++) {
		solve();
		cout << "Passed test: " << tt << nl;
	}
}

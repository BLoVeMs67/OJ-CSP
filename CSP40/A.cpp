// 202512
// A.集合

#include <bits/stdc++.h>
using namespace std;

bool act1(vector<int>& s, vector<int>& t)
{
    return s == t;
}

bool act2(vector<int>& s, vector<int>& t, vector<int>& A)
{
    int a = 0;
    for (int i = 0; i < s.size(); i++) a ^= A[s[i]-1];
    int b = 0;
    for (int i = 0; i < t.size(); i++) b ^= A[t[i]-1];
    return a == b;
}

int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<vector<int>> S(m), T(m);
    for (int i = 0, cnt; i < m; i++)
    {
        cin >> cnt;
        for (int j = 0, x; j < cnt; j++)
        {
            cin >> x;
            S[i].push_back(x);
        }
    }
    for (int i = 0, cnt; i < m; i++)
    {
        cin >> cnt;
        for (int j = 0, x; j < cnt; j++)
        {
            cin >> x;
            T[i].push_back(x);
        }
    }
    for (int i = 0, a1, a2; i < m; i++)
    {
        a1 = act1(S[i], T[i]);
        a2 = act2(S[i], T[i], a);
        if (a1 == a2) cout << "correct\n";
        else cout << "wrong\n";
    }
    return 0;
}
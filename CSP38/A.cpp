// 202506
// A. 正态分布

#include <bits/stdc++.h>
using namespace std;

int k, u, o, n;

int main()
{
    cin >> k;
    int x;
    for (int i = 0; i < k; i++)
    {
        cin >> u >> o >> n;
        x = (n - u)*100/o;
        cout << (x / 10+1) << ' ' << (x%10+1) << '\n';
    }
    return 0;
}
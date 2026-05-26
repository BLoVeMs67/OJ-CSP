// B.数字变换

#include <bits/stdc++.h>
using namespace std;
int n, m;
int k[1005];
int help[1<<9]; 

int f(int x, int k)
{
    return ((x*x + k*k) % 8) ^ k;
}

int g(int x, int k)
{
    int a = x >> 6;
    int b = (x >> 3) % 8;
    int c = x % 8;
    int g1 = b;
    int g2 = c ^ f(b, k);
    int g3 = a ^ f(c, k);
    return (g1 << 6) + (g2 << 3) + g3;
}

int kg(int x)
{
    for (int i = 1; i <= m; i++)
    {
        x = g(x, k[i]);
    }
    return x;
}

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> k[i];
    for (int i = 0; i < (1 << 9); i++) help[kg(i)] = i;
    for (int i = 1, a; i <= n; i++) 
    {
        cin >> a;
        cout << help[a] << ' ';
    }
    return 0;
}
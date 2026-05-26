// 202509
// A. 蒙特卡洛

#include <bits/stdc++.h>
using namespace std;

int n, a;
double x, y;
int main()
{
    cin >> n >> a;
    a *= a;
    int m = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> x >> y;
        if (x*x+y*y <= a) m++;
    }
    cout << (double)m*4.0/n;
    return 0;
}
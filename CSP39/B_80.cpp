// B. 水印检查

// 暴力只能80

#include <bits/stdc++.h>
using namespace std;

int n, L;
int grid[205][205];
bool help[5][9] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 1, 0, 0, 1, 0, 1},
    {1, 0, 0, 1, 1, 1, 1, 1, 0},
    {1, 0, 0, 0, 0, 1, 1, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 0, 0}
};

bool check(int x, int y, int k)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if ((grid[x+i][y+j] >= k) != help[i][j]) return false;
        }
    }
    return true;
}

int main()
{
    cin >> n >> L;
    int mx = INT_MIN;
    int mn = INT_MAX;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cin >> grid[i][j];
            mx = max(mx, grid[i][j]);
            mn = min(mn, grid[i][j]);
        }
    }
    for (int k = mn; k <= mx; k++)
    {
        
        for (int i = 1; i <= n - 4; i++)
        {
            for (int j = 1; j <= n - 8; j++)
            {
                if (check(i, j, k))
                {
                    cout << k << '\n';
                    goto cont;
                }
            }
        }
        cont:
    }
    return 0;
}
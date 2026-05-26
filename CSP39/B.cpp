// B. 水印检查

// 差分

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
int diff[66000];

int main()
{
    cin >> n >> L;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cin >> grid[i][j];
        }
    }

    for (int i = 1; i <= n - 4; i++)
    {
        for (int j = 1; j <= n - 8; j++)
        {
            // 计算当前窗口的k_min和k_max
            int k_min = 0, k_max = L - 1;
            for (int x = 0; x < 5; x++)
            {
                for (int y = 0; y < 9; y++)
                {
                    if (help[x][y])
                    {
                        k_max = min(k_max, grid[i+x][j+y]);
                    }
                    else
                    {
                        k_min = max(k_min, grid[i+x][j+y]+1);
                    }
                }
            }
            // 差分
            if (k_min <= k_max)
            {
                diff[k_min]++;
                diff[k_max+1]--;
            }
        }
    }
    int cnt = 0;
    for (int k = 0; k < L; k++)
    {
        cnt += diff[k];
        if (cnt > 0)
        {
            cout << k << '\n';
        }
    }
    return 0;
}
// B. 窗口

#include <bits/stdc++.h>
using namespace std;

int grid[2600][1500] = {0};
int N, M;
int chunk[11][4];

void paint(int x1, int y1, int x2, int y2, int c)
{
    for (int i = x1; i <= x2; i++)
    {
        for (int j = y1; j <= y2; j++)
        {
            grid[i][j] = c;
        }
    }
}

int main()
{
    cin >> N >> M;
    for (int i = 1; i <= N; i++)
    {
        //        x1            y1              x2              y2
        cin >> chunk[i][0] >> chunk[i][1] >> chunk[i][2] >> chunk[i][3];
        paint(chunk[i][0], chunk[i][1], chunk[i][2], chunk[i][3], i);
    }
    for (int i = 1, c, x, y; i <= M; i++)
    {
        cin >> x >> y;
        c = grid[x][y];
        if (c == 0)
        {
            cout << "IGNORED\n";
        }
        else
        {
            cout << c << '\n';
            paint(chunk[c][0], chunk[c][1], chunk[c][2], chunk[c][3], c);
        }
    }
    return 0;
}
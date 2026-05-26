// C.图片解码

#include <bits/stdc++.h>
using namespace std;

int n, m, Z, k, t;
int gr;
char ot[405][405];
char tmp[405][405];
int help[50005][6];

pair<int,int> trans(int x,int y)
{
    if(gr==0)
        return {x,y};

    if(gr==1)
        return {Z-y+1,x};

    if(gr==2)
        return {Z-x+1,Z-y+1};

    return {y,Z-x+1};
}

void rotate(int u, int v, int L)
{
    for (int i = 0; i < L; i++)
    {
        for (int j = 0; j < L; j++)
        {
            auto [x1,y1]=trans(u+i,v+j);
            auto [x2,y2]=trans(u+j,v+L-1-i);
            tmp[x2][y2]=ot[x1][y1];
        }
    }

    for (int i = 0; i < L; i++)
    {
        for (int j = 0; j < L; j++)
        {
            auto [x,y]=trans(u+i,v+j);
            ot[x][y]=tmp[x][y];
        }
    }
}

void op1(int u, int v, int L, int d, int r)
{
    int cnt1 = d/90;
    int cnt2 = (4-r) % 4; // 顺时针翻转次数
    cnt1 = (4 - cnt1) % 4;
    cnt2 = (4 - cnt2) % 4;
    gr = (gr + cnt2) % 4;
    while (cnt1--)
    {
        rotate(u, v, L);
    }
}

void op2(int u, int d, int l, int r, int o)
{
    if (o == 1) //上下
    {
        for (int i = u; i <= d; i++)
        {
            for (int j = l; j <= r; j++)
            {
                auto [x,y]=trans(i,j);
                tmp[d-i+u][j] = ot[x][y];
            }
        }
    }
    else // o == -1 左右
    {
        
        for (int j = l; j <= r; j++)
        {
            for (int i = u; i <= d; i++)
            {
                auto [x,y]=trans(i,j);
                tmp[i][r-j+l] = ot[x][y];
            }
        }
    
    }
    for (int i = u; i <= d; i++)
    {
        for (int j = l; j <= r; j++)
        {
            auto [x,y]=trans(i,j);
            ot[x][y] = tmp[i][j];
        }
    }
}

int main()
{
    gr = 0;
    cin >> Z;
    string s;
    for (int i = 1; i <= Z; i++)
    {
        cin >> s;
        for (int j = 1; j <= Z; j++)
        {
            ot[i][j] = s[j-1];
        }
    }
    cin >> k >> t;
    // 这不就是t吗
    // k--;
    // k /= 6;
    for (int i = t; i > 0; i--)
    {
        for (int j = 0; j < 6; j++)
        {
            cin >> help[i][j];
        }
    }

    for (int i = 1, op, u, v, L, d, r, l, o; i <= t; i++)
    {
        op = help[i][0];
        if (op == 1)
        {
            u = help[i][1];
            v = help[i][2];
            L = help[i][3];
            d = help[i][4];
            r = help[i][5];
            // 翻转次数 4 - 原先的 在整体mod4
            op1(u, v, L, d, r);
        }
        else // op == 2
        {
            u = help[i][1];
            d = help[i][2];
            l = help[i][3];
            r = help[i][4];
            o = help[i][5];
            // 翻回去就是了
            op2(u, d, l, r, o);
        }
    }
    n = Z;
    m = Z;
    while (gr--)
    {
        rotate(1, 1, Z);
    }
    for (int i = 1; i <= Z; i++)
    {
        if (ot[i][1] == '?')
        {
            n = i - 1;
            break;
        }
    }
    for (int j = 1; j <= Z; j++)
    {
        if (ot[1][j] == '?')
        {
            m = j - 1;
            break;
        }
    }
    cout << n << ' ' << m << '\n';
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            cout << ot[i][j];
        }
        cout << '\n';
    }
    return 0;
}
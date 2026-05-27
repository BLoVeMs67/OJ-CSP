// D. 造题计划（上）

// 暴力

#include <bits/stdc++.h>
using namespace std;

int a[200005];

vector<int> tmp;
bool found;
void dfs(vector<vector<int>>& grid, int from, int to, int parent)
{
    if (found) return;
    if (from == to)
    {
        found = true;
        return;
    }
    for (int i = 0, x; i < grid[from].size(); i++)
    {
        x = grid[from][i];
        if (x == parent) continue;
        tmp.push_back(a[x]);
        dfs(grid, x, to, from);
        if (found) return;
        tmp.pop_back();
    }
}

// 必须传入有序的
int mex(vector<int>& vec)
{
    int n = vec.size();
    for (int i = 0; i < n; i++)
    {
        if (vec[i] != i) return i;
    }
    return n;
}

int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    // grid[from][?] = to
    // grid[0] 弃用 
    vector<vector<int>> grid(n+1); 
    int x, y;
    for (int i = 1; i < n; i++)
    {
        cin >> x >> y;
        grid[x].push_back(y);
        grid[y].push_back(x);
    }
    for (int i = 1; i <= m; i++)
    {
        cin >> x >> y;
        // 从x到y
        // fix1
        tmp = vector<int>{a[x]};
        found = false;
        dfs(grid, x, y, 0);
        sort(tmp.begin(), tmp.end());
        cout << mex(tmp) << '\n';
    }
    return 0;
}
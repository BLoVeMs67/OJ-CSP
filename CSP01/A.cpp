// 201403
// A. 相反数

#include <bits/stdc++.h>
using namespace std;

int N;

int main()
{
    cin >> N;
    unordered_set<int> st;
    for (int i = 0, x; i < N; i++)
    {
        cin >> x;
        st.insert(x);
    }
    int diff = 0;
    for (int x : st)
    {
        if (!st.count(-x))
        {
            diff++;
        }
    }
    cout << (st.size()-diff)/2;
    return 0;
}
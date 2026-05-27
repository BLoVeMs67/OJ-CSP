// C. 命令行选项

// 质疑样例是何意味

#include <bits/stdc++.h>
using namespace std;

string pars;
int c[26] = {0};
int N;
int main()
{
    cin >> pars;
    int i = pars.size();
    while (i > 0)
    {
        i--;
        if (pars[i] == ':')
        {
            c[pars[--i]-'a'] = 2;
        }   
        else
        {
            c[pars[i]-'a'] = 1;
        }
    }
    cin >> N;
    cin.ignore();
    char t;
    for (int i = 1; i <= N; i++)
    {
        string line;
        getline(cin, line);

        stringstream ss(line);
        string word;
        ss >> word;
        cout << "Case " << i << ": ";
        map<int, string> mp;
        while (ss >> word)
        {
            // 规则1：只要不是以 '-' 开头，说明遇到了普通参数（如 documents），立刻刹车！
            if (word[0] != '-') {
                break; 
            }
            
            // 规则2：格式不合法（比如只有 "-" 或者 "-1"），立刻刹车！
            if (word.length() != 2 || word[1] < 'a' || word[1] > 'z') {
                break;
            }
            
            t = word[1];
            
            // 规则3：不在合法选项列表中（如 -c），立刻刹车！（绝对不能用 continue！）
            if (c[t-'a'] == 0) {
                break; 
            }


            if (c[t-'a'] == 1)
            {
                mp[t-'a'] = "";
            }
            else if (c[t-'a'] == 2)
            {
                ss >> word;
                mp[t-'a'] = word;
            }
            else if (c[t-'a'] == 0)
            {
                continue;
            }
            
        }
        for (auto [k, v]: mp)
        {
            if (v == "")
            {
                cout << "-" << (char)(k + 'a') << " ";

            }
            else
            {
                cout << "-" << (char)(k + 'a') << " " << v << ' ';
            }
        }
        cout << '\n';
    }
    return 0;
}
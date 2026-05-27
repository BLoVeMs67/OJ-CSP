// C. HTTP 头信息

#include <bits/stdc++.h>
using namespace std;



int S, D;
struct Node {
    char data;
    shared_ptr<Node> left;
    shared_ptr<Node> right;

    Node(char d) : data(d), left(nullptr), right(nullptr) {}
    Node() : data('\0'), left(nullptr), right(nullptr) {}
};
string huffman(string man, shared_ptr<Node> root);
shared_ptr<Node> rebuildHuffmanTree(const string& s, int& index) {
    if (index >= s.length()) return nullptr;

    if (s[index] == '1') {
        index++; // 跳过'1'
        char ch = s[index++]; // 读取字符
        return make_shared<Node>(ch);
    } else if (s[index] == '0') {
        index++; // 跳过'0'
        auto node = make_shared<Node>();
        node->left = rebuildHuffmanTree(s, index);
        node->right = rebuildHuffmanTree(s, index);
        return node;
    }
    return nullptr;
}

// // 辅助函数：打印树结构（前序遍历）
// void printTree(const shared_ptr<Node>& root, string prefix = "") {
//     if (!root) return;

//     if (root->data != '\0') {
//         cout << prefix << "Leaf: " << root->data << endl;
//     } else {
//         cout << prefix << "Internal Node" << endl;
//     }
//     printTree(root->left, prefix + "  ");
//     printTree(root->right, prefix + "  ");
// }

// id -> key
struct kv{
    string key;
    string value;
};

string k, v;


// // 不应该print的时候解码，因为可能多次解码
// void printkv(kv node, shared_ptr<Node> root)
// {
//     cout << huffman(node.key, root) << ": " << huffman(node.value, root) << '\n';
// }

void printkv(kv node)
{
    cout << node.key << ": " <<node.value << '\n';
}

void pushd(kv node, vector<kv>& d)
{
    d.erase(d.end()-1);
    d.insert(d.begin()+1, node);
}

int uid(int i)
{
    if (i > S) i -= S;
    return i;
}

string huffman(string man, shared_ptr<Node> root)
{
    if (man.empty()) return man;
    if (man[0] != 'H')
    {
        return man;
    }
    if (man.size()>=2 && man[1] == 'H')
    {
        string res(man.begin()+1, man.end());
        return res;
    }
    string hex = string(man.begin()+1, man.end());
    string dataHex = hex.substr(0, hex.size() - 2);
    int p = hex.back() - '0';
   
    string bits;
    for (char c : dataHex)
    {
        int val = isdigit(c) ? c - '0' : c - 'a' + 10;
        for (int i = 3; i >= 0; i--)
        {
            bits += ((val >> i) & 1) ? '1' : '0';
        }
    }
    if (p)
    {
        bits.resize(bits.size() - p);
    }

    string res;
    auto cur = root;
    for (char bit : bits)
    {
        cur = (bit == '0') ? cur->left : cur->right;
        if (cur->data != '\0')
        {
            res += cur->data;
            cur = root;
        }
    }
    return res;
}

int main() {
    cin >> S >> D;
    vector<kv> s(S+1);
    vector<kv> d(D+1);
    for (int i = 1; i <= S; i++)
    {
        cin >> k >> v;
        s[i] = kv{k, v};
    }


    string encodedTree; // 示例：0表示内部节点，1表示叶子节点
    cin >> encodedTree;
    int index = 0;
    auto root = rebuildHuffmanTree(encodedTree, index);

    int N;
    cin >> N;
    for (int i = 1, op, id; i <= N; i++)
    {
        cin >> op;
        if (op == 1)
        {
            cin >> id;
            if (id > S)
            {
                id = uid(id);
                printkv(d[id]);
            }
            else
            {
                printkv(s[id]);
            }
        }
        else if (op == 2)
        {
            cin >> id;
            if (id == 0)
            {
                kv node;
                cin >> node.key >> node.value;
                node.key = huffman(node.key, root);
                node.value = huffman(node.value, root);
                printkv(node);
                pushd(node, d);
            }
            else
            {
                kv node;
                cin >> node.value;
                node.value = huffman(node.value, root);
                if (id > S)
                {
                    id = uid(id);
                    // 走s
                    node.key = d[id].key;
                    printkv(node);
                    pushd(node, d);
                }
                else
                {
                    node.key = s[id].key;
                    printkv(node);
                    pushd(node, d);
                }
            }
        }
        else // op == 3
        {
            cin >> id;
            if (id == 0)
            {
                kv node;
                cin >> node.key >> node.value;
                node.key = huffman(node.key, root);
                node.value = huffman(node.value, root);
                printkv(node);
            }
            else
            {
                kv node;
                cin >> node.value;
                node.value = huffman(node.value, root);
                if (id > S)
                {
                    id = uid(id);
                    // 走s
                    node.key = d[id].key;
                    printkv(node);
                }
                else
                {
                    node.key = s[id].key;
                    printkv(node);
                }
            }
        }
    }

    // cout << "Rebuilt Huffman Tree:" << endl;
    // printTree(root);

    return 0;
}
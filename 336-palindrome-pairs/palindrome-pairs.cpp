class Solution {
public:
    struct Node {
        int next[26];
        int index = -1;
        vector<int> pal;

        Node() {
            fill(next, next + 26, -1);
        }
    };

    vector<Node> trie;

    // Manacher's algorithm
    void preprocess(const string& s, vector<bool>& pre,
                    vector<bool>& suf) {
        int n = s.size();
        pre.assign(n + 1, false);
        suf.assign(n + 1, false);

        pre[0] = suf[n] = true;

        vector<int> d1(n), d2(n);

        // Odd-length palindromes
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 1 :
                    min(d1[l + r - i], r - i + 1);

            while (i - k >= 0 && i + k < n &&
                   s[i - k] == s[i + k])
                k++;

            d1[i] = k;

            if (i - k + 1 == 0)
                pre[i + k] = true;

            if (i + k == n)
                suf[i - k + 1] = true;

            if (i + k - 1 > r) {
                l = i - k + 1;
                r = i + k - 1;
            }
        }

        // Even-length palindromes
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 :
                    min(d2[l + r - i + 1], r - i + 1);

            while (i - k - 1 >= 0 && i + k < n &&
                   s[i - k - 1] == s[i + k])
                k++;

            d2[i] = k;

            if (i - k == 0)
                pre[i + k] = true;

            if (i + k == n)
                suf[i - k] = true;

            if (i + k - 1 > r) {
                l = i - k;
                r = i + k - 1;
            }
        }
    }

    vector<vector<int>> palindromePairs(vector<string>& words) {
        trie.clear();
        trie.emplace_back();

        int n = words.size();
        vector<vector<bool>> pre(n), suf(n);
        vector<vector<int>> ans;

        // Insert reversed words into Trie
        for (int i = 0; i < n; i++) {
            preprocess(words[i], pre[i], suf[i]);

            int node = 0;

            for (int j = (int)words[i].size() - 1; j >= 0; j--) {
                if (pre[i][j + 1])
                    trie[node].pal.push_back(i);

                int c = words[i][j] - 'a';

                if (trie[node].next[c] == -1) {
                    trie[node].next[c] = trie.size();
                    trie.emplace_back();
                }

                node = trie[node].next[c];
            }

            trie[node].index = i;
            trie[node].pal.push_back(i);
        }

        // Search for palindrome pairs
        for (int i = 0; i < n; i++) {
            int node = 0;
            int len = words[i].size();

            for (int j = 0; j < len; j++) {
                int idx = trie[node].index;

                if (idx != -1 && idx != i && suf[i][j])
                    ans.push_back({i, idx});

                int c = words[i][j] - 'a';
                node = trie[node].next[c];

                if (node == -1)
                    break;
            }

            if (node == -1)
                continue;

            for (int idx : trie[node].pal) {
                if (idx != i)
                    ans.push_back({i, idx});
            }
        }

        return ans;
    }
};
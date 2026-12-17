class Solution {
public:
    struct Node{
        char leftCh, rightCh;
        int preLen, sufLen, best, len;

        Node(){
            leftCh = '#';
            rightCh = '#';
            preLen = 0;
            sufLen = 0;
            best = 0;
            len = 0;
        }

        Node(char c){
            leftCh= c;
            rightCh = c;
            preLen = 1;
            sufLen = 1;
            best = 1;
            len = 1;
        }
    };

    vector<Node> tree;
    string s;

    Node merge(const Node &l, const Node &r) {
    if (l.len == 0) return r;
    if (r.len == 0) return l;

    Node res;
    res.len = l.len + r.len;
    res.leftCh = l.leftCh;
    res.rightCh = r.rightCh;

    // prefix
    res.preLen = l.preLen;
    if (l.preLen == l.len && l.rightCh == r.leftCh)
        res.preLen = l.len + r.preLen;

    // suffix
    res.sufLen = r.sufLen;
    if (r.sufLen == r.len && l.rightCh == r.leftCh)
        res.sufLen = r.len + l.sufLen;

    // best
    res.best = max(l.best, r.best);
    if (l.rightCh == r.leftCh)
        res.best = max(res.best, l.sufLen + r.preLen);

    return res;
}
    void update(int node, int l, int r, int idx, char c){
        if(l == r){
            tree[node] = Node(c);
            return;
        }
        int mid = (l + r)/2;

        if(idx <= mid){  //left
            update(2*node, l, mid, idx, c);
        }
        else{
            update(2*node + 1, mid + 1, r, idx, c);
        }
        tree[node] = merge(tree[2*node], tree[2*node + 1]);
    }

    void build(int node, int l, int r){
        if(l == r){
            tree[node] = Node(s[l]);
            return;
        }

        int mid = (l + r)/2;

        build(2*node, l, mid);
        build(2*node + 1, mid+1, r);

        tree[node] = merge(tree[2*node], tree[2*node + 1]);
    }
    vector<int> longestRepeating(string s, string queryCharacters, vector<int>& queryIndices) {
        int n = s.length();
        int k = queryIndices.size();
        tree.assign(4*n + 4, Node());
        this->s = s;

        build(1, 0, n - 1);

        vector<int> ans;
        for(int i = 0; i < k; i++){
            int idx = queryIndices[i];
            char c = queryCharacters[i];

            this->s[idx] = c;

            update(1, 0, n - 1, idx, c);

            ans.push_back(tree[1].best); //root best
        }
        return ans;
    }
};
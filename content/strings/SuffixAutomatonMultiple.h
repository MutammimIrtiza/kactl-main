/**
 * Author:
 * Date: 
 * Description:
 */
// Automaton that accepts all substrings of input strings.
// Each state represents a set of substrings sharing the exact same endpos set.
// Substrings in state u form a contiguous length interval [len(link(u)) + 1, len(u)].
// Suffix Link: State containing the longest suffix of u (has larger endpos set, smaller len) (forms a tree).
// Transitions: Transition u --c--> v appends 'c' to all strings in u into state v (len(v) >= len(u) + 1).
// edtaid, ektapos: any string id in which the state occurs, and the 1-based ending-position in that string.
// for 1 string's distinct substr count for every prefix, do ans += koyta(last) after each character.
// ends vector: contains (state, string_ID, pos_in_string) for EVERY character inserted.
// These are to be propagated via links for solving problems.
struct SAM {
    struct State {
        int link = -1, len = 0, ektapos = 0, ektaid = -1;
        map<char,int> next;
    };
    struct Endpoint {
        int state, id, pos;
    };
    vector<State> st;
    vector<vector<int>> g;      // suffix-link tree
    vector<int> end_count;      // helps occ. ignore this.
    vector<Endpoint> ends;      
    vector<long long> occ;      // total occurences
    vector<int> finals; // suffix. follow links to visit all.
    int sz, last;
    SAM(int N = 0) {
        int cap = 2*N + 5;
        st.reserve(cap); st.emplace_back(); 
        g.resize(cap); ends.reserve(N);
        end_count.assign(cap, 0);
        sz = 1; last = 0;
    }
    void extend(char c, int id = -1, int pos = -1) {
        auto it = st[last].next.find(c);
        if (it != st[last].next.end()) { // NOT for one string
            int q = it->second;
            if (st[q].len == st[last].len + 1)
                last = q;
            else {
                int cl = sz++;
                State cp = st[q];
                cp.len = st[last].len + 1;
                st.push_back(cp);
                int p = last;
                while (p != -1) {
                    auto jt = st[p].next.find(c);
                    if(jt == st[p].next.end() || jt->second!=q)
                        break;
                    jt->second = cl;
                    p = st[p].link;
                }
                st[q].link = cl;
                last = cl;
            }
        } else {
            int cur = sz++;
            st.emplace_back();
            st[cur].len = st[last].len + 1;
            st[cur].ektapos = (pos == -1 ? st[cur].len : pos);
            st[cur].ektaid = id;
            int p = last;
            while (p != -1 && !st[p].next.count(c)) {
                st[p].next[c] = cur;
                p = st[p].link;
            }
            if (p == -1) st[cur].link = 0;
            else {
                int q = st[p].next.find(c)->second;
                if (st[p].len + 1 == st[q].len)
                    st[cur].link = q;
                else {
                    int cl = sz++;
                    State cp = st[q];
                    cp.len = st[p].len + 1;
                    st.push_back(cp);
                    while (p != -1) {
                        auto jt = st[p].next.find(c);
                        if (jt == st[p].next.end() || jt->second != q)
                            break;
                        jt->second = cl;
                        p = st[p].link;
                    }
                    st[q].link = st[cur].link = cl;
                }
            }
            last = cur;
        }
        end_count[last]++;
        if (id != -1) ends.push_back({last, id, pos});
    }
    void add_string(const string& s, int id = -1) {
        last = 0;
        rep(i, 0, (int)s.size()) extend(s[i], id, i+1);
        finals.push_back(last);
    }
    void build_tree() {
        rep(i,0,sz) g[i].clear();
        rep(i,1,sz) g[st[i].link].push_back(i);
    }
    long long koyta(int v) const {
        return st[v].len - st[st[v].link].len; // v != 0
    }
    long long distinct_substrings() const { 
        long long ans = 0;
        rep(i,1,sz) ans += koyta(i);
        return ans;
    }
    void calc_occ() { // after adding all strings
        occ.assign(sz, 0);
        int mx = 0;
        rep(i,0,sz) {
            occ[i] = end_count[i];
            mx = max(mx, st[i].len);
        }
        vector<int> cnt(mx+1), ord(sz);
        rep(i,0,sz) cnt[st[i].len]++;
        L(i,1,mx) cnt[i] += cnt[i-1];
        R(i,sz-1,0) ord[--cnt[st[i].len]] = i;
        for (int i = sz-1; i > 0; i--) {
            int v = ord[i];
            if (st[v].link != -1)
                occ[st[v].link] += occ[v];
        }
    }
};
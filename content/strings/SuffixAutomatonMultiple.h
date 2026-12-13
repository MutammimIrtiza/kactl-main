/**
 * Author:
 * Date: 
 * Description:
 */
// dont use define int long long
// Automaton that accepts all substrings of input strings.
// Transitions: Transition u --c--> v appends 'c' to all strings in u into state v (len(v) >= len(u) + 1).
// Substrings in state u form a contiguous length interval [len(link(u)) + 1, len(u)].
// Suffix Link: State containing the longest suffix of u (has larger endpos set, smaller len) (forms a tree).
// for 1 string's distinct substr count for every prefix, do ans += koyta(last) after each character.

// Each state represents a set of substrings sharing the exact same endpos set.
// Endpos set of a substring : SET of (stringID, endPosInStr)
// visualize all occcurences of the largest...
// [doesnt need to be in a single string, or in every string]...
// The smaller ones occur at exactly those occurences.

// ends vector: contains (string_ID, pos_in_string, state) for EVERY character inserted.
// this tells state : you are present in string_ID 
// (i.e. all substrings you hold are present in in string_ID)
// but the ancestors dont know that they are also present in string_ID. so small to large.
// clones are states too. but they are not directly in ANY string_ID.

// each leaf's longest string = a prefix of the whole string
// number of leaves = number of prefixes occuring exactly once
// for leaves, size of endpos set = 1. For inner nodes, >= 2
struct SAM {
    struct State { 
        int link = -1, len = 0;
        array<int, 26> next;
        State() { next.fill(-1); }
    };
    struct Endpoint {
        int id, pos, state;
    };
    vector<State> st;           // the only mandatory
    vector<vector<int>> g;      // suffix-link tree
    vector<Endpoint> ends;      // everything for propagation
    vector<long long> occ;      // total occurences. long long
    vector<int> end_count;      // helps occ. ignore this.
    int sz, last;
    SAM(int N = 0) {
        int cap = 2*N + 5;
        st.reserve(cap); st.emplace_back(); 
        g.resize(cap); ends.reserve(N);
        end_count.assign(cap, 0);
        sz = 1; last = 0;
    }
    void extend(char c, int pos, int id = 1) {
        int x = c - 'a'; // lowercase alphabet
        int q = st[last].next[x];
        if (q != -1) { // NOT for one string
            if (st[q].len == st[last].len + 1)
                last = q;
            else {
                int cl = sz++;
                State cp = st[q];
                cp.len = st[last].len + 1;
                st.push_back(cp);
                int p = last;
                while (p != -1) {
                    if (st[p].next[x] != q) break;
                    st[p].next[x] = cl;
                    p = st[p].link;
                }
                st[q].link = cl;
                last = cl;
            }
        } else {
            int cur = sz++;
            st.emplace_back();
            st[cur].len = st[last].len + 1;
            int p = last;
            while (p != -1 && st[p].next[x] == -1) {
                st[p].next[x] = cur;
                p = st[p].link;
            }
            if (p == -1) st[cur].link = 0;
            else {
                q = st[p].next[x];
                if (st[p].len + 1 == st[q].len)
                    st[cur].link = q;
                else {
                    int cl = sz++;
                    State cp = st[q];
                    cp.len = st[p].len + 1;
                    st.push_back(cp);
                    while (p != -1) {
                        if (st[p].next[x] != q) break;
                        st[p].next[x] = cl;
                        p = st[p].link;
                    }
                    st[q].link = st[cur].link = cl;
                }
            }
            last = cur;
        }
        end_count[last]++;
        ends.push_back({id, pos, last});
    }
    void add_string(const string& s, int id = 1) {
        last = 0;
        rep(i, 0, (int)s.size()) extend(s[i], i+1, id);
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
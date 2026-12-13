/**
 * Author:
 * Date: 
 * Description:
 */
#include "SegmentTreeIterative.h"

struct SegTree2D {
    int nx, mx = 1;
    vector<vector<int>> ys;
    vector<Seg> segs;
    SegTree2D(int _nx) : nx(_nx) {
        while (mx < nx) mx <<= 1;
        ys.resize(2 * mx);
        segs.resize(2 * mx);
    }
    // Call for every (x, y) that will be updated
    void fakeUpdate(int x, int y) {
        for (int p = x + mx; p >= 1; p >>= 1) {
            ys[p].push_back(y);
        }
    }
    void init() { // call after all fakeUpdates
        for (int p = 1; p < 2 * mx; ++p) {
            auto& v = ys[p];
            sort(v.begin(), v.end());
            v.erase(unique(v.begin(), v.end()), v.end());
            segs[p] = Seg((int)v.size());
        }
    }
    int y_idx(int p, int y) const {
        const auto& v = ys[p];
        return lower_bound(v.begin(), v.end(), y) - v.begin();
    }
    void upd(int x, int y, int val) {
        for (int p = x + mx; p >= 1; p >>= 1) {
            segs[p].upd(y_idx(p, y), val);
        }
    }
    // Query max on inclusive [x1, x2] x [y1, y2]
    int qry(int x1, int x2, int y1, int y2) {
        if (x1 > x2 || y1 > y2) return -inf;
        int res = -inf;
        for (int l = x1+mx, r = x2+mx+1;  l<r;  l>>=1, r>>=1) {
            if (l & 1) {
                const auto& v = ys[l];
                int ly = lower_bound(all(v), y1) - v.begin();
                int ry = upper_bound(all(v), y2) - v.begin();
                res = max(res, segs[l].qry(ly, ry));
                ++l;
            }
            if (r & 1) {
                --r;
                const auto& v = ys[r];
                int ly = lower_bound(all(v), y1) - v.begin();
                int ry = upper_bound(all(v), y2) - v.begin();
                res = max(res, segs[r].qry(ly, ry));
            }
        }
        return res;
    }
};
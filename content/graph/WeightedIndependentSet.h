/**
 * Author: OpenAI
 * Date: 2026-10-21
 * License: CC0
 * Description: Finds a maximum-weight independent set in a bipartite graph.
 *  The graph is given by the neighbours of each left vertex. Returns the
 *  maximum weight and a boolean vector marking the selected vertices, with
 *  the left vertices first. Weights must be non-negative.
 * Time: $O(V^2\sqrt E)$ with PushRelabel
 * Status: tested
 */
#include "PushRelabel.h"
pair<ll, vector<bool>> weightedIndependentSet(const vector<vi>& g,
		const vector<ll>& wl, const vector<ll>& wr) {
	int n = sz(wl), m = sz(wr), s = n + m, t = s + 1;
	PushRelabel flow(t + 1);
	ll total = 0;
	rep(i,0,n) {
		flow.addEdge(s, i, wl[i]);
		total += wl[i];
		for (int j : g[i]) flow.addEdge(i, n + j, LLONG_MAX / 4);
	}
	rep(j,0,m) {
		flow.addEdge(n + j, t, wr[j]);
		total += wr[j];
	}
	ll cut = flow.calc(s, t);

	vector<bool> inSet(n + m);
	rep(i,0,n) inSet[i] = flow.leftOfMinCut(i);
	rep(j,0,m) inSet[n + j] = !flow.leftOfMinCut(n + j);
	return {total - cut, inSet};
}

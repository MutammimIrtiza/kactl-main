/**
 * Author: Simon Lindholm
 * Date: 2019-12-31
 * License: CC0
 * Source: folklore
 * Description: Eulerian undirected/directed path/cycle algorithm.
 * Graph should be connected.
 * Input should be a vector of (dest, global edge index), where
 * for undirected graphs, forward/backward edges have the same index.
 * Returns a list of nodes in the Eulerian path/cycle with src at both start and end, or
 * empty list if no cycle/path exists.
 * To get edge indices back, add .second to s and ret.
 * EULER PATH CONDITIONS:
 * For Undirected graph, euler path exists iff number of vertices with odd degree is 0 or 2 [if 0, start can be any node. But if 2, start must be either of the 2 odd degree vertices].
 * For Directed graph, euler path exists in 2 cases : (1) every node has indeg = outdeg [in this case, start can be any node] and (2) one node has outdeg=indeg+1 AND another has indeg=outdeg+1 AND all others are balanced [in this case, start must be the node with outdeg=indeg+1]
 * EULER TOUR CONDITIONS:
 * For Undirected graph, exists iff number of verticew with odd degree is 0.
 * For Directed graph, exists iff every vertex is balanced.
 * Time: O(V + E)
 * Status: stress-tested
 */
#pragma once

vi eulerWalk(vector<vector<pii>>& gr, int nedges, int src=0) {
	int n = sz(gr);
	vi D(n), its(n), eu(nedges), ret, s = {src};
	D[src]++; // to allow Euler paths, not just cycles
	while (!s.empty()) {
		int x = s.back(), y, e, &it = its[x], end = sz(gr[x]);
		if (it == end){ ret.push_back(x); s.pop_back(); continue; }
		tie(y, e) = gr[x][it++];
		if (!eu[e]) {
			D[x]--, D[y]++;
			eu[e] = 1; s.push_back(y);
		}}
	for (int x : D) if (x < 0 || sz(ret) != nedges+1) return {};
	return {ret.rbegin(), ret.rend()};
}

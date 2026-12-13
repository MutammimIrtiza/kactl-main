/**
 * Author: 
 * Description: Subtree of a node is [ in[node]...out[node] ].
 * The node itself is [ in[node]...in[node] ].
 * Two possible operations using one BIT are : (1) Subtree add + Node value query. 
 * (2) Node add + Root-to-node sum query (and so any path sum query). Both (1) and (2) have the same BIT update (add +1 to in[node] and -1 to out[node]+1) and the same query (prefix sum upto in[node])
 * But combining all operations will need lazy seg + HLD
 * Time: 
 * Status: 
 */
vll in(N), out(N);   ll timer = -1;
void euler_tour(ll node, ll par) {
    in[node] = ++timer;
    for(ll ch : gr[node]) {
        if(ch == par) continue;
        euler_tour(ch, node);
    }
    out[node] = timer;
}
//  usage :
    euler_tour(1, 0);
    vll flat_tree(n);
    L(i, 1, n) flat_tree[in[i]] = a[i];
    sumSeg seg(flat_tree);
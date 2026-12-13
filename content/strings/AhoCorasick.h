/**
 * Author:
 * Date: 
 * Description:
 */
#pragma once
// each state of the automaton is a prefix of some string.
// suffix link of current state is the state which is the longest suffix of current state.
// terminal link is the first state in the chain of suffix links having output = true
// if no valid link/terminal link exists, it points to root (0)
// suffix links form a tree. (also terminal links)
// usually if you visit a node and do sth, you probably also want to visit all terminal links and do the same
// length of path to root following term links : O(root(n)) !
struct Aho{
 static const int K=26; // alphabet size
 struct Vertex{
    int next[K],link,term_link; // suffix link, terminal link
    bool output; // true if this node is end of some pattern
    vector<int> ids; // pattern ids ending here
    int len;
    Vertex(){
      fill(begin(next), end(next), -1);
      link=-1;  term_link=-1;  output=false;  len=0; 
    } 
  };
 vector<Vertex> t = {Vertex()}; // root = state 0
 void add_string(const string& s,int id){
  int v=0;
  for(char ch:s){
   int c=ch-'a';
   if(t[v].next[c] == -1){
     t[v].next[c] = t.size();  t.emplace_back(); 
   }
   v=t[v].next[c]; 
  }
  t[v].output=true; t[v].ids.push_back(id); 
 }
 void build_automaton(){ // build the automaton T.T
  queue<int> q;
  t[0].link=0;  t[0].term_link=0;
  for(int c=0;  c<K;  c++){
   int u=t[0].next[c];
   if(u!=-1){ t[u].link=0; q.push(u); t[u].len=1; }
   else t[0].next[c]=0;// missing edge from root loops to root
  } 
  while(!q.empty()){
   int v=q.front(); q.pop();
   for(int c=0;  c<K;  c++){
    int u=t[v].next[c];
    if(u!=-1){ // compute suffix link
     t[u].link = t[t[v].link].next[c];
     t[u].len = t[v].len+1; 
     q.push(u); 
    }
    else t[v].next[c] = t[t[v].link].next[c]; 
  }
   // compute terminal link
   if(t[t[v].link].output) t[v].term_link = t[v].link;
   else t[v].term_link = t[t[v].link].term_link; 
  } 
 }
 void form_tree(){
    gr.resize(t.size());
    L(state,1,t.size()-1){
     gr[t[state].term_link].push_back(state); 
    } 
  }
};
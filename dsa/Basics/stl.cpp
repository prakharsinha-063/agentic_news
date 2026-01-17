#include<bits/stdc++.h>
using namespace std;
int main(){
  vector<int> v(5);
  v={1,2,3,4,5};
  // cout<<(v.back());
  for(auto it:v){
    // cout<<it<<" ";
  }
  deque<int>dq;
  dq.push_back(10);
  dq.emplace_back(20);
  dq.push_front(100);
  dq.emplace_front(200);
  cout<<dq.back();

}
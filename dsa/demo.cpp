#include<bit/stdc++.h>
using
vector < int > sortedArray(vector < int > a, vector < int > b) {
    // Write your code here
    //brute force approach 
    set<int> st;
    for(int i=0;i<a.size();a++){
        st.insert(a[i]);
    }
    for(int i=0;i<b.size();b++){
        st.insert(b[i]);
    }
    vector<int> union(st.size());
    int i=0;
    for(auto it:st){
        union[i]=it;
        i++;
    }
    return union;
}
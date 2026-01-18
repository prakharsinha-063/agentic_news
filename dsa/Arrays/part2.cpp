#include <bits/stdc++.h> 
vector<int> leftrotateArrayby1(vector<int>& arr, int n) {
    // Write your code here.
    int temp=*(arr.begin());
    for(int i=1;i<n;i++){
        arr[i-1]=arr[i];
    }arr[n-1]=temp;
    return arr;
}
---------------------------
vector<int> LeftrotateArray(vector<int>arr, int d) {
    // Write your code here.
    //brute force method
    // int n=arr.size();
    // d=d%n;
    // //copying the array
    // int temp[1000];
    // for(int i=0;i<d;i++){
    //     temp[i]=arr[i];
    // }
    // //shifting the peeche ka elements
    // for(int i=d;i<n;i++){
    //     arr[i-d]=arr[i];
    // }
    // //end me temp k values daalna
    // for(int i=0;i<d;i++){
    //     arr[n-d+i]=temp[i];
    // }
    // return arr;

    //optimal
    int n=arr.size();
    d=d%n;
    reverse(arr.begin(),arr.begin()+d);
    reverse(arr.begin()+d,arr.begin()+n);
    reverse(arr.begin(),arr.begin()+n);
    return arr;


}

-----------------------------
class Solution {
public:
    void moveZeroes(vector<int>& arr) {
        //brute force
        // vector<int> temp;
        // for(int i=0;i<arr.size();i++){
        //     if(arr[i]!=0) temp.push_back(arr[i]);
        // }
        // for(int i=0;i<temp.size();i++){
        //     arr[i]=temp[i];
        // }
        // for(int i=temp.size();i<arr.size();i++){
        //     arr[i]=0;
        // }

        //optimal approach
        int j=-1;
        for(int i=0;i<arr.size();i++){
            if(arr[i]==0){
                j=i;
                break;
            }
        }
        if (j==-1) return;
        for(int i=j+1;i<arr.size();i++){
            if(arr[i]!=0){
                swap(arr[i],arr[j]);
                j++;
            }
        }

    }
};

------------------------------
int linearSearch(int *arr, int n, int x)
{
    //Write your code here
    for(int i=0;i<n;i++){
        if(arr[i]==x) return i;
    }
    return -1;
}
------------------------------------
#include<bits/stdc++.h>
vector < int > sortedArray(vector < int > a, vector < int > b) {
    // Write your code here
    //brute force approach 
    // set<int> st;
    // for(int i=0;i<a.size();i++){
    //     st.insert(a[i]);
    // }
    // for(int i=0;i<b.size();i++){
    //     st.insert(b[i]);
    // }
    // vector<int> uni(st.size());
    // int i=0;
    // for(auto it:st){
    //     uni[i++]=it;
    // }
    // return uni;

    int n1=a.size();
    int n2=b.size();
    int i=0;
    int j=0;
    vector<int>uniArr;
    while(i<n1 && j<n2){
        if(a[i]<=b[j]){
            if(uniArr.size()==0 || uniArr.back()!=a[i]){
                uniArr.push_back(a[i]);
            }
            i++;
        }else{
            if(uniArr.size()==0 || uniArr.back()!=b[j]){
                uniArr.push_back(b[j]);
            }
            j++;
        }
    }
    while(j<n2){
        if(uniArr.size()==0 || uniArr.back()!=b[j]){
                uniArr.push_back(b[j]);
            }
            j++;
    }    
    while(i<n1){
        if(uniArr.size()==0 || uniArr.back()!=a[i]){
            uniArr.push_back(a[i]);
        }
        i++;
    }
    return uniArr;
}

------------------------------------------------


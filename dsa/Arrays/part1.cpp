#include <bits/stdc++.h> 
int largestElement(vector<int> &arr, int n) {
    //brute force
    // sort(arr.begin(),arr.end());
    // return arr[n-1];

    //optimal method
    int largest=*(arr.begin());
    for(vector<int>::iterator it=arr.begin()+1;it!=arr.end();it++){
        largest=(*(it)>largest?largest=*(it):largest);
    }
    return largest;
}

---------------------------------------------------------------------------
#include <bits/stdc++.h> 
int findSecondLargest(int n, vector<int> &arr)
{
    // Write your code here.
    //brute
    // sort(arr.begin(),arr.end());
    // int slargest=-1;
    // for(int i=n-2;i>=0;i--){
    //     if(arr[i]!=arr[n-1]){
    //         slargest=arr[i];
    //         break;
    //     }
    // }
    // return slargest;

    //better 2 passes
    // int largest=arr[0];
    // int slargest=INT_MIN;
    // for(int i=1;i<n;i++){
    //     largest=(arr[i]>largest?arr[i]:largest);
    // }
    // for(int i=0;i<n;i++){
    //     if(arr[i]<largest && arr[i]>slargest){
    //         slargest=arr[i];
    //     }
    // }
    // if(slargest==INT_MIN) return -1;
    // return slargest;

    //best
    int largest=arr[0];
    int slargest=INT_MIN;
    for(int i=1;i<n;i++){
        if(arr[i]>largest){
            slargest=largest;
            largest=arr[i];
        }else{
            if(arr[i]<largest && arr[i]>slargest){
                slargest=arr[i];
            }
        }

    }
    if(slargest==INT_MIN) return -1;
    return slargest;

} 

---------------------------------------------------------------------------
int isSorted(int n, vector<int> arr) {
    // Write your code here.
    for(int i=1;i<n;i++){
        if(arr[i]>=arr[i-1]){}
        else{
            return false;
        }
    }
    return true;
    
}
---------------------------------------------------------------------------
class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        //brute
        // set<int>st;
        // st.insert(nums.begin(),nums.end());
        // int index=0;
        // for(auto it:st){
        //     nums[index]=it;
        //     index++;
        // }
        // return st.size();  

        //optimal
        int i=0;
        for(int j=1;j<nums.size();j++){
            if(nums[i]!=nums[j]){
                nums[i+1]=nums[j];
                i++;
            }
        }
        return i+1;


    }
};


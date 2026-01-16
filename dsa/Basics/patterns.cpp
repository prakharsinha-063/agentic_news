#include<iostream>
using namespace std;
void pattern22(int n){
  for(int i=0;i<2*n-1;i++){
    for(int j=0;j<2*n-1;j++){
      int top=i;
      int left=j;
      int bottom=2*n-1-i-1;
      int right=2*n-1-j-1;
      cout<<n-min(min(top,bottom),min(left,right));
    }cout<<endl;
  }
}
void pattern21(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
      ((i==0)||(i==n-1)||(j==0)||(j==n-1))?cout<<"*":cout<<" ";
    }cout<<endl;
  }
}
void pattern20(int n){
  for(int i=0;i<2*n-1;i++){
    //stars space star
    int str,spc;
    i<n?str=i+1:str=2*n-i-1;
    i<n?spc=2*n-2*i-2:spc=2*i-2*n+2;
    for(int j=0;j<str;j++){
      cout<<"*";
    }
    for(int j=0;j<spc;j++){
      cout<<"-";
    }
    for(int j=0;j<str;j++){
      cout<<"*";
    }cout<<endl;

  }
}
void pattern19(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<n-i;j++){
      cout<<"*";
    }
    for(int j=0;j<2*i;j++){
      cout<<"-";
    }
    for(int j=0;j<n-i;j++){
      cout<<"*";
    }
    cout<<endl;
  }
  for(int i=0;i<n;i++){
    for(int j=0;j<i+1;j++){
      cout<<"*";
    }
    for(int j=0;j<2*n-2*i-2;j++){
      cout<<"-";
    }
    for(int j=0;j<i+1;j++){
      cout<<"*";
    }cout<<endl;
  }
}
void pattern18(int n){
  for(int i=0;i<n;i++){
    for(char ch='E'-i;ch<='E';ch++){
      cout<<ch<<" ";
    }cout<<endl;
  }
}
void pattern17(int n){
  //spaces alphabets spaces
  for(int i=0;i<n;i++){
    for(int j=0;j<n-i-1;j++){
      cout<<" ";
    }
    //characters
    char ch='A';
    int bp=(2*i+1)/2;
    for(int j=0;j<2*i+1;j++){
      cout<<ch;
      if(j<bp) ch++;
      else ch--;

    }

    //spaces
    for(int j=0;j<n-i-1;j++){
      cout<<" ";
    }
    cout<<endl;
  }
}
void pattern16(int n){
  char ch='A';
  for(int i=0;i<n;i++){
    for(int j=0;j<i+1;j++){
      cout<<ch<<" ";
    }
    ch=ch+1;
    cout<<endl;
  }
}
void pattern15(int n){
  for(int i=0;i<n;i++){
    for(char ch='A' ;ch<'A'+n-i;ch++){
      cout<<ch<<" ";
    } 
    cout<<endl;
  }
}
void pattern14(int n){
  for(int i=0;i<n;i++){
    for(char ch='A';ch<='A'+i;ch++){
      cout<<ch<<" ";
    }
    cout<<endl;

  }
}
void pattern13(int n){
  int no=1;
  for(int i=0;i<n;i++){
    for(int j=0;j<i+1;j++){
      cout<<no++<<" ";
    }
    cout<<endl;
  }
}
void pattern12(int n){
  for(int i=0;i<n;i++){
    //numbers spaces numbers
    for(int j=0;j<i+1;j++){
      cout<<j+1;
    }
    //spaces
    for(int j=0;j<2*n-2*i-2;j++){
      cout<<" ";
    }
    //numbers in the opposite fashion
    for(int j=i+1;j>=1;j--){
      cout<<j;
    }
    
    cout<<endl;

  }
  
}
void pattern11(int n){
  for(int i=0;i<n;i++){
    int ptp;
    (i%2==0)?ptp=1:ptp=0;
    for(int j=0;j<i+1;j++){
      cout<<ptp<<" ";
      ptp=1-ptp;
    }
    cout<<endl;
  }
}
void pattern10(int n){
  for(int i=1;i<=2*n-1;i++){
    int stars;
    i>n?stars=2*n-i:stars=i;
    for(int j=1;j<=stars;j++){
      cout<<"*";
    }
    cout<<endl;
  }
}
void pattern8(int n){
  for(int i=0;i<n;i++){
    //spaces
    for(int j=0;j<i;j++){
      cout<<" ";
    }
    //star
    for(int j=0;j<2*n-2*i-1;j++){
      cout<<"*";
    }
    //spaces
    for(int j=0;j<i;j++){
      cout<<" ";
    }
    cout<<endl;
  }
}
void pattern7(int n){
  for(int i=0;i<n;i++){
    //space
    for(int j=0;j<n-i-1;j++){
      cout<<" ";
    }
    //spaces
    for(int j=0;j<2*i+1;j++){
      cout<<"*";
    }
    //space
    for(int j=0;j<n-i-1;j++){
      cout<<" ";
    }
    cout<<"\n";

  }
}
void pattern6(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<n-i;j++){
      cout<<j+1<<" ";
    }cout<<endl;
  }
}
void pattern5(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<n-i;j++){
      cout<<"* ";
    }cout<<endl;
  }
}
void pattern4(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<i+1;j++){
      cout<<i+1<<" ";
    }cout<<endl;
  }
}
void pattern3(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<i+1;j++){
      cout<<j+1<<" ";
    }cout<<endl;
  }
}
void pattern2(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<i+1;j++){
      cout<<"* ";
    }cout<<"\n";
  }
}
void pattern1(int n){
  for(int i=0;i<n;i++){
    for(int j=0;j<n;j++){
      cout<<"* ";
    }cout<<"\n";
  }
}
void pattern9(int n){
  pattern7(n);
  pattern8(n);
}
int main(){
  int n;
  cin>>n;
  // pattern1(n);
  // pattern2(n);
  // pattern3(n);
  // pattern4(n);
  // pattern5(n);
  // pattern6(n);
  // pattern7(n);
  // pattern8(n);
  // pattern9(n);
  // pattern10(n);
  // pattern11(n);
  // pattern12(n);
  // pattern13(n);
  // pattern14(n);
  // pattern15(n);
  // pattern16(n);
  // pattern17(n);
  // pattern18(n);
  // pattern19(n);
  // pattern20(n);
  // pattern21(n);
  pattern22(n);


  return 0;
}
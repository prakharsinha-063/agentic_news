#include<iostream>
#include<string>
using namespace std;
void add5(int &d){
  d+=5;
  cout<<"Value inside function: "<<d;
}
void minimum(int a,int b){
  cout<<(a>b?b:a);
}
void maximum(int a,int b){
  cout<<(a>b?a:b)<<"\n";
}
int sum(int a,int b){
  return a+b;
}
void greet1(string s){
  cout<<"Hello "<<s;
}
void greet(){
  cout<<"hello";
}
int main(){
  // cout<<"Prakhar"<<endl;
  // cout<<"Hello";

  //input and output
  int x,y;
  // cin>>x>>y; 
  // cout<<"value of x is "<<x<<endl;
  // cout<<"value of y is "<<y;

  //datatype
  // int a=10;
  // long b=123455;
  long long c=12345678;
  // float d=3.141527;
  double e=1.234567;
  // cout<<"The integer is"<<a<<" and it's size is "<<sizeof(a)<<endl;
  // cout<<"The long is"<<b<<" and it's size is "<<sizeof(b)<<endl;
  // cout<<"The long long is"<<c<<" and it's size is "<<sizeof(c)<<endl;
  // cout<<"The float is"<<d<<" and it's size is "<<sizeof(d)<<endl;
  // cout<<"The double is"<<e<<" and it's size is "<<sizeof(e)<<endl;
  string str;
  // cin.ignore(); //removes the left over character
  // getline(cin,str);
  // cin>>str; //only first word
  // cout<<str; 

  //if-else
  //takes input of age and tells if you're an adult or not
  // int age;
  // cin>>age;
  // if(age>=18){
  //   cout<<"you're an adult";
  // }else{
  //   cout<<"not an adult";
  // }
  //not mandatory to have an else statement

  //if-else if
  //below 25 F; 25 to 44 E;45 to 49 D;50 to 59 C;60 to 79 ;80 to 100 A;
  // int mks;
  // cin>>mks; //agar ek check hogya toh baaki check nahi hoga
  // if(mks<25){
  //   cout<<" F";
  // }else if(mks<45){
  //   cout<<"E";
  // }else if(mks<50){
  //   cout<<"D";
  // }else if(mks<60){
  //   cout<<"C";
  // }else if(mks<80){
  //   cout<<"B";
  // }else{
  //   cout<<"A";
  // }

  //nested if-else
  // int age;
  // cin>>age;
  // if(age<18){
  //   cout<<"not eligible for job";
  // }else{
  //   cout<<"eligible for job\t";
  //   if(age>=55 && age<=57){
  //     cout<<"but retirement soon";
  //   }else if(age>57){
  //     cout<<"retirement time baby!!";
  //   }
  // }
  
  //switch statement
  // int dno;
  // cin>>dno;
  // switch(dno){
  //   case 1: cout<<"Monday";
  //   break;
  //   case 2: cout<<"Tuesday";
  //   break;
  //   case 3: cout<<"Wednesday";
  //   break;
  //   case 4: cout<<"Thursday";
  //   break;
  //   case 5: cout<<"Fridat";
  //   break;
  //   case 6: cout<<"Saturday";
  //   break;
  //   case 7: cout<<"Sunday";
  //   break;
  //   default: cout<<"bakwaas din";
  // }

  //arrays - used when similar datatype stored multiple times
  // int arr[8]; //everything needs to be of similar datatype..contiguous memory location..first index kahi v store ho skta h ..1st wala uske baad and so on
  // cin>>arr[0]>>arr[1]>>arr[2]>>arr[3]>>arr[4]>>arr[5]>>arr[6];
  // // [ | | | | |]
  // //  0 1 2 3 4 
  // cout<<arr[4]<<endl;
  // cout<<arr[4]+arr[2];
  // arr[3]=16; //replace the value

  //2D array
  // int arr[3][5]; //indexing kaise hota h ? location not assigned or initialized will have garbage values...
  // arr[2][3]=43;


  //string
  string s="prakhar";
  // cout<<s[2]<<endl;
  // cout<<s[s.size()-1];

  //looping
  //for loop initialization condition incrementation scope of i is inside for loop only.     runs 5 times
  // for(int i=0;i<5;i++){
  //   cout<<"Prakhar"<<endl;
  // }
  //nested for loop
  //while loop
  // int i=0;
  // while(i<5){
  //   cout<<"prakhar"<<endl;
  //   i++;
  // }

  //do-while loop- line to be executed minimum of 1 times
  // int i=23;
  // do{
  //   cout<<"prakhar";
  //   i++;
  // }while(i<=1);

  //fucntions- used to modularize code ..increases redibility
  //set of code performs something for you ..same code used multiple times
  //function are of 4 types void return paramertized non-parametrized
  //function ka naam in built nahi ho skta
  //void function
  // greet();
  // greet1("Prakhar Sinha");
  // cout<<endl<<sum(11,15)<<endl;
  //maximum and minimum of 2 numbers
  // int a,b;
  // cin>>a>>b;
  // minimum(a,b);
  // cout<<endl;
  // maximum(a,b);
  //if there is a return in the fucntion but you don't return anything then the program returns you a garbage value

  //pass by reference and value - & add kr do pass by reference k liye
  //pass by value me duplicate ya copy jata h ..
  //pass by reference - deals with original ..arrays passed by reference
// int d;
// cin>>d;
// //pass by value
// cout<<"value before function\n"<<d;
// // add5(d);
// //pass by reference
// add5(d);
// cout<<"value after function\n"<<d;



  //Array input and output using looping
int n;
cin>>n;
int arr[1000];
for(int i=0;i<n;i++){
  cin>>arr[i];
}
for(int i=0;i<n;i++){
  cout<<arr[i];
}
  return 0;

}
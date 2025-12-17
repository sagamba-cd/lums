#include<iostream>
using namespace std;
int main(){
    double num1, num2;
    cout<<"enter the first number: "<<endl;
    cin>> num1;
    cout<<"enter the second number: "<<endl;
    cin>>num2;
    
    if (num1<num2){
        cout<<num1<<"is less than"<<num2;

    }
    else if( num1>num2){
        cout<<num1<<"is greater than"<<num2;

    }
    else if(num1==num2){
        cout<<num1<<"is equal to"<<num2;
    }
    else{
        cout<<"invalid operation";
    }
}
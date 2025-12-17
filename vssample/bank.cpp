#include<iostream>
using namespace std;
class A{
    int a;
    public:
    A(int a1) :a(a1){}
    int getA() const{ return a;}
    virtual void display()const{
        cout<<"A"<<getA()<<" ";
    }
};
class B: public A{
    int b;
    public:
    B(int a1, int b1):A(a1),b(b1){}
    int getB()const{ return b;}
    void display() const{
        cout<<"B"<< getA()<<" ";
    }
};
void print (const A& obj){
    obj.display();
}
int main()
{
    A a(1);
    B b(2,3);
    A c(b);
    print (a);
    print(b);
    print(c);
    return 0;
}
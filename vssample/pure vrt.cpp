#include<iostream>
using namespace std;
class base{
    public:
    virtual void show()=0;

};
class Derived:public base{
    public:
    void show(){
        cout<<"derived class is derived from the base class"<<endl;

    }
};
int main(){
    base*bptr;
    Derived d;
    bptr=&d;
    bptr->show();
    return 0;

}

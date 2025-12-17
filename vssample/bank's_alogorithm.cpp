#include<iostream>
#include<math.h>
using namespace std;
class Vector3D{
    private:
    float x,y,z;
    public:
    Vector3D (float x=0,float y=0, float z=0){
     this ->x=x;
     this ->y=y;
     this ->z=z;
    }

bool operator==(const Vector3D& m){
    return (x==m.x && y==m.y && z==m.z);
}
void input(){
    cout<<"enter x,y,z"<<endl;
    cin>>x>>y>>z;

}
void output(){
    cout<<"("<<x<<";"<<y<<";"<<z<<")";

}
};
int main(){
    Vector3D v1,v2;
    
    cout<<"enter the vector one";
    v1.input();
    cout<<"enter the 2nd vector";
    v2.input();
     if(v1==v2){
        cout <<"two vectors are equal";
     } 
     else{
        cout<<"are not equal";
     }           

    
    



    

    

    return 0;
}
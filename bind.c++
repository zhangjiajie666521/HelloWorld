#include<iostream>
#include<functional>
using namespace std;

class Test{
public:
    void output(int x,int y){
        cout<<"x:"<<x<<",y:"<<y<<endl;
    }

    int m_number;
};

void testFunc(int x,int y,const function<void(int,int)> &f){
    if(x%2==0){
        f(x,y);
    }
}

void output(int x,int y){
    cout<<"x:"<<x<<",y:"<<y<<endl;
}

int main(){
    for(int i=0;i<10;i++){
        //bind里面指定了固定的实参，下面参数列表里面的参数就不会生效了
        auto f=bind(output,i+100,i+200);
        testFunc(i,i,f);

        auto f1=bind(output,placeholders::_1,placeholders::_2);
        testFunc(i,i,f1);
    }

    //成员函数绑定
    Test t;
    auto f2=bind(&Test::output,&t,520,placeholders::_1);
    function<void(int,int)> f22=bind(&Test::output,&t,520,placeholders::_1);
    f22(111111,333333);
    f2(1314);

    //成员变量
    //注意这里f3和f33的类型是不一样的
    auto f3=bind(&Test::m_number,&t);
    function<int&(void)> f33=bind(&Test::m_number,&t);
    f33()=456789;
    cout<<f33()<<endl;
    f3()=666;
    cout<<t.m_number<<endl;

    return 0;
}
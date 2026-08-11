#include<iostream>
using namespace std;
#include<thread>

void f()
{
    cout<<"void F()"<<endl;
    cout<<this_thread::get_id()<<endl;
}

struct F
{
    F(int x):a(x){cout<<"构造"<<endl;cout<<this_thread::get_id()<<endl;}
    void operator()()
    {
        cout<<"F::operator()"<<endl;
        cout<<this_thread::get_id()<<endl;
    }
    void f()
    {
        cout<<"f member:"<<a<<endl;
        cout<<this_thread::get_id()<<endl;
    }
    int a;
};


int main()
{
    thread td1(f);
    td1.join();
    thread td2(F(10));
    td2.join();
    thread td3([](){cout<<"noname func work"<<endl;});
    td3.join();
    F c(10);
    thread td4(&F::f,&c);
    

    td4.join();

    return 0;
}
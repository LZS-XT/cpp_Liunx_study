#include<iostream>
#include<thread>
using namespace std;
//这里传的参数，a是值的话，thread th(func,a);输出5,
//a是引用的话，thread th(func,std::ref(a));输出20
//a是指针的话，thread th(func,a);输出为20
void func(int &a)
{
    cout<<a<<endl;
}

int main()
{
    int b =5;
    int a =5;
    thread th(func,std::ref(a));
    //this_thread::sleep_for(chrono::seconds(1));
    //*a = 20;
    
    a=20;
    th.join();
    
    return 0;
}
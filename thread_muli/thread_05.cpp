#include<iostream>
#include<thread>
using namespace std;
//同一个函数可以多次执行
void func(int a)
{
    this_thread::sleep_for(chrono::seconds(1));
    cout<<a<<endl;
}

int main()
{
    
    
    thread th1(func,1);
    th1.join();
    thread th2(func,2);
    th2.join();
    
    return 0;
}
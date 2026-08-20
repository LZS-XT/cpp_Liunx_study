#include<iostream>
#include<mutex>
#include<thread>

using namespace std;

//mutex和lock_guard的区别，前者是一个类，后者是一个类模板，会在作用域结束时析钩，析钩时会调用unlock，使用的RAII的思想

mutex m1;

void f()
{
    for(int i = 0;i<100;i++)
    {   
        //m1.lock();
        lock_guard<mutex> lg(m1); //直接程序退出时自动销毁，自动unlock;
        
        if(i==50)
        {
            break;
        }
        cout<<i<<endl;
        //m1.unlock(); //程序break，导致m1没解锁
    }
}

int main()
{
    thread th1(f);
    thread th2(f);
    th1.join();
    th2.join();

    return 0;
}
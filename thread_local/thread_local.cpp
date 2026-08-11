#include<iostream>
#include<thread>
#include<mutex>
using namespace std;

thread_local int x = 0;
mutex m;

void g()
{
    
    for(int i=0;i<10;i++){
        m.lock();
        x++;
    cout<<x<<endl;
    m.unlock();
    }
    
}

void f()
{
    g();
}

int main()
{
    thread th1(f);
    thread th2(f);
    th1.join();
    th2.join();
    return 0;
}


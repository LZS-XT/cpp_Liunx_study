#include<iostream>
#include<thread>
#include<mutex>
using namespace std;

mutex m1;
mutex m2;

void f1()
{
    lock(m1,m2);
    //m1.lock();
    
    cout<<"f1 m1 func"<<endl;
    this_thread::sleep_for(chrono::seconds(1));
    lock_guard<mutex> lck1(m1,adopt_lock);
    lock_guard<mutex> lck2(m2,adopt_lock);
    //m2.lock();
    cout<<"f1 m2 11111"<<endl;
   
}

void f2()
{
    lock(m1,m2);
   // m2.lock();
    lock_guard<mutex> lck1(m1,adopt_lock);
    lock_guard<mutex> lck2(m2,adopt_lock);
    cout<<"f2 m2 11111"<<endl;
    this_thread::sleep_for(chrono::seconds(1));
   // m1.lock();
    cout<<"f2 m1 func"<<endl;
    //m1.unlock();
    //m2.unlock();
}

int main()
{
    thread th1(f1);
    thread th2(f2);
    th1.join();
    th2.join();
    return 0;
}
#include<iostream>
#include<thread>
#include<mutex>

using namespace std;

timed_mutex g1;

void f()
{
    //this_thread::sleep_for(chrono::seconds(1));
    if(!g1.try_lock_for(chrono::seconds(3)))
    {
        //没抢到锁执行：
        cout<<"123456"<<endl;
    }
    else{
        //抢到锁执行：
        cout<<"ok.."<<endl;
        g1.unlock();
    }


}

int main()
{
    thread td1(f);
    this_thread::sleep_for(chrono::seconds(1));
    g1.lock();
    cin.ignore();
    g1.unlock();
    td1.join();
    return 0;
}
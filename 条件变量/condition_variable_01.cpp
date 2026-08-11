#include<iostream>
#include<thread>
#include<mutex>
#include<vector>
#include<condition_variable>
using namespace std;

vector<int> v;
mutex m1;
condition_variable cv;
bool ready =false;


void f()
{
    {unique_lock<mutex> un(m1);
    while(!ready)cv.wait(un);}
    //若没有这个while，即cv.wait(un);那么可能主线程先执行，唤醒时副线程还没wait，导致一直wait，这时需要sleep
    for(vector<int>::iterator it = v.begin();it!=v.end();it++)
    {
        cout<<*it<<endl;
    }

}

int main()
{
    thread th1(f);
    thread th2(f);
    {
        //this_thread::sleep_for(chrono::seconds(1));
        unique_lock<mutex> un(m1);
        for(int i =0;i<10;i++)
        {v.push_back(i*10);}
        cout<<"v ready"<<endl;
        ready =true;
    }
    cv.notify_all();
    th1.join();
    th2.join();
    return 0;
}
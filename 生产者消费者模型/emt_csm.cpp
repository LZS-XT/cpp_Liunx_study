#include<iostream>
#include<thread>
#include<mutex>
#include<condition_variable>
#include<queue>
#include<ctime>
using namespace std;

mutex mut;
queue<int>  Q;
condition_variable cv_emp,cv_pro;
int sum = 0;

//消费者
void f1()
{
    srand(time(0));
    unique_lock<mutex> uk1(mut,defer_lock);
    while(1)
    {
        uk1.lock();
        while(Q.empty()) cv_emp.wait(uk1);
        cout<<"thread<"<<this_thread::get_id()<<">:"<<"consum "<<Q.front()<<endl;
        Q.pop();
        if(Q.size()<=10) cv_pro.notify_all();
        uk1.unlock();
        int t = rand()%1000;
        this_thread::sleep_for(chrono::milliseconds(t));
    }
}

//生产者
void f2()
{
    srand(time(0));
    unique_lock<mutex> uk1(mut,defer_lock);
    for(;1;)
    {
        uk1.lock();
        while(Q.size()>10) cv_pro.wait(uk1);
        if(sum<100)
        {cout<<"thread<"<<this_thread::get_id()<<">:"<<"produce "<<sum<<endl;
        Q.push(sum);
        cv_emp.notify_all();
        sum++;
        uk1.unlock();
        int t = rand()%1000;
        this_thread::sleep_for(chrono::milliseconds(t));}
        else break;
    }
}

int main()
{
    thread td1[2],td2[4];
    for(int i =0 ;i<2;i++)
    {
        td1[i]=thread(f1);
    }
    for(int i =0 ;i<4;i++)
    {
        td2[i]=thread(f2);
    }
     for(int i =0 ;i<2;i++)
    {
        td1[i].join();
    }
    for(int i =0 ;i<4;i++)
    {
        td2[i].join();
    }
    return 0;
}
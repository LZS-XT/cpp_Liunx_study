#include<iostream>
#include<thread>
#include<mutex>

using namespace std;

mutex m1;
int sum =0;

void f(int x)
{
    //lock_guard<mutex> lg(m1);
    unique_lock<mutex> uk(m1,defer_lock);
    for(int i=0;i<1000*1000;i++)
    {
        while(!uk.try_lock())
        {
            cout<<this_thread::get_id()<<"lock fail .."<<endl;
            this_thread::sleep_for(chrono::milliseconds(100));
        }
        
        sum+=x;
        uk.unlock();
    }
}

int main()
{   
    thread td1(f,1);
    thread td2(f,-1);
    td1.join();
    td2.join();
    cout <<"sum = "<<sum<<endl;
    return 0;
}
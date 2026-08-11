#include<iostream>
#include<thread>
#include<mutex>

using namespace std;

mutex g1;

void f()
{
    for(int i =0;i<10;i++)
    {
        g1.lock();
        cout<<"thread:"<<"<"<<this_thread::get_id()<<">"<<i<<endl;
        g1.unlock();
    }
}

int main()
{
    thread td1(f);
    thread td2(f);
    td1.join();
    td2.join();

    return 0;
}
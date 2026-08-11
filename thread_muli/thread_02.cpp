#include<iostream>
#include<thread>
using namespace std;

void f()
{
    for(int i=0;i<10;i++)
    {
        this_thread::sleep_for(chrono::seconds(1));
        cout<<"thread:"<<i<<endl;
    }
}

int main()
{
    thread td(f);
    //td.join();
    for(int i=0;i<5;i++)
    {
        if(i==3)
        {
            //td.join();
        }
        this_thread::sleep_for(chrono::seconds(1));
        cout<<"main:"<<i<<endl;
    }
    td.detach();
    cout<<"main end"<<endl;
    
    return 0;
}
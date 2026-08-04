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
    auto p1 = chrono::high_resolution_clock::now();
    for(int i=0;i<10;i++)
    {
        this_thread::sleep_for(chrono::seconds(1));
        cout<<"main:"<<i<<endl;
    }
    auto p2 = chrono::high_resolution_clock::now();
    chrono::duration<double,milli> ela = p2-p1;
    cout<<"use:"<<ela.count()<<"ms"<<endl;
    return 0;
}

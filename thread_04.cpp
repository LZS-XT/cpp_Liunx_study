#include<iostream>
#include<thread>
using namespace std;

void func(int &a)
{
    cout<<a<<endl;
}

int main()
{
    int a =5;
    thread th(func);
    //int a = 20;
    return 0;
}
#include<iostream>
using namespace std;

void zs()
{
    cout<<"跳舞"<<endl;
}

void ls()
{
    cout<<"走路"<<endl;
}

void show(void (*pf)())
{
    cout<<"ready.."<<endl;
    pf();
    cout<<"end.."<<endl;
}



int main()
{
    show(zs);
    show(ls);
    return 0;
}
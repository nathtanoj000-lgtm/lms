#include<iostream>
#include<string>
#include<math.h>
#include<chrono>
#include "Student.h"
using namespace std;
using SystemClock=chrono::system_clock;
using TimePoint=chrono::time_point<SystemClock>;
class book
{
    protected:
    string Book_name,Author_name,Catogery;
    int Book_Code,Edition;
    public:
    void getdata(){
        cout<<"Enter Book name :   ";cin>>Book_name;
        cout<<"\nEnter Author name :   ";cin>>Author_name;
        cout<<"\nEnter Catogery of the book :   ";cin>>Catogery;
        cout<<"\nEnter Book Code  :   ";cin>>Book_Code;
        cout<<"\nEnter Book Edition :   ";cin>>Edition;
    }
    void showdata(){
        cout<<"Enter Book name :   ";cout<<Book_name;
        cout<<"\nEnter Author name :   ";cout<<Author_name;
        cout<<"\nEnter Catogery of the book :   ";cout<<Catogery;
        cout<<"\nEnter Book Code  :   ";cout<<Book_Code;
        cout<<"\nEnter Book Edition :   ";cout<<Edition;
    }
};

class Driver{
    int main(){
        student::Student s;
        s.getdata();

    }
};
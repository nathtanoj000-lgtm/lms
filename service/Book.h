#include<iostream>
#include<string>
using namespace std;
#ifndef STUDENT_H
#define STUDENT_H
namespace book{
class book
{
    protected:
    string Book_name, Author_name, Catogery;
    int Book_Code, Edition;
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
};}
#endif
#include<iostream>
#include<string>
using namespace std;
namespace student{
class Student
{
    protected:
    string Name,Address,Stream;
    int Semester,Roll_no,Contact_no;
    public:
    void getdata(){
        cout<<"Enter name of the student :   ";
        cin>>Name;
        cout<<"\nEnter Address of the student :   ";cin>>Address;
        cout<<"\nEnter Stream of the student :   ";cin>>Stream;
        cout<<"\nEnter Semester of the student :   ";cin>>Semester;
        cout<<"\nEnter Roll no of the student :   ";cin>>Roll_no;
        cout<<"\nEnter Contact no of the student :   ";cin>>Contact_no;
    }
    void showdata(){
        cout<<"Enter name of the student :   ";cout<<Name;
        cout<<"\nEnter Address of the student :   ";cout<<Address;
        cout<<"\nEnter Stream of the student :   ";cout<<Stream;
        cout<<"\nEnter Semester of the student :   ";cout<<Semester;
        cout<<"\nEnter Roll no of the student :   ";cout<<Roll_no;
        cout<<"\nEnter Contact no of the student :   ";cout<<Contact_no;
    }
};}
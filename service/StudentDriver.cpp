#include<iostream>
#include<string>
#include<conio.h>
#include<math.h>
#include<chrono>
using namespace std;
using SystemClock=chrono::system_clock;
using TimePoint=chrono::time_point<SystemClock>;
class book():public student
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
class Library():public student,public book
{
    protected:
    int Issue_date,No_of_book_taken;
    string Status;
    void getdata(){
        cout<<"Enter  Issue_date :   ";cin>>Issue_date;
        cout<<"\nEnter No_of_book_taken :   ";cin>>No_of_book_taken;
        cout<<"\nEnter Status of the book :   ";cin>>Status;
    }
};
class Transaction:public student
{
protected:
    string TransactionID,MemberID,BookI;
    Timepoint IssueDate,DueDate;
    double Fine;
private:

}

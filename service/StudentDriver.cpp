#include<iostream>
#include<string>
#include<math.h>
#include<chrono>
#include "Student.h"
using namespace std;
using SystemClock=chrono::system_clock;
using TimePoint=chrono::time_point<SystemClock>;


class Driver{
    int main(){
        student::Student s;
        s.getdata();

    }
};
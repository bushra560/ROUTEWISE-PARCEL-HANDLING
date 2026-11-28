#ifndef PARCEL_H
#define PARCEL_H

#include <iostream>
#include <string>
using namespace std;

struct Parcel
{
    string trackingID;
    int customerID;
    string source;
    string destination;
    float weight;
    int priority;
    int arrivalOrder;
    string status;
};

#endif
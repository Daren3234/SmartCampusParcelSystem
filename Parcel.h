#ifndef PARCEL_H
#define PARCEL_H

#include <string>

struct Parcel {
    std::string parcelID;
    std::string recipientID;
    std::string recipientName;
    std::string deliveryCompany;
    std::string parcelType;
    std::string serviceType;
    std::string parcelStatus;
    std::string arrivalDateTime;
};

#endif
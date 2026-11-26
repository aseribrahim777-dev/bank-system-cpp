#pragma once
#include <string>
#include <iostream>



class R_C {
private:
    std::string user_name, Password;
    std::string firstName, lastName, email, Address, date_of_birth;
    std::string national_id, phone_number;

public:
    std::string setUserName(std::string user_name);
    std::string setPassword(std::string Password);
    std::string setFirstName(std::string firstName);
    std::string setLastName(std::string lastName);
    std::string setEmail(std::string email);
    bool setNationalId(const std::string& national_id);
    bool setPhoneNumber(const std::string& phone_number);
    std::string setAddress(std::string Address);
    std::string setDateOfBirth(std::string date_of_birth);
};

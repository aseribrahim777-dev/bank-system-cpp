#include <iostream>
#include "RegisterClass.h"



bool isDigits(const std::string& s) {
    for (char c : s)
        if (!isdigit(c)) return false;
    return true;
}


std::string R_C::setFirstName(std::string firstName) {
    if (firstName.empty()) return "First name cannot be empty.";

    for (char c : firstName)
        if (isdigit(c)) return "First name must not contain numbers.";

    this->firstName = firstName;
    return "First name set successfully.";
}

std::string R_C::setLastName(std::string lastName) {
    if (lastName.empty()) return "Last name cannot be empty.";

    for (char c : lastName)
        if (isdigit(c)) return "Last name must not contain numbers.";

    this->lastName = lastName;
    return "Last name set successfully.";
}

std::string R_C::setEmail(std::string email) {
    if (email.empty()) return "Email cannot be empty.";

    if (email.find('@') == std::string::npos ||
        email.find('.') == std::string::npos ||
        email.find('@') > email.find('.'))
        return "Invalid email format.";

    this->email = email;
    return "Email set successfully.";
}

bool R_C::setNationalId(const std::string& national_id) {
    if (national_id.length() != 14 || !isDigits(national_id)) {
        std::cout << "National ID must be 14 digits.\n";
        return false;
    }
    this->national_id = national_id;
    std::cout << "National ID set successfully.\n";
    return true;
}

bool R_C::setPhoneNumber(const std::string& phone_number) {
    if (phone_number.length() != 11 || !isDigits(phone_number)) {
        std::cout << "Phone number must be 11 digits.\n";
        return false;
    }
    this->phone_number = phone_number;
    std::cout << "Phone number set successfully.\n";
    return true;
}

std::string R_C::setAddress(std::string Address) {
    if (Address.empty()) return "Address cannot be empty.";
    this->Address = Address;
    return "Address set successfully.";
}

std::string R_C::setDateOfBirth(std::string date_of_birth) {
    if (date_of_birth.empty()) return "Date of birth cannot be empty.";
    this->date_of_birth = date_of_birth;
    return "Date of birth set successfully.";
}



std::string R_C::setUserName(std::string user_name) {
    if (user_name.empty()) return "Username cannot be empty.";
    if (user_name.length() < 5) return "Username must be at least 5 characters.";
    this->user_name = user_name;
    return "Username set successfully.";
}

std::string R_C::setPassword(std::string Password) {
    if (Password.empty()) return "Password cannot be empty.";
    if (Password.length() < 5) return "Password must be at least 5 characters.";
    this->Password = Password;
    return "Password set successfully.";
}

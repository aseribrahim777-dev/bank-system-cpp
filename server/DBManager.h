#pragma once
#include <string>
#include <sqlite3.h>
#include <nlohmann/json.hpp>

class DBManager {
private:
    sqlite3* db;

    bool execSimple(const char* sql);
    bool adjustBalance(const std::string& username, long long delta);

public:
    DBManager();
    ~DBManager();
    bool OpenDB(const std::string& dbName);

    int AddUser(const std::string& username,
        const std::string& email,
        const std::string& password,
        const std::string& firstName,
        const std::string& lastName,
        const std::string& national_id,
        const std::string& phone_number,
        const std::string& Address,
        const std::string& date_of_birth);

    bool LoginAuthentication(const std::string& username, const std::string& password);

    bool TransferCredits(const std::string& sender_username, const std::string& receiver_username, int amount);
    bool Deposit(const std::string& username, int amount);
    bool WithDraw(const std::string& username, int amount);
    int SaveTransactions(const std::string& from_username, const std::string& to_username, int amount);
    nlohmann::json GetTransactions(const std::string& username);
    int GetBalance(const std::string& username);  // -1 if the user does not exist
    bool PayUtility(const std::string& username, const std::string& utilityName, int price);
};

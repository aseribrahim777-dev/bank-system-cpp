#include "DBManager.h"
#include "Hash.h"
#include <iostream>

namespace {
// Small RAII wrapper so every statement is prepared and finalized safely.
struct Stmt {
    sqlite3_stmt* s = nullptr;
    bool ok = false;
    Stmt(sqlite3* db, const char* sql) { ok = sqlite3_prepare_v2(db, sql, -1, &s, nullptr) == SQLITE_OK; }
    ~Stmt() { if (s) sqlite3_finalize(s); }
    void text(int i, const std::string& v) { sqlite3_bind_text(s, i, v.c_str(), -1, SQLITE_TRANSIENT); }
    void integer(int i, long long v) { sqlite3_bind_int64(s, i, v); }
};
}

DBManager::DBManager() : db(nullptr) {}

DBManager::~DBManager() {
    if (db) sqlite3_close(db);
}

bool DBManager::OpenDB(const std::string& dbName) {
    if (sqlite3_open(dbName.c_str(), &db) != SQLITE_OK) {
        std::cerr << "Cannot open database: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }
    return true;
}

bool DBManager::execSimple(const char* sql) {
    return sqlite3_exec(db, sql, nullptr, nullptr, nullptr) == SQLITE_OK;
}

int DBManager::AddUser(const std::string& username, const std::string& email, const std::string& password,
    const std::string& firstName, const std::string& lastname, const std::string& national_id,
    const std::string& phone_number, const std::string& Address, const std::string& date_of_birth) {
    Stmt st(db, "INSERT INTO users (username, email, password, firstname, lastname, national_id, phone_number, Address, date_of_birth) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)");
    if (!st.ok) return 1;
    st.text(1, username);
    st.text(2, email);
    st.text(3, makePasswordHash(password));
    st.text(4, firstName);
    st.text(5, lastname);
    st.text(6, national_id);
    st.text(7, phone_number);
    st.text(8, Address);
    st.text(9, date_of_birth);
    if (sqlite3_step(st.s) != SQLITE_DONE) {
        std::cerr << "AddUser failed: " << sqlite3_errmsg(db) << std::endl;
        return 1;
    }
    return 0;
}

bool DBManager::LoginAuthentication(const std::string& username, const std::string& password) {
    Stmt st(db, "SELECT password FROM users WHERE username = ?");
    if (!st.ok) return false;
    st.text(1, username);
    if (sqlite3_step(st.s) != SQLITE_ROW) return false;
    const unsigned char* p = sqlite3_column_text(st.s, 0);
    if (!p) return false;
    return verifyPassword(password, reinterpret_cast<const char*>(p));
}

int DBManager::GetBalance(const std::string& username) {
    Stmt st(db, "SELECT AccountBalance FROM users WHERE username = ?");
    if (!st.ok) return -1;
    st.text(1, username);
    if (sqlite3_step(st.s) != SQLITE_ROW) return -1;
    return sqlite3_column_int(st.s, 0);
}

// Atomic balance change. Fails if the user does not exist or the balance would go negative.
bool DBManager::adjustBalance(const std::string& username, long long delta) {
    Stmt st(db, "UPDATE users SET AccountBalance = AccountBalance + ? WHERE username = ? AND AccountBalance + ? >= 0");
    if (!st.ok) return false;
    st.integer(1, delta);
    st.text(2, username);
    st.integer(3, delta);
    return sqlite3_step(st.s) == SQLITE_DONE && sqlite3_changes(db) > 0;
}

bool DBManager::Deposit(const std::string& username, int amount) {
    if (amount <= 0) return false;
    return adjustBalance(username, amount);
}

bool DBManager::WithDraw(const std::string& username, int amount) {
    if (amount <= 0) return false;
    return adjustBalance(username, -static_cast<long long>(amount));
}

int DBManager::SaveTransactions(const std::string& from_username, const std::string& to_username, int amount) {
    Stmt st(db, "INSERT INTO Transactions (to_username, from_username, transfared_balance) VALUES (?, ?, ?)");
    if (!st.ok) return 1;
    st.text(1, to_username);
    st.text(2, from_username);
    st.integer(3, amount);
    return sqlite3_step(st.s) == SQLITE_DONE ? 0 : 1;
}

nlohmann::json DBManager::GetTransactions(const std::string& username) {
    nlohmann::json arr = nlohmann::json::array();
    Stmt st(db, "SELECT to_username, from_username, transfared_balance FROM Transactions "
                "WHERE to_username = ? OR from_username = ?");
    if (!st.ok) return arr;
    st.text(1, username);
    st.text(2, username);
    while (sqlite3_step(st.s) == SQLITE_ROW) {
        nlohmann::json row;
        row["to_username"] = reinterpret_cast<const char*>(sqlite3_column_text(st.s, 0));
        row["from_username"] = reinterpret_cast<const char*>(sqlite3_column_text(st.s, 1));
        row["transfared_balance"] = sqlite3_column_int(st.s, 2);
        arr.push_back(row);
    }
    return arr;
}

// Withdraw from sender, deposit to receiver, and log it, all in one database transaction.
bool DBManager::TransferCredits(const std::string& sender_username, const std::string& receiver_username, int amount) {
    if (amount <= 0 || sender_username == receiver_username) return false;
    if (GetBalance(receiver_username) < 0) return false;  // receiver must exist
    if (!execSimple("BEGIN IMMEDIATE")) return false;
    bool ok = WithDraw(sender_username, amount)
           && Deposit(receiver_username, amount)
           && SaveTransactions(sender_username, receiver_username, amount) == 0;
    if (ok) return execSimple("COMMIT");
    execSimple("ROLLBACK");
    return false;
}

bool DBManager::PayUtility(const std::string& username, const std::string& utilityName, int price) {
    if (price <= 0) return false;
    bool ok = WithDraw(username, price);
    if (ok) std::cout << utilityName << " bill paid by " << username << ": " << price << std::endl;
    return ok;
}

-- Schema inferred from the queries in server/DBManager.cpp
CREATE TABLE IF NOT EXISTS users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username TEXT UNIQUE NOT NULL,
    email TEXT,
    password TEXT NOT NULL,
    firstname TEXT,
    lastname TEXT,
    national_id TEXT,
    phone_number TEXT,
    Address TEXT,
    date_of_birth TEXT,
    AccountBalance INTEGER NOT NULL DEFAULT 0
);

-- Column order matters: GetTransactions reads columns 0, 1, 2 by index.
CREATE TABLE IF NOT EXISTS Transactions (
    to_username TEXT,
    from_username TEXT,
    transfared_balance INTEGER
);

# AAHO Bank System

A client/server banking app in C++, built as a team project in my first year, second semester. The server exposes a REST API (Crow) backed by an SQLite database. The client is a console app that talks to the server over HTTP.

## Features
- Register and log in
- Deposit and withdraw
- Transfer money between users (with a record of each transfer)
- Check balance
- Pay a utility bill (deducts from balance)
- Input checks on registration: username/password length, 14-digit national ID, 11-digit phone number, email format

## Tech
- C++20 (uses `std::format`)
- [Crow](https://crowcpp.org/) web framework (server)
- [cpp-httplib](https://github.com/yhirose/cpp-httplib) (client HTTP requests)
- [nlohmann/json](https://github.com/nlohmann/json)
- SQLite3

## Structure
```
server/   Crow REST server + DBManager (SQLite access)
client/   Console client (menus, validation, HTTP requests)
schema.sql  Database tables
```

## Run
1. Create the database: `sqlite3 bank_sys.db < schema.sql`
2. Build and start the server (listens on `127.0.0.1:8000`). Optional env vars: `BANK_DB_PATH` (database file, default `bank_sys.db`) and `BANK_BIND_ADDR` (default `127.0.0.1`; set `0.0.0.0` to accept other machines).
3. Build and run the client. Optional: `BANK_SERVER_URL` (default `http://localhost:8000`).

Server and client are two separate programs, each with its own `main`. Build them as two targets. Libraries: Crow (+ asio), cpp-httplib, nlohmann/json, SQLite3. Needs a C++20 compiler.

## Security
- Passwords are stored as salted, iterated SHA-256 hashes (never plain text).
- Every SQL statement uses prepared statements (no string-built queries).
- Login returns a random session token. All account endpoints use the logged-in user from the token, so one user cannot act on another user's account.
- Transfers run inside a database transaction (all or nothing). Withdrawals and bill payments are rejected if the balance is too low, and amounts must be positive.
- Server input is validated and bad requests get proper HTTP error codes.

## Endpoints
`POST /Register`, `/Login_auth` (returns a token), then with `Authorization: Bearer <token>`: `/Deposit`, `/WithDraw`, `/Transfer`, `/Balance`, `/get_transactions`, `/utilities`

## Known limitations
- Sessions live in memory and never expire (restarting the server logs everyone out).
- Traffic is plain HTTP; put it behind HTTPS before any real use.
- The hashing is hand-written for this project. A real system should use a vetted library (bcrypt, Argon2 or PBKDF2 from OpenSSL).
- Amounts are whole integers, with no currencies or decimals.

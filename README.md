# Bank System

A C++20 console banking simulator with role-based accounts, transfers and persistent transaction history. Built as an object-oriented programming exercise using fictional data.

![Client deposits 100.00 and sends 35.50, leaving 64.50](docs/client.svg)

## Try it on Windows

Install Visual Studio with Desktop development with C++, CMake and vcpkg. Open Developer PowerShell in the repository root. With VCPKG_ROOT pointing to your vcpkg installation, run

```powershell
cmake -S . -B build "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\bank.exe
```

The vcpkg manifest requests OpenSSL. For the original Visual Studio solution, use the v145 toolset with vcpkg MSBuild integration enabled (`vcpkg integrate install`), open `bank system.slnx`, select x64 and press Ctrl+F5. CMake also supports other compatible C++20 toolsets.

## Linux

Use a C++20 compiler, CMake 3.16+ and OpenSSL development headers (libssl-dev on Ubuntu).

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/bank
```

## First session

1. Create the administrator with a name, a demo password and salary above 5000.00. Keep the printed ID.
2. Type `login` and enter the admin ID and password. Use `add` to create an employee. Record the new ID, then type `logout`.
3. Log in as the employee and use `add` twice to create two clients. Use `list` to confirm their IDs.
4. Log in as the first client. Run `deposit` for 100.00, then `transfer` to the second client for 35.50. Open `history` to verify both entries and the remaining balance of 64.50.
5. Exit and relaunch in the same working directory. The second client should now have 35.50.

![Employee listing two new clients](docs/staff.svg)

| Role | Commands |
| --- | --- |
| Admin | add, list, find, edit and delete employees |
| Employee | add, list, find, edit and delete clients |
| Client | balance, deposit, withdraw, transfer, history |
| All signed-in users | password, logout, exit |

## Rules and design

- Names accept 5–20 ASCII letters including single spaces between words. Passwords accept 8–20 bytes. Use fictional credentials only.
- IDs increase monotonically. New clients start at zero. Close an account only after withdrawing its funds.
- Amounts use integer cents. Transfers must be positive, below 1500.00 and covered by the available balance. Clients cannot send funds to themselves.
- **include/** defines the Person, Client, Employee, Admin and Bank interfaces. Derived classes override role and display behavior.
- **src/Bank.cpp** enforces permissions and records transactions. **src/Storage.cpp** writes accounts and history together to a temporary file before replacing the previous snapshot. **src/main.cpp** handles interactive input.
- **tests/tests.cpp** covers monetary boundaries, validation, role restrictions, password changes, account removal, transfer history, reloads and malformed input files.

## Limits

Single-process educational demo. Run one instance per data directory. The working directory determines the location of `data/bank.db`, a versioned text snapshot. Do not commit it. Passwords use salted PBKDF2-HMAC-SHA256 with 600,000 iterations. Other records are readable and editable by anyone with filesystem access. No real payments, concurrent writers, account recovery or legacy text-file import.

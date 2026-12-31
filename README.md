# QuickBite

A C++17 console food delivery simulator. Register or select a local profile, browse sample restaurants, build a cart, choose a simulated payment method, and manage delivery status. Profiles and orders are saved locally between runs.

## Build on Windows

Install a C++17-capable g++ compiler and make sure `g++ --version` works in PowerShell. From this project folder run

```powershell
./build.ps1 -Test
./build/quickbite.exe
```

If PowerShell blocks script execution, compile directly with

```powershell
New-Item -ItemType Directory -Force build
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/quickbite.cpp src/main.cpp -o build/quickbite.exe
./build/quickbite.exe
```

## Build on Linux or macOS

```sh
make
make test
./build/quickbite
```

## Using the application

Choose **Register local profile** or **Select local profile** first. Choose **Place order**, select a restaurant, enter item IDs and quantities, then enter 0 to finish the cart. Choose cash on delivery, UPI or card. **View orders** displays totals, payment methods and statuses. **Cancel order** works while an order is placed. **Advance delivery status** moves it through Preparing, Out for delivery and Delivered.

The program writes `orders.txt` and `profiles.txt` relative to the current working directory. Run it from the project root to use the same data each time. Profiles are name selections without authentication. Payments are simulated and no card or UPI details are collected. This is a local, single-user demonstration with no real payments or delivery integrations.

## Structure

- `include/quickbite.hpp` defines the domain types and service interface.
- `src/quickbite.cpp` implements ordering, status transitions and file storage.
- `src/main.cpp` provides the console interface.
- `tests/test.cpp` checks totals, validation, status transitions and storage round trips.
- [Interview practice guide](docs/INTERVIEW_GUIDE.md) includes a demo, code walkthrough and resume guidance.

## Background

This independent implementation was inspired by [Gowtham's QuickBite project](https://github.com/gowthamlaptop17-cloud/QuickBite-CPP-Food-Delivery-System). The source in this repository was written separately.

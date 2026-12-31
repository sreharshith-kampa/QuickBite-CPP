# Source and build notes

The original source files, README, Makefile and archive are from [Gowtham's QuickBite repository](https://github.com/gowthamlaptop17-cloud/QuickBite-CPP-Food-Delivery-System), accessed through [the fork](https://github.com/sreharshith-kampa/QuickBite-CPP-Food-Delivery-System). The original commit history is included for attribution. The standalone repository contains the same root source files and README.

The original Makefile and C++ includes expect `src/` and `include/` directories, while the published files are at the repository root. The Windows build helper stages the files into that layout under `build/layout` without changing the originals.

## Windows

Install a C++17 compiler and SQLite development headers and library for that compiler. GCC 6.3 lacks the structured bindings used by this project. From the repository root, run `./build.ps1`, then `./build/food_delivery.exe` if compilation succeeds. If SQLite is installed outside the compiler's default search paths, configure the appropriate include and library paths for your installation.

## Linux or macOS

Install a C++17 compiler and SQLite development files. From the repository root, run the following commands.

```sh
mkdir -p build/layout/src build/layout/include
cp Customer.cpp Database.cpp FoodDeliveryApp.cpp Order.cpp main.cpp build/layout/src/
cp Customer.h Database.h FoodDeliveryApp.h Order.h Payment.h Restaurant.h User.h build/layout/include/
make -C build/layout -f ../../Makefile
./build/layout/food_delivery
```

When describing this project on a resume, credit the original author and describe only your own contributions as your work.

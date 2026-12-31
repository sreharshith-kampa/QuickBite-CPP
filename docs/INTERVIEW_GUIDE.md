# QuickBite interview practice

## Run a short demo

From the project root in PowerShell, run `./build.ps1 -Test`, followed by `./build/quickbite.exe`.

1. Choose 5 and register a sample local profile.
2. Choose 1, then restaurant 1.
3. Enter item 101 with quantity 2 and item 102 with quantity 1.
4. Enter 0, then choose a simulated payment method.
5. Choose 2 to see the Rs 225.00 total.
6. Choose 4 and the displayed order ID to move it to Preparing.
7. Exit and restart. Choose 2 to confirm the saved status.

Use the displayed order ID if you already have saved orders.

## Follow the code

1. In `src/main.cpp`, follow the menu choice through cart input and `placeOrder`.
2. In `include/quickbite.hpp`, inspect `MenuItem`, `OrderLine`, `Order` and `Status`.
3. In `src/quickbite.cpp`, trace validation, price calculation and status transitions.
4. Follow `save` and `load` to see how quoted names and order lines are stored.
5. Read `tests/test.cpp` and explain what each assertion checks.

## Practice questions

**Why store prices as integers?** Prices use integer hundredths of a rupee, which avoids binary floating-point rounding in totals.

**How does the cart work?** A map associates each item ID with its quantity. Repeated selections increase the quantity up to 99.

**How are invalid orders handled?** The service rejects unknown restaurants, items outside the selected menu, empty carts and invalid quantities by throwing an exception.

**What is the order lifecycle?** Placed → Preparing → Out for delivery → Delivered. A placed order can also be cancelled.

**How does persistence work?** The program reads and writes a text file in the current working directory. Each order stores its item names and prices at purchase time.

**What would you improve for real users?** Replace the single-user text file with a transactional database, add concurrent request handling, and integrate real delivery and payment services. The current app is a local simulator.

**What is the cost of placing an order?** The service scans restaurants and the selected menu to find IDs. For R restaurants, M menu items and K distinct cart entries, the lookup work is O(R + K × M). Saving also writes all stored orders.

## Resume wording

Use only statements that match your actual involvement. For example, after reviewing and running the application, you can describe it as an AI-assisted learning project you studied and tested. If you implement an enhancement, name the specific change and explain the tests you added.

Possible format after completing an enhancement

- Extended an AI-assisted C++17 food ordering simulator with **[feature you implemented]**.
- Added **[tests you wrote]** to verify **[behavior]**.

## Suggested personal exercise

Add a cart review step before placement. Display the selected items and total, then let the customer confirm or return to the menu. Test both choices and explain your implementation in your own words.

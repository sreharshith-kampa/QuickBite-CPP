#include "quickbite.hpp"
#include <cassert>
#include <cstdio>
#include <iostream>
#include <stdexcept>

using namespace quickbite;
int main() {
    DeliveryService service;
    bool rejected = false;
    try { service.placeOrder("Sam", 1, {{201, 1}}); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected && service.orders().empty());
    rejected = false;
    try { service.placeOrder("Sam", 1, {{101, 0}}); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
    ProfileStore profiles;
    assert(!profiles.add("  "));
    assert(profiles.add("Sam \"S\"") && !profiles.add("Sam \"S\""));
    const std::string profileFile = "quickbite-test-profiles.tmp";
    profiles.save(profileFile);
    ProfileStore restored;
    restored.load(profileFile);
    assert(restored.contains("Sam \"S\""));
    std::remove(profileFile.c_str());
    int id = service.placeOrder("Sam \"S\"", 1, {{101, 2}, {102, 1}}, PaymentMethod::Upi);
    assert(id == 1 && service.orders()[0].total() == 22500);
    assert(money(22500) == "Rs 225.00");
    assert(service.advanceOrder(id));
    assert(!service.cancelOrder(id));
    assert(service.advanceOrder(id) && service.advanceOrder(id));
    assert(!service.advanceOrder(id));
    int second = service.placeOrder("Lee", 2, {{201, 1}});
    assert(second == 2 && service.cancelOrder(second));
    assert(!service.advanceOrder(second));
    const std::string file = "quickbite-test-orders.tmp";
    service.save(file);
    DeliveryService loaded;
    loaded.load(file);
    assert(loaded.orders().size() == 2);
    assert(loaded.orders()[0].customer == "Sam \"S\"" && loaded.orders()[0].total() == 22500);
    assert(loaded.orders()[0].status == Status::Delivered && loaded.orders()[1].status == Status::Cancelled);
    assert(loaded.orders()[0].payment == PaymentMethod::Upi);
    std::remove(file.c_str());
    std::cout << "All QuickBite tests passed.\n";
}

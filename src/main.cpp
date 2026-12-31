#include "quickbite.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace quickbite;

int readNumber(const std::string& prompt) {
    for (;;) {
        std::cout << prompt;
        std::string input;
        if (!std::getline(std::cin, input)) throw std::runtime_error("Input closed.");
        std::istringstream stream(input);
        int value;
        if (stream >> value) {
            stream >> std::ws;
            if (stream.eof()) return value;
        }
        std::cout << "Enter a whole number.\n";
    }
}
void showOrders(const DeliveryService& service) {
    if (service.orders().empty()) std::cout << "No orders yet.\n";
    for (const auto& order : service.orders()) {
        std::cout << "\nOrder #" << order.id << " | " << order.customer << " | "
                  << order.restaurant << " | " << statusName(order.status) << '\n';
        for (const auto& line : order.lines)
            std::cout << "  " << line.quantity << " x " << line.name << "  " << money(1LL * line.quantity * line.unitCents) << '\n';
        std::cout << "  Total: " << money(order.total()) << '\n';
        std::cout << "  Payment: " << paymentName(order.payment) << '\n';
    }
}
int main() {
    const std::string dataFile = "orders.txt";
    try {
        DeliveryService service;
        service.load(dataFile);
        ProfileStore profiles;
        profiles.load("profiles.txt");
        std::string activeProfile;
        for (;;) {
            std::cout << "\n=== QuickBite ===\nProfile: " << (activeProfile.empty() ? "None" : activeProfile)
                      << "\n1. Place order\n2. View orders\n3. Cancel order\n4. Advance delivery status"
                      << "\n5. Register local profile\n6. Select local profile\n0. Exit\n";
            int choice = readNumber("Choice: ");
            if (choice == 0) break;
            if (choice == 1) {
                if (activeProfile.empty()) { std::cout << "Register or select a profile first.\n"; continue; }
                for (const auto& r : service.restaurants()) std::cout << r.id << ". " << r.name << '\n';
                int rid = readNumber("Restaurant ID: ");
                const Restaurant* selected = nullptr;
                for (const auto& r : service.restaurants()) if (r.id == rid) selected = &r;
                if (!selected) { std::cout << "Unknown restaurant.\n"; continue; }
                for (const auto& item : selected->menu)
                    std::cout << item.id << ". " << item.name << " - " << money(item.priceCents) << '\n';
                std::map<int, int> cart;
                for (;;) {
                    int id = readNumber("Item ID (0 to finish): ");
                    if (id == 0) break;
                    bool found = false;
                    for (const auto& item : selected->menu) if (item.id == id) found = true;
                    if (!found) { std::cout << "Unknown item.\n"; continue; }
                    int quantity = readNumber("Quantity (1-99): ");
                    if (quantity < 1 || quantity > 99 || cart[id] + quantity > 99) {
                        std::cout << "Total quantity must be 1-99.\n"; continue;
                    }
                    cart[id] += quantity;
                }
                if (cart.empty()) { std::cout << "Cart is empty.\n"; continue; }
                std::cout << "1. Cash on delivery\n2. UPI (simulated)\n3. Card (simulated)\n";
                int method = readNumber("Payment method: ");
                if (method < 1 || method > 3) { std::cout << "Invalid payment method.\n"; continue; }
                int id;
                try { id = service.placeOrder(activeProfile, rid, cart, static_cast<PaymentMethod>(method - 1)); }
                catch (const std::invalid_argument& e) { std::cout << e.what() << '\n'; continue; }
                service.save(dataFile);
                std::cout << "Placed order #" << id << '\n';
            } else if (choice == 2) {
                showOrders(service);
            } else if (choice == 3 || choice == 4) {
                int id = readNumber("Order ID: ");
                bool changed = choice == 3 ? service.cancelOrder(id) : service.advanceOrder(id);
                if (changed) { service.save(dataFile); std::cout << "Order updated.\n"; }
                else std::cout << "Order not found or transition unavailable.\n";
            } else if (choice == 5) {
                std::cout << "New profile name: ";
                std::string name;
                if (!std::getline(std::cin, name)) throw std::runtime_error("Input closed.");
                if (!profiles.add(name)) { std::cout << "Invalid or existing profile.\n"; continue; }
                profiles.save("profiles.txt");
                activeProfile = name;
                std::cout << "Profile registered and selected.\n";
            } else if (choice == 6) {
                if (profiles.names().empty()) { std::cout << "No profiles registered.\n"; continue; }
                for (std::size_t i = 0; i < profiles.names().size(); ++i)
                    std::cout << i + 1 << ". " << profiles.names()[i] << '\n';
                int index = readNumber("Profile number: ");
                if (index < 1 || static_cast<std::size_t>(index) > profiles.names().size()) {
                    std::cout << "Unknown profile.\n"; continue;
                }
                activeProfile = profiles.names()[index - 1];
                std::cout << "Profile selected.\n";
            } else std::cout << "Unknown choice.\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Stopped: " << e.what() << '\n';
        return 1;
    }
}

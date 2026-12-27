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
    }
}
int main() {
    const std::string dataFile = "orders.txt";
    try {
        DeliveryService service;
        service.load(dataFile);
        for (;;) {
            std::cout << "\n=== QuickBite ===\n1. Place order\n2. View orders\n3. Cancel order\n4. Advance delivery status\n0. Exit\n";
            int choice = readNumber("Choice: ");
            if (choice == 0) break;
            if (choice == 1) {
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
                std::cout << "Customer name: ";
                std::string name;
                if (!std::getline(std::cin, name)) throw std::runtime_error("Input closed.");
                int id;
                try { id = service.placeOrder(name, rid, cart); }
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
            } else std::cout << "Unknown choice.\n";
        }
    } catch (const std::exception& e) {
        std::cerr << "Stopped: " << e.what() << '\n';
        return 1;
    }
}

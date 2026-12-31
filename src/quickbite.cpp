#include "quickbite.hpp"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace quickbite {
std::string paymentName(PaymentMethod method) {
    switch (method) {
        case PaymentMethod::CashOnDelivery: return "Cash on delivery";
        case PaymentMethod::Upi: return "UPI (simulated)";
        case PaymentMethod::Card: return "Card (simulated)";
    }
    return "Unknown";
}
bool ProfileStore::contains(const std::string& name) const {
    return std::find(names_.begin(), names_.end(), name) != names_.end();
}
bool ProfileStore::add(const std::string& name) {
    if (name.find_first_not_of(" \t\r\n") == std::string::npos ||
        name.find_first_of("\r\n") != std::string::npos || contains(name)) return false;
    names_.push_back(name);
    return true;
}
void ProfileStore::save(const std::string& path) const {
    std::ofstream out(path, std::ios::trunc);
    if (!out) throw std::runtime_error("Cannot write profiles.");
    for (const auto& name : names_) out << std::quoted(name) << '\n';
    out.close();
    if (!out) throw std::runtime_error("Could not finish writing profiles.");
}
void ProfileStore::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) return;
    ProfileStore loaded;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream row(line);
        std::string name;
        if (!(row >> std::quoted(name)) || !loaded.add(name)) throw std::runtime_error("Invalid profile file.");
        row >> std::ws;
        if (!row.eof()) throw std::runtime_error("Invalid profile file.");
    }
    if (in.bad()) throw std::runtime_error("Could not read profiles.");
    names_ = std::move(loaded.names_);
}
long long Order::total() const {
    long long sum = 0;
    for (const auto& line : lines) sum += 1LL * line.unitCents * line.quantity;
    return sum;
}
std::string money(long long cents) {
    std::ostringstream out;
    out << "Rs " << cents / 100 << '.' << std::setfill('0') << std::setw(2) << cents % 100;
    return out.str();
}
std::string statusName(Status status) {
    switch (status) {
        case Status::Placed: return "Placed";
        case Status::Preparing: return "Preparing";
        case Status::OutForDelivery: return "Out for delivery";
        case Status::Delivered: return "Delivered";
        case Status::Cancelled: return "Cancelled";
    }
    return "Unknown";
}
std::vector<Restaurant> sampleRestaurants() {
    return {
        {1, "Urban Tiffin", {{101, "Idli plate", 6500}, {102, "Masala dosa", 9500}, {103, "Filter coffee", 3500}}},
        {2, "Basil Kitchen", {{201, "Margherita pizza", 24000}, {202, "Pasta bowl", 18500}, {203, "Lemon soda", 4500}}}
    };
}
int DeliveryService::placeOrder(const std::string& customer, int restaurantId, const std::map<int, int>& quantities, PaymentMethod payment) {
    if (payment < PaymentMethod::CashOnDelivery || payment > PaymentMethod::Card)
        throw std::invalid_argument("Invalid payment method.");
    if (customer.find_first_not_of(" \t\r\n") == std::string::npos || customer.find_first_of("\r\n") != std::string::npos || quantities.empty())
        throw std::invalid_argument("Customer and cart are required.");
    auto restaurant = std::find_if(restaurants_.begin(), restaurants_.end(), [restaurantId](const auto& r) { return r.id == restaurantId; });
    if (restaurant == restaurants_.end()) throw std::invalid_argument("Unknown restaurant.");
    Order order;
    order.id = orders_.empty() ? 1 : orders_.back().id + 1;
    order.customer = customer;
    order.payment = payment;
    order.restaurant = restaurant->name;
    for (const auto& entry : quantities) {
        auto item = std::find_if(restaurant->menu.begin(), restaurant->menu.end(), [&](const auto& m) { return m.id == entry.first; });
        if (item == restaurant->menu.end() || entry.second < 1 || entry.second > 99)
            throw std::invalid_argument("Invalid item or quantity (1–99).");
        order.lines.push_back({item->id, item->name, item->priceCents, entry.second});
    }
    orders_.push_back(order);
    return order.id;
}
bool DeliveryService::cancelOrder(int id) {
    for (auto& order : orders_) {
        if (order.id == id && order.status == Status::Placed) {
            order.status = Status::Cancelled;
            return true;
        }
    }
    return false;
}
bool DeliveryService::advanceOrder(int id) {
    for (auto& order : orders_) {
        if (order.id != id) continue;
        switch (order.status) {
            case Status::Placed: order.status = Status::Preparing; return true;
            case Status::Preparing: order.status = Status::OutForDelivery; return true;
            case Status::OutForDelivery: order.status = Status::Delivered; return true;
            default: return false;
        }
    }
    return false;
}
void DeliveryService::save(const std::string& path) const {
    std::ofstream out(path, std::ios::trunc);
    if (!out) throw std::runtime_error("Cannot open order file for writing.");
    out << "QUICKBITE1\n";
    for (const auto& order : orders_) {
        out << order.id << ' ' << static_cast<int>(order.status) << ' '
            << std::quoted(order.customer) << ' ' << std::quoted(order.restaurant) << ' ' << order.lines.size();
        for (const auto& line : order.lines)
            out << ' ' << line.itemId << ' ' << std::quoted(line.name) << ' ' << line.unitCents << ' ' << line.quantity;
        out << ' ' << static_cast<int>(order.payment);
        out << '\n';
    }
    out.close();
    if (!out) throw std::runtime_error("Could not finish writing orders.");
}
void DeliveryService::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) return;
    std::string line;
    if (!std::getline(in, line) || line != "QUICKBITE1") throw std::runtime_error("Invalid order file.");
    std::vector<Order> loaded;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream row(line);
        Order order;
        int status;
        std::size_t count;
        if (!(row >> order.id >> status >> std::quoted(order.customer) >> std::quoted(order.restaurant) >> count)
            || order.id <= 0 || (!loaded.empty() && order.id <= loaded.back().id)
            || status < 0 || status > 4 || count == 0 || count > 100)
            throw std::runtime_error("Invalid order record.");
        order.status = static_cast<Status>(status);
        for (std::size_t i = 0; i < count; ++i) {
            OrderLine item;
            if (!(row >> item.itemId >> std::quoted(item.name) >> item.unitCents >> item.quantity)
                || item.unitCents < 0 || item.quantity < 1 || item.quantity > 99)
                throw std::runtime_error("Invalid order item.");
            order.lines.push_back(item);
        }
        row >> std::ws;
        if (!row.eof()) {
            int payment;
            if (!(row >> payment) || payment < 0 || payment > 2) throw std::runtime_error("Invalid payment method.");
            order.payment = static_cast<PaymentMethod>(payment);
            row >> std::ws;
            if (!row.eof()) throw std::runtime_error("Unexpected order data.");
        }
        loaded.push_back(order);
    }
    if (in.bad()) throw std::runtime_error("Could not read orders.");
    orders_ = std::move(loaded);
}
}

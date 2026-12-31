#pragma once
#include <map>
#include <string>
#include <vector>

namespace quickbite {
struct MenuItem {
    int id;
    std::string name;
    int priceCents;
};
struct Restaurant {
    int id;
    std::string name;
    std::vector<MenuItem> menu;
};
struct OrderLine {
    int itemId;
    std::string name;
    int unitCents;
    int quantity;
};
enum class Status { Placed, Preparing, OutForDelivery, Delivered, Cancelled };
enum class PaymentMethod { CashOnDelivery, Upi, Card };
std::string paymentName(PaymentMethod method);
struct Order {
    int id;
    std::string customer;
    std::string restaurant;
    std::vector<OrderLine> lines;
    Status status = Status::Placed;
    PaymentMethod payment = PaymentMethod::CashOnDelivery;
    long long total() const;
};
std::string statusName(Status status);
std::string money(long long cents);
std::vector<Restaurant> sampleRestaurants();

// Local demonstration profiles. Selecting a profile does not authenticate a user.
class ProfileStore {
    std::vector<std::string> names_;
public:
    const std::vector<std::string>& names() const { return names_; }
    bool add(const std::string& name);
    bool contains(const std::string& name) const;
    void save(const std::string& path) const;
    void load(const std::string& path);
};

class DeliveryService {
    std::vector<Restaurant> restaurants_ = sampleRestaurants();
    std::vector<Order> orders_;
public:
    const std::vector<Restaurant>& restaurants() const { return restaurants_; }
    const std::vector<Order>& orders() const { return orders_; }
    int placeOrder(const std::string& customer, int restaurantId, const std::map<int, int>& quantities,
                   PaymentMethod payment = PaymentMethod::CashOnDelivery);
    bool cancelOrder(int id);
    bool advanceOrder(int id);
    void save(const std::string& path) const;
    void load(const std::string& path);
};
}

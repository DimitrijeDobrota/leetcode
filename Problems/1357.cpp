class Cashier {
    std::unordered_map<int, int> lookup;
    double discount;
    int n;
    int customer;

public:
    Cashier(int n, int discount, const std::vector<int>& products, const std::vector<int>& prices)
        : discount((100.0 - discount) / 100.0)
        , n(n)
        , customer(0)
    {
        lookup.reserve(std::size(products));
        for (const auto [product, price]: std::views::zip(products, prices)) {
            lookup.insert(std::make_pair(product, price));
        }
    }
    
    double getBill(const std::vector<int>& product, const std::vector<int>& amount) {
        double total = 0;
        for (const auto [product, amount]: std::views::zip(product, amount)) {
            total += lookup[product] * amount;
        }

        if (++customer == n) {
            customer = 0;
            return total * discount;
        }
        return total;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */